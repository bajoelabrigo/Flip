// "One push": a glass marble, a line of dominoes, a toy car and a sign that lights up. One take, no words.
// physics.js works out every fall and every knock, trace.js the light, sound.js makes each knock heard when it is seen.
// data: { title, logo: a name in assets, exposures: 10 to look, 48 to deliver, ending: 'sparks' (the blow shakes the sign; what you get if you say nothing), 'dark' (the switch takes the light of the room) or 'letters' (one by one, room lit) }
import * as THREE from 'three';
import { RoundedBoxGeometry } from 'three/addons/geometries/RoundedBoxGeometry.js';
import { mergeGeometries } from 'three/addons/utils/BufferGeometryUtils.js';
import { physics } from 'flip/physics.js';
import { tracer } from 'flip/trace.js';
import { sound } from 'flip/sound.js';
import { surface, wrap } from 'flip/surface.js';
import { letters } from 'flip/shape.js';
import { track } from 'flip/film.js';
import { random, clamp, mix, makeCanvas, fbm } from 'flip/common.js';

function machine() {   // ---------- the real thing, in tenths of a metre ----------
  const w = physics({ unit: .1 }), B = {}; const fix = (n, p, s, o = {}) => (B[n] = { id: w.box(p, s, { fixed: true, ...o }), size: s });
  fix('table', [0, -.2, 0], [17, .4, 8], { kind: 'table', grip: .5 });
  const ramps = []; const ramp = (x0, y0, x1, y1) => { const a = Math.atan2(y1 - y0, x1 - x0), L = Math.hypot(x1 - x0, y1 - y0), cx = (x0 + x1) / 2, cy = (y0 + y1) / 2, n = [-Math.sin(a), Math.cos(a)]; for (const [dy, dz, h, d] of [[-.05, 0, .1, .5], [.07, .22, .2, .07], [.07, -.22, .2, .07]]) { const p = [cx + n[0] * dy, cy + n[1] * dy, dz], s = [L, h, d]; ramps.push({ id: w.box(p, s, { fixed: true, turn: [0, 0, a], kind: 'ramp', grip: .5, bounce: .15 }), size: s }); } };
  ramp(-7.7, 3.72, -4.95, 3.3); ramp(-7.05, 2.1, -4.25, 2.52); ramp(-7.65, .95, -3.3, .26);   // it ends high, so that the marble pushes the first piece near its top: it tips over instead of sliding
  for (const [x, y] of [[-4.12, 3.0], [-7.72, 2.05], [-7.78, 3.8]]) ramps.push({ id: w.box([x, y, 0], [.1, .9, .5], { fixed: true, kind: 'ramp', bounce: .12 }), size: [.1, .9, .5] });
  ramps.push({ id: w.box([-3.33, .28, 0], [.06, .04, .4], { fixed: true, kind: 'ramp', bounce: 0 }), size: [.06, .04, .4] });
  B.ramps = ramps; B.marble = w.ball([-7.45, 3.72 + .17, 0], .15, { density: 2500, awake: true, kind: 'marble', grip: .5, bounce: .2, roll: .02 });
  // The line: a curve through these points, a piece every .27
  const curve = new THREE.CatmullRomCurve3([[-3.1, 0], [-2.4, .05], [-1.55, 1.1], [-.45, 2.05], [.75, 1.5], [1.1, .15], [1.5, -1.35], [2.6, -2.05], [3.75, -1.5], [4.35, -1.15], [4.92, -1.15]].map(([x, z]) => new THREE.Vector3(x, 0, z)), false, 'centripetal'), L = curve.getLength(), N = Math.round(L / .27); B.line = [];
  for (let i = 0; i <= N; i++) { const u = i / N, p = curve.getPointAt(u), q = curve.getTangentAt(u); B.line.push(w.box([p.x, .24, p.z], [.075, .48, .24], { turn: [0, Math.atan2(-q.z, q.x), 0], density: 1800, grip: .22, bounce: .05, kind: 'domino' })); }
  B.tall = w.box([5.2, .46, -1.15], [.14, .92, .5], { density: 700, grip: .4, kind: 'block', bounce: .05 });
  B.car = w.box([5.86, .17, -1.15], [.72, .26, .36], { density: 900, grip: .5, slide: 'x', kind: 'car', bounce: 0 });
  B.rails = [-1, 1].map(k => ({ id: w.box([6.35, .05, -1.15 + k * .24], [1.55, .1, .07], { fixed: true, grip: .05, kind: 'rail' }), size: [1.55, .1, .07] }));
  B.box = { id: w.box([7.6, .55, -1.15], [.9, 1.1, 2.1], { fixed: true, kind: 'button', bounce: 0 }), size: [.9, 1.1, 2.1] };
  return { w, B, curve };
}

function clock(run) {
  const hit = (a, b) => run.hits.find(h => h.kinds.includes(a) && h.kinds.includes(b))?.t, T = { fall: hit('marble', 'domino'), tall: hit('domino', 'block'), car: hit('block', 'car'), on: hit('car', 'button') }, F = { fall: 3.7, slow: 4.1, tall: 10.1, on: 11.7, end: 18.6 };
  // Film time -> real time: the line falls four times slower.
  const real = track([[0, .02], [1.6, .62], [2.9, 1.42], [F.fall, T.fall - .02], [F.slow + .3, T.fall + .16], [7.3, T.fall + (T.tall - T.fall) * .57], [F.tall, T.tall], [F.on, T.on], [12.6, T.on + .5], [F.end + 1, T.on + 3.4]]);
  const film = t => { let a = 0, b = F.end; if (t > real(b)) return undefined; for (let i = 0; i < 30; i++) { const m = (a + b) / 2; real(m) < t ? a = m : b = m; } return a; };
  return { T, F, real, film };
}
// When each letter of the sign lights: one after the other, or nearly all at once after the blow ('sparks').
export const lighting = (ending, n, on) => Array.from({ length: n }, (_, i) => ending === 'sparks' ? on + .55 + (i * .618 % 1) * .5 : on + 1.35 + i * 2.1 / Math.max(1, n - 1));
// How bright a tube is s seconds after its current comes: it catches, fails twice and stays.
export const tube = s => s < 0 ? 0 : s < .05 ? .85 : s < .11 ? .06 : s < .17 ? .6 : s < .23 ? .14 : 1 + .25 * Math.exp(-(s - .23) * 6);
function foley({ run, B, T, F, real, film, ending = 'dark', when = [], logo = 0 }) {
  const s = sound(F.end, { seed: 5, room: .6 }), x = (id, t) => run.pose(id, Math.min(real(t), 7.9)).p, line = new Map(B.line.map((id, i) => [id, i])), scale = [0, 2, 4, 7, 9], seen = new Set();
  const pan = X => clamp(X / 9, -.7, .7), at = film;
  // The line plays a tune: one note of the scale for every piece, climbing to the sign.
  run.hits.forEach(h => { const i = line.get(h.a), j = line.get(h.b), k = i !== undefined && j !== undefined ? Math.max(i, j) : h.kinds.includes('marble') && h.kinds.includes('domino') ? 0 : -1; if (k < 0 || seen.has(k)) return; seen.add(k); const t = at(h.t); if (t === undefined) return; const n = Math.floor(k / 3), hz = 261.63 * 2 ** (Math.floor(n / 5) + scale[n % 5] / 12), p = pan(x(B.line[k], t)[0]); s.strike(t, { material: 'wood', pitch: 1500 + k * 14, force: .92, pan: p, length: .06, gain: 1.3 }); if (k % 3 === 0) s.note(t, hz, { force: .7, pan: p, gain: .7 }); });
  // Pieces landing on the table, softer; the marble on its ramps; the tall piece.
  s.hits(run.hits.filter(h => h.t > .1 && !(line.has(h.a) && line.has(h.b)) && !h.kinds.includes('button')), { when: at, quiet: .03, of: h => { const k = h.kinds; if (k.includes('marble')) return { material: k.includes('domino') ? 'glass' : 'wood', pitch: k.includes('domino') ? 1300 : 520, pan: pan(h.at[0]), gain: 1.1 }; if (k.includes('block')) return { material: 'wood', pitch: k.includes('table') ? 240 : 420, pan: pan(h.at[0]), length: .12, gain: 1.2 }; if (k.includes('domino') && k.includes('table')) return { material: 'felt', pitch: 210, pan: pan(h.at[0]), gain: .4, length: .06 }; return null; } });
  const speed = id => t => { const a = real(t - .02), b = real(t + .02), p = run.pose(id, Math.max(0, a)).p, q = run.pose(id, Math.min(b, 7.9)).p; const fall = Math.abs(q[1] - p[1]) > .55 * Math.hypot(q[0] - p[0], q[2] - p[2]); return fall ? 0 : clamp(Math.hypot(q[0] - p[0], q[2] - p[2]) / .04 / 5); };
  s.roll(.15, 5.2, { speed: speed(B.marble), pitch: 330, pan: t => pan(x(B.marble, t)[0]), gain: .6 }); s.roll(F.tall, F.on, { speed: t => 2.2 * speed(B.car)(t), pitch: 520, pan: () => .5, gain: .7 });
  // The switch, and what it does
  s.ui(F.on, 'switch', { pan: .5 }); s.strike(F.on + .004, { material: 'felt', pitch: 95, force: .95, pan: .3 });
  if (ending === 'dark') { s.strike(F.on + .03, { material: 'felt', pitch: 52, force: 1, gain: 1.5, length: .7 }); s.strike(F.on + .05, { material: 'metal', pitch: 210, force: .35, gain: .5, length: .9, far: .6 }); }
  if (ending === 'sparks') { s.boom(F.on, { gain: .8 }); [0, .1, .19, .27, .36, .47].forEach((d, i) => s.strike(F.on + d, { material: 'wood', pitch: 260 + 40 * (i % 2), force: .8 * .72 ** i, pan: .4, length: .1 })); [0, .07, .16, .3, .52].forEach((d, i) => s.ui(F.on + d, 'spark', { pan: .5 - i * .1, gain: .9 - i * .13 })); }
  // Every letter: its tube catches (two ticks), and a note of the same tune, climbing
  when.forEach((t, i) => { const pan = -.25 + .5 * i / Math.max(1, when.length - 1), hz = 261.63 * 2 ** (Math.floor(i / 5) + scale[i % 5] / 12); s.ui(t, 'spark', { pan, gain: .32 }); s.strike(t + .11, { material: 'glass', pitch: 2100 + i * 60, force: .35, pan, length: .12 }); s.note(t + .23, hz, { voice: 'glass', force: .6, pan, gain: .75 }); });
  s.hum(when.length ? Math.min(...when) + .1 : F.on + .1, F.end, { pitch: 100, gain: .42, fade: 1.6, pan: .1 });
  for (const hz of [130.81, 196, 261.63, 329.63]) s.note(logo + .1, hz, { voice: 'pad', length: F.end - logo - .3, force: .8, gain: .07 }); [523.25, 659.25, 783.99].forEach((hz, i) => s.note(logo + .1 + i * .05, hz, { voice: 'marimba', force: .75, pan: .1 }));
  return s.air(-60);
}

export default async function ({ width: W, height: H, asset, data, brand, captions }) {
  // ending: 'letters' one by one with the room lit, 'dark' the switch takes the light of the room, 'sparks' the blow shakes the sign
  const ending = data.ending ?? 'sparks', { w, B, curve } = machine(), run = w.run(8), S = new THREE.Scene(), look = tracer(W, H), cam = new THREE.PerspectiveCamera(34, W / H, .05, 200), P = o => new THREE.MeshPhysicalMaterial(o), { T, F, real, film } = clock(run);
  const put = (g, m, p = [0, 0, 0], to = S) => { const o = new THREE.Mesh(g, m); o.position.set(...p); to.add(o); return o; }, rbox = (x, y, z, r = .02, n = 3) => new RoundedBoxGeometry(x, y, z, n, Math.min(r, x / 2.1, y / 2.1, z / 2.1));
  // ---------- the room ----------
  const oak = surface('oak', { color: '#cfa679', dark: '#94643a', planks: 6, unit: 10, across: 1.1, tones: .34, rough: .36, material: { clearcoat: .3, clearcoatRoughness: .22 } }), planks = surface('oak', { color: '#c8a27c', dark: '#855a3c', planks: 7, unit: 10, across: 1.25, up: true, alternate: .42, tones: .4, knots: .3, gap: .003, seed: 4 }), beam = [3, 8, 14].map(seed => surface('one board', { unit: 10, across: .52, seed, color: '#e2bd8a', dark: '#b98650', tones: .1, material: { clearcoat: .15, clearcoatRoughness: .3 } })), pale = beam[0]; let turn = 0;
  // A piece of pale wood with its grain along the longest side, cut from another part of the board each time.
  const plank = (x, y, z, p = [0, 0, 0], to = S, r = .015) => { const g = rbox(x, y, z, r, 4), i = turn++; wrap(g, beam[i % 3], { turn: y > x || z > x, at: [i * 1.7, i * .9, i * 1.3] }); return put(g, beam[i % 3], p, to); };
  put(wrap(rbox(17, .4, 8, .06, 4), oak, { at: [0, 0, 1.2] }), oak, [0, -.2, 0]); put(wrap(new THREE.PlaneGeometry(40, 20), planks), planks, [0, 3, -5.4]);
  put(new THREE.PlaneGeometry(60, 40), P({ color: '#2c2621', roughness: .8 }), [0, -9, 0]).rotation.x = -Math.PI / 2;
  const paint = { red: '#b3202a', blue: '#1f4f9e', green: '#1d7a45', yellow: '#e0a51a', teal: '#12a08c', white: '#e9e3d6', orange: '#d8631c' }, gloss = Object.fromEntries(Object.entries(paint).map(([k, c]) => [k, P({ color: c, roughness: .34, clearcoat: .7, clearcoatRoughness: .1 })]));
  const shelf = (x, y, l) => { plank(l, .14, 1, [x, y, -4.85]); for (const s of [-1, 1]) plank(.12, .5, .7, [x + s * (l / 2 - .6), y - .3, -4.95]); };
  shelf(-3.6, 4.35, 7.2); shelf(4.6, 4.9, 5.4); const r = random(77), names = Object.keys(gloss);
  const cup = new THREE.LatheGeometry([[0, 0], [.22, 0], [.25, .03], [.29, .55], [.27, .57], [.25, .55], [.21, .06], [0, .06]].map(p => new THREE.Vector2(...p)), 40);
  for (let i = 0; i < 15; i++) { const x = i < 9 ? -6.7 + i * .75 + r() * .2 : 2.4 + (i - 9) * .85 + r() * .2, y = i < 9 ? 4.42 : 4.97, m = gloss[names[Math.floor(r() * 7)]], k = r(); if (k < .5) put(cup, m, [x, y, -4.8 + r() * .2]).rotation.y = r() * 6; else if (k < .75) { put(new THREE.CylinderGeometry(.24, .24, .5, 40), m, [x, y + .25, -4.8]); } else { const o = put(rbox(.42, .42, .42, .04), m, [x, y + .21, -4.8]); o.rotation.y = r() * 1.5; } }
  // Toys at the back of the table, out of the way
  const toys = [[-2.2, -3], [-1.1, -3.3], [.2, -3.1], [3.4, -3.4], [4.6, -3.2]]; toys.forEach(([x, z], i) => { const a = gloss[names[(i * 3) % 7]], b = gloss[names[(i * 5 + 2) % 7]]; if (i % 2) { put(new THREE.CylinderGeometry(.27, .27, .5, 48), a, [x, .25, z]); put(new THREE.ConeGeometry(.3, .45, 48), b, [x, .725, z]); } else { const o = put(rbox(.5, .5, .5, .05), a, [x, .25, z]); o.rotation.y = .4 + i; const q = put(rbox(.36, .36, .36, .04), b, [x + .03, .68, z]); q.rotation.y = 1.1 * i; } });
  { const cover = ['#7d2230', '#1f3d5c', '#c8a24a', '#2f5d4a', '#8a5a2b'], page = P({ color: '#e8dcc0', roughness: .8 }); let y = 0; cover.forEach((c, i) => { const g = new THREE.Group(); put(rbox(1.9, .28, 1.3, .03), P({ color: c, roughness: .55 }), [0, .14, 0], g); put(new THREE.BoxGeometry(1.86, .2, 1.28), page, [.05, .14, -.03], g); g.position.set(-5.1 + r() * .1, y, -3.1); g.rotation.y = -.15 + r() * .35; S.add(g); y += .285; }); }
  // A window with the last light of the day
  const dusk = new THREE.CanvasTexture(makeCanvas(1024, 1024, (g, a, b) => { const q = g.createLinearGradient(0, 0, 0, b); q.addColorStop(0, '#0e1f4a'); q.addColorStop(.55, '#33589c'); q.addColorStop(.8, '#8a8fb8'); q.addColorStop(1, '#e09a72'); g.fillStyle = q; g.fillRect(0, 0, a, b); const s = random(4); g.fillStyle = '#fff'; for (let i = 0; i < 70; i++) { g.globalAlpha = .3 + s() * .7; g.beginPath(); g.arc(s() * a, s() * b * .5, .8 + s() * 1.6, 0, 7); g.fill(); } g.globalAlpha = 1; g.fillStyle = '#131c36'; g.beginPath(); g.moveTo(0, b); for (let x = 0; x <= a; x += 16) g.lineTo(x, b * (.86 - .13 * fbm(x * .006, 3, 4))); g.lineTo(a, b); g.fill(); }));
  const pane = put(new THREE.PlaneGeometry(3.4, 3.4), P({ color: '#000', map: dusk, emissive: '#fff', emissiveMap: dusk, emissiveIntensity: 1.5 }), [-.1 + 9.6, 4.6, -5.33]); pane.material.color.set('#fff'); for (const [x, y, a, b] of [[0, 1.75, 3.8, .22], [0, -1.75, 3.8, .22], [1.75, 0, .22, 3.6], [-1.75, 0, .22, 3.6], [0, 0, .12, 3.4], [0, 0, 3.4, .12]]) put(rbox(a, b, .22, .03), gloss.white, [9.5 + x, 4.6 + y, -5.28]);
  // ---------- the machine ----------
  for (const q of [...B.ramps, ...B.rails]) run.place(plank(...q.size), q.id, 0);
  for (const z of [-.32, .32]) plank(.12, .52, .1, [-3.62, .26, z]);
  for (const [x, z, h] of [[-7.0, -.32, 3.55], [-7.0, .32, 3.55], [-4.75, -.32, 3.2], [-4.75, .32, 3.2], [-7.78, -.32, 4.3], [-7.78, .32, 4.3], [-4.07, -.32, 3.5], [-4.07, .32, 3.5]]) { plank(.16, h, .12, [x, h / 2, z]); }
  const marble = new THREE.Group(); S.add(marble); put(new THREE.SphereGeometry(.15, 64, 48), P({ color: '#fff', transmission: 1, ior: 1.5, roughness: .02, attenuationColor: '#ffb3a8', attenuationDistance: .5 }), [0, 0, 0], marble);
  for (let k = 0; k < 3; k++) { const n = 40, v = [], ix = [], a0 = k * Math.PI * 2 / 3; for (let i = 0; i <= n; i++) { const u = i / n * 2 - 1, r = .112 * Math.sqrt(Math.max(0, 1 - u * u)), a = a0 + u * 1.5; for (const e of [-.42, .42]) v.push(Math.cos(a + e) * r, u * .118, Math.sin(a + e) * r); if (i < n) ix.push(i * 2, i * 2 + 1, i * 2 + 2, i * 2 + 1, i * 2 + 3, i * 2 + 2); } const g = new THREE.BufferGeometry(); g.setAttribute('position', new THREE.Float32BufferAttribute(v, 3)); g.setIndex(ix); g.computeVertexNormals(); put(g, P({ color: ['#e01822', '#ff3b1f', '#c50f2e'][k], roughness: .3, side: THREE.DoubleSide }), [0, 0, 0], marble); }
  const ivory = P({ color: '#efe9da', roughness: .28, clearcoat: .6, clearcoatRoughness: .1 }), ink = P({ color: '#111', roughness: .35 }), brass = P({ color: '#d9a441', metalness: 1, roughness: .25 }), n = B.line.length, body = new THREE.InstancedMesh(rbox(.075, .48, .24, .014, 4), ivory, n); S.add(body);
  const spots = { 0: [], 1: [[0, 0]], 2: [[-1, 1], [1, -1]], 3: [[-1, 1], [0, 0], [1, -1]], 4: [[-1, 1], [1, 1], [-1, -1], [1, -1]], 5: [[-1, 1], [1, 1], [0, 0], [-1, -1], [1, -1]], 6: [[-1, 1], [-1, 0], [-1, -1], [1, 1], [1, 0], [1, -1]] };
  const disc = (y, z) => [-1, 1].map(s => { const g = new THREE.CylinderGeometry(.0225, .0225, .003, 20); g.rotateZ(Math.PI / 2); g.translate(s * .0372, y, z); return g; }), faces = [[6, 5], [3, 4], [5, 2], [1, 6], [4, 4], [2, 3], [6, 1], [5, 5]].map(([a, b]) => mergeGeometries([...spots[a].flatMap(([z, y]) => disc(.12 + y * .066, z * .066)), ...spots[b].flatMap(([z, y]) => disc(-.12 + y * .066, z * .066)), ...[-1, 1].map(s => { const g = new THREE.BoxGeometry(.002, .009, .19); g.translate(s * .0375, 0, 0); return g; })])), dots = B.line.map((_, i) => put(faces[(i * 5 + 2) % 8], ink)), pin = new THREE.SphereGeometry(.013, 16, 12), pins = new THREE.InstancedMesh(pin, brass, n * 2); S.add(pins);
  const tall = put(rbox(.14, .92, .5, .02, 4), gloss.teal), car = new THREE.Group(); S.add(car);
  { const y = P({ color: '#e8a90c', roughness: .25, clearcoat: 1, clearcoatRoughness: .05 }), dark = P({ color: '#0d1116', roughness: .08, clearcoat: 1 }), rubber = P({ color: '#15130f', roughness: .7 }); put(rbox(.72, .15, .34, .05, 5), y, [0, .0, 0], car); put(rbox(.4, .15, .29, .05, 5), y, [-.04, .12, 0], car); put(rbox(.405, .075, .24, .02), dark, [-.04, .125, 0], car); put(rbox(.3, .075, .296, .02), dark, [-.04, .125, 0], car); for (const s of [-1, 1]) { put(new THREE.SphereGeometry(.028, 20, 14), P({ color: '#fff3d0', emissive: '#ffd890', emissiveIntensity: 3 }), [.355, .015, s * .11], car); put(rbox(.02, .035, .07, .008), gloss.red, [-.36, .015, s * .11], car); }
    car.wheels = [[.21, .17], [.21, -.17], [-.21, .17], [-.21, -.17]].map(([x, z]) => { const g = new THREE.Group(); const a = put(new THREE.TorusGeometry(.055, .026, 16, 36), rubber, [0, 0, 0], g), b = put(new THREE.CylinderGeometry(.05, .05, .04, 28), gloss.white, [0, 0, 0], g); b.rotation.x = Math.PI / 2; for (let i = 0; i < 5; i++) { const s = put(rbox(.018, .075, .046, .006), gloss.red, [0, 0, 0], g); s.rotation.z = i * Math.PI / 5; } g.position.set(x, -.052, z); car.add(g); return g; }); }
  // The box with its button, and the sign on top
  plank(...B.box.size, [7.6, .55, -1.15], S, .05); const button = put(new THREE.CylinderGeometry(.2, .2, .1, 48), gloss.red, [7.13, .2, -1.15]); button.rotation.z = Math.PI / 2; const collar = put(new THREE.TorusGeometry(.215, .025, 16, 48), brass, [7.15, .2, -1.15]); collar.rotation.y = Math.PI / 2;
  const logo = data.logo ?? brand?.logo, img = logo && await new Promise((ok, no) => { const i = new Image(); i.onload = () => ok(i); i.onerror = no; i.src = asset(logo); }), sign = new THREE.Group(); S.add(sign); sign.position.set(7.55, 1.1, -1.15); sign.rotation.y = -.5;
  put(rbox(2.6, 2.7, .2, .12, 5), gloss.white, [0, 1.4, 0], sign); put(rbox(2.36, 2.46, .03, .01), P({ color: '#0a0f14', roughness: .22, clearcoat: 1, clearcoatRoughness: .05 }), [0, 1.4, .1], sign); for (const s of [-1, 1]) put(new THREE.CylinderGeometry(.05, .05, .2, 24), brass, [s * .7, .05, 0], sign);
  const picture = new THREE.CanvasTexture(makeCanvas(512, 512, g => { g.fillStyle = '#0a0f14'; g.fillRect(0, 0, 512, 512); if (img) { const k = 480 / Math.max(img.width, img.height); g.drawImage(img, 256 - img.width * k / 2, 256 - img.height * k / 2, img.width * k, img.height * k); } else { g.fillStyle = g.strokeStyle = '#4fe3c1'; g.lineJoin = 'round'; g.lineWidth = 56; g.beginPath(); g.moveTo(160, 110); g.lineTo(400, 256); g.lineTo(160, 402); g.closePath(); g.fill(); g.stroke(); } })), lit = P({ map: picture, emissive: '#fff', emissiveMap: picture, emissiveIntensity: 0, roughness: .2 }); picture.colorSpace = THREE.SRGBColorSpace; put(new THREE.PlaneGeometry(.78, .78), lit, [0, 2.13, .12], sign);
  // The name in letters with volume, each with its own light
  const name = captions ? data.title ?? brand?.name ?? 'Play' : '', [first, ...others] = name.trim().split(/\s+/), rows = [[first, .6, 1.42, '#1fd8b8'], [others.join(' '), .33, .6, '#ffc27a']].filter(q => q[0]), signs = [], lamps = [];
  for (const [text, tall, y, c] of rows) { let size = tall, L = letters(text, { size, deep: .1 }); const wide = a => a.at(-1).at[0] + a.at(-1).wide / 2 - a[0].at[0] + a[0].wide / 2; if (wide(L) > 2.1) L = letters(text, { size: size *= 2.1 / wide(L), deep: .1 }); const half = Math.ceil(L.length / 2);
    L.forEach(l => { const m = P({ color: '#cfd8d6', roughness: .3, clearcoat: .5, emissive: c, emissiveIntensity: 0 }); put(l.geometry, m, [l.at[0], y + l.at[1], .165], sign); signs.push(m); });
    for (const part of [L.slice(0, half), L.slice(half)]) if (part.length) { const l = new THREE.RectAreaLight(c, 0, wide(part), size), x = (part[0].at[0] + part.at(-1).at[0]) / 2; l.position.set(x, y, .3); l.rotation.y = Math.PI; sign.add(l); lamps.push({ l, of: signs.slice(signs.length - L.length).slice(part === L ? 0 : L.indexOf(part[0]), L.indexOf(part.at(-1)) + 1) }); } }
  const when = lighting(ending, signs.length, F.on), logoAt = Math.max(F.on + 1.35, ...when) + .45;
  // Little bulbs along the wall
  const wire = new THREE.CatmullRomCurve3(Array.from({ length: 23 }, (_, i) => new THREE.Vector3(-7.5 + i * .72, 6.15 - .28 * Math.abs(Math.sin(i * Math.PI / 4)) + (i % 4 ? -.05 : .08), -5.05))); put(new THREE.TubeGeometry(wire, 160, .018, 8), ink); const bulbs = Array.from({ length: 22 }, (_, i) => { const p = wire.getPointAt((i + .5) / 22); const m = P({ color: '#fff1d6', roughness: .3, emissive: '#ffb84d', emissiveIntensity: 0 }); put(new THREE.CylinderGeometry(.035, .035, .08, 16), ink, [p.x, p.y - .04, p.z]); return put(new THREE.SphereGeometry(.075, 20, 14), m, [p.x, p.y - .13, p.z]); });
  // ---------- the light ----------
  S.userData.sky = { top: '#43464c', middle: '#575a60', bottom: '#2a2826', power: 2.1 };
  const lamp = (c, k, a, b, p, to) => { const l = new THREE.RectAreaLight(c, k, a, b); l.position.set(...p); l.lookAt(...to); S.add(l); return l; }; const key = lamp('#ffe9cf', 28, 5, 4, [-7, 10, 7], [0, 0, -1]), fill = lamp('#e6ecff', 9, 8, 4, [7, 9, 8], [2, 0, -1]), blue = lamp('#7fa8ff', 9, 3.4, 3.4, [9.5, 4.6, -5.2], [3, 0, 2]);
  const full = { key: key.intensity, fill: fill.intensity, blue: blue.intensity, sky: S.userData.sky.power }, fall = ending === 'dark' ? [.04, .07, 2, .3, 1] : ending === 'sparks' ? [.3, .3, .7, .3, .8] : [.42, .42, .8, .42, .9];
  // Sparks that fly from the blow
  const spark = new THREE.InstancedMesh(new THREE.SphereGeometry(.014, 10, 8), P({ color: '#000', emissive: '#ffb347', emissiveIntensity: 26 }), 80), fly = Array.from({ length: 80 }, () => ({ v: [-(1 + r() * 4), 1.5 + r() * 5, (r() - .35) * 6], life: .35 + r() * .75, late: r() < .6 ? 0 : r() * .35 })); if (ending === 'sparks') S.add(spark);
  // ---------- the camera: always a little ahead of what is happening ----------
  const at = track([[0, [-6.2, 3.1, 0]], [1.5, [-5.9, 2.5, 0]], [2.8, [-5.6, 1.4, 0]], [F.fall, [-3.6, .5, .1]], [4.6, [-2.2, .25, .5]], [5.9, [-.6, .2, 1.2]], [7.3, [1.1, .2, .5]], [8.7, [2.3, .2, -1.2]], [F.tall, [4.9, .4, -1.2]], [F.on, [6.6, .7, -1.1]], [12.6, [7.1, 1.7, -1.1]], [13.4, [7.4, 2.2, -1.1]], [15.7, [7.3, 2.2, -1.1]], ...(ending === 'dark' ? [[18.1, [4.4, 1.35, -.9]], [F.end, [4.3, 1.33, -.9]]] : [[18.1, [3.0, 2.75, -.9]], [F.end, [2.9, 2.75, -.9]]])]);
  const eye = track([[0, [-7.6, 3.9, 6.6]], [1.5, [-6.9, 3.3, 6.6]], [2.8, [-5.9, 2.3, 5.8]], [F.fall, [-4.6, 1.5, 4.0]], [4.6, [-3.9, 1.25, 3.7]], [5.9, [-2.6, 1.15, 4.1]], [7.3, [-.5, 1.3, 3.9]], [8.7, [1.2, 1.2, 2.2]], [F.tall, [3.5, 1.3, 1.7]], [F.on, [4.9, 1.6, 2.2]], [12.6, [4.9, 2.0, 3.0]], [13.4, [4.9, 2.35, 3.8]], [15.7, [4.7, 2.4, 4.0]], ...(ending === 'dark' ? [[18.1, [.4, 3.1, 9.2]], [F.end, [.35, 3.1, 9.3]]] : [[18.1, [.2, 4.3, 13.4]], [F.end, [.18, 4.3, 13.6]]])]);
  cam.userData.target = new THREE.Vector3(); const m4 = new THREE.Matrix4(), one = new THREE.Vector3(1, 1, 1), v = new THREE.Vector3(), q4 = new THREE.Quaternion(), rel = new THREE.Matrix4();
  const lens = track([[0, .035], [F.fall, .014], [7, .014], [F.tall, .016], [F.end, .03]]);
  let rest = T.on; while (run.pose(B.car, rest + .004).p[0] > run.pose(B.car, rest).p[0]) rest += .004;   // the car stays where it pressed
  function place(t) {
    const R = Math.min(real(t), 7.9), on = t - F.on; run.place(marble, B.marble, R);
    B.line.forEach((id, i) => { const o = run.pose(id, R); m4.compose(v.set(...o.p), q4.set(...o.q), one); body.setMatrixAt(i, m4); dots[i].position.set(...o.p); dots[i].quaternion.set(...o.q); for (const s of [0, 1]) pins.setMatrixAt(i * 2 + s, rel.copy(m4).multiply(new THREE.Matrix4().makeTranslation(s ? .036 : -.036, 0, 0))); });
    run.place(tall, B.tall, R); run.place(car, B.car, Math.min(R, rest)); const gone = car.position.x - 5.86; for (const c of car.wheels) c.rotation.z = -gone / .081; button.position.x = 7.13 + clamp(car.position.x + .36 - 7.08, 0, .067);   // it goes in as far as the car pushes it
    // The room goes down: at once in the dark ending, slowly in the one with the letters
    const down = clamp((on - .04) / (ending === 'letters' ? 1.1 : .13)), dim = k => mix(1, fall[k], down * down * (3 - 2 * down)); key.intensity = full.key * dim(0); fill.intensity = full.fill * dim(1); blue.intensity = full.blue * dim(2); S.userData.sky.power = full.sky * dim(3); pane.material.emissiveIntensity = 1.5 * dim(4);
    const power = ending === 'dark' ? 1 : 1.25; signs.forEach((m, i) => { m.emissiveIntensity = 1.5 * power * tube(t - when[i]); }); for (const q of lamps) q.l.intensity = (ending === 'dark' ? 27 : 12) * power * q.of.reduce((a, m) => a + m.emissiveIntensity, 0) / q.of.length / 1.5 / power; lit.emissiveIntensity = 1.5 * tube(t - logoAt);
    bulbs.forEach((b, i) => { b.material.emissiveIntensity = ending === 'dark' ? 0 : 14 * clamp((t - logoAt - .2 - (21 - i) * .05) / .12); });
    if (ending === 'sparks') { const s = Math.max(0, on), a = on < 0 ? 0 : Math.exp(-2.4 * s); sign.rotation.set(.05 * a * Math.sin(29 * s), -.5 + .03 * a * Math.sin(23 * s), -.085 * a * Math.sin(33 * s)); fly.forEach((f, i) => { const s = on - f.late, k = s / f.life; if (s < 0 || k > 1) m4.makeTranslation(0, -60 - i, 0); else { const y = 1.0 + f.v[1] * s - 7 * s * s; m4.makeTranslation(7.0 + f.v[0] * s, y < .02 ? .02 + (.02 - y) * .3 : y, -.9 + f.v[2] * s); m4.scale(v.setScalar(1 - .7 * k)); } spark.setMatrixAt(i, m4); }); }
    cam.position.set(...eye(t)); cam.userData.target.set(...at(t)); if (W < H) { const T = cam.userData.target, wide = clamp((cam.position.distanceTo(T) - 9) / 6); T.x += 5.6 * wide; cam.position.x += 5.6 * wide; cam.position.lerp(T, -.75 * (1 - wide)); }   // tall picture: the same take from further back, and the wide one round the sign
    cam.userData.aperture = lens(t); cam.userData.focus = undefined;
  }
  return { audio: foley({ run, B, T, F, real, film, ending, when, logo: logoAt }).audio(), canvas: look.canvas, duration: F.end, events: [{ t: F.fall, what: 'marble hits dominoes' }, { t: F.on, what: 'switch, lights on' }], T, F, run, real, B, draw(t) { look(S, cam, t, place, { n: data.exposures ?? 48, bounces: 8, shutter: .5 / 30, expose: 1.15, glow: .07, vignette: .25, grain: .02 }); } };
}
