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

// clashes(parts, place, times, { slack }): puts the machine at each instant and measures every part against the others.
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
