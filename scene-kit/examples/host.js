// A painted person tells it to the viewer: the mouth follows the voice and the face acts what is said.
// data: { who, text, sky, cues, cards, captions, lead }. text: only while there is no voice. cards land on a word of the voice.
import { clamp, makeCanvas, mix } from 'flip/common.js';
import { blend, damped, drawType, ease, setType } from 'flip/motion.js';
import { speech } from 'flip/speech.js';
import { icon } from 'flip/figures.js';
import { acting, person, puppet } from 'flip/puppet.js';

export default async function ({ width: W, height: H, data, voice, asset, brand, captions = true }) {
  const d = { who: 'vera', text: 'Hola, ¿tu video tiene muchas pausas? En Flip Studio, abre Quitar silencios. La aplicación encuentra las pausas y las corta por ti.', sky: ['#8fd3d1', '#d9f0ea'], cards: [{ word: 'pausas', title: 'Muchas pausas', icon: 'clock' }, { word: 'quitar', title: 'Quitar silencios', icon: 'scissors' }, { word: 'corta', title: 'Listo, sin pausas', icon: 'check' }], ...data }; if (voice) { d.text = data?.text ?? ''; d.cards = data?.cards ?? []; }
  // The person greets first and speaks `lead` seconds later: put the voice at that second of the timeline.
  if (voice && d.lead > 0) voice = { ...voice, duration: voice.duration + d.lead, levels: [...Array(Math.round(d.lead * voice.rate)).fill(0), ...voice.levels], words: voice.words.map(q => ({ ...q, t: q.t + d.lead, end: q.end + d.lead })) };
  // Without cues: a wave on the first word and a thumb up at the end.
  // Wide: the person on the left and the cards beside; tall: cards and captions above the head. Nothing ever covers the face or the hands.
  const wide = W > H, U = Math.min(W, H) / 1080, say = speech(voice, { text: d.text }), who = d.meta ? await puppet(asset, d.who, d.meta) : await person(d.who), last = say.words.at(-1), play = acting(say, d.cues ?? [{ t: (say.words[0]?.t ?? 0) + .02, pose: 'hola', to: (say.words[1]?.t ?? 1) + .4, wave: true }, { t: (last?.t ?? Math.max(1.6, say.duration - .6)) - .1, pose: 'bien', to: 1e9 }]), D = d.duration ?? say.duration + .8, canvas = makeCanvas(W, H), g = canvas.getContext('2d');
  const CX = W * (wide ? .27 : .5), TALL = H * (d.size ?? (wide ? .92 : .66)), ink = d.ink ?? brand?.ink ?? '#152a38', accent = d.accent ?? brand?.accent ?? '#35d0ba', font = brand?.font;
  const back = makeCanvas(W, H, g => { const l = g.createLinearGradient(0, 0, 0, H); l.addColorStop(0, d.sky[0]); l.addColorStop(1, d.sky[1]); g.fillStyle = l; g.fillRect(0, 0, W, H); const r = g.createRadialGradient(CX, H * .56, 0, CX, H * .56, Math.min(W, H) * .72); r.addColorStop(0, 'rgba(255,255,255,.55)'); r.addColorStop(1, 'rgba(255,255,255,0)'); g.fillStyle = r; g.fillRect(0, 0, W, H); });
  const type = (s, px, most) => { const o = { px: px * U, weight: 800, ...(font ? { font } : {}) }, k = setType(s, o); return k.w > most ? setType(s, { ...o, px: o.px * most / k.w }) : k; };

  // ---- cards: each one arrives a little before its word and stays until the next ----
  const plain = w => w.toLowerCase().normalize('NFD').replace(/[^a-z0-9ñ]/g, ''); let after = 0;
  const cards = d.cards.map(c => { const t = c.t ?? say.words.find(q => q.t >= after && plain(q.w).startsWith(plain(c.word)))?.t ?? after; after = t + .01; return { ...c, t: t - .12, type: type(c.title, 62, 640 * U) }; }); cards.forEach((c, i) => { c.to = cards[i + 1]?.t ?? 1e9; });
  const BX = wide ? W * .73 : W / 2, BY = wide ? H * .42 : H * .165, BW = (wide ? 860 : 900) * U, BH = 250 * U;
  const card = (c, t) => { const p = damped(t - c.t, .72, 2.1), out = ease.in(clamp((t - c.to + .16) / .22)); if (p <= 0 || out >= 1) return; const x = -BW / 2 + 125 * U;
    g.save(); g.translate(BX, BY + (1 - p) * -170 * U - out * 90 * U); g.scale(mix(.82, 1, p), mix(.82, 1, p)); g.globalAlpha = clamp((t - c.t) / .1) * (1 - out); g.shadowColor = 'rgba(20,50,70,.28)'; g.shadowBlur = 50 * U; g.shadowOffsetY = 20 * U; g.fillStyle = ink; g.beginPath(); g.roundRect(-BW / 2, -BH / 2, BW, BH, 48 * U); g.fill(); g.shadowColor = 'transparent';
    const k = damped(t - c.t - .12, .5, 2.6); g.fillStyle = accent; g.beginPath(); g.arc(x, 0, 72 * U * k, 0, 7); g.fill(); if (c.icon && k > .05) icon(g, c.icon, x, 0, 80 * U * k, ink, { line: 2.4 }); g.translate(x + 110 * U + c.type.w / 2, 0); drawType(g, c.type, 0, 0, '#ffffff'); g.restore(); };

  // ---- captions: short lines, the word being said in colour, where neither the mouth nor the hands ever are ----
  const groups = []; for (const q of say.words) { const l = groups.at(-1); if (l && [...l.map(x => x.w), q.w].join(' ').length < 21 && !/[.!?,;:]$/.test(l.at(-1).w)) l.push(q); else groups.push([q]); }
  const lines = groups.map((q, i) => ({ from: q[0].t - .05, to: (groups[i + 1]?.[0].t ?? 1e9) - .05, words: q, type: type(q.map(x => x.w).join(' '), 68, W * .84) }));
  const caption = t => { const l = lines.find(q => t >= q.from && t < q.to); if (!l) return; const z = mix(.94, 1, damped(t - l.from, .7, 3)); g.save(); g.globalAlpha = clamp((t - l.from) / .05); g.translate(wide ? BX : W / 2, wide ? H * .74 : H * .322); g.scale(z, z); g.fillStyle = blend(ink, '#000000', .06); g.beginPath(); g.roundRect(-l.type.w / 2 - 40 * U, -64 * U, l.type.w + 80 * U, 128 * U, 38 * U); g.fill(); drawType(g, l.type, 0, 0, '#ffffff', q => ({ color: t >= l.words[Math.min(q.word, l.words.length - 1)].t - .04 && t < (l.words[q.word + 1]?.t ?? 1e9) - .04 ? '#ffd257' : '#ffffff' })); g.restore(); };

  return { canvas, duration: D, events: cards.map(c => ({ t: c.t + .1, what: 'card: ' + c.title, sound: 'pop' })), draw(t) {
    g.clearRect(0, 0, W, H); if (!d.clear && !globalThis.flip?.transparent) g.drawImage(back, 0, 0); who.draw(g, CX, H, TALL, t, { say, play }); for (const c of cards) card(c, t); if (captions) caption(t);
  } };
}
