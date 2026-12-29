// Technical cutaway: the drawing of a canal lock turns solid, opens, and the water lifts a boat. 6 s, vertical.
import * as THREE from 'three';
import { RoomEnvironment } from 'three/addons/environments/RoomEnvironment.js';
import { RoundedBoxGeometry } from 'three/addons/geometries/RoundedBoxGeometry.js';
import { makeRenderer, cinemaCamera, finish, makeCanvas, random, mix, smooth, ramp } from 'flip/common.js';
import { cutaway } from 'flip/cutaway.js';

export default async function ({ width: W, height: H, captions, data }) {
  const gl = makeRenderer(W, H), cinema = cinemaCamera(gl, W, H), world = new THREE.Scene(), cam = new THREE.PerspectiveCamera(24, W / H, .5, 140); cam.userData.target = new THREE.Vector3(); gl.localClippingEnabled = true;
  world.background = new THREE.Color('#0d3a70'); world.fog = new THREE.Fog('#0d3a70', 42, 92); world.environment = new THREE.PMREMGenerator(gl).fromScene(new RoomEnvironment(), .03).texture; world.environmentIntensity = .5;
  const drawing = cutaway({ stretch: .74 }), { rig, model, solid, slice, material: M, masonry, part, box, pool, wave } = drawing, { concrete, earth, grass, timber, iron, paint: whitep, red } = drawing.materials; world.add(drawing.group);
  const texts = data.texts ?? ['How does a boat', 'climb a stair of water?', 'No pumps:', 'the water runs down and lifts it'];

  // Low reach on the left (x < -4), chamber in the middle, high reach on the right (x > 4). Water: low 0, high 2.
  const LOW = 0, HIGH = 2, rough = masonry([1, 1]);
  for (const s of [-1, 1]) { box(9.6, 4.4, .7, rough, 0, .75, s * 1.95); box(10, .22, 1.0, concrete, 0, 3.06, s * 1.98); box(6, 2.6, .7, rough, -7.8, -.15, s * 1.95); box(6, .2, .95, concrete, -7.8, 1.25, s * 1.98); box(6, 4.4, .7, rough, 7.8, .75, s * 1.95); box(6, .22, 1.0, concrete, 7.8, 3.06, s * 1.98); box(9.7, 4.2, 1.6, earth, 0, .64, s * 3.15); box(9.7, .2, 1.65, grass, 0, 2.84, s * 3.15); box(6, 2.4, 1.6, earth, -7.85, -.26, s * 3.15); box(6, .2, 1.65, grass, -7.85, 1.04, s * 3.15); box(6, 4.2, 1.6, earth, 7.85, .64, s * 3.15); box(6, .2, 1.65, grass, 7.85, 2.84, s * 3.15); }
  box(9.6, .55, 3.2, concrete, 0, -1.72, 0); box(6, .55, 3.2, concrete, -7.8, -1.72, 0); box(6, 2.3, 3.2, concrete, 7.8, -.85, 0); 
  // The culvert: water goes in under the high gate and comes up through the floor of the chamber.
  const pipe = new THREE.Shape(); pipe.absarc(0, 0, .3, 0, Math.PI * 2); const hole = new THREE.Path(); hole.absarc(0, 0, .22, 0, Math.PI * 2, true); pipe.holes.push(hole); const pg = new THREE.ExtrudeGeometry(pipe, { depth: 9.4, bevelEnabled: false, curveSegments: 22 }); pg.rotateY(Math.PI / 2); part(pg, iron, -3.4, -1.7, 0);
  const valve = new THREE.Group(); model.add(valve); valve.position.set(4.9, 0, 0); part(new THREE.BoxGeometry(.12, .62, .62), red, 0, -1.7, 0, { parent: valve }); part(new THREE.CylinderGeometry(.045, .045, 5, 12), iron, 0, 1.0, 0, { parent: valve }); part(new THREE.TorusGeometry(.32, .05, 10, 28), red, 0, 3.55, 0, { parent: valve }).rotation.x = Math.PI / 2;
  // Mitre gates: two leaves each, closed in a wide V that points at the higher water, with their balance beams.
  const leaf = (x, h, side, y0 = -1.44) => { const p = new THREE.Group(), len = 1.72; p.position.set(x, 0, side * 1.6); model.add(p); part(new THREE.BoxGeometry(.16, h, len), timber, 0, y0 + h / 2, -side * len / 2, { parent: p }); for (let i = 0; i < 4; i++) part(new THREE.BoxGeometry(.24, .13, len), i % 2 ? timber : iron, 0, y0 + .3 + i * (h - .5) / 3, -side * len / 2, { parent: p }); part(new THREE.BoxGeometry(.24, .24, 3.5), whitep, 0, y0 + h + .22, side * .6, { parent: p }); p.userData = { side }; return p; };
  const lowGate = [leaf(-4.55, 4.5, 1), leaf(-4.55, 4.5, -1)], highGate = [leaf(5.2, 2.76, 1, .3), leaf(5.2, 2.76, -1, .3)];
  // Water: three bodies with a bright skin; the front face shows depth.
  const pools = [pool(-10.8, -4.65, -1.45), pool(-4.45, 4.8, -1.45), pool(5.45, 10.8, .3), pool(4.8, 5.45, .3)];
  const jets = [-2.8, -1.4, 0, 1.4, 2.8], rb = random(31), bubbles = Array.from({ length: 170 }, () => ({ j: Math.floor(rb() * 5), a: rb(), b: rb(), s: .025 + rb() * .055, v: .5 + rb() * .6 })), bm = new THREE.InstancedMesh(new THREE.SphereGeometry(1, 10, 8), new THREE.MeshStandardMaterial({ color: '#ffffff', transparent: true, opacity: .75, roughness: .2, emissive: '#bfe9ff', emissiveIntensity: .5 }), 170); bm.frustumCulled = false; bm.renderOrder = 4; rig.add(bm);
  for (const x of jets) part(new THREE.CylinderGeometry(.13, .13, .34, 18), iron, x, -1.5, 0);
  // Arrows of flow that run inside the culvert.
  const arrows = Array.from({ length: 7 }, () => { const s = new THREE.Shape(); s.moveTo(-.26, 0); s.lineTo(.04, .17); s.lineTo(.04, .065); s.lineTo(.3, .065); s.lineTo(.3, -.065); s.lineTo(.04, -.065); s.lineTo(.04, -.17); s.closePath(); const m = new THREE.Mesh(new THREE.ShapeGeometry(s), new THREE.MeshBasicMaterial({ color: '#7ff0ff', transparent: true, side: THREE.DoubleSide, depthTest: false, toneMapped: false })); m.renderOrder = 8; rig.add(m); return m; });

  // A small barge with a cabin.
  const boat = new THREE.Group(); boat.scale.set(1.24, 1, 1); model.add(boat); { const pos = [], idx = [], R = 40, K = 14; for (let i = 0; i <= R; i++) { const u = i / R * 2 - 1, f = Math.pow(1 - Math.pow(Math.abs(u), u > 0 ? 3.4 : 7), .5), rim = .42 + Math.pow(Math.max(0, u), 3) * .28; for (let j = 0; j <= K; j++) { const a = (j / K - .5) * Math.PI, c = Math.cos(a); pos.push(u * 2.35, mix(rim, -.42, Math.pow(c, .32) * (.35 + .65 * f)), Math.sin(a) * .78 * Math.max(.02, f)); if (i < R && j < K) { const n = i * (K + 1) + j; idx.push(n, n + 1, n + K + 1, n + 1, n + K + 2, n + K + 1); } } } const g = new THREE.BufferGeometry(); g.setAttribute('position', new THREE.Float32BufferAttribute(pos, 3)); g.setIndex(idx); g.computeVertexNormals(); const free = { clippingPlanes: [solid] }; part(g, M('#c23a2c', { roughness: .35, ...free }), 0, 0, 0, { parent: boat, lines: false }); const deck = new THREE.Shape(); deck.moveTo(-2.25, -.7); deck.lineTo(1.2, -.74); deck.quadraticCurveTo(2.05, -.5, 2.3, 0); deck.quadraticCurveTo(2.05, .5, 1.2, .74); deck.lineTo(-2.25, .7); deck.closePath(); const dg = new THREE.ShapeGeometry(deck, 20); dg.rotateX(-Math.PI / 2); part(dg, M('#d9b27c', free), 0, .33, 0, { parent: boat }); part(new RoundedBoxGeometry(1.5, .72, 1.0, 4, .08), M('#fbf6ea', { roughness: .4, ...free }), -1.0, .7, 0, { parent: boat }); part(new RoundedBoxGeometry(1.72, .1, 1.18, 3, .04), M('#20558a', { roughness: .4, ...free }), -1.0, 1.1, 0, { parent: boat }); for (const s of [-1, 1]) for (let i = 0; i < 3; i++) part(new THREE.BoxGeometry(.3, .28, .02), M('#0f2233', { roughness: .1, metalness: .4, ...free }), -1.48 + i * .47, .78, s * .505, { parent: boat, lines: false }); part(new THREE.CylinderGeometry(.09, .11, .46, 16), M('#e8a23a', free), -1.45, 1.35, 0, { parent: boat }); for (const [x, c] of [[.35, '#e0a93c'], [.95, '#3f8f7a']]) part(new RoundedBoxGeometry(.5, .42, .8, 3, .04), M(c, free), x, .56, 0, { parent: boat }); }
  drawing.ready();
  const m4 = new THREE.Matrix4(), vs = new THREE.Vector3(), qa = new THREE.Quaternion(), v3 = new THREE.Vector3();

  const key = new THREE.DirectionalLight('#fff1d8', 3.1); key.position.set(-7, 13, 11); key.castShadow = true; key.shadow.mapSize.set(3072, 3072); Object.assign(key.shadow.camera, { left: -13, right: 13, top: 13, bottom: -13, near: 1, far: 45 }); key.shadow.bias = -.0005; key.shadow.normalBias = .03; key.userData.size = .5; world.add(key, key.target, new THREE.HemisphereLight('#d5e8ff', '#36506f', .9));
  const level = t => mix(LOW, HIGH, ramp(t, 2.75, 5.0));
  function place(t) {
    const wipe = ramp(t, .95, 2.05), open = ramp(t, 1.9, 2.75), y = level(t), flow = ramp(t, 2.6, 2.9) * (1 - ramp(t, 4.7, 5.1)), out = ramp(t, 4.95, 5.7);
    solid.constant = mix(-11.5, 11.5, wipe); slice.constant = mix(5, .02, open);
    for (const p of lowGate) p.rotation.y = p.userData.side * -.3; for (const p of highGate) p.rotation.y = p.userData.side * mix(-.3, -1.5, out); valve.position.y = .62 * ramp(t, 2.45, 2.85) * (1 - ramp(t, 4.8, 5.2)); valve.children[2].rotation.z = t > 2.4 ? ramp(t, 2.4, 2.9) * 5 : 0;
    boat.position.set(-.2 + ramp(t, 5.15, 7.6) * 3.2, y + .1 + Math.sin(t * 2.3) * .025, 0); boat.rotation.set(Math.sin(t * 1.9) * .012, 0, Math.sin(t * 2.6) * .012 * (1 + flow));
    const calm = .018; wave(pools[0], LOW, t, calm); wave(pools[1], y, t, calm + .03 * flow); wave(pools[2], HIGH, t + 2, calm); wave(pools[3], Math.max(.31, y), t, calm + .03 * flow); const wet = ramp(t, 1.5, 2.3); pools.forEach((p, i) => { p.visible = wet > .01 && (i < 3 || y > .31); p.material.opacity = .7 * wet; });
    drawing.trace(t / 1.05, wipe, 1 - ramp(t, 2.2, 3.0) * .8);
    bubbles.forEach((b, i) => { const q = (t * b.v * .8 + b.a) % 1, top = y + 1.3, s = flow * b.s * smooth(q * 6) * smooth((1 - q) * 5); m4.compose(vs.set(jets[b.j] + Math.sin(q * 8 + b.b * 6) * .16 * (1 + q), -1.3 + q * top, -.1 - b.b * .9), qa, new THREE.Vector3(s * 1.35, s, s)); bm.setMatrixAt(i, m4); }); bm.instanceMatrix.needsUpdate = true;
    arrows.forEach((a, i) => { const q = (t * .42 + i / 7) % 1; a.position.set(mix(5.8, -3.0, q), -1.7, .05); a.material.opacity = flow * smooth(q * 6) * smooth((1 - q) * 6); });
    const k = smooth(t / 6.2), a = mix(-.62, -.16, k), d = mix(38, 29.5, k); cam.position.set(Math.sin(a) * d + .6, mix(17, 8.2, k), Math.cos(a) * d); cam.userData.target.set(mix(0, .45, k), mix(1.3, 1.45, k), 0); cam.userData.aperture = .05;
  }
  const canvas = makeCanvas(W, H), g = canvas.getContext('2d'), P = (x, y, z) => { const v = v3.set(x, y, z).project(cam); return [(v.x + 1) / 2 * W, (1 - v.y) / 2 * H]; };
  const words = (txt, y, px, a) => { if (a <= .01) return; g.save(); g.globalAlpha = a; g.font = `700 ${px}px Montserrat`; g.textAlign = 'center'; g.fillStyle = '#fff'; g.shadowColor = 'rgba(2,14,32,.8)'; g.shadowBlur = 18; g.fillText(txt, W / 2, y); g.restore(); };
  // What happens and when, for the sounds. until: how long it lasts.
  const events = [{ t: .2, until: 2, what: 'pencil draws' }, { t: 1.9, until: 2.75, what: 'wall slides open' }, { t: 2.45, what: 'valve turns' }, { t: 2.6, until: 5, what: 'water rushes in' }, { t: 4.95, until: 5.7, what: 'gates open' }, { t: 5.15, until: 6, what: 'boat moves out' }];
  return { canvas, duration: 6, events, draw(t) {
    place(t); cam.lookAt(cam.userData.target); cam.updateMatrixWorld(); const y = level(t), dim = ramp(t, 2.6, 3.0), a0 = P(2.75, LOW, .1), a1 = P(2.75, Math.max(LOW + .001, y), .1);
    cinema(world, cam, t, place, { n: 14, shutter: .3 / 30, lights: [key] }); finish(g, gl, W, H, t, { glow: .14, vignette: .42, grain: .03 });
    if (!captions) return;
    words(texts[0], H * .15, W * .064, ramp(t, .2, .6) * (1 - ramp(t, 2.1, 2.4))); words(texts[1], H * .188, W * .064, ramp(t, .4, .8) * (1 - ramp(t, 2.1, 2.4))); words(texts[2], H * .15, W * .07, ramp(t, 2.6, 2.95)); words(texts[3], H * .19, W * .05, ramp(t, 3.1, 3.5));
    // A dimension line that measures the climb.
    g.save(); g.globalAlpha = dim; g.strokeStyle = g.fillStyle = '#ffd65a'; g.lineWidth = W * .0045; g.beginPath(); g.moveTo(...a0); g.lineTo(...a1); for (const p of [a0, a1]) { g.moveTo(p[0] - W * .018, p[1]); g.lineTo(p[0] + W * .018, p[1]); } g.stroke(); g.font = `700 ${W * .036}px Montserrat`; g.textAlign = 'right'; g.textBaseline = 'middle'; g.shadowColor = 'rgba(2,14,32,.9)'; g.shadowBlur = 10; g.fillText(`+${(y * 2).toFixed(1).replace('.', data.decimal ?? '.')} m`, a0[0] - W * .028, (a0[1] + a1[1]) / 2); g.restore();
  } };
}
