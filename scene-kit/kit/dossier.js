// Printed file: newspaper-dot cut-outs, grey graph paper, coloured tape, black labels with huge condensed
// letters. One strong colour in the whole video. Everything here returns a canvas for layer() of flip/collage.js.
import { clamp, fbm, makeCanvas, mix, random, smooth } from 'flip/common.js';

const canvasOf = s => s instanceof HTMLCanvasElement ? s : makeCanvas(s.naturalWidth, s.naturalHeight, g => g.drawImage(s, 0, 0));
const speckle = (g, w, h, r, n, a, colors) => { for (let i = 0; i < n; i++) { g.globalAlpha = r() * a; g.fillStyle = colors[Math.floor(r() * colors.length)]; g.fillRect(r() * w, r() * h, 1 + r() * 3, 1 + r() * 2); } g.globalAlpha = 1; };

// printed(source, { dot, contrast, bright, dots, sticker, tint }): black and white with printing dots in its middle
// tones. sticker: width in pixels of a white cut edge (0 none). tint: colour of the ink instead of black.
export function printed(source, { dot = 7, contrast = 1.5, bright = 1.05, dots = .55, sticker = 0, tint } = {}) {
  const c = canvasOf(source), p = Math.ceil(sticker) + 2, w = c.width + p * 2, h = c.height + p * 2, grey = makeCanvas(w, h, g => { g.filter = `grayscale(1) contrast(${contrast}) brightness(${bright})`; g.drawImage(c, p, p); }), cols = Math.ceil(w / dot), rows = Math.ceil(h / dot);
  const small = makeCanvas(cols, rows, g => g.drawImage(grey, 0, 0, cols, rows)).getContext('2d').getImageData(0, 0, cols, rows).data;
  const screen = makeCanvas(w, h, g => { g.fillStyle = '#fff'; g.fillRect(0, 0, w, h); g.fillStyle = '#000'; for (let j = 0; j < rows; j++) for (let i = 0; i < cols; i++) { const o = (j * cols + i) * 4, l = small[o] / 255; if (small[o + 3] < 40 || l > .93) continue; const s = Math.sqrt(1 - l) * dot * .72, x = (i + (j % 2 ? 1 : .5)) * dot, y = (j + .5) * dot; g.beginPath(); g.arc(x, y, s, 0, 7); g.fill(); } });
  const ink = makeCanvas(w, h, g => { g.drawImage(grey, 0, 0); g.globalCompositeOperation = 'source-atop'; g.globalAlpha = dots; g.drawImage(screen, 0, 0); g.globalAlpha = 1; if (tint) { g.globalCompositeOperation = 'screen'; g.fillStyle = tint; g.fillRect(0, 0, w, h); } g.globalCompositeOperation = 'destination-in'; g.drawImage(c, p, p); });
  return sticker ? makeCanvas(w, h, g => { const e = makeCanvas(w, h, q => { for (let i = 0; i < 28; i++) q.drawImage(c, p + Math.cos(i / 28 * 6.283) * sticker, p + Math.sin(i / 28 * 6.283) * sticker); q.globalCompositeOperation = 'source-in'; q.fillStyle = '#f4f2ec'; q.fillRect(0, 0, w, h); }); g.drawImage(e, 0, 0); g.drawImage(ink, 0, 0); }) : ink;
}

// Graph paper with folds and stains and a slightly torn edge. draw(g, w, h) prints on it.
export function sheet(w, h, { color = '#b9b8b3', grid = 46, line = 'rgba(30,30,34,.2)', seed = 1, edge = 7, draw } = {}) {
  const r = random(seed); return makeCanvas(w, h, g => {
    g.beginPath(); const side = (x0, y0, x1, y1) => { const n = Math.ceil(Math.hypot(x1 - x0, y1 - y0) / 14); for (let i = 0; i < n; i++) { const k = i / n; g.lineTo(x0 + (x1 - x0) * k + (r() - .5) * edge, y0 + (y1 - y0) * k + (r() - .5) * edge); } }; side(edge, edge, w - edge, edge); side(w - edge, edge, w - edge, h - edge); side(w - edge, h - edge, edge, h - edge); side(edge, h - edge, edge, edge); g.closePath(); g.fillStyle = color; g.fill(); g.save(); g.clip();
    const s = 6, a = Math.ceil(w / s), b = Math.ceil(h / s), stain = makeCanvas(a, b, q => { const d = q.createImageData(a, b); for (let y = 0; y < b; y++) for (let x = 0; x < a; x++) { const n = fbm(x * .012 + seed * 5, y * .012, 5), v = n > .5 ? 255 : 0; d.data.set([v, v, v, Math.abs(n - .5) * 300], (y * a + x) * 4); } q.putImageData(d, 0, 0); }); g.globalCompositeOperation = 'soft-light'; g.drawImage(stain, 0, 0, w, h); g.globalCompositeOperation = 'source-over';
    if (grid) { g.strokeStyle = line; g.lineWidth = 1.6; g.beginPath(); for (let x = grid / 2; x < w; x += grid) { g.moveTo(x, 0); g.lineTo(x, h); } for (let y = grid / 2; y < h; y += grid) { g.moveTo(0, y); g.lineTo(w, y); } g.stroke(); }
    speckle(g, w, h, r, w * h / 500, .16, ['#000', '#fff']); for (let i = 0; i < 3; i++) { const x = w * (.2 + r() * .6), f = g.createLinearGradient(x - 26, 0, x + 26, 0); f.addColorStop(0, 'rgba(0,0,0,0)'); f.addColorStop(.48, 'rgba(0,0,0,.09)'); f.addColorStop(.52, 'rgba(255,255,255,.16)'); f.addColorStop(1, 'rgba(255,255,255,0)'); g.fillStyle = f; g.fillRect(x - 26, 0, 52, h); }
    draw?.(g, w, h); g.globalAlpha = .1; g.globalCompositeOperation = 'screen'; g.drawImage(stain, 0, 0, w, h); g.restore();
  });
}

// Shiny coloured tape with creases and a saw-cut end.
export function tape(w = 520, h = 300, { color = '#19a34a', seed = 2 } = {}) {
  const r = random(seed); return makeCanvas(w, h, g => { g.beginPath(); g.moveTo(8, 6); g.lineTo(w - 10, 3); for (let y = 3, i = 0; y < h - 6; y += 11, i++) g.lineTo(w - 10 + (i % 2 ? 7 : 0), y); g.lineTo(w - 12, h - 4); g.lineTo(10, h - 8); for (let y = h - 8, i = 0; y > 6; y -= 11, i++) g.lineTo(i % 2 ? 2 : 10, y); g.closePath(); g.fillStyle = color; g.fill(); g.save(); g.clip(); g.fillStyle = 'rgba(0,0,0,.13)'; for (let y = 0; y < h; y += 5) g.fillRect(0, y, w, 1.4);
    for (let i = 0; i < 13; i++) { const x = r() * w, y = r() * h, a = (r() - .5) * 1.3, l = w * (.15 + r() * .5); for (const [s, c, z] of [[0, 'rgba(255,255,255,.55)', 2.4], [5, 'rgba(0,0,0,.33)', 6]]) { g.strokeStyle = c; g.lineWidth = z * (.5 + r()); g.filter = `blur(${s ? 3 : 1}px)`; g.beginPath(); g.moveTo(x, y + s); g.quadraticCurveTo(x + Math.cos(a) * l * .5, y + s + (r() - .5) * 60, x + Math.cos(a) * l, y + s + Math.sin(a) * l * .5); g.stroke(); } } g.filter = 'none'; g.restore(); });
}

// Black label with huge condensed letters: slab([['ELEVEN', '#e5202b'], ['COPIES']], { px }). line: a rule below.
export function slab(lines, { px = 200, back = '#0a0a0b', color = '#f1efe8', pad = .16, seed = 4, font = 'Anton', torn = 5, line } = {}) {
  const q = makeCanvas(8, 8).getContext('2d'), rows = lines.map(l => [].concat(l)), size = rows.map(l => l[2] ?? 1), wide = rows.map((l, i) => { q.font = `400 ${px * size[i]}px "${font}"`; return q.measureText(l[0]).width; }), w = Math.ceil(Math.max(...wide) + px * pad * 2.2), step = size.map(s => px * s * 1.16), h = Math.ceil(step.reduce((a, b) => a + b, 0) + px * pad * 1.1), r = random(seed);
  return makeCanvas(w, h + (line ? 16 : 0), g => { if (back) { g.fillStyle = back; g.beginPath(); for (const [x0, y0, x1, y1] of [[0, 0, w, 0], [w, 0, w, h], [w, h, 0, h], [0, h, 0, 0]]) for (let i = 0; i < 24; i++) { const k = i / 24; g.lineTo(clamp(x0 + (x1 - x0) * k + (r() - .5) * torn * 2, 0, w), clamp(y0 + (y1 - y0) * k + (r() - .5) * torn * 2, 0, h)); } g.fill(); } let y = px * pad * .55; rows.forEach((l, i) => { y += step[i]; g.font = `400 ${px * size[i]}px "${font}"`; g.textAlign = 'center'; g.fillStyle = l[1] ?? color; g.fillText(l[0], w / 2, y - px * size[i] * .16); }); if (line) { g.fillStyle = line; g.fillRect(w * .04, h + 7, w * .92, 5); } g.globalCompositeOperation = 'source-atop'; speckle(g, w, h, r, w * h / 900, .16, ['#000', '#fff']); });
}

// Round seal: a dark disc with a thin ring where draw(g, radius) draws, centred on 0,0.
export const badge = (size, draw, { back = '#0c0c0d', ring = 'rgba(255,255,255,.75)' } = {}) => makeCanvas(size, size, g => { g.translate(size / 2, size / 2); g.fillStyle = back; g.beginPath(); g.arc(0, 0, size * .47, 0, 7); g.fill(); g.strokeStyle = ring; g.lineWidth = size * .006; g.beginPath(); g.arc(0, 0, size * .485, 0, 7); g.stroke(); draw(g, size * .47); });

// Hand-drawn arrow with a loop, traced as k goes 0..1. Draw it over the picture.
export function scribble(g, x, y, s, k, { color = '#0b0b0c', width = .05, flip = 1, turn = 0 } = {}) {
  if (k <= 0) return; g.save(); g.translate(x, y); g.rotate(turn); g.scale(s * flip, s); g.strokeStyle = color; g.lineWidth = width; g.lineCap = g.lineJoin = 'round'; const at = u => u < .3 ? [mix(-1, -.35, u / .3), -.55 + Math.sin(u / .3 * 3) * .12] : u < .7 ? [-.2 + Math.cos(2.6 - (u - .3) / .4 * 6.6) * .24, -.42 + Math.sin(2.6 - (u - .3) / .4 * 6.6) * .24] : [mix(-.36, .55, (u - .7) / .3), mix(-.25, .5, ((u - .7) / .3) ** .8)], n = Math.ceil(80 * smooth(clamp(k / .85))); g.beginPath(); for (let i = 0; i <= n; i++) g.lineTo(...at(i / 80)); g.stroke(); const e = clamp((k - .85) / .15); if (e > 0) { g.beginPath(); g.moveTo(.55 - .1 * e, .5 - .36 * e); g.lineTo(.55, .5); g.lineTo(.55 - .38 * e, .5 - .02 * e); g.stroke(); } g.restore();
}

// Number that counts up and settles. k 0..1. count(2781, k, 'es') -> "1.309"
export const count = (to, k, locale) => Math.round(to * (1 - (1 - clamp(k)) ** 3)).toLocaleString(locale);

// Whip between two finished pictures: `next` enters from the right while everything smears. k 0..1.
export function whip(g, now, next, W, H, k, { dir = 1 } = {}) {
  const e = k < .5 ? 8 * k ** 4 : 1 - 8 * (1 - k) ** 4, v = Math.sin(clamp(k) * Math.PI), n = 1 + Math.round(v * 9); g.save(); g.globalCompositeOperation = 'source-over'; for (let i = 0; i < n; i++) { const x = -dir * (e + (i / n - .5) * v * .13) * W; g.globalAlpha = 1 / (i + 1); for (const [c, o] of [[now, 0], [next, dir * W]]) g.drawImage(c, x + o, 0, W, H); if (v) { g.drawImage(now, x - dir * W * 1.0001, 0, W, H); } } g.restore();
}
