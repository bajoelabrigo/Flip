// A real picture of a program brought to life: lift a button off it, look at a panel, type in a field, tick a box.
// Rects are [x, y, w, h] in pixels of the picture. Only real screens: never invent a button the program lacks.
import { clamp, mix, makeCanvas } from './common.js';

export async function screen(url, { radius = 18 } = {}) {
  const img = new Image(); img.src = url; await img.decode(); const W = img.naturalWidth, H = img.naturalHeight, data = makeCanvas(W, H, g => g.drawImage(img, 0, 0)), all = data.getContext('2d').getImageData(0, 0, W, H).data, known = new Map();
  const hex = p => '#' + [p[0], p[1], p[2]].map(v => v.toString(16).padStart(2, '0')).join(''), colorAt = (x, y) => { const i = (clamp(Math.round(y), 0, H - 1) * W + clamp(Math.round(x), 0, W - 1)) * 4; return hex(all.subarray(i, i + 3)); };
  // The commonest colour on the border of a rect: what is behind its text.
  const behind = ([x, y, w, h]) => { const key = [x, y, w, h].join(); if (known.has(key)) return known.get(key); const n = new Map(); for (let i = 0; i < 40; i++) { const k = i / 40; for (const p of [[x + 1 + k * (w - 2), y + 1], [x + 1 + k * (w - 2), y + h - 2], [x + 1, y + 1 + k * (h - 2)], [x + w - 2, y + 1 + k * (h - 2)]]) { const c = colorAt(...p); n.set(c, (n.get(c) ?? 0) + 1); } } const c = [...n].sort((a, b) => b[1] - a[1])[0][0]; known.set(key, c); return c; };
  const box = (g, [x, y, w, h], r = 0) => { g.beginPath(); g.roundRect(x, y, w, h, r); };
  const self = {
    w: W, h: H, image: img, colorAt, behind,
    // The whole screen with its shadow. Its top left corner is at 0, 0 in pixels of the picture: move and scale before.
    // hide: rects erased with the colour behind them (what will be drawn again, moving).
    draw(g, { hide = [], shadow = .35, r = radius } = {}) { g.save(); if (shadow) { g.save(); g.shadowColor = `rgba(10,12,30,${shadow})`; g.shadowBlur = 90; g.shadowOffsetY = 34; g.fillStyle = '#101018'; box(g, [0, 0, W, H], r); g.fill(); g.restore(); } box(g, [0, 0, W, H], r); g.clip(); g.drawImage(img, 0, 0); for (const q of hide) { g.fillStyle = behind(q); box(g, q, q[4] ?? 0); g.fill(); } g.restore(); },
    // Where a rect is seen from: [x, y, zoom] for camera() of motion.js, so that it fills that part of the W x H picture.
    aim: ([x, y, w, h], VW, VH, fill = .7) => [x + w / 2, y + h / 2, Math.min(VW * fill / w, VH * fill / h)],
    whole: (VW, VH, fill = .86) => [W / 2, H / 2, Math.min(VW * fill / W, VH * fill / H)],
    // A piece of the screen that comes off it. k: 0 lying, 1 in the hand. to: [x, y] where its centre ends, size: how much it grows.
    lift(g, rect, k, { to, size = 1.18, r = 12, turn = 0, glow } = {}) { const [x, y, w, h] = rect, cx = x + w / 2, cy = y + h / 2, s = mix(1, size, k); g.save(); g.translate(mix(cx, to?.[0] ?? cx, k), mix(cy, to?.[1] ?? cy - h * .12, k)); g.rotate(turn * k); g.scale(s, s); if (k > 0) { g.save(); g.shadowColor = `rgba(8,10,28,${.5 * k})`; g.shadowBlur = 60 * k; g.shadowOffsetY = 26 * k; g.fillStyle = '#000'; box(g, [-w / 2, -h / 2, w, h], r); g.fill(); g.restore(); } g.save(); box(g, [-w / 2, -h / 2, w, h], r); g.clip(); g.drawImage(img, x, y, w, h, -w / 2, -h / 2, w, h); g.restore(); if (glow && k > 0) { g.globalAlpha *= k; g.strokeStyle = glow; g.lineWidth = 4 / s; box(g, [-w / 2, -h / 2, w, h], r); g.stroke(); } g.restore(); },
    // Everything darker but one part. k: 0..1.
    spot(g, rect, k, { dark = .62, r = 14, grow = 10 } = {}) { if (k <= 0) return; const [x, y, w, h] = rect; g.save(); g.fillStyle = `rgba(6,8,20,${dark * k})`; g.beginPath(); g.roundRect(0, 0, W, H, radius); g.roundRect(x - grow, y - grow, w + 2 * grow, h + 2 * grow, r); g.fill('evenodd'); g.restore(); },
    // A frame that draws itself around a part.
    ring(g, rect, k, { color = '#ffc528', line = 6, r = 14, grow = 8 } = {}) { if (k <= 0) return; const [x, y, w, h] = rect, L = 2 * (w + h + 4 * grow); g.save(); g.strokeStyle = color; g.lineWidth = line; g.lineCap = 'round'; g.setLineDash([L * clamp(k), L * 2]); box(g, [x - grow, y - grow, w + 2 * grow, h + 2 * grow], r); g.stroke(); g.restore(); },
    // Text typed in a field over what the picture shows there. k: 0..1 of the text.
    type(g, rect, text, k, { px = rect[3] * .5, color = '#ffffff', font = '600 0px Inter', pad = rect[3] * .3, caret = true, t = 0 } = {}) { const [x, y, w, h] = rect, s = [...text].slice(0, Math.round(text.length * clamp(k))).join(''); g.save(); box(g, rect, rect[4] ?? 0); g.clip(); g.fillStyle = behind(rect); g.fillRect(x, y, w, h); g.font = font.replace(/\d+px/, `${px}px`); g.textBaseline = 'middle'; g.textAlign = 'left'; g.fillStyle = color; g.fillText(s, x + pad, y + h / 2 + px * .04); if (caret && (k < 1 || t % 1 < .5)) g.fillRect(x + pad + g.measureText(s).width + px * .08, y + h / 2 - px * .55, Math.max(2, px * .07), px * 1.1); g.restore(); },
    // A bar that moves: progress, volume or a slider. k: 0..1.
    slide(g, rect, k, { back = 'rgba(255,255,255,.16)', color = '#19c3b2', knob = true } = {}) { const [x, y, w, h] = rect; g.save(); g.fillStyle = back; box(g, rect, h / 2); g.fill(); g.fillStyle = color; box(g, [x, y, Math.max(h, w * clamp(k)), h], h / 2); g.fill(); if (knob) { g.fillStyle = '#fff'; g.beginPath(); g.arc(x + w * clamp(k), y + h / 2, h * 1.25, 0, 7); g.fill(); } g.restore(); },
  };
  return self;
}
