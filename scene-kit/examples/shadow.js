// Shadow theatre: jointed leather puppets behind a lit cloth. The father runs to the son. 6 s, vertical.
import { random, mix, clamp, smooth, ramp } from 'flip/common.js';
import { shadowStage, puppet, stride } from 'flip/shadow.js';

export default async function ({ width: W, height: H, captions, data }) {
  const texts = data.texts ?? ['“While he was still far off,', 'his father saw him… and ran.”', 'Luke 15:20'];
  const stage = shadowStage(W, H), { canvas, g, U, cast, ground, heightAt, tree, home, birds } = stage;
  // 0-3.7: they come towards each other. 3.7-6: the embrace, and it breathes.
  function figures(t) {
    const meet = ramp(t, 3.35, 4.15), base = H * .815, near = 1 + .1 * smooth(t / 6), pan = t * 60 * U, amp = 120 * U;
    const sonX = mix(W * .13, W * .40, smooth(clamp(t / 3.9)) * .55 + clamp(t / 3.9) * .45), run = clamp(t / 3.75), fatherX = mix(W * 1.32, W * .615, run * .8 + smooth(run) * .2);
    const sway = Math.sin(t * 1.5) * .018, sp = Math.min(t, 3.9) * 4.1, fp = Math.min(t, 3.75) * 10.4, legsS = stride(sp, .36 * (1 - meet), .5), legsF = stride(fp, .74, 1.25), M = (a, b) => mix(a, b, meet), M2 = (a, b) => [M(a[0], b[0]), M(a[1], b[1])];
    const lift = Math.abs(Math.sin(fp)) * 3.2 * (1 - meet);
    const son = { x: sonX, y: heightAt(sonX, pan, base, amp, 3.3) + 6 * U, h: 660 * U * near, dir: 1, kind: 'son', t, pose: { leg: [M2(legsS[0], [.95, -.75]), M2(legsS[1], [.18, -1.42])], arm: [M2([.5 + Math.sin(sp) * .08, 1.05], [1.32, 1.72]), M2([-.25 + Math.sin(sp) * .25, .1], [1.05, 1.5])], lean: M(.24 + Math.sin(sp * 2) * .025, .26 + sway), head: M(.36, .02), drop: M(Math.abs(Math.sin(sp)) * 1.2, 15), staff: t < 3.2 } };
    const father = { x: fatherX, y: heightAt(fatherX, pan, base, amp, 3.3) + 6 * U - lift * 5 * U, h: mix(590, 800, smooth(t / 4)) * U * near, dir: -1, kind: 'father', t: t, pose: { leg: [M2(legsF[0], [.34, -.05]), M2(legsF[1], [-.3, -.4])], arm: [M2([1.75 + Math.sin(fp) * .16, 1.95], [1.02, .42]), M2([1.35 - Math.sin(fp) * .16, 1.75], [.8, .16])], lean: M(.34, .3 + sway), head: M(-.12, .42), fly: M(1, .1 + .06 * Math.sin(t * 2)), drop: M(0, 2) } };
    return { son, father, base, pan, amp, meet };
  }
  const line = (txt, y, px, a, color) => { g.save(); g.globalAlpha = a; g.font = `700 ${px}px "Playfair Display"`; g.textAlign = 'center'; g.fillStyle = color; g.fillText(txt, W / 2, y); g.restore(); };
  // What happens and when, for the sounds. until: how long it lasts.
  const events = [...Array.from({ length: 12 }, (_, i) => ({ t: i * Math.PI / 10.4, what: 'father runs' })), ...Array.from({ length: 5 }, (_, i) => ({ t: (i + .5) * Math.PI / 4.1, what: 'son walks' })), { t: 0, until: 6, what: 'evening air' }, { t: 3.2, what: 'staff falls' }, { t: 3.75, what: 'they embrace' }];
  return { canvas, duration: 6, events, draw(t) {
    const f = figures(t), flame = stage.flame(t), warm = ramp(t, 3.5, 5); stage.lamp(t, W * mix(.62, .5, warm), H * .52, warm);
    // Far hills and the house, out of focus and pale; the road, the tree and the puppets, crisp.
    cast(9, .28, c => ground(c, f.pan * .25, H * .69, 330 * U, 9.1)); cast(5, .42, c => { const dx = f.pan * .5; ground(c, dx, H * .75, 210 * U, 5.7); home(c, W * .84 - dx * .5, heightAt(W * .84 - dx * .5, dx, H * .75, 210 * U, 5.7) + 6 * U, .78 * U, .55 + .45 * flame - .3); });
    cast(2.5, .75, c => birds(c, t));
    cast(1.6, .97, c => { ground(c, f.pan, f.base, f.amp, 3.3); c.lineCap = 'round'; c.strokeStyle = '#1a0a08'; const r = random(5); for (let i = 0; i < 150; i++) { const x = ((r() * 1.5 * W - f.pan) % (W * 1.4) + W * 1.4) % (W * 1.4) - W * .1, y = heightAt(x, f.pan, f.base, f.amp, 3.3), h = (12 + r() * 42) * U; c.lineWidth = (2 + r() * 3) * U; c.beginPath(); c.moveTo(x, y + 6); c.quadraticCurveTo(x, y - h * .6, x + (Math.sin(t * 1.9 + i) * 7 + 8) * U, y - h); c.stroke(); } tree(c, W * -.02 - f.pan, heightAt(W * -.02 - f.pan, f.pan, f.base, f.amp, 3.3) + 8 * U, 2.35 * U, t); });
    // The embrace glows through the cloth.
    if (warm) stage.glow((f.son.x + f.father.x) / 2, f.base - 430 * U, 620 * U, .3 * warm * flame);
    const soft = mix(7, .9, smooth(t / 3.6)); cast(1.1, 1, c => puppet(c, f.son)); cast(soft, .98, c => puppet(c, f.father));
    stage.finish(t);
    if (captions) { line(texts[0], H * .125, W * .058, ramp(t, .3, 1) * (1 - ramp(t, 3, 3.4)), '#ffe2a8'); line(texts[1], H * .16, W * .058, ramp(t, 1.2, 1.9) * (1 - ramp(t, 3, 3.4)), '#ffe2a8'); line(texts[2], H * .14, W * .066, ramp(t, 4.3, 5), '#ffe9bd'); }
  } };
}
