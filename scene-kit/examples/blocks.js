// Toy blocks: two friends argue about which drink is best. 6 s, vertical.
import * as THREE from 'three';
import { makeRenderer, smooth, ramp, spring, timeline, captionGroups, caption, makeCanvas, random } from 'flip/common.js';
import { person, dog, tree, cloud, stand, box, mat } from 'flip/blocks.js';

export default async function ({ width: W, height: H, captions, data }) {
  const T = timeline([{ id: 'stand', start: 0 }, { id: 'dog', start: 3 }], 6), gl = makeRenderer(W, H), world = new THREE.Scene(), cam = new THREE.PerspectiveCamera(38, W / H, .1, 300);
  world.background = new THREE.Color('#8fd0ff'); world.fog = new THREE.Fog('#a9dcff', 45, 120); gl.toneMappingExposure = 1.05;
  const sun = new THREE.DirectionalLight('#fff1d2', 3.4); sun.position.set(-9, 16, 12); sun.castShadow = true; sun.shadow.mapSize.set(2048, 2048); sun.shadow.bias = -.0006; Object.assign(sun.shadow.camera, { left: -16, right: 16, top: 16, bottom: -10 }); world.add(sun, new THREE.HemisphereLight('#cfeaff', '#7fae5c', 1.5));
  const ground = box(160, 1, 160, mat('#79c257'), .1); ground.position.y = -.5; world.add(ground);
  const r = random(4); for (let i = 0; i < 9; i++) { const t = tree(.9 + r() * .7); t.position.set(-22 + i * 5.5, 0, -14 - r() * 9); world.add(t); const c = cloud(r); c.position.set(-34 + i * 9, 17 + r() * 8, -45); world.add(c); }
  const shop = stand('#d8433b', data.label ?? 'TEA'); shop.position.set(0, 0, -1); world.add(shop);
  const ana = person({ shirt: '#d8433b', hair: '#3a221a', hairStyle: 'long', mood: 'shout' }), leo = person({ shirt: '#2f6fd6', hairStyle: 'spiky', mood: 'smile' }), rex = dog('#d8433b');
  ana.position.set(-2.9, 0, 1.6); leo.position.set(2.9, 0, 1.6); rex.position.set(0, 0, 4); world.add(ana, leo, rex);
  const far = W < H ? 1.4 : 1; // a tall picture is narrow: step back so nobody is cut
  const canvas = makeCanvas(W, H), g = canvas.getContext('2d');
  const lines = { stand: captionGroups(data.line1 ?? 'Tea is the best!', .2, 2.6), dog: captionGroups(data.line2 ?? 'Even the dog agrees!', 3.1, 5.6) };
  // What happens and when, for the sounds. until: how long it lasts.
  const events = [{ t: .1, what: 'arm goes up' }, { t: .2, until: 2.6, what: 'argument' }, { t: 3, what: 'cut to the dog' }, { t: 3.1, what: 'dog barks' }, ...[1, 2, 3, 4, 5, 6].map(i => ({ t: 3 + i * Math.PI / 7, what: 'jump lands' })), { t: 0, until: 6, what: 'birds in a park' }];
  return { canvas, duration: T.duration, events, draw(t) {
    const { id, s, k } = T.at(t), talk = Math.sin(t * 17) * .06, up = spring(s * 1.6);
    ana.userData.armR.rotation.set(-2.7 * up, 0, -.15 + talk); ana.userData.head.rotation.set(talk * .7, .35, 0); ana.rotation.y = .35; leo.rotation.y = -.35; leo.userData.head.rotation.y = -.3;
    if (id === 'dog') { leo.userData.mood('happy'); leo.userData.armL.rotation.x = leo.userData.armR.rotation.x = -2.9 * up; leo.position.y = Math.abs(Math.sin(s * 7)) * .5; } else { leo.userData.mood('smile'); leo.userData.armL.rotation.x = leo.userData.armR.rotation.x = 0; leo.position.y = 0; }
    rex.userData.jaw.rotation.x = Math.max(0, Math.sin(t * 13)) * .5; rex.userData.tail.rotation.z = Math.sin(t * 16) * .5;
    if (id === 'stand') { cam.position.set(1.5 - k * 1.2, 4.6, (19 - smooth(k) * 2) * far); cam.lookAt(0, 3.1, 0); } else { cam.position.set(3 - k * 3, 3.2, (15.5 - smooth(k) * 1.5) * far); cam.lookAt(0, 2.5, 1.5); }
    gl.render(world, cam); g.drawImage(gl.domElement, 0, 0);
    if (captions) caption(g, W, H, lines[id], t, { px: W * .085, active: '#ffe04a', y: .8 });
  } };
}
