// A human right hand with its forearm: bones, skin with veins, tendons, creased knuckles and nails. For trace.js (real light) or any three.js scene.
//   const h = hand({ tone: '#b98566' }); scene.add(h.mesh); h.pose(POSES.open);          // x along the arm (wrist at 0, finger tips near 1.7), y out of the back, the thumb on -z
//   h.pose(blend(POSES.fist, POSES.open, k));                                           // k from 0 to 1. fist, relaxed, open, point, grip
//   h.pose({ wrist: [20], 'finger2-1': [40, 5] });                                      // degrees: [close, open sideways, twist]; finger 1 is the thumb, joints 1 to 3 from the palm
//   h.pose(p, (i, p, n) => ...)                                                         // push(i, p, n) moves point i afterwards (swelling, snow, ripples)
// h.drawings: [back, palm], each { C colour, R relief, G polish }: canvases to paint on (then material.map.needsUpdate = true). h.spot(x, z): where a place of the hand falls on them, 0..1.
// Left hand: put it in a group with scale.z = -1. Size: 1 unit is about 11 cm. The model is MakeHuman's (CC0): free for any use.
import * as THREE from 'three';
import { noise3 } from './sim.js';
import { POINTS, FACES, BONES, DATA } from '../people/hand.js';
const clamp = (x, a = 0, b = 1) => Math.min(b, Math.max(a, x)), smooth = (a, b, x) => { x = clamp((x - a) / (b - a)); return x * x * (3 - 2 * x); };
const fingers = (a, b, c, spread = [-3, 0, 3, 7], step = 0) => Object.fromEntries([2, 3, 4, 5].flatMap((f, i) => [[`finger${f}-1`, [a + step * i, spread[i]]], [`finger${f}-2`, [b + step * i]], [`finger${f}-3`, [c + step * i]]]));
const thumb = (a, b, c, s = 0) => ({ 'finger1-1': [a, s], 'finger1-2': [b], 'finger1-3': [c] });
export const POSES = {
  open: { wrist: [3], ...thumb(4, 8, 6), ...fingers(-4, 3, 0, [-3, 0, 3, 8], 2) }, relaxed: { wrist: [10], ...thumb(12, 14, 12), ...fingers(14, 20, 12, [-2, 0, 2, 5], 4) },
  grip: { wrist: [14], ...thumb(34, 28, 30), ...fingers(32, 44, 28, [0, 0, 0, 0], 3) }, fist: { wrist: [6], ...thumb(58, 34, 56), ...fingers(66, 82, 52, [0, 0, 0, 0], 2) },
  point: { wrist: [4], ...thumb(56, 38, 54), ...fingers(62, 80, 50, [0, 0, 0, 0], 2), 'finger2-1': [0], 'finger2-2': [4], 'finger2-3': [2] },
};
export const blend = (a, b, k) => Object.fromEntries([...new Set([...Object.keys(a), ...Object.keys(b)])].map(n => [n, [0, 1, 2].map(i => (a[n]?.[i] ?? 0) * (1 - k) + (b[n]?.[i] ?? 0) * k)]));
// Rounds a net of four-sided faces: each pass makes four of one (Catmull-Clark). X: numbers per point (place and bone weights together).
function round(X, w, F) {
  const n = X.length / w, m = F.length / 4, E = new Map(), ends = [], sides = [], eid = new Int32Array(m * 4), mean = (o, ...ids) => { for (let k = 0; k < w; k++) { let s = 0; for (const i of ids) s += X[i * w + k]; o[k] = s / ids.length; } }, fp = new Float32Array(m * w), one = new Float32Array(w);
  for (let i = 0; i < m; i++) { const f = F.subarray(i * 4, i * 4 + 4); mean(one, ...f); fp.set(one, i * w); for (let j = 0; j < 4; j++) { const a = f[j], b = f[(j + 1) % 4], key = Math.min(a, b) * 1e6 + Math.max(a, b); let e = E.get(key); if (e === undefined) { E.set(key, e = sides.length); ends.push([a, b]); sides.push([]); } sides[e].push(i); eid[i * 4 + j] = e; } }
  const e = ends.length, P = new Float32Array((n + e + m) * w), val = new Float32Array(n), Q = new Float32Array(n * w), R = new Float32Array(n * w), B = new Float32Array(n * w), rim = new Float32Array(n);
  for (let i = 0; i < m; i++) for (let j = 0; j < 4; j++) for (let k = 0; k < w; k++) Q[F[i * 4 + j] * w + k] += fp[i * w + k];
  ends.forEach(([a, b], i) => { const s = sides[i]; val[a]++; val[b]++; for (let k = 0; k < w; k++) { const d = (X[a * w + k] + X[b * w + k]) / 2; R[a * w + k] += d; R[b * w + k] += d; if (s.length < 2) { B[a * w + k] += d; B[b * w + k] += d; } P[(n + i) * w + k] = s.length < 2 ? d : (2 * d + fp[s[0] * w + k] + fp[s[1] * w + k]) / 4; } if (s.length < 2) { rim[a]++; rim[b]++; } });
  for (let i = 0; i < n; i++) for (let k = 0; k < w; k++) { const c = i * w + k, v = val[i]; P[c] = rim[i] ? (2 * X[c] + B[c]) / (2 + rim[i]) : (Q[c] / v + 2 * R[c] / v + (v - 3) * X[c]) / v; }
  P.set(fp, (n + e) * w); const G = new Uint32Array(m * 16); for (let i = 0; i < m; i++) for (let j = 0; j < 4; j++) G.set([F[i * 4 + j], n + eid[i * 4 + j], n + e + i, n + eid[i * 4 + (j + 3) % 4]], (i * 4 + j) * 4); return [P, G];
}
const X0 = -1.05, X1 = 1.75, Z0 = -1.5, Z1 = 1.3;
const spot = (x, z) => [Math.abs(x - X0) / (X1 - X0), (z - Z0) / (Z1 - Z0)];
const near = (px, pz, ax, az, bx, bz) => { const dx = bx - ax, dz = bz - az, k = clamp(((px - ax) * dx + (pz - az) * dz) / (dx * dx + dz * dz)); return [Math.hypot(px - ax - dx * k, pz - az - dz * k), k]; };
// The three lines of a palm, each a bent stroke: start, bend, end.
const LINES = [[[.34, -.34], [.52, -.02], [.66, .30]], [[.36, -.36], [.36, -.02], [.24, .24]], [[.38, -.36], [.18, -.20], [.02, -.14]]];
const near2 = (x, z, a, b, c) => { let best = 9, px = a[0], pz = a[1]; for (let i = 1; i <= 8; i++) { const t = i / 8, u = 1 - t, qx = u * u * a[0] + 2 * u * t * b[0] + t * t * c[0], qz = u * u * a[1] + 2 * u * t * b[1] + t * t * c[1]; best = Math.min(best, near(x, z, px, pz, qx, qz)[0]); px = qx; pz = qz; } return best; };
function skin(h, tone, dark, nail, palm) {
  const S = palm ? 1024 : 2048;
  const B = h.bones, J = k => { const p = h.head[B[k]]; return [p.x, p.z]; }, T = k => { const p = h.tail[B[k]]; return [p.x, p.z]; };
  const joints = [], nails = []; for (let f = 1; f <= 5; f++) { const a = J(`finger${f}-1`), b = J(`finger${f}-2`), c = J(`finger${f}-3`), t = T(`finger${f}-3`); const dir = (p, q) => { const l = Math.hypot(q[0] - p[0], q[1] - p[1]) || 1; return [(q[0] - p[0]) / l, (q[1] - p[1]) / l]; };
    joints.push({ p: a, d: dir(a, b), r: .12, k: .55, soft: 1 }, { p: b, d: dir(a, c), r: f === 1 ? .085 : .085, k: 1 }, { p: c, d: dir(b, t), r: .055, k: .75 }); nails.push({ p: t, d: dir(c, t) }); }
  { const n = h.rest.length / 3; nails.forEach(q => { let far = -9; for (let i = 0; i < n; i++) { const u = (h.rest[i * 3] - q.p[0]) * q.d[0] + (h.rest[i * 3 + 2] - q.p[1]) * q.d[1], v = Math.abs(-(h.rest[i * 3] - q.p[0]) * q.d[1] + (h.rest[i * 3 + 2] - q.p[1]) * q.d[0]); if (v < .03 && u < .2) far = Math.max(far, u); } q.p = [q.p[0] + q.d[0] * (far + .012), q.p[1] + q.d[1] * (far + .012)]; }); }
  const canvas = () => { const c = document.createElement('canvas'); c.width = c.height = S; return c; }, C = canvas(), R = canvas(), G = canvas(), ci = C.getContext('2d').createImageData(S, S), ri = R.getContext('2d').createImageData(S, S), gi = G.getContext('2d').createImageData(S, S);
  const lin = x => Math.round(255 * Math.pow(clamp(x), 1 / 2.2));
  for (let j = 0; j < S; j++) for (let i = 0; i < S; i++) {
    const x = X0 + (i + .5) / S * (X1 - X0), z = Z0 + (1 - (j + .5) / S) * (Z1 - Z0), o = (j * S + i) * 4;
    const w1 = noise3(x * 3, z * 3, 1), w2 = noise3(x * 11, z * 11, 4), w3 = noise3(x * 40, z * 40, 7);
    // the small lozenges of skin: two sets of crossing furrows that wander
    const a = x * 118 + 2.2 * w2 + 3 * noise3(x * 30, z * 30, 2), b = z * 108 + 2.4 * w1 * 3 + 3 * noise3(x * 30, z * 30, 9), f1 = Math.abs(Math.sin(a + b * .62)), f2 = Math.abs(Math.sin(a * .7 - b)), furrow = Math.min(f1, f2);
    let bump = .5 + .06 * smooth(0, .45, furrow) + .05 * w3 + .03 * noise3(x * 120, z * 120, 3), d = .16 + .3 * w1 + .16 * w2 + .10 * w3 + .10 * (1 - smooth(0, .3, furrow)), gloss = .50 + .10 * w2 + .06 * w3, red = 0;
    for (const q of joints) { const u = (x - q.p[0]) * q.d[0] + (z - q.p[1]) * q.d[1], v = -(x - q.p[0]) * q.d[1] + (z - q.p[1]) * q.d[0], m = Math.exp(-((u / q.r) ** 2) - (v / (q.r * 1.15)) ** 2); if (m < .01) continue;
      if (palm) { red += .10 * m; const c = q.soft ? 0 : Math.exp(-(((u - .01 * noise3(v * 14, 1, q.p[0])) / .007) ** 2)) * Math.exp(-((v / .07) ** 4)); bump -= .5 * c; d += .5 * c; continue; } d += .55 * m * q.k; red += .2 * m; if (q.soft) continue; const wob = .010 * noise3(v * 22, u * 6, q.p[0] * 9) + v * v * 1.6 * Math.sign(u); let c = 0; for (const l of [-.62, -.3, -.06, .2, .52]) c = Math.max(c, Math.exp(-(((u + wob - l * q.r * .9) / .0055) ** 2)) * (1 - Math.abs(l) * .55)); bump -= .34 * c * Math.sqrt(m); d += .5 * c * m; }
    if (palm) { for (const [a, b, c] of LINES) { const k = Math.exp(-((near2(x, z, a, b, c) / .010) ** 2)); bump -= .45 * k; d += .45 * k; } }
    else for (const q of nails) { const u = (x - q.p[0]) * q.d[0] + (z - q.p[1]) * q.d[1], v = -(x - q.p[0]) * q.d[1] + (z - q.p[1]) * q.d[0], e = Math.max(Math.abs(u + .055) / .062, Math.abs(v) / .046), s = ((Math.abs(u + .055) / .062) ** 3.2 + (Math.abs(v) / .046) ** 3.2) ** (1 / 3.2); q.s = s; if (s < 1.35) { const k = 1 - smooth(.94, 1.0, s); q.k = k; const rim = Math.exp(-(((s - 1.05) / .07) ** 2)); bump = bump * (1 - k) + (.60 + .01 * Math.sin(v * 900)) * k - .16 * rim * (1 - k); gloss = gloss * (1 - k) + .24 * k; d = d * (1 - k) + .7 * rim * (1 - k); }
      }
    let nk = 0, moon = 0; if (!palm) for (const q of nails) if (q.s < 1) { nk = 1 - smooth(.94, 1, q.s); const u = (x - q.p[0]) * q.d[0] + (z - q.p[1]) * q.d[1]; moon = u > -.012 ? smooth(-.012, -.004, u) : 0; }
    d = clamp(d, 0, 1); for (let c = 0; c < 3; c++) { let s = tone[c] * (1 - d) + dark[c] * d; if (c === 0) s += .03 * red; s = s * (1 - nk) + (nail[c] + .16 * moon) * nk; ci.data[o + c] = lin(s); ri.data[o + c] = 255 * clamp(bump); gi.data[o + c] = 255 * clamp(gloss); } ci.data[o + 3] = ri.data[o + 3] = gi.data[o + 3] = 255;
  }
  C.getContext('2d').putImageData(ci, 0, 0); R.getContext('2d').putImageData(ri, 0, 0); G.getContext('2d').putImageData(gi, 0, 0);
  const tex = (c, srgb) => { const t = new THREE.CanvasTexture(c); if (srgb) t.colorSpace = THREE.SRGBColorSpace; return t; };
  const m = new THREE.MeshPhysicalMaterial({ map: tex(C, 1), bumpMap: tex(R), bumpScale: .012, roughness: 1, roughnessMap: tex(G) }); m.userData.wax = .035;
  if (palm) return { material: m, canvases: { C, R, G } };
  // tendons from the wrist to each knuckle, veins between them, and the hollows beside
  const n = h.rest.length / 3, up = new Float32Array(n), K = [2, 3, 4, 5].map(f => J(`finger${f}-1`)), W = [.02, .0, -.03, -.05];
  const veins = [[[-.9, .10], [-.45, .16], [-.1, .10], [.15, .02], [.36, .06], [.52, .03]], [[-.1, .10], [.12, .17], [.34, .18], [.5, .16]], [[-.7, -.12], [-.2, -.12], [.1, -.10], [.28, -.13], [.44, -.12]], [[.15, .02], [.28, -.13]]];
  for (let i = 0; i < n; i++) { const x = h.rest[i * 3], y = h.rest[i * 3 + 1], z = h.rest[i * 3 + 2]; let s = 0;
    K.forEach((k, f) => { const [d, t] = near(x, z, .02, W[f], k[0], k[1]); s += .020 * Math.exp(-((d / .020) ** 2)) * smooth(0, .25, t) * (1 - smooth(.93, 1, t) * .3); s += .016 * Math.exp(-(((x - k[0]) ** 2 + (z - k[1]) ** 2) / .0032)); });
    for (const v of veins) { let best = 9; for (let a = 0; a < v.length - 1; a++) best = Math.min(best, near(x + .012 * noise3(x * 14, z * 14, 3), z + .02 * noise3(x * 9, z * 9, 5), ...v[a], ...v[a + 1])[0]); s += .010 * Math.exp(-((best / .013) ** 2)); }
    up[i] = s; }
  return { material: m, up, canvases: { C, R, G } };
}
function paint(h, sk) {     // puts the drawing on the hand: seen from above the back
  const g = h.mesh.geometry, uv = g.attributes.uv, r = h.rest, src = h.src; for (let k = 0; k < src.length; k++) { const [u, v] = spot(r[src[k] * 3], r[src[k] * 3 + 2]); uv.setXY(k, u, v); } h.mesh.material = sk.material;
}
const linear = c => new THREE.Color(c).toArray();
export function hand({ tone = '#a9846e', dark, nails, veins = 1, fine = 2, material } = {}) {
  const raw = Uint8Array.from(atob(DATA), c => c.charCodeAt(0)), nb = BONES.length, W0 = 3 + nb, v0 = new Float32Array(raw.buffer, 0, POINTS * 3), f0 = new Uint16Array(raw.buffer, POINTS * 12, FACES * 4), at = POINTS * 12 + FACES * 8; let net = new Float32Array(POINTS * W0), F = Uint32Array.from(f0);
  for (let i = 0; i < POINTS; i++) { net.set(v0.subarray(i * 3, i * 3 + 3), i * W0); for (let j = 0; j < 4; j++) net[i * W0 + 3 + raw[at + i * 4 + j]] += raw[at + POINTS * 4 + i * 4 + j] / 255; }
  for (let k = 0; k < fine; k++) [net, F] = round(net, W0, F); const n = net.length / W0, q = F.length / 4, P = new Float32Array(n * 3), I = new Uint8Array(n * 4), W = new Float32Array(n * 4);
  for (let i = 0; i < n; i++) { P.set(net.subarray(i * W0, i * W0 + 3), i * 3); const w = Array.from(net.subarray(i * W0 + 3, i * W0 + W0), (k, j) => [k, j]).sort((a, b) => b[0] - a[0]).slice(0, 4), s = w.reduce((t, k) => t + k[0], 0) || 1; w.forEach(([k, j], e) => { I[i * 4 + e] = j; W[i * 4 + e] = k / s; }); }
  const H = BONES.map(([n, a, b, c, d, e, f, p]) => ({ n, h: [a, b, c], t: [d, e, f], p }));
  const by = Object.fromEntries(H.map((h, i) => [h.n, i])), V = a => new THREE.Vector3(...a), h = k => V(H[by[k]].h), t = k => V(H[by[k]].t);
  // x along the arm, y out of the back of the hand, z towards the thumb side
  const X = t('lowerarm02').sub(h('lowerarm01')).normalize(), side = h('finger2-1').sub(h('finger5-1')), Y = new THREE.Vector3().crossVectors(X, side).normalize(), Z = new THREE.Vector3().crossVectors(X, Y).normalize(), O = h('wrist');
  const M = new THREE.Matrix4().makeBasis(X, Y, Z).setPosition(O).invert(), p0 = new Float32Array(n * 3), v = new THREE.Vector3(); for (let i = 0; i < n; i++) { v.fromArray(P, i * 3).applyMatrix4(M).toArray(p0, i * 3); }
  const head = H.map(b => V(b.h).applyMatrix4(M)), tail = H.map(b => V(b.t).applyMatrix4(M)), par = H.map(b => b.p);
  // corners of their own, because the uv has seams; the normals are the shared ones
  let backs = 0; { const flat = i => { const [A, B, C, D] = F.subarray(i * 4, i * 4 + 4), y = (p, q) => p0[q * 3 + p]; return (y(2, C) - y(2, A)) * (y(0, D) - y(0, B)) - (y(0, C) - y(0, A)) * (y(2, D) - y(2, B)); }, back = [], palm = []; for (let i = 0; i < q; i++) (flat(i) >= 0 ? back : palm).push(i); const G = new Uint32Array(q * 4); [...back, ...palm].forEach((i, k) => G.set(F.subarray(i * 4, i * 4 + 4), k * 4)); F = G; backs = back.length; }
  const g = new THREE.BufferGeometry(), idx = [0, 1, 2, 0, 2, 3], N = q * 6, pos = new Float32Array(N * 3), nor = new Float32Array(N * 3), uv = new Float32Array(N * 2), src = new Uint32Array(N);
  for (let i = 0; i < q; i++) idx.forEach((c, j) => { const k = i * 6 + j; src[k] = F[i * 4 + c]; uv[k * 2] = 0; uv[k * 2 + 1] = 0; });
  g.setAttribute('position', new THREE.BufferAttribute(pos, 3)); g.setAttribute('normal', new THREE.BufferAttribute(nor, 3)); g.setAttribute('uv', new THREE.BufferAttribute(uv, 2));
  g.addGroup(0, backs * 6, 0); g.addGroup(backs * 6, (q - backs) * 6, 1);
  const mesh = new THREE.Mesh(g, material), p = new Float32Array(n * 3), nn = new Float32Array(n * 3), order = H.map((_, i) => i).sort((a, b) => depth(a) - depth(b)); function depth(i) { let d = 0; while ((i = par[i]) >= 0) d++; return d; }
  // turns: { 'finger2-1': [curl, spread, twist] } in degrees; curl closes towards the palm. push(i, p, n): moves the skin afterwards.
  function pose(turns = {}, push) {
    const mats = [], a = new THREE.Matrix4(), b = new THREE.Matrix4();
    for (const i of order) {
      const m = par[i] >= 0 ? mats[par[i]].clone() : new THREE.Matrix4(), k = turns[H[i].n];
      if (k) { const d = tail[i].clone().sub(head[i]).normalize(), thumb = H[i].n.startsWith('finger1'), up = thumb ? new THREE.Vector3(-.1, .5, -.85).normalize() : new THREE.Vector3(0, 1, 0), ax = new THREE.Vector3().crossVectors(up, d).normalize(), u = new THREE.Vector3().crossVectors(d, ax), r = Math.PI / 180;
        a.makeRotationAxis(ax, k[0] * r).multiply(b.makeRotationAxis(u, (k[1] ?? 0) * r)).multiply(b.makeRotationAxis(d, (k[2] ?? 0) * r)); m.multiply(b.makeTranslation(...head[i].toArray())).multiply(a).multiply(b.makeTranslation(...head[i].clone().negate().toArray())); }
      mats[i] = m;
    }
    for (let i = 0; i < n; i++) { let x = 0, y = 0, z = 0; const X = p0[i * 3], Y = p0[i * 3 + 1], Z = p0[i * 3 + 2]; for (let j = 0; j < 4; j++) { const w = W[i * 4 + j]; if (w < .001) continue; const e = mats[I[i * 4 + j]].elements; x += w * (e[0] * X + e[4] * Y + e[8] * Z + e[12]); y += w * (e[1] * X + e[5] * Y + e[9] * Z + e[13]); z += w * (e[2] * X + e[6] * Y + e[10] * Z + e[14]); } p[i * 3] = x; p[i * 3 + 1] = y; p[i * 3 + 2] = z; }
    const norms = () => { nn.fill(0); for (let i = 0; i < q; i++) { const A = F[i * 4] * 3, B = F[i * 4 + 1] * 3, C = F[i * 4 + 2] * 3, D = F[i * 4 + 3] * 3, a = [p[C] - p[A], p[C + 1] - p[A + 1], p[C + 2] - p[A + 2]], b = [p[D] - p[B], p[D + 1] - p[B + 1], p[D + 2] - p[B + 2]], c = [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]; for (const k of [A, B, C, D]) for (let j = 0; j < 3; j++) nn[k + j] += c[j]; } for (let i = 0; i < n; i++) { const l = Math.hypot(nn[i * 3], nn[i * 3 + 1], nn[i * 3 + 2]) || 1; for (let j = 0; j < 3; j++) nn[i * 3 + j] /= l; } };
    norms(); if (push) { for (let i = 0; i < n; i++) push(i, p, nn, p0); norms(); }
    for (let k = 0; k < N; k++) for (let j = 0; j < 3; j++) { pos[k * 3 + j] = p[src[k] * 3 + j]; nor[k * 3 + j] = nn[src[k] * 3 + j]; }
    g.attributes.position.needsUpdate = g.attributes.normal.needsUpdate = true; g.computeBoundingSphere();
  }
  pose(); const me = { mesh, pose: null, src, rest: p0, bones: by, head, tail }, rgb = linear(tone), sk = skin(me, rgb, dark ? linear(dark) : rgb.map((x, i) => x * [.5, .42, .41][i]), nails ? linear(nails) : rgb.map((x, i) => Math.min(.85, x * [1.12, 1.18, 1.3][i] + .05))); const inner = skin(me, rgb.map((x, i) => x * .78 + [.62, .40, .31][i] * .22), rgb.map((x, i) => x * [.62, .5, .48][i]), rgb, true); paint(me, sk); mesh.material = material ?? [sk.material, inner.material];
  const lift = (i, p, m) => { const k = veins * sk.up[i] * Math.max(0, m[i * 3 + 1]); for (let j = 0; j < 3; j++) p[i * 3 + j] += m[i * 3 + j] * k; };
  me.pose = (turns = POSES.relaxed, push) => { pose(turns, push ? (i, p, m) => { lift(i, p, m); push(i, p, m); } : lift); return me; }; me.drawings = [sk.canvases, inner.canvases]; me.points = n; me.spot = spot; return me.pose();
}
