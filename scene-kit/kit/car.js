// A sports car of our own design (no brand), sculpted with formulas. In metres: 4.4 long, 1.2 tall; it looks towards +x and stands on y = 0.
//   const c = car({ color: '#a3070b' }); scene.add(c.group);        // colour, rims, brakes, lamps
//   c.group.position.x = v * t; c.drive(v * t, steer);              // turns the wheels as far as it has gone; steer in radians, + to its right
//   const c = rally({ color: '#c8281e', second: '#f1ede2', sign: canvas }); // a square rally car of the eighties, with round lamps; sign: a square canvas for the doors (a logo, a number). net: true draws its bare mesh
//   const run = ride({ ground: (x, z) => height, way: s => [x, z], speed: 24, seconds: 4, start: -40 }); c.put(run.at(t)); // springs, dampers, jumps and landings worked out for real
//   run.hits: [{ t, at, force }] every wheel that lands, for sound, dust and stones; run.wheels(t): where the four tyres touch, or null in the air
// Movement that looks true: a slow lean in the bend, a few millimetres of shake, the camera going along with it. Its sound: s.engine() of sound.js.
import * as THREE from 'three';
const { min, max, abs, exp, hypot, sqrt, PI, cos, sin } = Math, cl = (x, a = 0, b = 1) => min(b, max(a, x)), sm = (a, b, x) => { x = cl((x - a) / (b - a)); return x * x * (3 - 2 * x); }, G = (x, s) => exp(-((x / s) ** 2));
const smax = (a, b, k) => { const h = max(k - abs(a - b), 0) / k; return max(a, b) + h * h * k * .25; }, smin = (a, b, k) => -smax(-a, -b, k);
// smooth line through points [x, y] (monotone cubic)
const line = P => { const n = P.length, d = [], m = []; for (let i = 0; i < n - 1; i++) d.push((P[i + 1][1] - P[i][1]) / (P[i + 1][0] - P[i][0])); for (let i = 0; i < n; i++) m.push(i === 0 ? d[0] : i === n - 1 ? d[n - 2] : d[i - 1] * d[i] <= 0 ? 0 : 2 * d[i - 1] * d[i] / (d[i - 1] + d[i])); return x => { if (x <= P[0][0]) return P[0][1]; if (x >= P[n - 1][0]) return P[n - 1][1]; let i = 0; while (x > P[i + 1][0]) i++; const h = P[i + 1][0] - P[i][0], t = (x - P[i][0]) / h, a = t * t, b = a * t; return P[i][1] * (2 * b - 3 * a + 1) + m[i] * h * (b - 2 * a + t) + P[i + 1][1] * (3 * a - 2 * b) + m[i + 1] * h * (b - a); }; };
const WB = 1.32, R = .345;
const deck = line([[-2.25, .84], [-2.1, .90], [-1.7, .93], [-1.0, .90], [-.3, .86], [.45, .84], [.9, .78], [1.4, .68], [1.85, .56], [2.25, .44]]), plan = line([[-2.3, .84], [-1.9, .935], [-1.35, .975], [-.7, .945], [0, .915], [.6, .925], [1.25, .955], [1.7, .92], [2.05, .84], [2.3, .70]]), sill = line([[-2.25, .30], [-1.9, .2], [-1.3, .14], [1.4, .13], [2.25, .12]]);
const roof = line([[-1.95, .80], [-1.5, .945], [-1.0, 1.075], [-.5, 1.155], [-.1, 1.172], [.2, 1.14], [.55, 1.02], [.9, .86], [1.15, .72]]);
const box = (x, y, z, a, b, c, r) => { const X = abs(x) - a + r, Y = abs(y) - b + r, Z = abs(z) - c + r; return hypot(max(X, 0), max(Y, 0), max(Z, 0)) + min(max(X, Y, Z), 0) - r; };
function shape(x, y, z0) {
  const z = abs(z0), arch = G(x - WB, .46) + G(x + WB, .52) * 1.1;
  let top = deck(x) + .088 * arch * G(z - .72, .24) - .035 * G(z, .42) * sm(.3, 1.2, x) - .22 * max(0, z - .80) ** 1 * 1.2;
  top += .012 * G(z - .40, .05) * sm(.5, .9, x) * (1 - sm(1.6, 2.0, x)); // two folds on the bonnet
  let w = plan(x) - .55 * max(0, y - .58) ** 2 * 2.2 - .28 * max(0, .32 - y) + .018 * arch;
  w -= .062 * G(y - .44, .13) * sm(-.95, -.55, x) * (1 - sm(.55, .98, x)); w += .02 * G(y - .70 - .03 * x, .035) * sm(-1.2, -.6, x) * (1 - sm(.7, 1.2, x)); // waist and shoulder fold
  const nose = 2.22 - .30 * (z / .9) ** 2.6 - .55 * max(0, y - .40) ** 1.4 - .22 * max(0, .30 - y), tail = -2.18 + .16 * (z / .9) ** 3 + .30 * max(0, .5 - y) - .05 * G(y - .86, .05);
  let d = smax(smax(y - top, z - w, .10), smax(sill(x) - y, smax(x - nose, tail - x, .02), .05), .07);
  const cw = .735 - .62 * max(0, y - .82) - .05 * max(0, x - .2) - .10 * max(0, -x - .7) ** 1.2; // the cabin
  const cab = smax(smax(smax(y - roof(x), z - cw, .10), .6 - y, .05), max(x - 1.12, -1.9 - x), .05); d = smin(d, cab, .045);
  for (const wx of [WB, -WB]) d = smax(d, -max(hypot(x - wx, y - R) - .392, .665 - z), .018); // wheel arches
  d = smax(d, -box(x - 2.2, y - .235, z, .30, .070, .34, .03), .015); // mouth
  d = smax(d, -box(x - 2.05, y - .29 + .10 * (z - .62), z - .62, .24, .075, .125, .03), .015); // side mouths
  d = smax(d, -box(x + .62 + .5 * (y - .6), y - .56, z - .96, .22, .115, .085, .04), .02); // the side intake
  d = smax(d, -box(x + 2.24, y - .30, z, .12, .10, .55, .03), .015);
  return d;
}
// surface nets over half the car, mirrored
function mesh(h, shape, [x0, long, y0, tall, wide]) {
  const nx = Math.ceil(long / h), ny = Math.ceil(tall / h), nz = Math.ceil(wide / h) + 2, A = ny * nz, v = new Float32Array(nx * A), X = i => x0 + i * h, Y = j => y0 + j * h, Z = k => (k - 1) * h;
  for (let i = 0; i < nx; i++) for (let j = 0; j < ny; j++) for (let k = 0; k < nz; k++) v[i * A + j * nz + k] = shape(X(i), Y(j), Z(k));
  const id = new Int32Array(nx * A).fill(-1), P = [], F = [], C = [0, A, nz, A + nz, 1, A + 1, nz + 1, A + nz + 1], E = [[0, 1], [2, 3], [4, 5], [6, 7], [0, 2], [1, 3], [4, 6], [5, 7], [0, 4], [1, 5], [2, 6], [3, 7]], o = [[0, 0, 0], [1, 0, 0], [0, 1, 0], [1, 1, 0], [0, 0, 1], [1, 0, 1], [0, 1, 1], [1, 1, 1]];
  for (let i = 0; i < nx - 1; i++) for (let j = 0; j < ny - 1; j++) for (let k = 0; k < nz - 1; k++) { const c = i * A + j * nz + k; let n = 0; for (const q of C) if (v[c + q] < 0) n++; if (n === 0 || n === 8) continue; let a = 0, b = 0, e = 0, m = 0; for (const [p, q] of E) { const u = v[c + C[p]], w = v[c + C[q]]; if ((u < 0) === (w < 0)) continue; const t = u / (u - w); a += o[p][0] + t * (o[q][0] - o[p][0]); b += o[p][1] + t * (o[q][1] - o[p][1]); e += o[p][2] + t * (o[q][2] - o[p][2]); m++; } id[c] = P.length / 3; P.push(X(i + a / m), Y(j + b / m), Z(k + e / m)); }
  for (let i = 1; i < nx - 1; i++) for (let j = 1; j < ny - 1; j++) for (let k = 1; k < nz - 1; k++) { const c = i * A + j * nz + k, s = v[c] < 0; for (const [q, a, b] of [[A, nz, 1], [nz, 1, A], [1, A, nz]]) if (s !== v[c + q] < 0) { const Q = [id[c - a - b], id[c - b], id[c], id[c - a]]; if (Q.some(x => x < 0)) continue; if (!s) Q.reverse(); F.push(Q); } }
  // onto the true surface, normals from the formula
  const N = new Float32Array(P.length), e = .002; for (let i = 0; i < P.length; i += 3) for (let r = 0; r < 3; r++) { const [x, y, z] = [P[i], P[i + 1], P[i + 2]], d = shape(x, y, z), g = [(shape(x + e, y, z) - shape(x - e, y, z)) / (2 * e), (shape(x, y + e, z) - shape(x, y - e, z)) / (2 * e), (shape(x, y, z + e) - shape(x, y, z - e)) / (2 * e)], l = hypot(...g) || 1; if (r < 2) for (let k = 0; k < 3; k++) P[i + k] -= cl(d / l, -h * .6, h * .6) * g[k] / l; else for (let k = 0; k < 3; k++) N[i + k] = g[k] / l; }
  return { P, N: Array.from(N), F };
}
// the lamps: a leaf laid on the front wing, from the nose towards the wheel
const LENS = (x, y, z) => { const a = (z - .52) / .32; if (a < 0 || a > 1 || y < .42) return false; const c = 1.985 - .36 * a ** 1.35, w = .115 * a ** .45 * (1 - a) ** .55; return x > c - w * 1.25 && x < c + w * .75; };
const on = (x, z) => { let a = .3, b = 1.3; for (let i = 0; i < 24; i++) { const m = (a + b) / 2; if (shape(x, m, z) < 0) a = m; else b = m; } return a; };
// which part each face belongs to: 0 paint, 1 glass, 2 black
function part(x, y, z, n) {
  if (z > .64 && (hypot(x - WB, y - R) < .391 && z < .97 || hypot(x + WB, y - R) < .391 && z < .985) && shape(x, y + .012, z) < shape(x, y, z) + .004 || z > .5 && z < .69 && y < .60 && (hypot(x - WB, y - R) < .40 || hypot(x + WB, y - R) < .40)) return 2;
  if (LENS(x, y, z)) return 1; if (y < .19) return 2;
  if (abs(y - .235) < .066 && z < .335 && x > 1.7 && x < 2.14 - .2 * z * z || abs(y - .29 + .1 * (z - .62)) < .07 && abs(z - .62) < .12 && x > 1.7 && x < 2.02 - .3 * (z - .5)) return 2;
  if (abs(x + .62 + .5 * (y - .6)) < .21 && abs(y - .56) < .11 && z < .93 && z > .7 && z < plan(x) - .035) return 2;
  if (x < -2.05 && y < .42) return 2;
  const cw = .735 - .62 * max(0, y - .82) - .05 * max(0, x - .2) - .10 * max(0, -x - .7) ** 1.2, side = z > cw - .022, belt = deck(x) + .045;
  if (y > belt && z < cw + .01) { const pillar = abs(z - cw + .055) < .028; if (side && y < roof(x) - .055 && x < .72 && x > -1.05 && abs(x + .52 + .3 * (y - 1)) > .022) return 1; if (!side && !pillar && z < cw - .07 && (x > .20 && x < .90 && y > belt + .005 || x < -.62 && x > -1.5)) return 1; }
  return 0;
}
// The skin of a shape as a group of meshes, one for each material; part(x, y, z) says which.
function skin(h, shape, size, part, mats) {
  const { P, N, F } = mesh(h, shape, size), tris = mats.map(() => []), group = new THREE.Group(), get = i => [P[i * 3], P[i * 3 + 1], P[i * 3 + 2]];
  for (const q of F) { const c = [0, 0, 0]; for (const i of q) for (let k = 0; k < 3; k++) c[k] += P[i * 3 + k] / 4; 
    const same = q.map(i => part(...get(i))); same.push(part(...c)); if (same.every(k => k === same[0])) { tris[same[0]].push(q[0], q[1], q[2], q[0], q[2], q[3]); continue; }
    // a border between two materials runs through this face: cut it small so that the edge is clean
    const n = 7, g = []; for (let a = 0; a <= n; a++) for (let b = 0; b <= n; b++) { const u = a / n, v = b / n, w = [(1 - u) * (1 - v), u * (1 - v), u * v, (1 - u) * v]; g.push(P.length / 3); for (const [A, z] of [[P, 0], [N, 1]]) for (let k = 0; k < 3; k++) A.push(q.reduce((t, i, e) => t + w[e] * A[i * 3 + k], 0)); }
    for (let a = 0; a < n; a++) for (let b = 0; b < n; b++) { const o = a * (n + 1) + b, i = [g[o], g[o + n + 1], g[o + n + 2], g[o + 1]], m = [0, 1, 2].map(k => i.reduce((t, e) => t + P[e * 3 + k] / 4, 0)); tris[part(...m)].push(i[0], i[1], i[2], i[0], i[2], i[3]); } }
  mats.forEach((m, w) => { const idx = tris[w], n = idx.length, p = new Float32Array(n * 6), nn = new Float32Array(n * 6); for (let s = 0; s < 2; s++) for (let a = 0; a < n; a++) { const i = idx[s ? n - 1 - a : a], o = (s * n + a) * 3; p[o] = P[i * 3]; p[o + 1] = P[i * 3 + 1]; p[o + 2] = P[i * 3 + 2] * (s ? -1 : 1); nn[o] = N[i * 3]; nn[o + 1] = N[i * 3 + 1]; nn[o + 2] = N[i * 3 + 2] * (s ? -1 : 1); } const g = new THREE.BufferGeometry(); g.setAttribute('position', new THREE.BufferAttribute(p, 3)); g.setAttribute('normal', new THREE.BufferAttribute(nn, 3)); group.add(new THREE.Mesh(g, m)); });
  return { group, P, F };
}
export function car({ color = '#a3070b', rims = '#8d9094', brakes = '#d9a400', lamps = '#eef4ff', h = .0135 } = {}) {
  const paint = new THREE.MeshPhysicalMaterial({ color, metalness: .35, roughness: .32, clearcoat: 1, clearcoatRoughness: .02 }), glass = new THREE.MeshPhysicalMaterial({ color: '#07090b', roughness: .03, clearcoat: 1, clearcoatRoughness: .01 }), black = new THREE.MeshPhysicalMaterial({ color: '#0b0b0c', roughness: .5 }), { group } = skin(h, shape, [-2.36, 4.72, .06, 1.2, 1.06], part, [paint, glass, black]);
  const add = (g, m, x, y, z, rx = 0, ry = 0, rz = 0) => { const o = new THREE.Mesh(g, m); o.position.set(x, y, z); o.rotation.set(rx, ry, rz); group.add(o); return o; };
  const led = new THREE.MeshStandardMaterial({ color: '#fff', emissive: lamps, emissiveIntensity: 9 }), red = new THREE.MeshStandardMaterial({ color: '#400', emissive: '#ff1408', emissiveIntensity: 5 }), lens = new THREE.MeshPhysicalMaterial({ color: '#30353a', metalness: .9, roughness: .12 });
  for (const s of [1, -1]) {
    const at = (a, k) => { const z = .52 + .32 * a, w = .115 * a ** .45 * (1 - a) ** .55, x = 1.985 - .36 * a ** 1.35 + k * w; return new THREE.Vector3(x, on(x, z) + .001, z * s); };
    [.34, .50, .64].forEach((a, i) => { const p = at(a, -.35), m = add(new THREE.SphereGeometry(1, 24, 14), led, p.x, p.y, p.z); m.scale.set(.024 - .003 * i, .006, .020 - .002 * i); m.rotation.z = -.35; });
    group.add(new THREE.Mesh(new THREE.TubeGeometry(new THREE.CatmullRomCurve3([.05, .15, .3, .45, .6, .75, .9].map(a => at(a, .5))), 60, .0055, 8), led));
    const t = new THREE.CatmullRomCurve3([[-2.205, .775, .10], [-2.18, .78, .5], [-2.08, .79, .80]].map(p => new THREE.Vector3(p[0], p[1], p[2] * s))); group.add(new THREE.Mesh(new THREE.TubeGeometry(t, 30, .012, 8), red));
    const m = add(new THREE.SphereGeometry(1, 28, 18), paint, .60, .925, s * .93); m.scale.set(.085, .05, .10); const g = add(new THREE.SphereGeometry(1, 20, 12), glass, .555, .925, s * .93); g.scale.set(.06, .043, .092); add(new THREE.CapsuleGeometry(.016, .12, 6, 10), paint, .62, .885, s * .83, s * 1.0);
    for (let i = 0; i < 3; i++) add(new THREE.BoxGeometry(.25, .006, .10), black, 2.0, .245 + i * .035, s * .62);
  }
  for (let i = 0; i < 4; i++) add(new THREE.BoxGeometry(.02, .006, .66), black, 2.0, .19 + i * .03, 0);
  add(new THREE.BoxGeometry(.34, .018, 1.15), black, 1.985, .115, 0);
  // wheels: tyre, rim with ten blades, disc and calliper
  const tyre = new THREE.MeshPhysicalMaterial({ color: '#101011', roughness: .82 }), alloy = new THREE.MeshPhysicalMaterial({ color: rims, metalness: 1, roughness: .24 }), disc = new THREE.MeshPhysicalMaterial({ color: '#9a9a98', metalness: 1, roughness: .38 }), cal = new THREE.MeshPhysicalMaterial({ color: brakes, roughness: .35, clearcoat: 1 });
  const T = new THREE.LatheGeometry([[.245, -.135], [.30, -.148], [.332, -.135], [R, -.105], [R, .105], [.332, .135], [.30, .148], [.245, .135]].map(p => new THREE.Vector2(...p)), 96), L = new THREE.LatheGeometry([[.235, -.13], [.252, -.137], [.258, -.125], [.240, -.06], [.236, .1], [.258, .13], [.25, .136], [.238, .125], [.228, .09], [.228, -.05]].map(p => new THREE.Vector2(...p)), 96), wheels = [];
  const sp = new THREE.Shape(); sp.moveTo(-.022, .045); sp.lineTo(-.011, .238); sp.lineTo(.011, .238); sp.lineTo(.022, .045); sp.closePath(); const blade = new THREE.ExtrudeGeometry(sp, { depth: .02, bevelEnabled: true, bevelSize: .004, bevelThickness: .004, bevelSegments: 2 });
  for (const x of [WB, -WB]) for (const s of [1, -1]) { const hold = new THREE.Group(), spin = new THREE.Group(); hold.position.set(x, R, s * .83); hold.rotation.y = s > 0 ? 0 : PI; const a = new THREE.Mesh(T, tyre), b = new THREE.Mesh(L, alloy); a.rotation.x = b.rotation.x = PI / 2; spin.add(a, b);
    for (let i = 0; i < 10; i++) { const m = new THREE.Mesh(blade, alloy); m.rotation.z = (Math.floor(i / 2) + (i % 2 ? .19 : -.19)) / 5 * 2 * PI; m.position.z = .085; spin.add(m); } const hub = new THREE.Mesh(new THREE.CylinderGeometry(.045, .055, .05, 32), alloy); hub.rotation.x = PI / 2; hub.position.z = .10; spin.add(hub);
    const d = new THREE.Mesh(new THREE.CylinderGeometry(.19, .19, .025, 64), disc); d.rotation.x = PI / 2; d.position.z = .02; spin.add(d); const k = new THREE.Mesh(new THREE.TorusGeometry(.165, .035, 10, 24, .9), cal); k.position.z = .035; k.rotation.z = x > 0 ? 2.6 : -.4; hold.add(spin, k); group.add(hold); wheels.push({ hold, spin, side: s, front: x > 0 }); }
  const drive = (metres, steer = 0) => { for (const w of wheels) { w.spin.rotation.z = -w.side * metres / R; if (w.front) w.hold.rotation.y = (w.side > 0 ? 0 : PI) - steer; } };
  return { group, wheels, paint, drive };
}

// ---------- the rally car ----------
const RW = 1.21, RR = .325, hoodY = line([[-1.98, .93], [-1.6, .985], [-1.0, .97], [.7, .955], [1.3, .90], [1.86, .83], [2.0, .80]]), roofY = line([[-1.75, .92], [-1.32, 1.27], [-1.05, 1.375], [-.4, 1.405], [.05, 1.39], [.28, 1.33], [.85, .93]]);
const cabW = y => .735 - .30 * max(0, y - .95);
function boxy(x, y, z0) {
  const z = abs(z0), k = .035; let top = hoodY(x) - .05 * z * z + .022 * sm(.30, .27, abs(z)) * sm(.62, .70, x) * (1 - sm(1.5, 1.62, x));
  let w = .815 - .10 * max(0, y - .70) - .22 * max(0, .36 - y) + .010 * sm(.665, .675, y) * (1 - sm(.70, .71, y)) - .03 * max(0, abs(x) - 1.5) ** 1;
  let d = smax(smax(y - top, z - w, k), smax(.255 - y, max(x - 1.945 + .10 * z * z + .10 * max(0, y - .62), -1.94 + .05 * z * z - x), k), k);
  const cab = smax(smax(smax(y - roofY(x) + .05 * z * z, z - cabW(y), .05), .7 - y, .03), max(x - .92, -1.72 - x), .03); d = smin(d, cab, .02);
  for (const wx of [RW, -RW]) { const u = abs(x - wx), f = smax(smax(max(u - .53, (u - .30) * .72 + (y - .74) * .72 - .06, y - .80), z - .905 + .06 * max(0, y - .6), .02), smax(.27 - y, .5 - z, .02), .02); d = min(d, f); d = smax(d, -max(max(hypot(x - wx, y - RR - .03) - .405, y - .68), .60 - z), .012); }
  d = smax(d, -box(x - 1.95, y - .655, z, .055, .105, .66, .012), .008); // the grille
  d = min(d, box(x - 1.95, y - .42, z, .10, .085, .775, .03), box(x + 1.95, y - .47, z, .10, .10, .775, .03)); // bumpers
  d = smax(d, -box(x - 2.05, y - .42, z, .05, .035, .30, .01), .008);
  d = min(d, box(x + 1.50 + .2 * (y - 1.3), y - 1.335, z, .20, .016, .60, .014)); // the wing over the rear window
  d = min(d, box(x + .30, y - 1.445 + .12 * (x + .3), z, .16, .05, .13, .03)); // the roof vent
  return d;
}
function boxyPart(x, y, z) {
  if (abs(x - 1.95) < .13 && y < .515 || x < -1.86 && y < .575 || y < .29) return 2; if (x > 1.83 && z < .66 && abs(y - .655) < .104) return 2;
  for (const wx of [RW, -RW]) if (hypot(x - wx, y - RR - .03) < .404 && z < .895 && boxy(x, y + .01, z) < .004 || hypot(x - wx, y - RR - .03) < .42 && z < .62 && z > .56) return 2;
  const c = cabW(y), side = z > c - .03, belt = .995;
  if (y > belt && x < .9 && x > -1.75 && z < c + .02) { if (side && y < roofY(x) - .075 && x < .60 && x > -1.32 && abs(x + .42) > .035 && abs(x + 1.02) > .025) return 1; if (!side && z < c - .075 && y < roofY(x) + .01 && (x > .30 && x < .84 || x < -1.30 && x > -1.70 && y < 1.27)) return 1; }
  if (y > .705 && y < .80 && z > .7 || y > .84 && z < .27 && x > .55) return 3; return 0;
}
export function rally({ color = '#c8281e', second = '#f1ede2', rims = '#e8e4da', sign = null, net = false, dirt = .5, h = net ? .055 : .0135 } = {}) {
  const M = (color, o) => new THREE.MeshPhysicalMaterial({ color, roughness: .5, ...o }), coat = { metalness: .05, roughness: .30 + .25 * dirt, clearcoat: 1 - .6 * dirt, clearcoatRoughness: .05 + .3 * dirt }, paint = M(color, coat), white = M(second, coat), glass = M('#0a0d10', { roughness: .04 + .12 * dirt, clearcoat: 1 }), black = M('#131313', { roughness: .7 });
  const size = [-2.16, 4.30, .16, 1.42, 1.02], { group, P, F } = skin(h, boxy, size, boxyPart, [paint, glass, black, white]), add = (g, m, x, y, z, rx = 0, ry = 0, rz = 0) => { const o = new THREE.Mesh(g, m); o.position.set(x, y, z); o.rotation.set(rx, ry, rz); group.add(o); return o; };
  const lens = M('#dfe6ea', { metalness: .55, roughness: .10, clearcoat: 1 }), bright = M('#fff', { emissive: '#ffe9bd', emissiveIntensity: 5 }), chrome = M('#c9ccd0', { metalness: 1, roughness: .15 }), red = M('#7a0705', { roughness: .2, clearcoat: 1, emissive: '#ff1a08', emissiveIntensity: .8 }), rubber = M('#17150f', { roughness: .95 }), flap = M(second, { roughness: .8 });
  const lamp = (x, y, z, r, pod) => { if (pod) { const g = add(new THREE.CylinderGeometry(r * 1.06, r * .7, .10, 36), black, x - .05, y, z, 0, 0, -PI / 2); g.castShadow = true; } add(new THREE.TorusGeometry(r, r * .10, 10, 40), chrome, x, y, z, 0, PI / 2); const o = add(new THREE.SphereGeometry(r, 32, 12, 0, 2 * PI, 0, PI / 2), lens, x - r * .1, y, z, 0, 0, -PI / 2); o.scale.y = .28; const b = add(new THREE.SphereGeometry(r * .42, 20, 10), bright, x + r * .02, y, z); b.scale.x = .5; };
  for (const s of [1, -1]) { lamp(1.915, .655, s * .55, .088); lamp(1.92, .655, s * .355, .078); lamp(2.02, .815, s * .185, .098, true); lamp(1.99, .815, s * .46, .098, true); add(new THREE.BoxGeometry(.03, .13, .30), red, -1.945, .70, s * .60); add(new THREE.BoxGeometry(.13, .10, .06), black, .55, 1.03, s * .83); add(new THREE.BoxGeometry(.018, .34, .25), flap, -RW - .47, .30, s * .76, 0, 0, -.10); add(new THREE.BoxGeometry(.018, .28, .25), flap, RW - .47, .30, s * .76, 0, 0, -.10); }
  for (let i = 0; i < 6; i++) add(new THREE.BoxGeometry(.012, .008, .22), black, 1.92, .575 + i * .032, 0); add(new THREE.CylinderGeometry(.035, .035, .14, 20), chrome, -2.02, .33, -.45, 0, 0, PI / 2); add(new THREE.CylinderGeometry(.003, .005, .42, 6), black, -.85, 1.58, 0, 0, 0, .25);
  if (sign) { const t = new THREE.CanvasTexture(sign); t.colorSpace = THREE.SRGBColorSpace; const m = new THREE.MeshPhysicalMaterial({ map: t, transparent: true, roughness: .5 }); for (const s of [1, -1]) { const g = new THREE.PlaneGeometry(.44, .44, 12, 12), q = g.attributes.position; for (let i = 0; i < q.count; i++) { const X = q.getX(i) * s - .02, Y = q.getY(i) + .55; let a = .5, b = 1; for (let k = 0; k < 20; k++) { const c = (a + b) / 2; if (boxy(X, Y, c) < 0) a = c; else b = c; } q.setXYZ(i, X, Y, s * (a + .004)); } g.computeVertexNormals(); group.add(new THREE.Mesh(g, m)); } }
  const T = new THREE.LatheGeometry([[.20, -.10], [.255, -.118], [.292, -.108], [.312, -.09], [.312, .09], [.292, .108], [.255, .118], [.20, .10]].map(q => new THREE.Vector2(...q)), net ? 28 : 80), L = new THREE.LatheGeometry([[.05, .02], [.13, .035], [.165, .06], [.185, .05], [.192, .095], [.212, .108], [.212, .085], [.198, -.09]].map(q => new THREE.Vector2(...q)), net ? 20 : 64), wheels = [], alloy = M(rims, { roughness: .4, clearcoat: .5, side: THREE.DoubleSide }), knob = new THREE.BoxGeometry(.035, .028, .062);
  for (const x of [RW, -RW]) for (const s of [1, -1]) { const hold = new THREE.Group(), spin = new THREE.Group(); hold.position.set(x, RR, s * .775); hold.rotation.y = s > 0 ? 0 : PI; const a = new THREE.Mesh(T, rubber), b = new THREE.Mesh(L, alloy); a.rotation.x = b.rotation.x = PI / 2; if (s) { a.rotation.x = PI / 2; } spin.add(a, b); const n = net ? 0 : 34, tread = new THREE.InstancedMesh(knob, rubber, Math.max(1, n * 3)); tread.count = n * 3; tread.frustumCulled = false; const Q = new THREE.Object3D(); for (let i = 0; i < n; i++) for (let k = 0; k < 3; k++) { const w = (i + (k === 1 ? .5 : 0)) / n * 2 * PI; Q.position.set(cos(w) * .316, sin(w) * .316, (k - 1) * .072); Q.rotation.set(0, 0, w + PI / 2); Q.rotateX((k - 1) * .25); Q.updateMatrix(); tread.setMatrixAt(i * 3 + k, Q.matrix); } if (n) spin.add(tread);
    for (let i = 0; i < 8; i++) { const w = i / 8 * 2 * PI, m = new THREE.Mesh(new THREE.CylinderGeometry(.021, .021, .02, 14), black); m.rotation.x = PI / 2; m.position.set(cos(w) * .148, sin(w) * .148, .052); spin.add(m); } const hub = new THREE.Mesh(new THREE.CylinderGeometry(.042, .048, .05, 24), chrome); hub.rotation.x = PI / 2; hub.position.z = .04; spin.add(hub); hold.add(spin); group.add(hold); wheels.push({ hold, spin, side: s, front: x > 0 }); }
  const drive = (metres, steer = 0) => { for (const w of wheels) { w.spin.rotation.z = -w.side * metres / RR; if (w.front) w.hold.rotation.y = (w.side > 0 ? 0 : PI) - steer; } }, face = new THREE.Euler(0, 0, 0, 'YZX');
  const put = p => { group.position.set(p.x, p.y, p.z); face.set(p.roll, -p.turn, p.pitch); group.quaternion.setFromEuler(face); drive(p.metres, p.steer); wheels.forEach((w, i) => { w.hold.position.y = RR + p.wheels[i]; }); };
  return { group, wheels, paint, drive, put, faces: F, points: P };
}
// Four wheels on springs over any ground. way(s): the path by metres; slide(s): how far the tail hangs out, in radians; speed: m/s or t => m/s.
export function ride({ ground = () => 0, way = s => [s, 0], speed = 24, seconds = 4, start = 0, slide = () => 0, steer = () => 0, sag = .11, hard = 1, mass = 1050, before = 1.5 } = {}) {
  const dt = 1 / 960, n = Math.ceil((seconds + before) / dt) + 1, C = [[RW, .775], [RW, -.775], [-RW, .775], [-RW, -.775]], K = mass * 9.81 / 4 / sag, D = 2 * .42 * hard * sqrt(K * mass / 4), Ip = mass * 1.25, Ir = mass * .38, v = typeof speed === 'function' ? speed : () => speed, S = 16, out = [], hits = [], old = [0, 0, 0, 0], off = [0, 0, 0, 0], sink = [0, 0, 0, 0]; let s = start - v(-before) * before, y = null, vy = 0, a = 0, wa = 0, b = 0, wb = 0;
  for (let i = 0; i < n; i++) { const t = i * dt - before, [x, z] = way(s), [x1, z1] = way(s + .4), [x2, z2] = way(s - .4), h1 = Math.atan2(z1 - z, x1 - x), h0 = Math.atan2(z - z2, x - x2), turn = h1 + slide(s), bend = Math.atan2(sin(h1 - h0), cos(h1 - h0)) / .4, c = cos(turn), e = sin(turn), low = C.map(([l, m]) => ground(x + l * c - m * e, z + l * e + m * c)); if (y === null) { y = (low[0] + low[1] + low[2] + low[3]) / 4; a = (low[0] + low[1] - low[2] - low[3]) / 4 / RW; }
    let f = -mass * 9.81, p = 0, q = 0, down = 0; C.forEach(([l, m], w) => { const gap = y + l * sin(a) + m * sin(b) - low[w], rate = i ? (gap - old[w]) / dt : 0; old[w] = gap; let k = 0; if (gap < sag) { k = max(0, K * hard * (sag - gap) / hard - D * cl(rate, -5, 3) * (rate > 0 ? 2.1 : 1)); if (gap < -.12) k += rate < 0 ? 2.4e5 * (-.12 - gap) - 9e3 * rate : 1.5e4 * (-.12 - gap); if (off[w] > .07) hits.push({ t, at: [x + l * c - m * e, low[w], z + l * e + m * c], force: abs(rate), wheel: w, air: off[w] }); off[w] = 0; down++; } else off[w] += dt; f += k; p += k * l; q += k * m; sink[w] += (cl(-gap, -sag, .15) - sink[w]) * min(1, dt * 60); });
    if (down) q -= mass * v(t) ** 2 * bend * .34 * down / 4; vy += f / mass * dt; y += vy * dt; wa += (p / Ip - wa * .25) * dt; a += wa * dt; wb += (q / Ir - wb * (down ? 1.2 : .2)) * dt; b = cl(b + wb * dt, -.35, .35);
    if (i % S === 0) out.push([x, y, z, turn, a, b, s - start, steer(s), ...sink, down]); s += v(t) * dt; }
  const at = t => { const u = cl((t + before) / dt / S, 0, out.length - 1.001), i = Math.floor(u), k = u - i, A = out[i], B = out[i + 1] ?? A, m = A.map((x, j) => x + (B[j] - x) * k); return { x: m[0], y: m[1], z: m[2], turn: m[3], pitch: m[4], roll: -m[5], metres: m[6], steer: m[7], wheels: m.slice(8, 12), down: A[12] }; };
  return { at, hits, wheels: t => { const p = at(t), c = cos(p.turn), e = sin(p.turn); return C.map(([l, m], w) => { const X = p.x + l * c - m * e, Z = p.z + l * e + m * c, g = ground(X, Z); return p.wheels[w] <= -sag + .004 ? null : [X, g, Z]; }); } };
}
