// Shadow theatre: jointed leather puppets behind a lit cloth. 2D canvas.
import { makeCanvas, random, fbm, mix } from 'flip/common.js';

const INK = '#1a0a08';
export const limb = (c, x0, y0, x1, y1, r0, r1) => { const a = Math.atan2(y1 - y0, x1 - x0); c.beginPath(); c.arc(x0, y0, r0, a + Math.PI / 2, a - Math.PI / 2); c.arc(x1, y1, r1, a - Math.PI / 2, a + Math.PI / 2); c.closePath(); c.fill(); };
// Punches light through the leather; a tinted hole lets coloured light in.
export const hole = (c, path, tint) => { c.save(); c.globalCompositeOperation = 'destination-out'; path(c); c.fill(); if (tint) { c.globalCompositeOperation = 'source-over'; c.fillStyle = tint; path(c); c.fill(); } c.restore(); };
export const bone = (x, y, a, l) => [x + Math.sin(a) * l, y + Math.cos(a) * l];

// puppet(c, {…}): one figure in profile, h tall, feet near (x, y). pose: { leg: [thigh, shin]x2, arm: [upper, fore]x2, lean, head, fly }
export function puppet(c, { x, y, h, dir = 1, kind = 'son', pose, t }) {
  const father = kind === 'father'; c.save(); c.translate(x, y); c.scale(dir * h / 100, h / 100); c.fillStyle = INK; c.strokeStyle = INK; c.lineJoin = c.lineCap = 'round';
  const hip = [0, -47 + (pose.drop ?? 0)], lean = pose.lean ?? 0, neck = [hip[0] + Math.sin(lean) * 33, hip[1] - Math.cos(lean) * 33], fly = pose.fly ?? 0;
  const at = (u, v) => [hip[0] + Math.sin(lean) * u + Math.cos(lean) * v, hip[1] - Math.cos(lean) * u + Math.sin(lean) * v];
  const leg = ([a, b], back) => { const k = bone(...hip, a, 23), f = bone(...k, b, 23); limb(c, ...hip, ...k, 6, 4.2); limb(c, ...k, ...f, 4.2, 2.4); c.beginPath(); c.save(); c.translate(...f); c.rotate(-b * .55 + (back ? .25 : 0)); c.moveTo(-3, -2); c.quadraticCurveTo(2, -3, 9.5, 1.5); c.quadraticCurveTo(10, 3.4, 7, 3.4); c.lineTo(-3.4, 3.4); c.closePath(); c.fill(); c.restore(); return { k, f }; };
  const arm = ([a, b], s) => { const e = bone(...s, a, 16.5), w = bone(...e, b, 15); limb(c, ...s, ...e, 4.4, 3.1); limb(c, ...e, ...w, 3.1, 1.9); c.save(); c.translate(...w); c.rotate(-b); c.beginPath(); c.ellipse(0, 3, 2.3, 4.2, 0, 0, 7); c.fill(); c.beginPath(); c.lineWidth = 1.5; for (const f of [-.5, -.1, .35]) { c.moveTo(0, 4); c.lineTo(Math.sin(f) * 5.5, 4 + Math.cos(f) * 5); } c.moveTo(1, 1); c.lineTo(4.4, 3.8); c.stroke(); c.restore(); return { e, w }; };
  const shoulder = at(29, 0); arm(pose.arm[1], shoulder); const b = leg(pose.leg[1], true), a = leg(pose.leg[0]);
  // Robe: from the shoulders to the shins, its hem follows the legs and trails behind.
  const wave = n => Math.sin(t * 9 - n * 1.3) * (1 + fly * 2.2), front = Math.max(a.k[0], b.k[0]) + (father ? 7 : 3.5), rear = Math.min(a.k[0], b.k[0]) - (father ? 7 : 3), low = father ? -11 : -27, L = at(31, -7), R = at(31, 6.4);
  c.beginPath(); c.moveTo(...at(34, 0)); c.quadraticCurveTo(...at(34, 6), ...R); c.quadraticCurveTo(...at(14, 9.5), hip[0] + 8.5, hip[1] + 3); c.quadraticCurveTo(front + 1, hip[1] + 14, front + 1, low - 1 + wave(0) * .5);
  if (father) { for (let i = 1; i <= 5; i++) { const u = i / 5, hx = mix(front, rear - fly * 17, u), hy = low + 1 - u * fly * 9 + wave(i) * .9; c.quadraticCurveTo(hx + (front - rear + fly * 17) * .1, hy + 3.4, hx, hy); } } else { for (let i = 1; i <= 7; i++) { const u = i / 7, hx = mix(front, rear, u); c.lineTo(hx + 1.6, low + (i % 2 ? 6 : -1) + wave(i) * .4); c.lineTo(hx, low + (i % 3 ? -2 : 3)); } }
  c.quadraticCurveTo(hip[0] - 12 - fly * 7, hip[1] + 8, hip[0] - 7.5, hip[1] - 1); c.quadraticCurveTo(...at(14, -9.5), ...L); c.closePath(); c.fill();
  if (father) { // cloak that streams out behind
    c.beginPath(); c.moveTo(...at(33, 1)); const n = 7, len = 30 + fly * 26; for (let i = 1; i <= n; i++) { const u = i / n; c.lineTo(at(33, -5)[0] - u * len * (.35 + .65 * fly), at(33, 0)[1] + u * (54 - fly * 34) + wave(i) * u * 2.2); } c.lineTo(at(33, 0)[0] - len * (.3 + .55 * fly), at(33, 0)[1] + 63 - fly * 26 + wave(8)); c.quadraticCurveTo(hip[0] - 9, hip[1] + 6, ...at(8, -7)); c.closePath(); c.fill();
    hole(c, p => { p.beginPath(); for (let i = 0; i < 5; i++) { const [px, py] = at(25 - i * 5.6, Math.sin(i * 1.4) * .4); p.moveTo(px, py - 2.1); p.lineTo(px + 1.7, py); p.lineTo(px, py + 2.1); p.lineTo(px - 1.7, py); p.closePath(); } }, 'rgba(196,58,24,.62)');
    hole(c, p => { p.beginPath(); for (let i = 0; i < 6; i++) { const u = (i + .5) / 6, px = mix(front - 3, rear + 2, u), py = low - 6 + Math.sin(i * 2) * .5; p.moveTo(px + 1.5, py); p.arc(px, py, 1.5, 0, 7); } }, 'rgba(226,142,30,.7)');
    hole(c, p => { p.beginPath(); const [x0, y0] = at(1.5, -7.5), [x1, y1] = at(1.5, 8), [x2, y2] = at(4, 8), [x3, y3] = at(4, -7.5); p.moveTo(x0, y0); p.lineTo(x1, y1); p.lineTo(x2, y2); p.lineTo(x3, y3); p.closePath(); }, 'rgba(226,142,30,.7)');
  } else { hole(c, p => { p.beginPath(); for (const [u, v, s] of [[20, -2.5, 1.7], [9, 2.6, 2.1], [-6, -1, 1.6]]) { const [px, py] = at(u, v); p.moveTo(px - s, py); p.lineTo(px + s * .3, py - s * 1.1); p.lineTo(px + s, py + s * .5); p.closePath(); } }); }
  // Head in profile: brow, nose, lips, beard and turban for the father; loose hair for the son.
  c.save(); c.translate(...neck); c.rotate(lean * .6 + (pose.head ?? 0)); limb(c, 0, 3, 1, -6, 3.6, 3.1); c.beginPath(); c.moveTo(-6.4, -10); c.bezierCurveTo(-7.4, -19, 4, -21, 5.6, -14.6); c.lineTo(5.4, -12.6); c.lineTo(8.6, -8.8); c.quadraticCurveTo(8.4, -8, 6.7, -7.9); c.lineTo(7.4, -6.4); c.lineTo(6.5, -5.7); c.lineTo(7, -4.6);
  if (father) { c.bezierCurveTo(12, -2, 13.5, 5, 9.4, 12.4); c.bezierCurveTo(7, 8.5, 1.5, 4, -2, -2.6); } else c.bezierCurveTo(6.6, -1.6, 3.6, -1, .4, -2.4); c.quadraticCurveTo(-5, -4, -6.4, -10); c.fill();
  if (father) { c.beginPath(); c.ellipse(-1.6, -17.6, 9.4, 6.6, -.16, 0, 7); c.fill(); c.beginPath(); c.ellipse(-2.4, -21.2, 6.2, 4.6, -.1, 0, 7); c.fill(); c.beginPath(); c.moveTo(-9, -17); c.bezierCurveTo(-13 - fly * 4, -10 + wave(2) * .5, -11 - fly * 6, -2 - fly * 4 + wave(3) * .7, -14 - fly * 7, 5 - fly * 8 + wave(4)); c.bezierCurveTo(-9 - fly * 3, 0, -6, -6, -4, -11); c.fill(); hole(c, p => { p.beginPath(); p.moveTo(-9.6, -16.6); p.quadraticCurveTo(-1, -13.8, 6.8, -18.4); p.quadraticCurveTo(-1, -15.2, -9.9, -18.2); p.closePath(); }, 'rgba(226,142,30,.7)'); }
  else { c.beginPath(); c.moveTo(5.4, -15.4); c.bezierCurveTo(3, -23, -9, -21, -8.6, -11); c.lineTo(-10.8, -5.8); c.lineTo(-7.6, -7.2); c.lineTo(-8.4, -2); c.lineTo(-4.4, -5); c.lineTo(-1, -11.5); c.closePath(); c.fill(); }
  hole(c, p => { p.beginPath(); p.moveTo(2.6, -11.1); p.quadraticCurveTo(4.1, -11.9, 5.1, -11); p.quadraticCurveTo(4, -10.5, 2.6, -11.1); p.closePath(); }); c.restore();
  const hand = arm(pose.arm[0], shoulder); if (pose.staff) { c.lineWidth = 1.9; c.beginPath(); c.moveTo(hand.w[0] + 3.5, hand.w[1] - 30); c.lineTo(hand.w[0] - 2, 2); c.stroke(); }
  // The rod of the puppeteer, thin and faint.
  c.globalAlpha = .36; c.lineWidth = .7; c.beginPath(); c.moveTo(...at(18, 0)); c.lineTo(at(18, 0)[0] - 13, 190); c.stroke(); c.restore();
}
// stride(phase, step, lift): the two legs of a walk or a run.
export const stride = (p, wide, lift = 1) => [0, Math.PI].map(o => { const s = Math.sin(p + o), c = Math.cos(p + o); return [s * wide, s * wide - Math.max(0, c) * lift - .12]; });

// The cloth, the lamp and what is drawn on it. Each frame: lamp(), then cast() from far to near, then finish().
export function shadowStage(W, H) {
  const canvas = makeCanvas(W, H), g = canvas.getContext('2d'), U = W / 1080, layer = makeCanvas(W, H), q = layer.getContext('2d');
  // The cloth: a real weave, folds and a hem.
  const cloth = makeCanvas(W, H, (c, w, h) => {
    const d = c.createImageData(w, h); for (let y = 0; y < h; y++) for (let x = 0; x < w; x++) { const weave = ((x >> 1) + (y >> 1)) % 2 ? 7 : -7, slub = (fbm(x * .012, y * .5, 2) - .5) * 26 + (fbm(x * .5, y * .012, 2) - .5) * 26, fold = Math.sin(x * .011 + fbm(x * .002, y * .0012, 3) * 7) * 9, stain = (fbm(x * .004, y * .004, 4) - .5) * 44, v = 214 + weave + slub + fold + stain; d.data.set([v, v, v, 255], (y * w + x) * 4); } c.putImageData(d, 0, 0);
  });
  const rnd = random(7), motes = Array.from({ length: 46 }, () => [rnd(), rnd(), rnd(), rnd()]);
  // Draws on a clear layer and lays it on the cloth, softer the farther the puppet is from it.
  const cast = (blur, alpha, draw) => { q.setTransform(1, 0, 0, 1, 0, 0); q.clearRect(0, 0, W, H); q.save(); draw(q); q.restore(); g.save(); g.globalCompositeOperation = 'multiply'; g.globalAlpha = alpha; g.filter = blur > .2 ? `blur(${blur * U}px)` : 'none'; g.drawImage(layer, 0, 0); g.restore(); };
  const ground = (c, dx, y0, amp, seed) => { c.fillStyle = INK; c.beginPath(); c.moveTo(0, H); for (let x = 0; x <= W; x += 6) c.lineTo(x, y0 - (fbm((x + dx) * .0021 / U + seed, seed, 3) - .5) * amp); c.lineTo(W, H); c.fill(); };
  const heightAt = (x, dx, y0, amp, seed) => y0 - (fbm((x + dx) * .0021 / U + seed, seed, 3) - .5) * amp;
  const tree = (c, x, y, s, t) => { const r = random(12); c.save(); c.translate(x, y); c.scale(s, s); c.fillStyle = c.strokeStyle = INK; c.lineCap = 'round'; const branch = (x0, y0, a, l, w, n) => { const x1 = x0 + Math.sin(a) * l, y1 = y0 - Math.cos(a) * l; c.lineWidth = w; c.beginPath(); c.moveTo(x0, y0); c.quadraticCurveTo(x0 + Math.sin(a - .3) * l * .5, y0 - Math.cos(a - .3) * l * .5, x1, y1); c.stroke(); if (n) { for (const d of [-.62, .12, .66]) branch(x1, y1, a + d + (r() - .5) * .4 + Math.sin(t * 1.3 + n) * .012, l * (.62 + r() * .16), w * .56, n - 1); } else for (let i = 0; i < 8; i++) { c.save(); c.translate(x1 + (r() - .5) * 46, y1 + (r() - .5) * 38); c.rotate(r() * 6 + Math.sin(t * 1.6 + i) * .12); c.beginPath(); c.ellipse(0, 0, 11, 4.2, 0, 0, 7); c.fill(); c.restore(); } }; branch(0, 0, -.06, 190, 34, 3); c.restore(); };
  const home = (c, x, y, s, lit) => { c.save(); c.translate(x, y); c.scale(s, s); c.fillStyle = INK; c.fillRect(-150, -150, 300, 170); c.fillRect(-165, -164, 330, 20); c.fillRect(20, -262, 120, 120); c.beginPath(); c.arc(80, -262, 60, Math.PI, 0); c.fill(); for (let i = 0; i < 6; i++) c.fillRect(-150 + i * 30, -180, 16, 20); for (const [a, b, w, h] of [[-100, -108, 44, 60], [56, -232, 40, 58]]) hole(c, p => { p.beginPath(); p.moveTo(a, b + h); p.lineTo(a, b + w / 2); p.arc(a + w / 2, b + w / 2, w / 2, Math.PI, 0); p.lineTo(a + w, b + h); p.closePath(); }, `rgba(232,140,30,${lit})`); hole(c, p => { p.beginPath(); p.moveTo(-20, 20); p.lineTo(-20, -60); p.arc(12, -60, 32, Math.PI, 0); p.lineTo(44, 20); p.closePath(); }, `rgba(240,160,50,${lit})`); c.restore(); };
  const birds = (c, t) => { c.strokeStyle = INK; c.lineWidth = 5 * U; c.lineCap = c.lineJoin = 'round'; for (let i = 0; i < 5; i++) { const x = W * (.12 + i * .075 + t * .055) - (i % 2) * 14 * U, y = H * (.27 - t * .012 + Math.abs(i - 2) * .016), f = Math.sin(t * 7 + i * 1.4) * 13 * U; c.beginPath(); c.moveTo(x - 30 * U, y - f); c.quadraticCurveTo(x - 12 * U, y - 13 * U, x, y); c.quadraticCurveTo(x + 12 * U, y - 13 * U, x + 30 * U, y - f); c.stroke(); } };
  const flame = t => 1 + .035 * Math.sin(t * 8.3) + .025 * Math.sin(t * 13.7 + 1) + .02 * Math.sin(t * 21.1);
  // The lamp behind the cloth at (cx, cy); warm 0..1 makes it brighter.
  const lamp = (t, cx, cy, warm = 0) => {
    const flicker = flame(t);
    g.setTransform(1, 0, 0, 1, 0, 0); g.globalCompositeOperation = 'source-over'; g.globalAlpha = 1; g.filter = 'none'; const L = g.createRadialGradient(cx, cy, 0, cx, cy, H * .66 * flicker); for (const [k, c0, c1] of [[0, [255, 226, 160], [255, 236, 178]], [.22, [250, 184, 92], [255, 200, 104]], [.52, [206, 104, 34], [228, 124, 42]], [.8, [98, 36, 16], [126, 46, 18]], [1, [26, 9, 8], [40, 13, 9]]]) L.addColorStop(k, `rgb(${c0.map((v, i) => Math.round(mix(v, c1[i], warm)))})`); g.fillStyle = L; g.fillRect(0, 0, W, H);
  };
  // A soft light between two puppets.
  const glow = (x, y, r, a) => { g.save(); g.globalCompositeOperation = 'screen'; const b = g.createRadialGradient(x, y, 0, x, y, r); b.addColorStop(0, `rgba(255,190,96,${a})`); b.addColorStop(1, 'rgba(255,150,60,0)'); g.fillStyle = b; g.fillRect(0, 0, W, H); g.restore(); };
  // The weave of the cloth over everything, dust in the light and dark corners.
  const finish = t => {
    g.save(); g.globalCompositeOperation = 'multiply'; g.globalAlpha = .82; g.drawImage(cloth, 0, 0); g.restore();
    g.save(); g.globalCompositeOperation = 'screen'; for (const [a, b, c0, d] of motes) { const x = ((a + t * .012 * (c0 - .4) + Math.sin(t * .6 + d * 9) * .012) % 1) * W, y = ((b - t * (.015 + c0 * .03) + 2) % 1) * H; g.fillStyle = `rgba(255,214,140,${.1 + .25 * d * (.5 + .5 * Math.sin(t * 2 + d * 20))})`; g.beginPath(); g.arc(x, y, (1.5 + c0 * 3.5) * U, 0, 7); g.fill(); } g.restore();
    const v = g.createRadialGradient(W / 2, H * .48, W * .5, W / 2, H * .48, H * .62); v.addColorStop(0, 'rgba(0,0,0,0)'); v.addColorStop(1, 'rgba(8,2,2,.82)'); g.fillStyle = v; g.fillRect(0, 0, W, H);
  };
  return { canvas, g, U, cast, ground, heightAt, tree, home, birds, flame, lamp, glow, finish };
}
