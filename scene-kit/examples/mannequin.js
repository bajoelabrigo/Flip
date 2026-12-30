// Documentary re-enactment with mannequins: a visitor walks up to an empty frame. 6 s, 2.35:1 or wide.
import * as THREE from 'three';
import { RoomEnvironment } from 'three/addons/environments/RoomEnvironment.js';
import { makeRenderer, cinemaCamera, finish, makeCanvas, colorMap, random, mix, ramp, smooth, timeline } from 'flip/common.js';
import { mannequin, walk, stand, reach } from 'flip/mannequin.js';

export default async function ({ width: W, height: H, captions, data }) {
  const T = timeline([{ id: 'walk', start: 0 }, { id: 'touch', start: 3.2 }], 6), gl = makeRenderer(W, H), cinema = cinemaCamera(gl, W, H), world = new THREE.Scene(), cam = new THREE.PerspectiveCamera(30, W / H, .05, 80), rnd = random(5); cam.userData.target = new THREE.Vector3(); world.background = new THREE.Color('#050406');
  world.environment = new THREE.PMREMGenerator(gl).fromScene(new RoomEnvironment(), .04).texture; world.environmentIntensity = .16;
  const M = (color, roughness = .6, o = {}) => new THREE.MeshStandardMaterial({ color, roughness, ...o }), put = (geo, m, x, y, z) => { const o = new THREE.Mesh(geo, m); o.position.set(x, y, z); o.castShadow = o.receiveShadow = true; world.add(o); return o; };
  const plaster = colorMap(makeCanvas(1024, 512, (g, w, h) => { g.fillStyle = '#35524d'; g.fillRect(0, 0, w, h); for (let i = 0; i < 5000; i++) { g.globalAlpha = .05; g.fillStyle = rnd() > .5 ? '#000' : '#fff'; g.beginPath(); g.ellipse(rnd() * w, rnd() * h, rnd() * 30, rnd() * 9, rnd() * 3, 0, 7); g.fill(); } }));
  put(new THREE.PlaneGeometry(24, 7), M('#fff', .9, { map: plaster }), 0, 3.5, 0); put(new THREE.BoxGeometry(24, .9, .12), M('#24150f', .4), 0, .45, .06); const floor = put(new THREE.PlaneGeometry(24, 14), M('#33211a', .28), 0, 0, 7); floor.rotation.x = -Math.PI / 2;
  const gold = M('#b98330', .36, { metalness: .85 }); for (const [x, y, a, b] of [[0, 2.62, 1.3, .13], [0, 1.38, 1.3, .13], [-.59, 2, .13, 1.2], [.59, 2, .13, 1.2]]) put(new THREE.BoxGeometry(a, b, .12), gold, x, y, .07);
  const man = mannequin({ coat: '#8d2f2b', trousers: '#22242c' }); world.add(man);
  const key = new THREE.SpotLight('#ffc98a', 110, 16, .34, .75, 1.6); key.position.set(-.5, 5.6, 3.2); key.target.position.set(0, 1.8, 0); key.castShadow = true; key.shadow.mapSize.set(2048, 2048); key.shadow.bias = -.0004; key.shadow.normalBias = .01; key.userData.size = .22; const cold = new THREE.SpotLight('#7fa2ff', 90, 30, .5, .8, 1.6); cold.position.set(-8, 5, 8); cold.target.position.set(0, 1, 1); world.add(key, key.target, cold, cold.target, new THREE.HemisphereLight('#8092c8', '#2b130e', .22));
  function place(t) {
    const { id, s, k } = T.at(t);
    if (id === 'walk') { man.rotation.y = Math.PI - .3; man.position.set(mix(1.9, .45, k), 0, mix(5.4, 1.2, k)); walk(man, s * 5.6); cam.position.set(mix(3.2, 2.1, smooth(k)), 1.35, mix(8.4, 5.2, smooth(k))); cam.userData.target.set(.5, 1.5, 0); cam.userData.focus = cam.position.z - man.position.z + .3; cam.userData.aperture = .03; }
    else { man.position.set(-.1, 0, .72); man.rotation.y = Math.PI; stand(man, t); const a = ramp(k, .1, .5); reach(man, 'L', mix(.32, .5, a), mix(1.1, 1.62, a), mix(.55, .19, a)); man.userData.head.rotation.x = -.12; cam.position.set(mix(1.8, 1.45, smooth(k)), 1.7, mix(2.5, 2.1, smooth(k))); cam.userData.target.set(.1, 1.75, .3); cam.userData.focus = undefined; cam.userData.aperture = .022; }
  }
  const canvas = makeCanvas(W, H), g = canvas.getContext('2d');
  // What happens and when, for the sounds. until: how long it lasts.
  const events = [...Array.from({ length: Math.floor(T.at(0).to / (Math.PI / 5.6)) }, (_, i) => ({ t: (i + .5) * Math.PI / 5.6, what: 'step on a wooden floor' })), { t: 0, until: T.duration, what: 'empty museum' }, { t: T.at(T.duration - .01).from + .5 * T.at(T.duration - .01).length, what: 'hand touches the frame' }];
  return { canvas, duration: T.duration, events, draw(t) { const q = T.at(t); place(t); cinema(world, cam, t, tt => place(Math.min(Math.max(tt, q.from), q.to)), { n: 16, lights: [key] }); finish(g, gl, W, H, t, { glow: .32, vignette: .5, grain: .1 }); if (captions && t > .5 && t < 3.2) { const tall = H > W, u = Math.min(H / 816, W / 640), foot = tall ? H * .84 : H; g.globalAlpha = smooth((t - .5) / .15) * smooth((3.2 - t) / .15); g.fillStyle = '#e23b35'; g.fillRect(110 * u, foot - 182 * u, 7 * u, 96 * u); g.fillStyle = '#fff'; g.textAlign = 'left'; g.textBaseline = 'middle'; g.font = `700 ${50 * u}px Montserrat`; g.fillText(data.place ?? 'The museum', 138 * u, foot - 154 * u); g.fillStyle = '#ff9d8e'; g.font = `600 ${28 * u}px Inter`; g.fillText(data.date ?? 'The next morning', 138 * u, foot - 104 * u); g.globalAlpha = 1; } } };
}
