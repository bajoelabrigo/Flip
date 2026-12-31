// Things that work: springs that really shorten, parts that ride on others, and a check that nothing goes through anything
// nor moves before it is touched. The solids are the ones of shape.js: f(x, y, z) => distance to the skin, below 0 inside.
import * as THREE from 'three';

// const s = spring({ r: .1, wire: .02, coils: 7 }); s.fit(length): stands along x from 0 to length, with its end coils closed. s.solid = its shortest length.
export function spring({ r = .1, wire = .02, coils = 7, round = 8, fine = 22 } = {}) {
  const N = Math.round(coils * fine), R = round, pos = new Float32Array((N + 1) * R * 3), nor = new Float32Array(pos.length), ix = [];
  for (let i = 0; i < N; i++) for (let k = 0; k < R; k++) { const a = i * R + k, b = i * R + (k + 1) % R; ix.push(a, b, a + R, b, b + R, a + R); }
  const geometry = new THREE.BufferGeometry(); geometry.setAttribute('position', new THREE.BufferAttribute(pos, 3)); geometry.setAttribute('normal', new THREE.BufferAttribute(nor, 3)); geometry.setIndex(ix);
  const solid = coils * wire * 2, flat = Math.min(1, coils / 4), body = coils - flat * 2;
  const along = (turn, L) => { const pitch = (L - wire * 2 - flat * 2 * wire * 2) / body; return wire + (turn < flat ? turn * wire * 2 : turn > coils - flat ? L - wire * 2 - (coils - turn) * wire * 2 : flat * wire * 2 + (turn - flat) * pitch); };
  let now = -1; const fit = L => {
    if (Math.abs(L - now) < 1e-6) return geometry;
    if (L < solid) throw Error(`spring: ${L.toFixed(3)} is shorter than its closed coils (${solid.toFixed(3)})`); now = L;
    for (let i = 0; i <= N; i++) { const turn = i / N * coils, a = turn * Math.PI * 2, x = along(turn, L), dx = (along(Math.min(coils, turn + .01), L) - along(Math.max(0, turn - .01), L)) / (.02 * Math.PI * 2), l = Math.hypot(r, dx), T = [dx / l, -Math.sin(a) * r / l, Math.cos(a) * r / l], U = [0, Math.cos(a), Math.sin(a)], W = [T[1] * U[2] - T[2] * U[1], T[2] * U[0] - T[0] * U[2], T[0] * U[1] - T[1] * U[0]];
      for (let k = 0; k < R; k++) { const b = k / R * Math.PI * 2, c = Math.cos(b), s = Math.sin(b), q = (i * R + k) * 3; for (let j = 0; j < 3; j++) { const n = U[j] * c + W[j] * s; nor[q + j] = n; pos[q + j] = [x, Math.cos(a) * r, Math.sin(a) * r][j] + n * wire; } } }
    geometry.attributes.position.needsUpdate = geometry.attributes.normal.needsUpdate = true; geometry.computeBoundingSphere(); return geometry;
  };
  return { geometry, fit, solid };
}

// How far a follower is pushed by an edge that slides under it. edge(y): height of the edge; tip(d): how much the follower's end recedes at d from its axis.
export const ride = (edge, y, tip, half, rest = -Infinity, n = 40) => { let p = rest; for (let i = -n; i <= n; i++) { const d = i / n * half; p = Math.max(p, edge(y + d) - tip(Math.abs(d))); } return p; };
// Distance from the axis of a cam to the centre of a ball that leans on it. outline(a): radius of the cam at the angle a, from the ball's direction.
export const lean = (outline, ball, n = 240) => { let R = 0; for (let i = -n; i <= n; i++) { const a = i / n * Math.PI / 2, r = outline(a), h = r * Math.sin(a); if (Math.abs(h) <= ball) R = Math.max(R, r * Math.cos(a) + Math.sqrt(ball * ball - h * h)); } return R; };

// ---------- links, wheels and threads, by their measures ----------
// crank(angle, { r, rod, off }): a rod on a wheel that pushes a piston along +x. x: centre of the pin of the piston; lean: angle of the rod; pin: [x, y] on the wheel. Angle 0 = farthest out.
export function crank(angle, { r = 1, rod = 3, off = 0 } = {}) { const px = Math.cos(angle) * r, py = Math.sin(angle) * r, dy = off - py; if (Math.abs(dy) > rod) throw Error('crank: the rod is too short for that wheel'); const dx = Math.sqrt(rod * rod - dy * dy); return { x: px + dx, y: off, lean: Math.atan2(dy, dx), pin: [px, py] }; }
// bars(angle, { ground, input, coupler, output, flip }): four bars joined by pins, the first pin at [0, 0] and the last at [ground, 0]. → { a, b: the two moving pins, coupler, output: angles }
export function bars(angle, { ground, input, coupler, output, flip = false }) { const a = [Math.cos(angle) * input, Math.sin(angle) * input], dx = ground - a[0], dy = -a[1], d = Math.hypot(dx, dy); if (d > coupler + output || d < Math.abs(coupler - output)) throw Error(`bars: with those lengths it jams at ${(angle * 57.2958).toFixed(0)} degrees`); const k = (d * d + coupler * coupler - output * output) / (2 * d), h = Math.sqrt(Math.max(0, coupler * coupler - k * k)) * (flip ? -1 : 1), b = [a[0] + (dx * k - dy * h) / d, a[1] + (dy * k + dx * h) / d]; return { a, b, coupler: Math.atan2(b[1] - a[1], b[0] - a[0]), output: Math.atan2(b[1], b[0] - ground) }; }
// thread(r, length, { pitch, deep, starts, core }): a solid screw along y; the hole that takes it is carve(body, thread(r + .01, …)). It moves `pitch * starts` along its axis every turn: screwed(angle, pitch).
export function thread(r, length, { pitch = .2, deep = pitch * .5, starts = 1, left = false } = {}) { const lead = pitch * starts, s = left ? -1 : 1, slope = 1 / Math.hypot(1, 2 * deep / pitch), f = (x, y, z) => { const q = Math.hypot(x, z), u = (y + s * Math.atan2(z, x) / (2 * Math.PI) * lead) / pitch, w = Math.abs(u - Math.floor(u) - .5) * 2; return Math.max((q - r + deep * w) * slope, Math.abs(y) - length / 2); }; f.box = [-r, -length / 2, -r, r, length / 2, r]; return f; }
export const screwed = (angle, pitch, left = false) => angle / (2 * Math.PI) * pitch * (left ? -1 : 1);

// ---------- checks ----------
const spot = (p, i) => `${Math.round(p.getX(i) * 1e5)},${Math.round(p.getY(i) * 1e5)},${Math.round(p.getZ(i) * 1e5)}`;
// holes(geometry): edges with nothing on the other side. 0 = a closed solid, which is what a cut, glass and clashes need.
export function holes(geometry) { const p = geometry.attributes.position, ix = geometry.index, n = ix ? ix.count : p.count, id = new Map(), e = new Map(), num = i => { const k = spot(p, i); let v = id.get(k); if (v === undefined) id.set(k, v = id.size); return v; }; for (let i = 0; i < n; i += 3) { const t = [0, 1, 2].map(k => num(ix ? ix.getX(i + k) : i + k)); if (t[0] === t[1] || t[1] === t[2] || t[0] === t[2]) continue; for (let k = 0; k < 3; k++) { const a = t[k], b = t[(k + 1) % 3], key = a < b ? a * 2 ** 26 + b : b * 2 ** 26 + a; e.set(key, (e.get(key) ?? 0) + 1); } } let open = 0; for (const v of e.values()) if (v % 2) open++; return open; }
// solidOf(geometry): a model that came from a file (or an extrusion) as a solid for clashes(): inside or outside for certain, the depth as the way out along the nearest of three axes.
export function solidOf(geometry, cells = 48) {
  if (holes(geometry)) throw Error(`solidOf: the model is open (${holes(geometry)} loose edges), it has no inside`); geometry.computeBoundingBox(); const p = geometry.attributes.position, ix = geometry.index, n = (ix ? ix.count : p.count) / 3, B = geometry.boundingBox, lo = B.min.toArray(), hi = B.max.toArray(), T = new Float32Array(n * 9); for (let i = 0; i < n * 3; i++) { const v = ix ? ix.getX(i) : i; T[i * 3] = p.getX(v); T[i * 3 + 1] = p.getY(v); T[i * 3 + 2] = p.getZ(v); }
  // For each axis, the triangles by the square of the wall they are seen on.
  const seen = [0, 1, 2].map(a => { const u = (a + 1) % 3, w = (a + 2) % 3, grid = Array.from({ length: cells * cells }, () => []), c = (v, k) => Math.min(cells - 1, Math.max(0, Math.floor((v - lo[k]) / Math.max(1e-9, hi[k] - lo[k]) * cells))); for (let i = 0; i < n; i++) { const us = [T[i * 9 + u], T[i * 9 + 3 + u], T[i * 9 + 6 + u]], ws = [T[i * 9 + w], T[i * 9 + 3 + w], T[i * 9 + 6 + w]]; for (let x = c(Math.min(...us), u); x <= c(Math.max(...us), u); x++) for (let y = c(Math.min(...ws), w); y <= c(Math.max(...ws), w); y++) grid[x * cells + y].push(i); } return { a, u, w, grid, c }; });
  const f = (x, y, z) => { const q = [x + 1.3e-6, y + 2.1e-6, z + 1.7e-6]; if (q.some((v, k) => v < lo[k] || v > hi[k])) return 1e-3; let best = Infinity, votes = 0; for (const { a, u, w, grid, c } of seen) { let odd = 0; for (const i of grid[c(q[u], u) * cells + c(q[w], w)]) { const o = i * 9, u0 = T[o + u] - q[u], w0 = T[o + w] - q[w], u1 = T[o + 3 + u] - q[u], w1 = T[o + 3 + w] - q[w], u2 = T[o + 6 + u] - q[u], w2 = T[o + 6 + w] - q[w], A = u1 * w2 - u2 * w1, Bb = u2 * w0 - u0 * w2, C = u0 * w1 - u1 * w0; if ((A < 0 || Bb < 0 || C < 0) && (A > 0 || Bb > 0 || C > 0)) continue; const s = A + Bb + C; if (!s) continue; const far = (A * T[o + a] + Bb * T[o + 3 + a] + C * T[o + 6 + a]) / s - q[a]; if (far > 0) odd ^= 1; best = Math.min(best, Math.abs(far)); } votes += odd; } return votes >= 2 ? -best : best; };
  f.box = [...lo, ...hi]; return f;
}
// clashes(parts, place, times, { slack }): puts the machine at each instant and measures every part against the others.
//   A part from a file: solid: solidOf(mesh.geometry).
//   parts: { name: { mesh, solid?, skip?: ['name', …] } }   a part without `solid` (a spring) is only measured against the solids.
//   → [{ t, a, b, deep, at }] the deepest of each run, only what goes in more than `slack`.
export function clashes(parts, place, times, { slack = .01, most = 6000 } = {}) {
  const list = Object.entries(parts).map(([name, p]) => ({ name, ...p, skip: p.skip ?? [] })), v = new THREE.Vector3(), m = new THREE.Matrix4(), runs = new Map(), out = [];
  const points = new Map(list.map(p => { const g = p.mesh.geometry, n = g.attributes.position.count, step = Math.max(1, Math.ceil(n / most)); return [p.name, { step }]; }));
  for (const t of times) {
    place(t); for (const p of list) p.mesh.updateWorldMatrix(true, false); const seen = new Set();
    for (const a of list) for (const b of list) {
      if (a === b || !b.solid || a.skip.includes(b.name) || b.skip.includes(a.name)) continue;
      m.copy(b.mesh.matrixWorld).invert().multiply(a.mesh.matrixWorld); const q = a.mesh.geometry.attributes.position, box = b.solid.box ?? [-1e9, -1e9, -1e9, 1e9, 1e9, 1e9]; let deep = 0, at = null;
      for (let i = 0; i < q.count; i += points.get(a.name).step) { v.fromBufferAttribute(q, i).applyMatrix4(m); if (v.x < box[0] || v.y < box[1] || v.z < box[2] || v.x > box[3] || v.y > box[4] || v.z > box[5]) continue; const d = -b.solid(v.x, v.y, v.z); if (d > deep) { deep = d; at = v.clone().applyMatrix4(b.mesh.matrixWorld).toArray(); } }
      const key = a.name < b.name ? `${a.name}|${b.name}` : `${b.name}|${a.name}`; if (deep <= slack) continue; seen.add(key);
      const r = runs.get(key); if (!r) { const n = { t, until: t, a: a.name, b: b.name, deep, at, worst: t }; runs.set(key, n); out.push(n); } else { r.until = t; if (deep > r.deep) Object.assign(r, { deep, at, worst: t }); }
    }
    for (const k of [...runs.keys()]) if (!seen.has(k)) runs.delete(k);
  }
  return out;
}
