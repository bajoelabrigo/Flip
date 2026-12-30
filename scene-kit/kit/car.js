// A sports car of our own design (no brand), sculpted with formulas. In metres: 4.4 long, 1.2 tall; it looks towards +x and stands on y = 0.
//   const c = car({ color: '#a3070b' }); scene.add(c.group);        // colour, rims, brakes, lamps
//   c.group.position.x = v * t; c.drive(v * t, steer);              // turns the wheels as far as it has gone; steer in radians, + to its right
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
function mesh(h) {
  const x0 = -2.36, y0 = .06, nx = Math.ceil(4.72 / h), ny = Math.ceil(1.2 / h), nz = Math.ceil(1.06 / h) + 2, A = ny * nz, v = new Float32Array(nx * A), X = i => x0 + i * h, Y = j => y0 + j * h, Z = k => (k - 1) * h;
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
export function car({ color = '#a3070b', rims = '#8d9094', brakes = '#d9a400', lamps = '#eef4ff', h = .0135 } = {}) {
  const { P, N, F } = mesh(h), tris = [[], [], []], get = i => [P[i * 3], P[i * 3 + 1], P[i * 3 + 2]];
  for (const q of F) { const c = [0, 0, 0]; for (const i of q) for (let k = 0; k < 3; k++) c[k] += P[i * 3 + k] / 4; 
    const same = q.map(i => part(...get(i))); same.push(part(...c)); if (same.every(k => k === same[0])) { tris[same[0]].push(q[0], q[1], q[2], q[0], q[2], q[3]); continue; }
    // a border between two materials runs through this face: cut it small so that the edge is clean
    const n = 7, g = []; for (let a = 0; a <= n; a++) for (let b = 0; b <= n; b++) { const u = a / n, v = b / n, w = [(1 - u) * (1 - v), u * (1 - v), u * v, (1 - u) * v]; g.push(P.length / 3); for (const [A, z] of [[P, 0], [N, 1]]) for (let k = 0; k < 3; k++) A.push(q.reduce((t, i, e) => t + w[e] * A[i * 3 + k], 0)); }
    for (let a = 0; a < n; a++) for (let b = 0; b < n; b++) { const o = a * (n + 1) + b, i = [g[o], g[o + n + 1], g[o + n + 2], g[o + 1]], m = [0, 1, 2].map(k => i.reduce((t, e) => t + P[e * 3 + k] / 4, 0)); tris[part(...m)].push(i[0], i[1], i[2], i[0], i[2], i[3]); } }
  const paint = new THREE.MeshPhysicalMaterial({ color, metalness: .35, roughness: .32, clearcoat: 1, clearcoatRoughness: .02 }), glass = new THREE.MeshPhysicalMaterial({ color: '#07090b', roughness: .03, clearcoat: 1, clearcoatRoughness: .01 }), black = new THREE.MeshPhysicalMaterial({ color: '#0b0b0c', roughness: .5 }), group = new THREE.Group();
  [paint, glass, black].forEach((m, w) => { const idx = tris[w], n = idx.length, p = new Float32Array(n * 6), nn = new Float32Array(n * 6); for (let s = 0; s < 2; s++) for (let a = 0; a < n; a++) { const i = idx[s ? n - 1 - a : a], o = (s * n + a) * 3; p[o] = P[i * 3]; p[o + 1] = P[i * 3 + 1]; p[o + 2] = P[i * 3 + 2] * (s ? -1 : 1); nn[o] = N[i * 3]; nn[o + 1] = N[i * 3 + 1]; nn[o + 2] = N[i * 3 + 2] * (s ? -1 : 1); } const g = new THREE.BufferGeometry(); g.setAttribute('position', new THREE.BufferAttribute(p, 3)); g.setAttribute('normal', new THREE.BufferAttribute(nn, 3)); group.add(new THREE.Mesh(g, m)); });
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
