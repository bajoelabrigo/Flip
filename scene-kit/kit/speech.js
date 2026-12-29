// The mouth follows the voice. The app hands the scene `voice` = { duration, rate, levels: [0..1...], words: [{ t, end, w }] }
// when render_scene gets one. const say = speech(voice, { text }); say.mouth(t) -> { open, wide, round, teeth, tongue }.
// The words say which shape, the loudness how much. Without words the text is laid over the parts that sound;
// without text either, the loudness alone opens and closes it.
import { clamp, mix } from './common.js';

const V = (open, wide, round = 0, teeth = 0, tongue = 0) => ({ open, wide, round, teeth, tongue });
export const SHUT = V(0, .5);
const SHAPE = { a: V(1, .62), e: V(.62, .85), i: V(.34, 1, 0, .4), o: V(.78, .25, .75), u: V(.36, 0, 1), m: V(0, .5), f: V(.16, .55, 0, 1), l: V(.42, .6, 0, 0, 1), s: V(.17, .85, 0, 1), r: V(.34, .5, .1, .3), k: V(.4, .55), x: V(.28, .2, .7, .8) };
// Which sounds a word makes, one letter for each, near enough for Spanish, English, Portuguese and the like.
export function sounds(word) {
  const w = word.toLowerCase().normalize('NFD').replace(/[\u0300-\u0302\u0304-\u036f]/g, '').replace(/qu(?=[ei])/g, 'k').replace(/gu(?=[ei])/g, 'k').replace(/ch|sh/g, 'x').replace(/ll/g, 'i').replace(/rr/g, 'r').replace(/th/g, 'l').replace(/ph/g, 'f').replace(/[^a-z]/g, '');
  return [...w].map(c => 'aeiou'.includes(c) ? c : 'bmpv'.includes(c) ? 'm' : c === 'f' ? 'f' : 'lndt'.includes(c) ? 'l' : 'szc'.includes(c) ? 's' : c === 'r' ? 'r' : c === 'w' ? 'u' : c === 'y' ? 'i' : 'gkjqx'.includes(c) ? 'k' : '').join('');
}
// The parts that sound: [[from, to]...] in seconds.
export function voiced(levels, rate, { floor = .07, gap = .16, least = .06 } = {}) { const out = []; levels.forEach((v, i) => { if (v < floor) return; const t = i / rate, last = out.at(-1); if (last && t - last[1] < gap) last[1] = t + 1 / rate; else out.push([t, t + 1 / rate]); }); return out.filter(([a, b]) => b - a >= least); }
// Words of a text laid over the parts that sound, by how long each one takes to say.
export function lay(text, levels, rate) {
  const list = String(text).split(/\s+/).filter(w => sounds(w)), parts = voiced(levels, rate), total = parts.reduce((s, [a, b]) => s + b - a, 0); if (!list.length || !total) return []; const size = list.map(w => sounds(w).length + 1.2), all = size.reduce((a, b) => a + b, 0);
  const at = s => { for (const [a, b] of parts) { if (s <= b - a) return a + s; s -= b - a; } return parts.at(-1)[1]; }; let run = 0; return list.map((w, i) => { const t = at(run / all * total + 1e-6); run += size[i]; return { t, end: Math.max(t + .05, at(run / all * total)), w }; });
}
// A text with no voice yet, at the pace of somebody who talks calmly: for a preview before the voice exists.
export function spaced(text) { let t = .2; return String(text).split(/\s+/).filter(w => sounds(w)).map(w => { const from = t, end = t + .11 + .062 * sounds(w).length; t = end + (/[.!?…]["»”]?$/.test(w) ? .5 : /[,;:]$/.test(w) ? .22 : .03); return { t: from, end, w }; }); }
export function speech(voice, { text = '', strength = 1, lead = .045 } = {}) {
  const levels = voice?.levels ?? [], rate = voice?.rate ?? 60, words = voice?.words?.length ? voice.words : text ? levels.length ? lay(text, levels, rate) : spaced(text) : [], keys = [];
  const level = t => { if (!levels.length) return words.some(q => t >= q.t && t < (q.end ?? q.t + .3)) ? .7 : 0; const x = clamp(t * rate, 0, levels.length - 1), i = Math.floor(x); return mix(levels[i], levels[Math.min(levels.length - 1, i + 1)], x - i); };
  words.forEach((q, i) => { const s = sounds(q.w), end = Math.min(q.end ?? q.t + .09 * s.length + .08, words[i + 1]?.t ?? Infinity), size = [...s].map(c => 'aeiou'.includes(c) ? 1.7 : 1), all = size.reduce((a, b) => a + b, 0) || 1; let run = 0; [...s].forEach((c, j) => { keys.push({ t: q.t + (run + size[j] * .35) / all * (end - q.t), s: SHAPE[c] }); run += size[j]; }); keys.push({ t: end, s: words[i + 1] && words[i + 1].t - end < .12 ? V(.2, .5) : SHUT }); });
  const smooth = (a, f = .03) => (level(a - f) + 2 * level(a) + level(a + f)) / 4;
  const mouth = t => {
    const loud = clamp(smooth(t) * 1.35), a = t + lead; if (!keys.length) { const o = clamp((loud - .06) * 1.25) * strength; return V(o * .9, mix(.45, .75, .5 + .5 * Math.sin(t * 7.3)), .5 * clamp(Math.sin(t * 5.1)) * o); }
    let i = keys.findIndex(k => k.t > a); if (i < 0) i = keys.length; const p = keys[i - 1] ?? { t: a - 1, s: SHUT }, n = keys[i] ?? { t: a + 1, s: SHUT }, x = clamp((a - p.t) / Math.max(.03, n.t - p.t)), k = n.t - p.t > .3 && n.s !== SHUT ? clamp((a - n.t + .09) / .09) : x * x * (3 - 2 * x);
    const s = {}; for (const q of ['open', 'wide', 'round', 'teeth', 'tongue']) s[q] = mix(p.s[q], n.s[q], k); const how = levels.length ? clamp((loud - .035) * 9) * mix(.55, 1.12, loud) : 1; s.open = clamp(s.open * how * strength); if (s.open < .02) { s.wide = mix(.5, s.wide, .4); s.round *= .5; } return s;
  };
  // Words said hard: for a nod, a raised brow or a hand.
  const peaks = []; for (let i = 2; i < levels.length - 2; i++) { const t = i / rate; if (levels[i] > .62 && levels[i] >= Math.max(levels[i - 1], levels[i + 1], levels[i - 2], levels[i + 2]) && t - (peaks.at(-1) ?? -9) > .55) peaks.push(t); }
  const accent = t => { let v = 0; for (const p of peaks) { const x = t - p + .06; if (x > 0 && x < .5) v = Math.max(v, Math.sin(Math.PI * clamp(x / .5)) * (1 - x)); } return v; };
  return { mouth, level: t => smooth(t), words, accent, peaks, duration: voice?.duration ?? words.at(-1)?.end ?? 0, talking: t => smooth(t, .12) > .05, word: t => words.findLast(q => t >= q.t && t < (q.end ?? q.t + .4) + .05)?.w ?? '' };
}
