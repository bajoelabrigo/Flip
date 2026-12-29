// Ink character in a painted 3D room: a night watchman falls asleep. 6 s, vertical.
import * as THREE from 'three';
import { makeRenderer, cinemaCamera, finish, makeCanvas, colorMap, fbm, mix, ramp, smooth, timeline, captionGroups, caption } from 'flip/common.js';
import { inkPerson } from 'flip/ink.js';

export default async function ({ width: W, height: H, captions, data }) {
  const T = timeline([{ id: 'awake', start: 0 }, { id: 'asleep', start: 2.8 }], 6), gl = makeRenderer(W, H), cinema = cinemaCamera(gl, W, H), world = new THREE.Scene(), cam = new THREE.PerspectiveCamera(34, W / H, .1, 100); cam.userData.target = new THREE.Vector3(); gl.toneMappingExposure = 1.15; world.background = new THREE.Color('#0b1030');
  // Painted surfaces: flat colour with soft brush noise, never a plain material.
  const painted = (base, w = 512) => colorMap(makeCanvas(w, w, g => { const c = new THREE.Color(base).convertLinearToSRGB(), d = g.createImageData(w, w); for (let y = 0; y < w; y++) for (let x = 0; x < w; x++) { const v = .78 + fbm(x * .012, y * .05) * .45, o = (y * w + x) * 4; d.data.set([c.r * 255 * v, c.g * 255 * v, c.b * 255 * v, 255], o); } g.putImageData(d, 0, 0); }));
  const mat = (c, o = {}) => new THREE.MeshStandardMaterial({ map: painted(c), roughness: .85, ...o }), put = (geo, m, x, y, z) => { const o = new THREE.Mesh(geo, m); o.position.set(x, y, z); o.castShadow = o.receiveShadow = true; world.add(o); return o; };
  put(new THREE.BoxGeometry(12, .4, 9), mat('#8a4b2c'), 0, -.2, 0); put(new THREE.BoxGeometry(12, 8, .4), mat('#8f2f2f'), 0, 4, -3.4);
  put(new THREE.BoxGeometry(3, 2.6, .2), new THREE.MeshBasicMaterial({ color: '#25408f' }), -2, 4.4, -3.15); for (const [x, y, a, b] of [[-2, 3, 3.3, .2], [-2, 5.8, 3.3, .2], [-3.6, 4.4, .2, 3], [-.4, 4.4, .2, 3], [-2, 4.4, .1, 2.6]]) put(new THREE.BoxGeometry(a, b, .3), mat('#d8a257'), x, y, -3.05);
  put(new THREE.BoxGeometry(2.6, .2, 1.6), mat('#b8743c'), 2, 1.7, -1); for (const [x, z] of [[.9, -1.6], [3.1, -1.6], [.9, -.4], [3.1, -.4]]) put(new THREE.BoxGeometry(.18, 1.7, .18), mat('#9a5c30'), x, .85, z);
  const lamp = put(new THREE.SphereGeometry(.34, 32, 20), new THREE.MeshStandardMaterial({ color: '#ffce73', emissive: '#ffb347', emissiveIntensity: 2.4 }), 2, 2.4, -1); put(new THREE.CylinderGeometry(.16, .3, .35, 24), mat('#4b5574'), 2, 1.95, -1); lamp.castShadow = false;
  const glow = new THREE.PointLight('#ffb45c', 60, 20, 1.6); glow.position.set(2, 2.6, .2); glow.castShadow = true; glow.shadow.mapSize.set(1024, 1024); glow.shadow.bias = -.002; glow.userData.size = .25; const moon = new THREE.DirectionalLight('#7f9cff', .9); moon.position.set(-5, 7, 7); world.add(glow, moon, new THREE.HemisphereLight('#6f7cc8', '#5a2d1c', .9));
  const man = inkPerson({ shirt: '#3b7f63', hat: 'rain', height: 3.3 }); man.position.set(-.5, 0, 1); world.add(man);
  const canvas = makeCanvas(W, H), g = canvas.getContext('2d'), lines = { awake: captionGroups(data.line1 ?? 'One rule: never fall asleep.', .2, 2.5), asleep: captionGroups(data.line2 ?? 'Ten minutes later...', 3, 4.8) };
  function place(t) {
    const { id, s, k } = T.at(t), blink = t % 2.3 < .12;
    if (id === 'awake') man.userData.pose({ eyes: blink ? 'asleep' : 'firm', mouth: 'flat', handR: [700, 700 - Math.sin(s * 9) * 24], elbowR: 40, look: .3 }); else man.userData.pose({ eyes: 'asleep', mouth: 'small', snore: s, tilt: .16 + Math.sin(s * 2) * .04, bounce: Math.sin(s * 2) * 6 });
    const on = id === 'awake' ? 1 : 1 - ramp(k, .35, .6) * .8; glow.intensity = 60 * on; lamp.material.emissiveIntensity = 2.4 * on; man.userData.light(mix(.75, 1.5, on), new THREE.Color('#aab6ff').lerp(new THREE.Color('#fff'), on));
    cam.position.set(mix(.9, .3, smooth(k)), 2.6, mix(10.6, 9.4, smooth(k))); cam.userData.target.set(.3, 2.35, 0); cam.userData.aperture = .07; cam.userData.focus = cam.position.z - 1;
  }
  // What happens and when, for the sounds. until: how long it lasts.
  const events = [{ t: 0, until: 6, what: 'sea at night' }, { t: 2.9, until: 6, what: 'snoring' }, { t: 2.8 + 3.2 * .35, until: 2.8 + 3.2 * .6, what: 'lamp goes down' }];
  return { canvas, duration: T.duration, events, draw(t) { const q = T.at(t); place(t); cinema(world, cam, t, tt => place(Math.min(Math.max(tt, q.from), q.to)), { n: 12, lights: [glow] }); finish(g, gl, W, H, t, { glow: .3, vignette: .45, grain: .05 }); if (captions) caption(g, W, H, lines[q.id], t, { px: W * .085, y: .8, active: '#ffe04a' }); } };
}
