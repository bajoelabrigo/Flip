// How things work, seen from inside: a bench with the light, the camera that flies like a drone and the cut that slides.
// The parts come from shape.js, what moves them from mechanism.js, the light and the cut from trace.js.
import * as THREE from 'three';
import { clamp, mix } from './common.js';
import { travel, hand, shoot } from './lens.js';

// bench(scene, { size: 5, wall: '#2c5561' }): lamps for metal, whatever the size of the thing (its largest side, in scene units), looking from +z. A flat face needs something to reflect: that is the big soft panel behind the camera.
export function bench(scene, { size = 5, at = [0, 0, 0], wall = '#2c5561', key = 1, rim = 1 } = {}) {
  const k = size / 5, group = new THREE.Group(); group.position.set(...at); group.scale.setScalar(k); scene.add(group);
  const panel = (c, power, w, h, p, soft = .7, flat = false) => { const l = new THREE.RectAreaLight(c, power * key, w * k, h * k); l.position.set(...p.map((v, i) => at[i] + v * k)); l.lookAt(...(flat ? [l.position.x, l.position.y, l.position.z + 1] : at)); l.userData.soft = soft; scene.add(l); return l; };
  const lamps = [panel('#ffe9cf', 9, 9, 9, [-9, 9, 13]), panel('#bfe0ff', 5, 4, 14, [13, 1, 5]), panel('#ffffff', 3, 16, 5, [0, 15, 3]), panel('#ffb070', 5, 5, 8, [-11, -2, -1]), panel('#fff4e4', 1.7, 34, 26, [-6, 4, 27], 1), panel('#dcebff', .8, 16, 26, [16, -5, 26], 1)];
  // Behind, out of sight: the rim of a chromed part mirrors what is behind it, and without these it melts into the wall. They face forward, so that the wall stays dark.
  if (rim) lamps.push(panel('#e6f0fb', 3.2 * rim, 3, 16, [-4.2, 0, -4.2], .5, true), panel('#e6f0fb', 3.2 * rim, 3, 16, [4.2, 0, -4.2], .5, true), panel('#e6f0fb', 2.6 * rim, 9, 3, [0, 6.4, -4.2], .5, true));
  if (wall) { const m = new THREE.Mesh(new THREE.PlaneGeometry(120, 120), new THREE.MeshPhysicalMaterial({ color: wall, roughness: .8 })); m.position.z = -5; group.add(m); }
  scene.userData.sky = { top: '#7d8a99', middle: '#4a5560', bottom: '#23272c', power: .9 }; return lamps;
}
// Metals that read well side by side.
const metal = (color, roughness) => () => new THREE.MeshPhysicalMaterial({ color, roughness, metalness: 1 }), paint = color => new THREE.MeshPhysicalMaterial({ color, roughness: .4, clearcoat: .6, clearcoatRoughness: .2 });
export const METALS = { brass: metal('#e8b552', .3), steel: metal('#b9c2cc', .28), dark: metal('#8d99ab', .36), chrome: metal('#e4e9ed', .1), copper: metal('#f0572a', .24), gold: metal('#f3cb6a', .24), wire: metal('#c3cad1', .24), paint };

// const fly = drone([[0, eye, at], [3, eye, at], …], { size }): one take. Between two marks it starts and stops round, without a straight stretch. A mark may carry { f } (blur, 1 = normal, 0 = none).
export function drone(rows, { size = 5, fov = 30, shake = .5, blur = 1 } = {}) {
  const at = (t, j) => { let i = 0; while (i < rows.length - 2 && t > rows[i + 1][0]) i++; const [a, b] = [rows[i], rows[i + 1] ?? rows[i]], k = b[0] > a[0] ? travel((t - a[0]) / (b[0] - a[0]), { start: .5, stop: .5 }) : 0; return j === 3 ? mix(a[3]?.f ?? 1, b[3]?.f ?? 1, k) : a[j].map((v, n) => mix(v, b[j][n], k)); };
  return (cam, t) => { const eye = at(t, 1), to = at(t, 2); shoot(cam, { eye, at: to, unit: size * 1.6 }, hand(t, { amount: shake })); if (cam.fov !== fov) { cam.fov = fov; cam.updateProjectionMatrix(); } cam.userData.aperture = .011 * size * blur * at(t, 3); cam.userData.focus = Math.max(size * .1, Math.hypot(...eye.map((v, i) => v - to[i])) - size * .04); };
}
// slide(scene, [t0, t1], { from: x, to: x }) → t => share: the front quarter opens from left to right. The meshes need userData.cut = true ('own' for what turns).
export const slide = (scene, [t0, t1], { from, to, also = [0, 0, 1], away = [-1, 0, 0], ...o }) => t => { let k = clamp((t - t0) / (t1 - t0)); k = k * k * k * (k * (k * 6 - 15) + 10); const x = mix(from, to, k), n = new THREE.Vector3(...away).normalize(); scene.userData.cut = { at: n.multiplyScalar(-x).toArray(), away, also, ...o }; return k; };
