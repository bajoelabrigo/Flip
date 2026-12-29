// Illustrated story: a girl lets a fallen star go home. 7.5 s, vertical. All painted here; a shot can
// also be a finished illustration: pass it in assets and name it in data.pictures: { garden, roof }.
import { captionGroups, caption, makeCanvas, mix, smooth, spring, timeline } from 'flip/common.js';
import { picture } from 'flip/collage.js';
import { stage, paintedSky, stars, hill, house, littleStar, tail, jar, hero, handAt, weather, fog, glow, living, filmed } from 'flip/story.js';

export default async function ({ width: W, height: H, captions, data, asset }) {
  const T = timeline([{ id: 'garden', start: 0 }, { id: 'roof', start: 3.6 }], 7.5), canvas = makeCanvas(W, H), g = canvas.getContext('2d'), u = Math.min(W, H * 9 / 16) / 1080, night = paintedSky(W, H, { seed: 3 }), deep = paintedSky(W, H, { seed: 8, colors: ['#070b28', '#15205a', '#33428c', '#7f78b8'] }), still = {};
  for (const [id, name] of Object.entries(data.pictures ?? {})) still[id] = await picture(asset(name));
  const words = [captionGroups(data.line1 ?? 'One night, a star fell into the garden.', .3, 3.2), captionGroups(data.line2 ?? 'So she climbed up… and let it go home.', 3.9, 7)];
  const wide = (img, plane) => plane(.05, q => q.drawImage(img, -W * .1, -H * .1, W * 1.2, H * 1.2));
  const shots = {
    // The star falls (cause), lands with a bounce, and only then the girl leans in and is lit by it.
    garden({ s, k }) {
      const e = smooth(k), plane = stage(g, W, H, { x: mix(-60, 30, e) * u, y: mix(-170, 60, smooth(s / 1.5)) * u, zoom: mix(1, 1.22, e) }), fall = Math.min(1, s / .85), hit = s - .85, SX = W * .5 + 175 * u, SY = H * .735, x = mix(W * .5 - 520 * u, SX, fall), y = mix(-H * .2, SY, fall * fall) - (hit > 0 ? Math.abs(Math.sin(hit * 7)) * 90 * u * Math.exp(-hit * 3.2) : 0), near = smooth((s - 1.1) / .9), lit = hit > 0 ? 1 : fall * .5;
      wide(night, plane); plane(.08, q => stars(q, W, H * .6, s)); plane(.25, q => { hill(q, W, H, s, { y: H * .6, rise: .07, seed: 4, colors: ['#46508f', '#2a3473'] }); }); plane(.45, q => { house(q, W * .5 - 330 * u, H * .655, 300 * u, { seed: 2 }); hill(q, W, H, s, { y: H * .66, rise: .03, seed: 9, colors: ['#26336c', '#182150'], grass: 26 * u }); });
      plane(.8, q => fog(q, W, H, s, { y: .69, power: .28 })); plane(1, q => {
        hill(q, W, H, s, { y: H * .735, rise: .012, seed: 6, colors: ['#1f3a5e', '#0c1838'], grass: 46 * u }); glow(q, SX, SY, 620 * u, '#ff9f3f', lit * .55);
        if (fall < 1) { tail(q, a => [mix(W * .5 - 520 * u, SX, a), mix(-H * .2, SY, a * a) - 26 * u], fall, { width: 46 * u, length: .42 }); }
        hero(q, { x: mix(W * .5 - 330 * u, W * .5 - 120 * u, near), y: H * .755, h: 560 * u, t: s, step: near > 0 && near < 1 ? s * 11 : undefined, face: hit > 0 ? 'wonder' : 'calm', look: [.9, hit > 0 ? 1 : -.6], lean: near * .07, kneel: smooth((s - 2) / .6) * .9, hands: [[-.13, -.3], [mix(.16, .27, smooth((s - 2.1) / .7)), mix(-.3, -.25, smooth((s - 2.1) / .7))]], light: { x: SX, y: SY - 40 * u, power: lit } });
        littleStar(q, x, y - 26 * u, 34 * u, s, { turn: fall < 1 ? s * 9 : Math.sin(hit * 3) * .12 }); });
      plane(1.7, q => hill(q, W, H, s, { y: H * .93, rise: .02, seed: 13, colors: ['#0a1230', '#050817'], grass: 150 * u, wind: 1.3 }), 7 * u); weather(g, W, H, s, 'fireflies', { n: 26 });
    },
    // She opens the jar; the star rises, the camera follows it and the whole town lights up.
    roof({ s, k }) {
      const up = smooth((s - 1.1) / 2.5), rise = up * up, plane = stage(g, W, H, { x: 0, y: mix(90, -330, smooth((s - 1) / 2.6)) * u, zoom: mix(1.26, 1.02, smooth(k)) }), me = { x: W * .5 - 60 * u, y: H * .75, h: 520 * u }, hands = [[-.055, -.36], [.115, -.36]], [hx, hy] = handAt(me, [.03, -.29]), open = smooth((s - .75) / .3), x = hx + Math.sin(rise * 9) * 70 * u * (1 - rise), y = mix(hy - 44 * u, -H * .12, rise), town = smooth((s - 2.1) / 1.2);
      wide(deep, plane); plane(.08, q => { q.save(); q.globalAlpha = .35 + town * .65; stars(q, W, H * .75, s, { n: 150, seed: 7 }); q.restore(); }); plane(.3, q => { hill(q, W, H, s, { y: H * .62, rise: .05, seed: 3, colors: ['#2f3c80', '#1a2458'] }); for (let i = 0; i < 6; i++) house(q, W * .5 + (i - 2.5) * 205 * u, H * (.665 + (i % 2) * .018), 150 * u, { seed: i + 3, lit: .12 + town * .88, wall: '#202b63' }); hill(q, W, H, s, { y: H * .69, rise: .012, seed: 12, colors: ['#26327a', '#131b48'] }); }); plane(.6, q => fog(q, W, H, s, { y: .7, power: .4 }));
      plane(1, q => { q.fillStyle = '#121838'; q.beginPath(); q.moveTo(-W, H * 1.35); q.lineTo(W * .5 - 150 * u, H * .738); q.lineTo(W * .5 + 60 * u, H * .738); q.lineTo(W * 2, H * 1.4); q.lineTo(W * 2, H * 2); q.lineTo(-W, H * 2); q.fill(); q.strokeStyle = '#2b3672'; q.lineWidth = 7 * u; for (let i = 1; i < 9; i++) { q.beginPath(); for (let a = -9; a <= 9; a++) { const px = W * .5 + a * 78 * u, py = H * .75 + i * 62 * u; if (Math.abs(a) > i * 1.3 + 1.2) continue; q.moveTo(px - 39 * u, py); q.arc(px, py, 39 * u, Math.PI, 0, true); } q.stroke(); }
        glow(q, x, y, 640 * u, '#ff9f3f', .45); const holds = () => jar(q, hx, hy, 100 * u, { lid: 1 - open }); hero(q, { ...me, t: s,  face: s < 1 ? 'calm' : 'smile', look: [.5, mix(.7, -1, up)], hands, light: { x, y, power: mix(1, .45, up) } });   holds(); littleStar(q, x, y, mix(18, 36, up) * u, s, { turn: Math.sin(s * 3) * .15 }); });
      weather(g, W, H, s, 'dust', { n: 40 });
    }
  };
  // What happens and when, for the sounds. until: how long it lasts.
  const events = [{ t: 0, until: .85, what: 'star falls' }, ...[0, 1, 2, 3].map(i => ({ t: .85 + i * Math.PI / 7, what: 'star bounces' })), { t: 1.1, until: 2, what: 'steps on grass' }, { t: 0, until: 7.5, what: 'crickets' }, { t: 3.6, what: 'page turns to light' }, { t: 4.4, what: 'jar opens' }, { t: 4.7, until: 7.2, what: 'star rises' }, { t: 5.8, what: 'windows light up' }];
  return { canvas, duration: T.duration, events, draw(t) {
    const q = T.at(t); g.globalAlpha = 1; g.filter = 'none'; g.fillStyle = '#070b28'; g.fillRect(0, 0, W, H);
    if (still[q.id]) living(g, still[q.id], W, H, t, q.k); else shots[q.id](q);
    filmed(g, W, H, t); const cut = Math.max(0, 1 - Math.abs(t - 3.6) / .16); if (cut) { g.globalAlpha = cut; g.fillStyle = '#ffe6a8'; g.fillRect(0, 0, W, H); g.globalAlpha = 1; }
    if (captions) caption(g, W, H, words[q.id === 'garden' ? 0 : 1], t, { px: 78 * u, y: .2, active: '#ffd76a', outline: 16 * u });
  } };
}
