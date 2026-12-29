// Cube puppets: every person, thing and letter is a sculpture of small cubes, with elbows, knees and a face that moves.
// One cube measures U. People stand on y = 0, face +z and are about 3.4 tall.
import * as THREE from 'three';
import { RoundedBoxGeometry } from 'three/addons/geometries/RoundedBoxGeometry.js';
import { random, clamp, smooth, mix, makeCanvas } from 'flip/common.js';

export const U = .1;
const cubeShape = new RoundedBoxGeometry(1, 1, 1, 1, .07), black = new THREE.Color();
const skinOf = (shine = 0, glow = 0) => new THREE.MeshStandardMaterial({ roughness: .78 - shine * .5, metalness: shine * .2, ...(glow ? { emissive: '#ffffff', emissiveIntensity: glow } : {}) });

// A heap of loose cubes: [{ p: [x, y, z], color, s }]. userData.move(i, x, y, z, size, turn) places one.
export function heap(list, { size = U, shine = 0, shadow = true } = {}) {
  const o = new THREE.InstancedMesh(cubeShape, skinOf(shine), Math.max(1, list.length)), m = new THREE.Matrix4(), q = new THREE.Quaternion(), e = new THREE.Euler(), v = new THREE.Vector3(), z = new THREE.Vector3(), c = new THREE.Color();
  o.castShadow = shadow; o.receiveShadow = true; o.frustumCulled = false;
  const move = (i, x, y, w, s = 1, turn = 0) => { e.set(turn, turn * 1.3, turn * .7); o.setMatrixAt(i, m.compose(v.set(x, y, w), q.setFromEuler(e), z.setScalar(Math.max(1e-5, s * size)))); o.instanceMatrix.needsUpdate = true; };
  list.forEach((k, i) => { move(i, ...k.p, k.s ?? 1); o.setColorAt(i, c.set(k.color)); });
  o.userData = { move, list, paint: (i, color) => { o.setColorAt(i, c.set(color)); o.instanceColor.needsUpdate = true; } }; return o;
}

// carve(fill => { fill(x, y, z, wide, high, deep, color) }, options): a sculpture on a grid of whole cubes.
// Later fills cover earlier ones. color: a colour, null (removes) or (i, j, k) => colour | null | undefined (leaves it), counted inside the block.
// options: size, at [cells] = what point of the grid sits on the origin, vary = how much the colour changes from cube to cube, shine, seed.
export function carve(build, { size = U, at = [0, 0, 0], vary = .05, shine = 0, seed = 1 } = {}) {
  const cells = new Map(), key = (x, y, z) => (x + 512) * 1048576 + (y + 512) * 1024 + z + 512, r = random(seed * 7919 + 3), c = new THREE.Color(), list = [];
  build((x, y, z, w, h, d, color) => { for (let i = 0; i < w; i++) for (let j = 0; j < h; j++) for (let k = 0; k < d; k++) { const v = typeof color === 'function' ? color(i, j, k) : color, n = key(x + i, y + j, z + k); if (v === null) cells.delete(n); else if (v !== undefined) cells.set(n, [x + i, y + j, z + k, v]); } });
  for (const [x, y, z, color] of cells.values()) {
    const has = (a, b, d) => cells.has(key(x + a, y + b, z + d)); if (has(1, 0, 0) && has(-1, 0, 0) && has(0, 1, 0) && has(0, -1, 0) && has(0, 0, 1) && has(0, 0, -1)) continue;   // nobody sees it
    let n = 0; for (let a = -1; a < 2; a++) for (let b = -1; b < 2; b++) for (let d = -1; d < 2; d++) if ((a || b || d) && has(a, b, d)) n++;
    c.set(color).multiplyScalar((1 - .055 * Math.max(0, n - 17)) * (1 + (r() - .5) * 2 * vary)); list.push({ p: [x + .5 - at[0], y + .5 - at[1], z + .5 - at[2]].map(v => v * size), color: c.clone() });
  }
  const o = heap(list, { size, shine }); o.frustumCulled = true; o.computeBoundingSphere(); return o;
}

const plate = (w, h, d, color, x, y, z, parent, shine = 0) => { const o = new THREE.Mesh(cubeShape, new THREE.MeshStandardMaterial({ color, roughness: .75 - shine * .6 })); o.scale.set(w * U, h * U, d * U); o.position.set(x * U, y * U, z * U); o.castShadow = o.receiveShadow = true; parent.add(o); return o; };
const joint = (x, y, z, parent) => { const g = new THREE.Group(); g.position.set(x * U, y * U, z * U); parent.add(g); return g; };
const darker = (color, k) => '#' + new THREE.Color(color).multiplyScalar(k).getHexString();

// person({ skin, hair, cut, beard, moustache, glasses, hat, wear, top, inner, trousers, shoes, old, round, scale, seed })
// cut: short | curly | long | bob | bun | bald.   wear: sweater | shirt | jacket | overalls | robe.   hat: cap | wool | straw | none
// userData: hips chest head (groups to turn), arms and legs by `reach` and `stand`, `face` for the expression.
export function person({ skin = '#d69a6b', hair = '#3a2418', cut = 'short', beard = false, moustache = false, glasses = null, hat = null, hatColor = '#3f8f4a', wear = 'sweater', top = '#d9a021', inner = '#f3ead8', trousers = '#3d5487', shoes = '#f1ece2', round = 0, scale = 1, seed = 1 } = {}) {
  const g = new THREE.Group(), hips = joint(0, 10, 0, g), chest = joint(0, 0, 0, hips), neck = joint(0, 9, 0, chest), head = joint(0, 0, 0, neck), r = random(seed + 40), robe = wear === 'robe', cloth = wear === 'overalls' ? inner : top;
  const torso = carve(f => {
    const w = 10 + round * 2, d = 6 + round * 2; f(-w / 2, 0, -3, w, 9, d, cloth); f(-w / 2, -1, -3, w, 2, d, robe ? top : trousers);
    const front = 2 + round * 2;
    if (wear === 'sweater') { f(-w / 2, 1, -3, w, 1, d, darker(top, .8)); f(-w / 2, 5, -3, w, 1, d, (i, j, k) => (i + k) % 2 ? inner : undefined); f(-2, 8, -2, 4, 1, 5, darker(top, .82)); }
    if (wear === 'shirt') { f(-1, 1, front, 1, 8, 1, inner); for (const y of [2, 4, 6]) f(-1, y, front, 1, 1, 1, darker(top, .55)); f(-3, 8, -2, 6, 1, 5, inner); }
    if (wear === 'jacket') { f(-2, 1, front, 4, 8, 1, inner); f(-3, 1, front, 1, 8, 1, darker(top, .78)); f(2, 1, front, 1, 8, 1, darker(top, .78)); f(-3, 8, -2, 6, 1, 4, darker(top, .85)); }
    if (wear === 'overalls') { f(-w / 2, 0, -3, w, 3, d, top); f(-3, 3, front, 6, 4, 1, top); f(-1, 4, front, 2, 2, 1, darker(top, .75)); for (const x of [-4, 3]) { f(x, 3, front, 1, 6, 1, top); f(x, 8, -3, 1, 1, d, top); f(x, 3, -3, 1, 6, 1, top); f(x, 6, front, 1, 1, 1, '#e9c65a'); } }
    if (robe) { f(-w / 2, 1, -3, w, 1, d, inner); f(-1, 2, front, 2, 7, 1, inner); }
  }, { seed }); chest.add(torso);
  const limb = (x, y, parent, up, low, build) => { const a = joint(x, y, 0, parent), b = joint(0, -up, 0, a), [m, n] = build(); a.add(m); b.add(n); return { a, b, up: up * U, low: low * U }; };
  const arm = s => limb(s * (6.5 + round), 7.5, chest, 5, 5, () => [carve(f => { f(0, -5, 0, 3, 7, 4, cloth); }, { at: [1.5, 0, 2], seed: seed + 2 }), carve(f => { f(0, -4, 0, 3, 5, 4, cloth); if (wear !== 'overalls') f(0, -4, 0, 3, 1, 4, wear === 'shirt' ? inner : darker(top, .8)); f(0, -7, 0, 3, 3, 4, skin); f(s > 0 ? 0 : 2, -6, 3, 1, 2, 1, skin); }, { at: [1.5, 0, 2], seed: seed + 3 })]);
  const lw = 4 + round, leg = s => { const l = limb(s * (2.6 + round / 2), 0, hips, 4, 4, () => [carve(f => f(0, -4, 0, lw, 5, 5, robe ? top : trousers), { at: [lw / 2, 0, 2.5], seed: seed + 4 }), carve(f => f(0, -4, 0, lw, 5, 5, robe ? top : trousers), { at: [lw / 2, 0, 2.5], seed: seed + 5 })]); l.foot = joint(0, -4, 0, l.b); l.foot.add(carve(f => { f(0, -2, 0, lw, 3, 5, robe ? top : trousers); f(0, -2, 0, lw, 2, 7, shoes); f(0, -2, 0, lw, 1, 7, darker(shoes, .7)); }, { at: [lw / 2, 0, 2.5], seed: seed + 6 })); return l; };
  const arms = [arm(1), arm(-1)], legs = [leg(1), leg(-1)];
  head.add(carve(f => {
    f(-2, -1, -2, 4, 2, 4, skin); f(-6, 1, -5, 12, 11, 10, skin); for (const x of [-7, 6]) f(x, 4, -1, 1, 3, 2, darker(skin, .92));
    if (cut !== 'bald') { f(-6, 11, -5, 12, 2, 10, hair); f(-6, 5, -6, 12, 8, 2, hair); f(-7, 7, -5, 1, 5, 4, hair); f(6, 7, -5, 1, 5, 4, hair); f(-6, 10, 4, 12, 3, 2, (i, j) => i < 9 - (j === 0 ? 3 : 0) ? hair : undefined); f(-5, 13, -4, 10, 1, 8, (i, j, k) => (i * 7 + k * 3) % 5 ? hair : undefined); }
    if (cut === 'curly') for (let i = 0; i < 130; i++) { const a = r() * 6.28, y = 8 + r() * 6, l = y > 12 ? r() * 6 : 6 + r() * .8; const x = Math.round(Math.cos(a) * l) - 1, z = Math.round(Math.sin(a) * l * .85) - 1; if (z < 4 || y > 11) f(x, Math.round(y), z, 2, 2, 2, hair); }
    if (cut === 'long' || cut === 'bob') { const n = cut === 'long' ? 12 : 8; f(-7, 11 - n, -6, 1, n + 1, 6, hair); f(6, 11 - n, -6, 1, n + 1, 6, hair); f(-7, 11 - n, -7, 14, n + 1, 2, hair); }
    if (cut === 'bun') { f(-3, 13, -4, 6, 4, 5, hair); f(-2, 17, -3, 4, 1, 3, hair); }
    if (beard) { f(-6, 1, -1, 12, 4, 7, (i, j, k) => k === 6 || i === 0 || i === 11 || j === 0 ? hair : undefined); f(-6, 1, 5, 12, 4, 1, (i, j) => i > 2 && i < 9 && j > 1 ? null : hair); f(-4, 0, 1, 8, 1, 5, hair); f(-7, 2, 0, 1, 6, 3, hair); f(6, 2, 0, 1, 6, 3, hair); }
    if (moustache) f(-4, 4, 5, 8, 1, 1, hair), f(-5, 3, 5, 2, 1, 1, hair), f(3, 3, 5, 2, 1, 1, hair);
    if (hat === 'cap') { f(-7, 11, -6, 14, 4, 12, hatColor); f(-5, 15, -4, 10, 1, 8, hatColor); f(-5, 11, 6, 10, 1, 4, darker(hatColor, .8)); }
    if (hat === 'wool') { f(-7, 10, -6, 14, 2, 13, darker(hatColor, .8)); f(-7, 12, -6, 14, 3, 12, (i, j, k) => (i + k) % 2 ? hatColor : darker(hatColor, .9)); f(-5, 15, -4, 10, 2, 8, hatColor); f(-1, 17, -1, 3, 2, 3, '#f4efe4'); }
    if (hat === 'straw') { f(-11, 11, -10, 22, 1, 21, (i, j, k) => Math.hypot(i - 10.5, k - 10) < 11 ? hatColor : undefined); f(-6, 12, -5, 12, 4, 11, hatColor); f(-6, 12, -5, 12, 1, 11, darker(hatColor, .45)); }
  }, { seed: seed + 9 }));
  // The face: small blocks that slide. Cells are counted from the middle of the neck; the front of the head is z = 5.
  const F = joint(0, 0, 5, head), eyes = [1, -1].map(s => { const e = joint(s * 2.75, 7, 0, F); return { s, white: plate(2.7, 2.7, .5, '#fbf7f0', 0, 0, .02, e), dot: plate(1.35, 1.7, .5, '#2a1a14', 0, 0, .12, e, .6), light: plate(.5, .5, .5, '#ffffff', .3, .45, .2, e), lid: plate(2.9, 1, .7, darker(skin, .93), 0, 1.4, .1, e), low: plate(2.9, .5, .7, darker(skin, .95), 0, -1.5, .1, e), brow: plate(3, .75, .8, hair === '#ffffff' ? '#d8d4cc' : darker(hair, .8), 0, 2.4, .25, e) }; });
  plate(1.3, 1.6, 1.2, darker(skin, .94), 0, 5.2, .5, F);
  const mouth = joint(0, 3, 0, F), hole = plate(1, 1, .4, '#5a1420', 0, 0, .05, mouth), teeth = plate(1, .6, .4, '#fffaf0', 0, 0, .12, mouth), tongue = plate(1, .6, .4, '#d9606a', 0, 0, .1, mouth), lip = Array.from({ length: 7 }, () => plate(.85, .6, .5, '#5e2a22', 0, 0, .12, mouth));
  if (glasses) for (const s of [1, -1]) { for (const [w, h, x, y] of [[4, .5, 0, 1.9], [4, .5, 0, -1.9], [.5, 4, -1.9, 0], [.5, 4, 1.9, 0]]) plate(w, h, .6, glasses, s * 2.75 + x, 7 + y, .7, F, .5); plate(.5, .6, 6, glasses, s * 6.3, 7.6, -2.4, F, .5); if (s > 0) plate(1.6, .5, .6, glasses, 0, 7.4, .7, F, .5); }
  // face({ open 0..1, smile -1..1, lids 0..1 (0 = shut), wide 0..1, brows -1 (angry)..1 (worried), raise, look: [x, y] })
  const face = ({ open = 0, smile = .5, lids = .92, brows = 0, raise = 0, look = [0, 0] } = {}) => {
    for (const e of eyes) { const h = clamp(lids, .02, 1.25), full = Math.min(1, h); e.white.scale.y = 2.7 * Math.max(1, h) * U; e.dot.position.set(clamp(look[0], -1, 1) * .62 * U, clamp(look[1], -1, 1) * .45 * U, .12 * U); e.light.position.set(e.dot.position.x + .3 * U, e.dot.position.y + .42 * U, .2 * U); const drop = 2.9 * (1 - full) + .35; e.lid.scale.y = drop * U; e.lid.position.y = (1.55 * Math.max(1, h) - drop / 2 + .2) * U; e.light.visible = full > .45; e.brow.position.y = (2.35 + raise * .9 + (h > 1 ? .4 : 0)) * U; e.brow.rotation.z = -e.s * brows * .38; }
    const o = clamp(open), wide = mix(4.6, 3.4, o) + Math.max(0, smile) * .9, high = o * 2.5; hole.visible = teeth.visible = tongue.visible = o > .05; hole.scale.set(wide * U, Math.max(.01, high) * U, .4 * U); hole.position.y = -high * .35 * U; teeth.scale.set((wide - .5) * U, Math.min(.65, high * .4) * U, .4 * U); teeth.position.y = (high * .15 - .2 * o) * U; tongue.scale.set(wide * .55 * U, high * .3 * U, .4 * U); tongue.position.y = -high * .68 * U;
    lip.forEach((l, i) => { const u = (i - 3) / 3, up = smile * (u * u - .45) * 1.15; l.position.set(u * wide * .47 * U, (o > .05 ? high * .17 + Math.max(0, smile) * u * u * .5 : up) * U, .12 * U); l.scale.y = (o > .05 ? .35 : .6) * U; });
  };
  face(); g.scale.setScalar(scale); g.userData = { show: on => g.traverse(x => { if (x.isInstancedMesh) x.visible = on; }), features: F, hips, chest, neck, head, arms, legs, face, scale, sole: 6 * U }; return g;
}

const A = new THREE.Vector3(), B = new THREE.Vector3(), Z = new THREE.Vector3(), Q = new THREE.Quaternion(), R = new THREE.Quaternion();
// Two bones that end exactly on a point of the world. way: 1 folds backwards (knee), -1 forwards (elbow).
function fold(l, point, way, low = l.low) {
  l.a.parent.updateWorldMatrix(true, false); A.copy(point); l.a.parent.worldToLocal(A).sub(l.a.position); const d = clamp(A.length(), Math.abs(l.up - low) + .01, l.up + low - .002), turn = way * (Math.PI - Math.acos(clamp((l.up * l.up + low * low - d * d) / (2 * l.up * low), -1, 1)));
  l.b.rotation.set(turn, 0, 0); B.set(0, -l.up - low * Math.cos(turn), -low * Math.sin(turn)).normalize(); l.a.quaternion.setFromUnitVectors(B, A.normalize());
}
// reach(p, 0 left | 1 right, [x, y, z]) puts the palm on a point of the world. rest(p, side, swing, out, bend) lets the arm hang.
export const reach = (p, side, point) => fold(p.userData.arms[side], Z.set(...point), -1, 5.8 * U);
export const rest = (p, side, swing = 0, out = .06, bend = .18) => { const l = p.userData.arms[side]; l.a.rotation.set(-swing, 0, (side ? -1 : 1) * out); l.b.rotation.set(-bend, 0, 0); };
// stand(p, [[x, y, z, , toe], [x, y, z, , toe]]), toe < 0 lifts it: both soles on their points of the world, whatever the hips do. Call it after moving the body.
export function stand(p, feet) { const s = p.userData.scale; p.getWorldQuaternion(Q); feet.forEach((f, i) => { const l = p.userData.legs[i]; fold(l, Z.set(f[0], f[1] + 2 * U * s, f[2]), 1); l.b.updateWorldMatrix(true, false); l.b.getWorldQuaternion(R).invert(); l.foot.quaternion.copy(R.multiply(Q)); if (f[4]) l.foot.rotateX(f[4]); }); }
// step(t, plan): feet for a walk. plan: { from: [x, z], to: [x, z], start, end, steps, wide }. -> { p: [x, z], turn, dip, feet, swing, moving }
export function step(t, { from, to, start, end, steps, wide = .5, lift = .28, ground = () => 0 }) {
  const dx = to[0] - from[0], dz = to[1] - from[1], turn = Math.atan2(dx, dz), one = (end - start) / steps, spot = (u, i) => { const x = mix(from[0], to[0], u) + Math.cos(turn) * (i ? -1 : 1) * wide / 2, z = mix(from[1], to[1], u) - Math.sin(turn) * (i ? -1 : 1) * wide / 2; return [x, ground(x, z), z]; };
  const foot = i => { let u = 0, y = 0; for (let k = i; k < steps; k += 2) { const a = start + k * one, goal = Math.min(1, (k + 1) / steps), v = clamp((t - a) / (one * 1.05)); if (v <= 0) break; const was = Math.max(0, (k - 1) / steps); u = mix(was, goal, smooth(v)); y = Math.sin(Math.PI * v) * lift; } if (steps > 1 && t > end) { const v = clamp((t - end) / one); u = mix(u, 1, smooth(v)); y = u < 1 ? Math.sin(Math.PI * v) * lift * .5 : 0; } const q = spot(u, i); return [q[0], q[1] + y, q[2], u, -y * .9]; };
  const a = foot(0), b = foot(1), m = (a[3] + b[3]) / 2, w = clamp((t - start) / one) * clamp((end + one - t) / one), beat = (t - start) / one * Math.PI; return { p: [mix(from[0], to[0], m), mix(from[1], to[1], m)], turn, dip: .07 * w * (1 + Math.cos(beat * 2)) / 2, feet: [a, b], swing: Math.sin(beat) * .6 * w, moving: w };
}
// pose(p, { at: [x, z], turn, dip, lean, twist, nod, look, tilt, feet }): the body first, then the soles. Feet stay where they were put.
export function pose(p, { at = [0, 0], y = 0, turn = 0, dip = 0, lean = 0, twist = 0, nod = 0, look = 0, tilt = 0, sway = 0, feet, wide = .5 } = {}) {
  const u = p.userData, s = u.scale, c = Math.cos(turn), n = Math.sin(turn); p.position.set(at[0], y, at[1]); p.rotation.y = turn; u.hips.position.set(sway, 10 * U - .004 - dip / s, 0); u.hips.rotation.set(lean * .35, 0, 0); u.chest.rotation.set(lean * .65, twist, tilt * .4); u.head.rotation.set(nod - lean * .6, look - twist, tilt);
  p.updateMatrixWorld(true); const w = wide * s / 2; stand(p, feet ?? [[at[0] + c * w, y, at[1] - n * w], [at[0] - c * w, y, at[1] + n * w]]);
}
// Blinks by itself, never at the same rhythm. talk(words, t): mouth opening for [{ t, w }...] or a loudness list.
export const blink = (t, seed = 1) => { const r = random(seed * 31 + Math.floor(t / 3.1)), at = r() * 2.4 + .2, x = t % 3.1 - at; return 1 - clamp(1 - Math.abs(x - .07) / .07); };
export const talk = (words, t) => { const i = words.findLastIndex(q => t >= q.t); if (i < 0) return 0; const next = words[i + 1]?.t ?? words[i].t + .4, d = Math.min(next - words[i].t, .1 + words[i].w.length * .065), x = t - words[i].t, n = Math.max(1, Math.round(words[i].w.length / 2.6)); return x > d ? 0 : Math.abs(Math.sin(x / d * Math.PI * n)) * .75 + .12; };

// Every cube of a sculpture or of a whole person, where it is now in the world: [{ p, color, s }].
export function cubesOf(o) {
  o.updateMatrixWorld(true); const out = [], m = new THREE.Matrix4(), q = new THREE.Quaternion(), c = new THREE.Color();
  o.traverse(x => { if (!x.isMesh || !x.visible) return; if (x.isInstancedMesh) for (let i = 0; i < x.count; i++) { x.getMatrixAt(i, m); m.premultiply(x.matrixWorld); const p = new THREE.Vector3(), z = new THREE.Vector3(); m.decompose(p, q, z); x.getColorAt(i, c); out.push({ p: p.toArray(), color: c.clone(), s: z.x }); } });
  return out;
}
// A picture as a wall of cubes. at: middle of its lower edge; crop: [x, y, w, h] in shares of the picture.
export function pictureCubes(image, { cols = 46, height = 4, at = [0, 0, 0], crop = [0, 0, 1, 1] } = {}) {
  const [cx, cy, cw, ch] = crop, w = image.width * cw, h = image.height * ch, rows = Math.round(cols * h / w), c = makeCanvas(cols, rows, g => { g.imageSmoothingQuality = 'high'; g.drawImage(image, image.width * cx, image.height * cy, w, h, 0, 0, cols, rows); }), d = c.getContext('2d').getImageData(0, 0, cols, rows).data, s = height / rows, out = [];
  for (let j = 0; j < rows; j++) for (let i = 0; i < cols; i++) { const k = (j * cols + i) * 4; out.push({ p: [at[0] + (i + .5 - cols / 2) * s, at[1] + height - (j + .5) * s, at[2]], color: new THREE.Color().setRGB(d[k] / 255, d[k + 1] / 255, d[k + 2] / 255, THREE.SRGBColorSpace), s }); }
  out.width = cols * s; out.height = height; return out;
}
// pour(from, to): the cubes of one thing fly and become the other. at(k), k 0..1; the wave crosses from left to right.
// Cubes look for a place of their own colour, so the red of a scarf ends in the scarf.
export function pour(from, to, { seed = 5, high = 1.6, out = 1.4, wave = .45 } = {}) {
  const r = random(seed), n = Math.max(from.length, to.length), hsl = c => { const q = {}; c.getHSL(q); return q; }, rank = l => l.map((q, i) => ({ i, k: Math.round(q.p[1] * 1.2) * 10 + hsl(q.color).l * 9 + Math.round(hsl(q.color).h * 6) })).sort((a, b) => a.k - b.k).map(q => q.i), a = rank(from), b = rank(to);
  const x0 = Math.min(...from.map(q => q.p[0])), x1 = Math.max(...from.map(q => q.p[0])), jobs = Array.from({ length: n }, (_, i) => { const f = from[a[Math.floor(i * a.length / n)]], g = to[b[Math.floor(i * b.length / n)]], first = i === 0 || Math.floor(i * a.length / n) !== Math.floor((i - 1) * a.length / n), last = i === 0 || Math.floor(i * b.length / n) !== Math.floor((i - 1) * b.length / n); return { f, g, first, last, late: wave * (f.p[0] - x0) / (x1 - x0 || 1) + r() * .1, side: (r() - .5) * 2, up: r(), spin: (r() - .5) * 9 }; });
  const o = heap(jobs.map(q => ({ p: q.f.p, color: q.f.color })), { size: 1 }), c = new THREE.Color(), len = 1 - wave - .1;
  o.userData.at = k => { jobs.forEach((q, i) => { const u = clamp((k - q.late) / len), e = smooth(u), arc = Math.sin(Math.PI * u), s = mix(q.first ? q.f.s : q.f.s * .02, q.last ? q.g.s : 0, smooth(u * 1.15)) * (1 - .1 * arc); o.userData.move(i, mix(q.f.p[0], q.g.p[0], e) + arc * q.side * out, mix(q.f.p[1], q.g.p[1], e) + arc * q.up * high, mix(q.f.p[2], q.g.p[2], e) + arc * (.6 + q.up) * out, s, q.spin * u * (1 - u) * 4); o.setColorAt(i, c.copy(q.f.color).lerp(q.g.color, e)); }); o.instanceColor.needsUpdate = true; };
  o.userData.at(0); return o;
}
// letters('HOLA', { size, high: cubes, color }) -> group with one sculpture per letter (userData.letters), standing on y = 0.
export function letters(text, { size = .12, high = 13, deep = 3, color = '#e23b32', font = 'Poppins', weight = 900 } = {}) {
  const g = new THREE.Group(), all = []; let x = 0; for (const ch of text) { if (ch === ' ') { x += high * .42; continue; } const px = Math.round(high * 1.38), c = makeCanvas(high * 3, high * 2, q => { q.font = `${weight} ${px}px ${font}`; q.fillStyle = '#fff'; q.textBaseline = 'alphabetic'; q.fillText(ch, 2, high * 1.55); }), W = c.width, H = c.height, d = c.getContext('2d').getImageData(0, 0, W, H).data, on = (i, j) => d[(j * W + i) * 4 + 3] > 118; let w = 0, low = 0; for (let j = 0; j < H; j++) for (let i = 0; i < W; i++) if (on(i, j)) { w = Math.max(w, i + 1); low = Math.max(low, j); }
    const base = Math.min(low, Math.round(high * 1.55) - 1), o = carve(f => { for (let j = 0; j < H; j++) for (let i = 0; i < w; i++) if (on(i, j)) f(i, base - j, 0, 1, 1, deep, typeof color === 'function' ? color(i, base - j, all.length) : color); }, { size, at: [w / 2, 0, deep / 2], seed: all.length + 3 }); o.position.x = (x + w / 2) * size; g.add(o); all.push(o); x += w; }
  all.forEach(o => { o.position.x -= x * size / 2; o.userData.home = o.position.x; }); g.userData = { letters: all, width: x * size }; return g;
}
export { darker };
