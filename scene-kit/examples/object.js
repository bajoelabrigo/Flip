// Realistic object close-up: a glazed cup on a wooden desk, macro lens. 6 s, vertical.
import * as THREE from 'three';
import { RoomEnvironment } from 'three/addons/environments/RoomEnvironment.js';
import { HDRLoader } from 'three/addons/loaders/HDRLoader.js';
import { makeRenderer, cinemaCamera, finish, makeCanvas, colorMap, dataMap, fbm, mix, smooth, captionGroups, caption } from 'flip/common.js';

export default async function ({ width: W, height: H, captions, data, asset }) {
  const gl = makeRenderer(W, H), cinema = cinemaCamera(gl, W, H), world = new THREE.Scene(), cam = new THREE.PerspectiveCamera(32, W / H, .05, 120); cam.userData.target = new THREE.Vector3(); world.background = new THREE.Color('#1b242c');
  // data.hdr: name of a studio .hdr passed in assets; without one, a plain room lights the scene.
  const pm = new THREE.PMREMGenerator(gl); if (data.hdr) { const t = await new HDRLoader().loadAsync(asset(data.hdr)); t.mapping = THREE.EquirectangularReflectionMapping; world.environment = pm.fromEquirectangular(t).texture; world.environmentIntensity = .8; } else { world.environment = pm.fromScene(new RoomEnvironment(), .03).texture; world.environmentIntensity = .4; }
  const wood = makeCanvas(1024, 1024, (g, w, h) => { const d = g.createImageData(w, h); for (let y = 0; y < h; y++) for (let x = 0; x < w; x++) { const n = fbm(x * .004, y * .03, 4), ring = .5 + .5 * Math.sin((n * 9 + y * .012) * 6.28), v = .62 + ring * .22 + fbm(x * .02, y * .4, 3) * .3; d.data.set([118 * v, 68 * v, 38 * v, 255], (y * w + x) * 4); } g.putImageData(d, 0, 0); });
  const put = (geo, m, x, y, z) => { const o = new THREE.Mesh(geo, m); o.position.set(x, y, z); o.castShadow = o.receiveShadow = true; world.add(o); return o; }, desk = put(new THREE.PlaneGeometry(40, 40), new THREE.MeshStandardMaterial({ map: colorMap(wood, [4, 4]), bumpMap: dataMap(wood, [4, 4]), bumpScale: .8, roughness: .45 }), 0, 0, 0); desk.rotation.x = -Math.PI / 2;
  const glaze = new THREE.MeshPhysicalMaterial({ color: data.color ?? '#0f5f63', roughness: .22, clearcoat: 1, clearcoatRoughness: .06, side: THREE.DoubleSide }), v = (...p) => new THREE.Vector2(...p);
  put(new THREE.LatheGeometry(new THREE.SplineCurve([v(.01, .06), v(.9, .05), v(1.12, .3), v(1.2, 1.2), v(1.22, 2.3), v(1.17, 2.36), v(1.1, 2.3), v(1.08, 1.2), v(.95, .3), v(.01, .22)]).getPoints(120), 96), glaze, 0, 0, 0); put(new THREE.TubeGeometry(new THREE.CatmullRomCurve3([[1.1, 1.95, 0], [1.75, 1.95, 0], [1.95, 1.3, 0], [1.6, .75, 0], [1.1, .7, 0]].map(p => new THREE.Vector3(...p))), 60, .15, 20), glaze, 0, 0, 0);
  const coffee = put(new THREE.CircleGeometry(1.09, 64), new THREE.MeshPhysicalMaterial({ color: '#1d0c05', roughness: .06, clearcoat: 1 }), 0, 2.02, 0); coffee.rotation.x = -Math.PI / 2;
  const key = new THREE.SpotLight('#fff0d6', 380, 60, .5, .8, 1.7); key.position.set(-6, 11, 5); key.castShadow = true; key.shadow.mapSize.set(2048, 2048); key.shadow.bias = -.0004; key.shadow.normalBias = .01; key.userData.size = .9; world.add(key, key.target);
  const canvas = makeCanvas(W, H), g = canvas.getContext('2d'), words = captionGroups(data.line1 ?? 'Look closely at this cup.', .3, 3.4);
  const far = W < H ? 1.5 : 1, place = t => { const k = smooth(t / 6), a = mix(-.5, .35, k); cam.position.set(Math.sin(a) * mix(9, 6.8, k) * far, mix(3.6, 4.4, k) * far, Math.cos(a) * mix(9, 6.8, k) * far); cam.userData.target.set(.3, 1.1, 0); cam.userData.aperture = .1; };
  // What happens and when, for the sounds. until: how long it lasts.
  const events = [{ t: 0, until: 6, what: 'quiet room' }];
  return { canvas, duration: 6, events, draw(t) { place(t); cinema(world, cam, t, place, { n: 20, lights: [key] }); finish(g, gl, W, H, t, { glow: .16, vignette: .36, grain: .05 }); if (captions) caption(g, W, H, words, t, { px: W * .068, y: .8, font: 'Montserrat', weight: 700, outline: 9, pop: false }); } };
}
