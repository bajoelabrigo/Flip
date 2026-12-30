// Motion graphics: curves with character, beats, type letter by letter, real motion blur, shapes that
// turn into other shapes, colour floods and a flat-shaded 3D stage, all on a 2D canvas.
import { clamp, mix, random, makeCanvas } from './common.js';

// Curves. out: arrives; in: leaves; move: goes from one place to another; pop: passes and comes back.
export const bezier = (a, b, c, d) => { const f = (p, q, u) => 3 * p * u * (1 - u) ** 2 + 3 * q * u * u * (1 - u) + u ** 3; return x => { if (x <= 0) return 0; if (x >= 1) return 1; let lo = 0, hi = 1, u = x; for (let i = 0; i < 22; i++) { if (f(a, c, u) < x) lo = u; else hi = u; u = (lo + hi) / 2; } return f(b, d, u); }; };
export const ease = { out: bezier(.16, 1, .3, 1), in: bezier(.7, 0, .84, 0), move: bezier(.76, 0, .18, 1), soft: bezier(.45, 0, .2, 1), pop: bezier(.34, 1.56, .64, 1), linear: x => clamp(x) };
export const tween = (t, from, length, f = ease.out) => f(clamp((t - from) / length));
// keys([time, value], [time, value, curve of the arrival]...)(t); a value may be an array.
export const keys = (...k) => t => { if (t <= k[0][0]) return k[0][1]; for (let i = 1; i < k.length; i++) if (t < k[i][0]) { const [a, v] = k[i - 1], [b, w, f = ease.move] = k[i], u = f((t - a) / (b - a)); return Array.isArray(v) ? v.map((x, j) => mix(x, w[j], u)) : mix(v, w, u); } return k.at(-1)[1]; };
// A spring from 0 to 1. ratio 1: no bounce, .75: premium, .5: playful. x in seconds.
export const damped = (x, ratio = .75, speed = 3) => { if (x <= 0) return 0; const w = 2 * Math.PI * speed, d = w * Math.sqrt(Math.max(1e-4, 1 - ratio * ratio)); return 1 - Math.exp(-ratio * w * x) * (Math.cos(d * x) + ratio * w / d * Math.sin(d * x)); };
// A thrown thing between two times: 0 at both ends, 1 at the top.
export const arc = (t, a, b) => { const x = clamp((t - a) / (b - a)); return 4 * x * (1 - x); };
// What a hit leaves behind: 1 at the hit, then a trembling that dies. For squash, shakes and titles.
export const recoil = (x, speed = 5, fade = 9) => x < 0 ? 0 : Math.exp(-fade * x) * Math.cos(2 * Math.PI * speed * x);
// Music: at(8) is the time of beat 8 (never add rounded steps); pulse(t) is 1 on each beat and falls.
export const beats = (bpm, offset = 0) => ({ at: n => offset + n * 60 / bpm, count: t => (t - offset) * bpm / 60, pulse: (t, fade = 7) => { const x = (t - offset) * bpm / 60; return x < 0 ? 0 : Math.exp(-fade * (x - Math.floor(x)) * 60 / bpm); } });
// Delay of piece i of n: the whole group is never longer than `most`. from: 'start', 'end', 'center', 'edges'.
export const stagger = (i, n, { step = .045, most = .5, from = 'start' } = {}) => { const m = (n - 1) / 2, k = from === 'end' ? n - 1 - i : from === 'center' ? Math.abs(i - m) : from === 'edges' ? m - Math.abs(i - m) : i, top = from === 'center' || from === 'edges' ? m : n - 1; return k * Math.min(step, most / Math.max(1, top)); };

// Averages n moments of the frame: what moves fast smears, what is still stays sharp.
// cuts: times of the hard cuts, so that no frame mixes both sides.
// const film = motionBlur(W, H); film.paint(t, (g, tt) => {...draw everything...}); film.canvas
export function motionBlur(W, H, { n = 12, shutter = .5, fps = 30, cuts = [] } = {}) {
  const canvas = makeCanvas(W, H), out = canvas.getContext('2d', { colorType: 'float16' }), one = makeCanvas(W, H), g = one.getContext('2d');
  const clear = globalThis.flip?.transparent, quick = globalThis.flip?.quick;
  return { canvas, paint(t, draw, count = n) { if (quick) count = 1; if (clear) { out.clearRect(0, 0, W, H); out.globalCompositeOperation = 'lighter'; } for (let i = 0; i < count; i++) { g.setTransform(1, 0, 0, 1, 0, 0); g.globalAlpha = 1; g.globalCompositeOperation = 'source-over'; if (clear) g.clearRect(0, 0, W, H); g.save(); const s = Math.max(0, t + ((i + .5) / count - .5) * shutter / fps); draw(g, cuts.some(c => (s < c) !== (t < c - 1e-4)) ? t + 1e-4 : s); g.restore(); if (!clear) { g.globalAlpha = .01; g.fillStyle = '#808080'; g.fillRect(9, 9, 2, 2); }   /* Edge skips a frame that is only one rect over everything, and leaves the picture that was there */ out.globalAlpha = clear ? 1 / count : 1 / (i + 1); out.drawImage(one, 0, 0); } out.globalAlpha = 1; } };
}

// Type. setType measures once (with kerning); drawType paints letter by letter, centred on x, y.
// how(letter) -> { x, y, size, sx, sy, turn, alpha, color }; letter = { c, x, y, w, i, word, line, n }.
const ruler = makeCanvas(8, 8).getContext('2d');
export function setType(text, { font = 'Poppins', weight = 800, px = 150, tracking = -.035, leading = 1.02, align = 'center', digits = false } = {}) {
  ruler.font = `${weight} ${px}px ${font}`; const lines = String(text).split('\n'), letters = [], widths = [], cell = digits ? Math.max(...[...'0123456789'].map(c => ruler.measureText(c).width)) : 0; let word = 0;
  lines.forEach((l, j) => { const cs = [...l]; let s = '', run = 0; const xs = cs.map((c, i) => { if (digits) { const w = /\d/.test(c) ? cell : ruler.measureText(c).width, x = run + (w - ruler.measureText(c).width) / 2; run += w + tracking * px; return x; } const x = ruler.measureText(s + c).width - ruler.measureText(c).width + i * tracking * px; s += c; return x; }), w = digits ? run - tracking * px : cs.length ? xs.at(-1) + ruler.measureText(cs.at(-1)).width : 0; widths.push(w); cs.forEach((c, i) => { if (c === ' ') { word++; return; } letters.push({ c, x: xs[i], w: ruler.measureText(c).width, y: (j - (lines.length - 1) / 2) * px * leading, word, line: j }); }); word++; });
  const w = Math.max(...widths); letters.forEach((q, i) => { q.i = i; q.n = letters.length; q.x += align === 'center' ? -widths[q.line] / 2 : align === 'right' ? w / 2 - widths[q.line] : -w / 2; });
  return { letters, w, h: lines.length * px * leading, px, css: `${weight} ${px}px ${font}` };
}
// A number written as people of that language write it. With setType(..., { digits: true }) every figure
// takes the same room, so a number that counts does not tremble.
export const figure = (value, { decimals = 0, lang = 'es', before = '', after = '' } = {}) => before + value.toLocaleString(lang, { minimumFractionDigits: decimals, maximumFractionDigits: decimals }) + after;
export function drawType(g, type, x, y, color, how) {
  g.save(); g.font = type.css; g.textAlign = 'center'; g.textBaseline = 'middle';
  for (const q of type.letters) { const m = how?.(q) ?? {}; if (m.alpha === 0 || m.size === 0) continue; g.save(); g.globalAlpha *= m.alpha ?? 1; g.translate(x + q.x + q.w / 2 + (m.x ?? 0), y + q.y + (m.y ?? 0)); if (m.turn) g.rotate(m.turn); g.scale((m.size ?? 1) * (m.sx ?? 1), (m.size ?? 1) * (m.sy ?? 1)); g.fillStyle = m.color ?? color; g.fillText(q.c, 0, type.px * .04); g.restore(); }
  g.restore();
}
// Entrances for drawType: (seconds since its start) -> how. Give each title a different one.
export const enter = {
  drop: s => q => { const k = damped(s - q.i * .03, .62, 3.2); return { y: (k - 1) * 320, alpha: s > q.i * .03 ? 1 : 0, turn: (1 - k) * (q.i % 2 ? .25 : -.25) }; },
  slam: s => q => { const k = ease.in(clamp(s / .16)), size = s < .16 ? mix(1.9, 1, k) : 1 - .05 * recoil(s - .16, 6, 14); return { size, x: (size - 1) * (q.x + q.w / 2), y: (size - 1) * q.y, alpha: s > 0 ? clamp(s / .05) : 0 }; },
  rise: (s, px = 150) => q => { const x = s - q.word * .09 - q.i * .008; return { y: (1 - ease.out(clamp(x / .5))) * px * 1.35, alpha: x > 0 ? 1 : 0 }; },
  open: s => q => { const k = ease.out(clamp(s / .7)); return { x: (k - 1) * (q.x + q.w / 2) * .55, alpha: clamp(s / .12) }; },
  wave: s => q => { const k = damped(s - q.i * .035, .5, 2.8); return { size: Math.max(0, k), y: (1 - k) * 60 }; },
};
// Draws only inside a line of type: the letters rise from behind an edge. Use with enter.rise.
export const behindEdge = (g, type, x, y, draw) => { g.save(); g.beginPath(); g.rect(x - type.w, y - type.h / 2 - type.px * .12, type.w * 2, type.h + type.px * .3); g.clip(); draw(); g.restore(); };

// Closed outlines with the same number of points, so that any one can become any other.
const N = 192, even = (p, n = N) => { const c = [...p, p[0]], d = [0]; for (let i = 1; i < c.length; i++) d.push(d[i - 1] + Math.hypot(c[i][0] - c[i - 1][0], c[i][1] - c[i - 1][1])); let j = 0; return Array.from({ length: n }, (_, i) => { const s = d.at(-1) * i / n; while (d[j + 1] < s) j++; const k = (s - d[j]) / (d[j + 1] - d[j] || 1); return [mix(c[j][0], c[j + 1][0], k), mix(c[j][1], c[j + 1][1], k)]; }); };
const round = (corners, r) => { const out = []; corners.forEach((b, i) => { const a = corners.at(i - 1), c = corners[(i + 1) % corners.length], u = Math.hypot(a[0] - b[0], a[1] - b[1]), v = Math.hypot(c[0] - b[0], c[1] - b[1]), ra = Math.min(r, u / 2), rc = Math.min(r, v / 2), p = [b[0] + (a[0] - b[0]) * ra / u, b[1] + (a[1] - b[1]) * ra / u], q = [b[0] + (c[0] - b[0]) * rc / v, b[1] + (c[1] - b[1]) * rc / v]; for (let k = 0; k <= 12; k++) { const s = k / 12; out.push([0, 1].map(e => (1 - s) ** 2 * p[e] + 2 * s * (1 - s) * b[e] + s * s * q[e])); } }); return out; };
export const outline = {
  circle: r => Array.from({ length: N }, (_, i) => [Math.sin(i / N * 2 * Math.PI) * r, -Math.cos(i / N * 2 * Math.PI) * r]),
  box: (w, h, r = 0) => even(round([[-w / 2, -h / 2], [w / 2, -h / 2], [w / 2, h / 2], [-w / 2, h / 2]], r)),
  play: (r, corner = r * .22) => even(round([[-r * .5, -r * .87], [r, 0], [-r * .5, r * .87]], corner)),
  star: (r, tips = 5, inner = .5, corner = r * .1) => even(round(Array.from({ length: tips * 2 }, (_, i) => { const a = i * Math.PI / tips, d = i % 2 ? r * inner : r; return [Math.sin(a) * d, -Math.cos(a) * d]; }), corner)),
  from: points => even(points),
};
// a becomes b: the start point of b is chosen so that nothing twists on the way.
export function morph(a, b) { let best = 0, low = Infinity; for (let s = 0; s < N; s += 2) { let d = 0; for (let i = 0; i < N; i += 8) d += (a[i][0] - b[(i + s) % N][0]) ** 2 + (a[i][1] - b[(i + s) % N][1]) ** 2; if (d < low) { low = d; best = s; } } return k => a.map((p, i) => { const q = b[(i + best) % N]; return [mix(p[0], q[0], k), mix(p[1], q[1], k)]; }); }
export const trace = (g, points, x = 0, y = 0) => { g.beginPath(); points.forEach((p, i) => g[i ? 'lineTo' : 'moveTo'](x + p[0], y + p[1])); g.closePath(); };
// A line that draws itself: only the part from a to b (0..1) of an open list of points.
export function trim(g, points, a, b) { const d = [0]; for (let i = 1; i < points.length; i++) d.push(d[i - 1] + Math.hypot(points[i][0] - points[i - 1][0], points[i][1] - points[i - 1][1])); const L = d.at(-1), at = s => { let i = 1; while (i < d.length - 1 && d[i] < s) i++; const k = clamp((s - d[i - 1]) / (d[i] - d[i - 1] || 1)); return [mix(points[i - 1][0], points[i][0], k), mix(points[i - 1][1], points[i][1], k)]; }; if (b <= a) return; g.beginPath(); g.moveTo(...at(a * L)); points.forEach((p, i) => { if (d[i] > a * L && d[i] < b * L) g.lineTo(...p); }); g.lineTo(...at(b * L)); g.stroke(); }
// Points inside a word, for particles that gather into it: [[x, y]...] centred on 0, 0.
export function wordDots(text, { font = 'Poppins', weight = 900, px = 300, step = 14 } = {}) { ruler.font = `${weight} ${px}px ${font}`; const w = Math.ceil(ruler.measureText(text).width) + 8, h = Math.ceil(px * 1.3), c = makeCanvas(w, h, g => { g.font = `${weight} ${px}px ${font}`; g.textAlign = 'center'; g.textBaseline = 'middle'; g.fillText(text, w / 2, h / 2); }), d = c.getContext('2d').getImageData(0, 0, w, h).data, out = []; for (let y = step / 2 | 0; y < h; y += step) for (let x = step / 2 | 0; x < w; x += step) if (d[(y * w + x) * 4 + 3] > 128) out.push([x - w / 2, y - h / 2]); return out; }
// Short lines that fly from a hit. k: 0..1 since the hit.
export function burst(g, x, y, k, { n = 10, from = 40, to = 130, width = 9, seed = 1, spread = 2 * Math.PI, aim = 0 } = {}) { if (k <= 0 || k >= 1) return; const r = random(seed), a = ease.out(k), b = ease.out(clamp(k * 1.7)); g.save(); g.lineCap = 'round'; g.lineWidth = width * (1 - k); for (let i = 0; i < n; i++) { const w = aim + (i / n - .5) * spread + (r() - .5) * .3, l = .75 + r() * .5; g.beginPath(); g.moveTo(x + Math.cos(w) * mix(from, to, a) * l, y + Math.sin(w) * mix(from, to, a) * l); g.lineTo(x + Math.cos(w) * mix(from, to, b) * l, y + Math.sin(w) * mix(from, to, b) * l); g.stroke(); } g.restore(); }

// Colours between two hex values, and lighter or darker ones.
const rgb = c => [1, 3, 5].map(i => parseInt(c.slice(i, i + 2), 16));
export const blend = (a, b, k) => { const p = rgb(a), q = rgb(b); return '#' + p.map((x, i) => Math.round(mix(x, q[i], clamp(k))).toString(16).padStart(2, '0')).join(''); };
export const shade = (c, k) => k < 1 ? blend('#000000', c, k) : blend(c, '#ffffff', k - 1);

// A stage in 3D with flat faces. view = { turn, tilt (0 front, 1.57 from above), size: height seen at the
// target, lens: degrees (4 looks flat), target: [x, y, z] }. H: height of the picture. Origin at its centre.
export function stage(H, { turn = 0, tilt = 0, size = 8, lens = 35, target = [0, 0, 0] }) {
  const half = lens * Math.PI / 360, far = size / 2 / Math.tan(half), focal = H / 2 / Math.tan(half), st = Math.sin(turn), ct = Math.cos(turn), se = Math.sin(tilt), ce = Math.cos(tilt), eye = [target[0] + far * st * ce, target[1] + far * se, target[2] + far * ct * ce];
  const point = ([x, y, z]) => { const a = x - eye[0], b = y - eye[1], c = z - eye[2], s = focal / Math.max(.05, -(a * st * ce + b * se + c * ct * ce)); return [(a * ct - c * st) * s, (a * st * se - b * ce + c * ct * se) * s, s]; };
  const face = (g, ps, color) => { g.beginPath(); ps.forEach((p, i) => { const q = point(p); g[i ? 'lineTo' : 'moveTo'](q[0], q[1]); }); g.closePath(); g.fillStyle = g.strokeStyle = color; g.fill(); g.lineWidth = .8; g.stroke(); };
  return { point, eye, face,
    // list: { x, z, w, d, y = 0, h, color, front?: colour, top?: 1.16 }. Shadows of all of them first, then the boxes from far to near.
    boxes(g, list, { shadow, sun = [.55, .3] } = {}) {
      if (shadow) { g.fillStyle = shadow; g.beginPath(); for (const b of list) { if (b.h < .01) continue; const c = [[-1, -1], [1, -1], [1, 1], [-1, 1]].map(([i, j]) => [b.x + i * b.w / 2, b.z + j * b.d / 2]), all = [...c, ...c.map(p => [p[0] + sun[0] * b.h, p[1] + sun[1] * b.h])].sort((p, q) => p[0] - q[0] || p[1] - q[1]), cross = (o, p, q) => (p[0] - o[0]) * (q[1] - o[1]) - (p[1] - o[1]) * (q[0] - o[0]), side = l => { const s = []; for (const p of l) { while (s.length > 1 && cross(s.at(-2), s.at(-1), p) <= 0) s.pop(); s.push(p); } s.pop(); return s; }; [...side(all), ...side([...all].reverse())].forEach((p, i) => { const q = point([p[0], 0, p[1]]); g[i ? 'lineTo' : 'moveTo'](q[0], q[1]); }); g.closePath(); } g.fill('nonzero'); }
      for (const b of [...list].sort((p, q) => Math.hypot(q.x - eye[0], q.z - eye[2]) - Math.hypot(p.x - eye[0], p.z - eye[2]))) { const x0 = b.x - b.w / 2, x1 = b.x + b.w / 2, z0 = b.z - b.d / 2, z1 = b.z + b.d / 2, y0 = b.y ?? 0, y1 = y0 + b.h; if (b.w <= 0 || b.d < 0) continue;
        if (eye[2] > z1) face(g, [[x0, y0, z1], [x1, y0, z1], [x1, y1, z1], [x0, y1, z1]], b.front ?? shade(b.color, .97)); else if (eye[2] < z0) face(g, [[x0, y0, z0], [x1, y0, z0], [x1, y1, z0], [x0, y1, z0]], shade(b.color, .7));
        if (eye[0] > x1) face(g, [[x1, y0, z0], [x1, y0, z1], [x1, y1, z1], [x1, y1, z0]], shade(b.color, .74)); else if (eye[0] < x0) face(g, [[x0, y0, z0], [x0, y0, z1], [x0, y1, z1], [x0, y1, z0]], shade(b.color, .74));
        if (eye[1] > y1) face(g, [[x0, y1, z0], [x1, y1, z0], [x1, y1, z1], [x0, y1, z1]], shade(b.color, b.top ?? 1.16)); } },
  };
}

// A cut nobody feels: what leaves is at full speed when it is replaced, and what arrives goes on in the same
// direction at the same speed and lands. by: how far it goes (pixels), zoom: how much it grows.
// const c = pass(t, cut, { by: [-260, 0] }); c.old tells which side to draw; translate(c.x, c.y), scale(c.size).
export function pass(t, cut, { by = [0, 0], zoom = 0, leave = .26, land = .55 } = {}) {
  const old = t < cut, k = old ? clamp((t - cut + leave) / leave) ** 4 : -land / leave * (1 - clamp((t - cut) / land)) ** 4;
  return { old, x: by[0] * k, y: by[1] * k, size: 1 + zoom * k };
}

// A card with weight: a tight shadow where it touches and a wide one that grows and moves away as it lifts.
// lift: 0 lying, 1 in the hand. inside(g, w, h) draws the content, clipped to the card, from its top left corner.
export function card(g, { x = 0, y = 0, w = 300, h = 400, r = 26, turn = 0, size = 1, lift = 0, color = '#ffffff', shadow = '20,14,50', alpha = 1 }, inside) {
  if (alpha <= 0 || size <= 0) return; g.save(); g.globalAlpha *= alpha; g.translate(x, y); g.rotate(turn); g.scale(size, size);
  const m = g.getTransform(), k = Math.hypot(m.a, m.b), shape = () => { g.beginPath(); g.roundRect(-w / 2, -h / 2, w, h, r); };
  for (const [blur, down, dark] of [[mix(5, 16, lift), mix(2, 10, lift), mix(.3, .12, lift)], [mix(22, 95, lift), mix(9, 60, lift), mix(.14, .24, lift)]]) { g.shadowColor = `rgba(${shadow},${dark})`; g.shadowBlur = blur * k; g.shadowOffsetY = down * k; g.fillStyle = color; shape(); g.fill(); }
  g.shadowColor = 'transparent'; if (inside) { shape(); g.clip(); g.translate(-w / 2, -h / 2); inside(g, w, h); } g.restore();
}

// ---- Things that change target many times ----
// A value on springs: chain(start, [arrival, value, { ratio, speed }]...)(t). The time is when it has ARRIVED, not
// when it starts, so it can be written on a beat. A new target never cuts the one before: they add up. Arrays too.
const early = speed => .75 / speed;
export const chain = (start, ...moves) => { const many = Array.isArray(start); let last = start; const jumps = moves.map(([at, to, { ratio = 1, speed = 1.6 } = {}]) => { const by = many ? to.map((v, i) => v - last[i]) : to - last; last = to; return { from: at - early(speed), by, ratio, speed }; }); return t => { let v = start; for (const j of jumps) { const k = damped(t - j.from, j.ratio, j.speed); if (k) v = many ? v.map((x, i) => x + j.by[i] * k) : v + j.by * k; } return v; }; };
// A camera over a big flat drawing: camera([x, y, zoom], [arrival, [x, y, zoom], { speed }]...).
// const look = cam(t); look.on(g, W, H) puts x, y in the middle of the picture. Zoom moves by proportion, as the eye feels it.
export function camera(start, ...moves) { const flat = v => [v[0], v[1], Math.log(v[2])], at = chain(flat(start), ...moves.map(([t, v, how]) => [t, flat(v), how])); return t => { const [x, y, z] = at(t), zoom = Math.exp(z); return { x, y, zoom, on(g, W, H) { g.translate(W / 2, H / 2); g.scale(zoom, zoom); g.translate(-x, -y); }, point: (px, py, W, H) => [W / 2 + (px - x) * zoom, H / 2 + (py - y) * zoom] }; }; }
// Something that stretches on its way (a tab, a switch, an underline, a selection): the edge in front runs, the one
// behind follows. stretch([left, right], [arrival, [left, right]]...)(t) -> { left, right, x, w }.
export function stretch(start, ...moves) { const edge = i => { let last = start; return chain(start[i], ...moves.map(([at, to]) => { const right = to[0] + to[1] > last[0] + last[1], front = (i === 1) === right; last = to; return [front ? at - .12 : at + .1, to[i], { ratio: front ? .86 : 1, speed: front ? 2.6 : 1.7 }]; })); }, l = edge(0), r = edge(1); return t => { const a = l(t), b = Math.max(a, r(t)); return { left: a, right: b, x: (a + b) / 2, w: b - a }; }; }

// Words that change inside a shape that stays: the old one leaves fast and blurred, and only then the new one
// arrives. swap(g, t, [[0, 'Send'], [4, 'Sending'], [5, 'Sent']], x, y, color, options of setType).
const words = new Map(), typed = (text, o) => { const id = text + JSON.stringify(o ?? {}); if (!words.has(id)) words.set(id, setType(text, o)); return words.get(id); };
export function swap(g, t, list, x, y, color, type) {
  const i = Math.max(0, list.findLastIndex(q => t >= q[0])), s = t - list[i][0], out = list[i + 1] ? clamp((t - list[i + 1][0] + .12) / .12) ** 2 : 0, k = i ? damped(s, 1, 4) : 1, soft = (1 - k) * 9 + out * 9, alpha = clamp(k * 1.4) * (1 - out);
  if (alpha <= .004) return; g.save(); g.globalAlpha *= alpha; if (soft > .3) g.filter = `blur(${(soft * Math.hypot(g.getTransform().a, g.getTransform().b)).toFixed(2)}px)`; drawType(g, typed(list[i][1], type), x, y + (1 - k) * 16 - out * 10, list[i][2] ?? color); g.restore();
}
// How wide the shape must be for the words it holds at t (with a spring between one and the next).
export const swapWidth = (t, list, type) => { let w = typed(list[0][1], type).w; for (let i = 1; i < list.length; i++) w += (typed(list[i][1], type).w - typed(list[i - 1][1], type).w) * damped(t - list[i][0] + .1, .8, 2.6); return w; };

// Figures that roll like the ones of a car: each one moves only while the one at its right passes from 9 to 0.
// Give it the exact value of the moment (not rounded): it lands on whole numbers. Returns the width.
export function odometer(g, value, x, y, color, { px = 200, font = 'Poppins', weight = 800, tracking = -.03, lang = 'es', before = '', after = '' } = {}) {
  const css = `${weight} ${px}px ${font}`; ruler.font = css; const v = Math.max(0, value), cell = Math.max(...[...'0123456789'].map(c => ruler.measureText(c).width)) + tracking * px, dot = (11111).toLocaleString(lang).replace(/\d/g, ''), size = s => ruler.measureText(s).width, parts = [], top = Math.max(1, Math.ceil(Math.log10(Math.floor(v) + 2)));
  for (let p = top - 1; p >= 0; p--) { const unit = 10 ** p, here = p ? clamp((v - unit + 1)) : 1, turn = Math.floor(v / unit) % 10 + (p ? Math.max(0, v % unit - unit + 1) : v % 1); if (here <= 0) continue; parts.push({ w: cell * here, turn, here, first: p && v < unit }); if (p && p % 3 === 0 && dot) parts.push({ w: (size(dot) + tracking * px) * here, text: dot, here }); }
  if (before) parts.unshift({ w: size(before), text: before, here: 1 }); if (after) parts.push({ w: size(after), text: after, here: 1 }); const all = parts.reduce((s, q) => s + q.w, 0); let at = x - all / 2; g.save(); g.font = css; g.textAlign = 'center'; g.textBaseline = 'middle'; g.fillStyle = color;
  for (const q of parts) { const cx = at + q.w / 2; at += q.w; g.save(); g.globalAlpha *= q.here; if (q.text !== undefined) g.fillText(q.text, cx, y + px * .04); else { g.beginPath(); g.rect(cx - cell, y - px * .56, cell * 2, px * 1.08); g.clip(); const n = Math.floor(q.turn), k = q.turn - n; if (!(q.first && n === 0)) g.fillText(n, cx, y + px * .04 - k * px); if (k > 0) g.fillText((n + 1) % 10, cx, y + px * .04 + (1 - k) * px); } g.restore(); }
  g.restore(); return all;
}

// The pointer that causes everything. pointer([x, y], [arrival, [x, y]]..., with clicks) -> hand;
// hand.press(t): 1 at the click and falls (shrink the button with it); hand.draw(g, t, { color, edge, name }).
export function pointer(start, moves, clicks = []) {
  const path = chain(start, ...moves.map(([t, p, how]) => [t, p, { ratio: .92, speed: 1.9, ...how }])), press = t => clicks.reduce((m, c) => Math.max(m, t < c ? clamp(1 - (c - t) / .07) : Math.exp(-(t - c) * 11)), 0), speed = t => { const a = path(t - .012), b = path(t + .012); return [(b[0] - a[0]) / .024, (b[1] - a[1]) / .024]; };
  return { at: path, press, draw(g, t, { size = 1, color = '#17132b', edge = '#ffffff', name = '', ring = color, trail = 1 } = {}) {
    const [x, y] = path(t), [vx, vy] = speed(t), fast = clamp((Math.hypot(vx, vy) - 900) / 2600); g.save(); g.lineCap = 'round'; g.strokeStyle = ring;
    if (fast && trail) for (let i = 0; i < 12; i++) { const a = path(t - i * .008), b = path(t - (i + 1) * .008); g.globalAlpha = .3 * fast * trail * (1 - i / 12); g.lineWidth = 13 * size * (1 - i / 12); g.beginPath(); g.moveTo(a[0] + 8 * size, a[1] + 12 * size); g.lineTo(b[0] + 8 * size, b[1] + 12 * size); g.stroke(); }
    for (const c of clicks) { const k = (t - c) / .45; if (k > 0 && k < 1) { const [cx, cy] = path(c); g.globalAlpha = (1 - k) * .8; g.lineWidth = 7 * size * (1 - k); g.beginPath(); g.arc(cx, cy, mix(10, 66, ease.out(k)) * size, 0, 7); g.stroke(); } }
    g.globalAlpha = 1; g.translate(x, y); g.rotate(clamp(-vx * .00007, -.24, .24)); const s = size * (1 - .17 * press(t)); g.scale(s, s); g.lineJoin = 'round'; g.beginPath(); [[0, 0], [0, 47], [11.5, 37], [19, 54], [27.5, 50.5], [20, 34], [35, 33]].forEach((p, i) => g[i ? 'lineTo' : 'moveTo'](...p)); g.closePath(); g.shadowColor = 'rgba(20,14,50,.35)'; g.shadowBlur = 14; g.shadowOffsetY = 6; g.lineWidth = 7; g.strokeStyle = edge; g.stroke(); g.shadowColor = 'transparent'; g.fillStyle = color; g.fill();
    if (name) { const q = typed(name, { px: 24, font: 'Montserrat', weight: 700, tracking: 0 }), lag = [clamp(-vx * .012, -26, 26), clamp(-vy * .012, -18, 18)]; g.fillStyle = color; g.beginPath(); g.roundRect(34 + lag[0], 48 + lag[1], q.w + 30, 42, 21); g.fill(); drawType(g, q, 49 + lag[0] + q.w / 2, 69 + lag[1], edge); } g.restore(); } };
}

// Handwriting with any font: finds the middle line of each letter, decides the order of the strokes and lets the
// ink appear along them. const ink = handwriting('Hola', { px: 220 }); ink.draw(g, x, y, k, color) with k from 0 to 1;
// ink.tip(k) is where the pen is (add x, y); ink.time is the seconds a hand would need. Best with 'Caveat'.
export function handwriting(text, { font = 'Caveat', weight = 700, px = 200, pace = 9 } = {}) {
  const css = `${weight} ${px}px ${font}`; ruler.font = css; const pad = Math.ceil(px * .35), W = Math.ceil(ruler.measureText(text).width) + pad * 2, H = Math.ceil(px * 1.7), q = Math.min(1, 90 / px), w = Math.ceil(W * q), h = Math.ceil(H * q);
  const write = (g, color) => { g.font = css; g.textBaseline = 'middle'; g.fillStyle = color; g.fillText(text, pad, H / 2); }, small = makeCanvas(w, h, g => { g.scale(q, q); write(g, '#000'); }), px4 = small.getContext('2d').getImageData(0, 0, w, h).data, on = new Uint8Array(w * h), thin = new Uint8Array(w * h);
  for (let y = 1; y < h - 1; y++) for (let x = 1; x < w - 1; x++) on[y * w + x] = thin[y * w + x] = px4[(y * w + x) * 4 + 3] > 110 ? 1 : 0;
  const ring = [-w, -w + 1, 1, w + 1, w, w - 1, -1, -w - 1]; // clockwise from the one above
  for (let changed = true, step = 0; changed || step % 2; step++) { if (step % 2 === 0) changed = false; const off = []; for (let i = w; i < w * h - w; i++) { if (!thin[i]) continue; const n = ring.map(d => thin[i + d]), sum = n.reduce((a, b) => a + b, 0); if (sum < 2 || sum > 6) continue; let turns = 0; for (let j = 0; j < 8; j++) if (!n[j] && n[(j + 1) % 8]) turns++; if (turns !== 1) continue; if (step % 2 ? n[0] * n[2] * n[6] || n[0] * n[4] * n[6] : n[0] * n[2] * n[4] || n[2] * n[4] * n[6]) continue; off.push(i); } if (off.length) { changed = true; off.forEach(i => { thin[i] = 0; }); } }
  // The pen: starts at the left, goes on as straight as it can, and lifts to the nearest line still to be drawn in the same letter.
  const left = new Set(), piece = new Int32Array(w * h).fill(-1), groups = [], pen = [], sides = [-w, 1, w, -1, -w + 1, w + 1, w - 1, -w - 1]; for (let i = 0; i < w * h; i++) if (thin[i]) left.add(i);
  for (let i = 0; i < w * h; i++) if (on[i] && piece[i] < 0) { const id = groups.length, todo = [i]; piece[i] = id; let min = w; const ink = []; while (todo.length) { const p = todo.pop(); min = Math.min(min, p % w); if (thin[p]) ink.push(p); for (const d of sides) if (on[p + d] && piece[p + d] < 0) { piece[p + d] = id; todo.push(p + d); } } groups.push({ min, ink }); }
  groups.sort((a, b) => a.min - b.min); let clock = 0;
  for (const { ink } of groups) { const mine = new Set(ink); let here = -1; while (mine.size) { const ends = [...mine].filter(p => sides.filter(d => mine.has(p + d)).length <= 1), pool = !ends.length ? [...mine] : here < 0 ? [...ends, Math.min(...mine)] : ends, cost = p => here < 0 ? p % w + (p / w | 0) * .35 : Math.hypot(p % w - here % w, (p / w | 0) - (here / w | 0)); let p = pool.reduce((a, b) => cost(b) < cost(a) ? b : a); clock += here < 0 ? 5 : Math.min(8, cost(p) * .35); const past = [];
    while (p !== undefined) { mine.delete(p); pen.push([p, clock]); past.push(p); here = p; const o = past.at(-7) ?? past[0], dx = p % w - o % w, dy = (p / w | 0) - (o / w | 0), next = sides.filter(d => mine.has(p + d)).map(d => { const ax = (p + d) % w - p % w, ay = ((p + d) / w | 0) - (p / w | 0); return [(ax * dx + ay * dy) / Math.hypot(ax, ay) / (Math.hypot(dx, dy) || 1), p + d, Math.hypot(ax, ay)]; }).sort((a, b) => b[0] - a[0])[0]; if (next) clock += next[2]; p = next?.[1]; } } }
  // Each point of the letter gets the moment of the nearest point of the pen inside the same stroke of ink.
  const when = new Float32Array(w * h).fill(-1), queue = pen.map(([p, c]) => { when[p] = c; return p; }); for (let i = 0; i < queue.length; i++) { const p = queue[i], x = p % w; for (const d of sides) { const n = p + d; if (n >= 0 && n < w * h && when[n] < 0 && Math.abs(n % w - x) < 2) { when[n] = when[p]; queue.push(n); } } }
  const total = clock + 6, sheet = makeCanvas(w, h), sg = sheet.getContext('2d'), mask = sg.createImageData(w, h), page = makeCanvas(W, H), pg = page.getContext('2d'); let done = '';
  return { w: W - pad * 2, h: px, time: clock / q / px / pace * 2.2, tip(k) { const c = clamp(k) * total, p = pen.findLast(a => a[1] <= c)?.[0] ?? pen[0][0]; return [(p % w) / q - W / 2, (p / w | 0) / q - H / 2]; },
    draw(g, x, y, k, color = '#17132b') { if (k <= 0) return; const id = k >= 1 ? 'all' + color : k.toFixed(5) + color; if (id !== done) { done = id; pg.globalCompositeOperation = 'source-over'; pg.clearRect(0, 0, W, H); if (k < 1) { const c = k * total; for (let i = 0; i < w * h; i++) mask.data[i * 4 + 3] = when[i] < 0 ? 0 : 255 * clamp((c - when[i]) / 3); sg.putImageData(mask, 0, 0); pg.drawImage(sheet, 0, 0, W, H); pg.globalCompositeOperation = 'source-in'; } write(pg, color); } g.drawImage(page, x - W / 2, y - H / 2); } };
}

// A diagram that draws itself in the order in which things happen: the first box appears, a line leaves it, and
// the box it reaches appears because the line touches it. nodes: { id, x, y, w, h, text, color, ink, at? (only
// the ones no line reaches) }; links: { from, to, at, length = .7, color, dash }. const d = diagram(nodes, links);
// d.draw(g, t, { line, flow }) (flow: seconds between the dots that travel); d.view(['a', 'b'], W, H) -> [x, y, zoom] for camera().
export function diagram(nodes, links, { r = 30, px = 44, font = 'Poppins', weight = 800 } = {}) {
  const by = new Map(nodes.map(n => [n.id, { w: 320, h: 150, color: '#ffffff', ink: '#17132b', at: 0, ...n }])), lines = links.map(l => { const a = by.get(l.from), b = by.get(l.to), dx = b.x - a.x, dy = b.y - a.y, wide = Math.abs(dx) / (a.w + b.w) > Math.abs(dy) / (a.h + b.h), s = Math.sign(wide ? dx : dy) || 1, p = wide ? [a.x + s * a.w / 2, a.y] : [a.x, a.y + s * a.h / 2], e = wide ? [b.x - s * (b.w / 2 + 14), b.y] : [b.x, b.y - s * (b.h / 2 + 14)], m = (wide ? e[0] - p[0] : e[1] - p[1]) * .5, c = wide ? [p[0] + m, p[1]] : [p[0], p[1] + m], f = wide ? [e[0] - m, e[1]] : [e[0], e[1] - m], path = Array.from({ length: 49 }, (_, i) => { const u = i / 48, v = 1 - u; return [0, 1].map(j => v ** 3 * p[j] + 3 * v * v * u * c[j] + 3 * v * u * u * f[j] + u ** 3 * e[j]); }); return { length: .7, color: '#17132b', ...l, path }; });
  for (const l of lines) by.get(l.to).at = Math.max(nodes.find(n => n.id === l.to).at ?? 0, l.at + l.length - .04); const along = (path, k) => { const u = clamp(k) * (path.length - 1), i = Math.min(path.length - 2, Math.floor(u)); return [mix(path[i][0], path[i + 1][0], u - i), mix(path[i][1], path[i + 1][1], u - i), Math.atan2(path[i + 1][1] - path[i][1], path[i + 1][0] - path[i][0])]; };
  return { nodes: by, view(ids, W, H, room = .2) { const l = ids.map(i => by.get(i)), x0 = Math.min(...l.map(n => n.x - n.w / 2)), x1 = Math.max(...l.map(n => n.x + n.w / 2)), y0 = Math.min(...l.map(n => n.y - n.h / 2)), y1 = Math.max(...l.map(n => n.y + n.h / 2)); return [(x0 + x1) / 2, (y0 + y1) / 2, Math.min(W * (1 - room) / (x1 - x0), H * (1 - room) / (y1 - y0))]; },
    draw(g, t, { line = 9, flow = 0, inside } = {}) {
      for (const l of lines) { const k = ease.soft(clamp((t - l.at) / l.length)); if (k <= 0) continue; g.save(); g.strokeStyle = g.fillStyle = l.color; g.lineWidth = line; g.lineCap = 'round'; g.lineJoin = 'round'; if (l.dash) g.setLineDash(l.dash); const [x, y, a] = along(l.path, k); trim(g, l.path, 0, k); g.setLineDash([]); g.translate(x, y); g.rotate(a); g.beginPath(); g.moveTo(-line * 2.4, -line * 1.9); g.lineTo(0, 0); g.lineTo(-line * 2.4, line * 1.9); g.stroke(); g.restore(); const s = t - l.at - l.length; if (flow && s > 0) for (let n = 0; n < 4; n++) { const u = (s - n * flow / 4) / flow; if (u <= 0) continue; const f = u % 1, [fx, fy] = along(l.path, f); g.save(); g.globalAlpha *= Math.sin(f * Math.PI); g.fillStyle = l.dot ?? '#ffffff'; g.beginPath(); g.arc(fx, fy, line * .62, 0, 7); g.fill(); g.restore(); } }
      for (const n of by.values()) { const s = t - n.at; if (s <= 0) continue; const k = damped(s, .62, 3), edge = outline.box(n.w, n.h, r); g.save(); g.translate(n.x, n.y); g.scale(mix(.6, 1, k), mix(.6, 1, k)); g.globalAlpha *= clamp(s / .06); trace(g, edge); g.fillStyle = n.color; g.fill(); if (inside?.(g, n, s) !== true && n.text) { let q = typed(n.text, { px, font, weight }); if (q.w > n.w - 48) q = typed(n.text, { px: px * (n.w - 48) / q.w, font, weight }); drawType(g, q, 0, 0, n.ink, enter.wave(s - .08)); } g.restore(); } } };
}
