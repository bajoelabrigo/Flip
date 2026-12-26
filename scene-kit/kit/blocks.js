// Toy-block world: people, dogs, trees, market stands, clouds and a billboard.
// Everything rests on y = 0 and faces +z.
import * as THREE from 'three';
import { RoundedBoxGeometry } from 'three/addons/geometries/RoundedBoxGeometry.js';
import { random, makeCanvas, colorMap } from 'flip/common.js';

// Cloth weave: a soft bump so clothes do not look like plastic.
const weave = new THREE.CanvasTexture(makeCanvas(128, 128, (g, w, h) => {
  const r = random(7); g.fillStyle = '#808080'; g.fillRect(0, 0, w, h);
  for (let y = 0; y < h; y += 4) for (let x = 0; x < w; x += 4) { const v = 105 + ((x / 4 + y / 4) % 2) * 45 + r() * 25; g.fillStyle = `rgb(${v},${v},${v})`; g.fillRect(x, y, 4, 3); }
}));
weave.wrapS = weave.wrapT = THREE.RepeatWrapping; weave.repeat.set(3, 3);

const mats = new Map();
export function mat(color, cloth = false) {
  const k = color + cloth;
  if (!mats.has(k)) mats.set(k, new THREE.MeshStandardMaterial({ color, roughness: cloth ? .92 : .62, ...(cloth ? { bumpMap: weave, bumpScale: 1.6 } : {}) }));
  return mats.get(k);
}
const geos = new Map();
export function box(w, h, d, m, r = .1) {
  const k = [w, h, d, r].join();
  if (!geos.has(k)) geos.set(k, new RoundedBoxGeometry(w, h, d, 4, Math.min(r, w / 2.01, h / 2.01, d / 2.01)));
  const o = new THREE.Mesh(geos.get(k), m); o.castShadow = o.receiveShadow = true; return o;
}
const put = (o, x, y, z, parent) => { o.position.set(x, y, z); parent.add(o); return o; };

const faces = new Map();
export function face(kind) {
  if (faces.has(kind)) return faces.get(kind);
  const c = makeCanvas(512, 512, g => {
    g.lineCap = 'round'; g.lineJoin = 'round';
    const eye = x => { g.fillStyle = '#17131a'; g.beginPath(); g.ellipse(x, 225, 27, 40, 0, 0, 7); g.fill(); g.fillStyle = '#fff'; g.beginPath(); g.arc(x + 9, 208, 10, 0, 7); g.fill(); };
    if (kind === 'closed') { g.strokeStyle = '#17131a'; g.lineWidth = 13; for (const x of [150, 362]) { g.beginPath(); g.arc(x, 245, 32, Math.PI * 1.1, Math.PI * 1.9); g.stroke(); } }
    else { eye(150); eye(362); }
    g.strokeStyle = '#2a1a16'; g.lineWidth = 17;
    const brow = (a, b, c, d) => { g.beginPath(); g.moveTo(a, b); g.lineTo(c, d); g.stroke(); };
    if (kind === 'shout' || kind === 'angry') { brow(95, 132, 195, 168); brow(417, 132, 317, 168); }
    else { brow(108, 148, 188, 136); brow(324, 136, 404, 148); }
    const mouth = (y, w, h) => {
      g.save(); g.beginPath(); g.moveTo(256 - w, y); g.lineTo(256 + w, y); g.quadraticCurveTo(256 + w * .8, y + h, 256, y + h); g.quadraticCurveTo(256 - w * .8, y + h, 256 - w, y); g.closePath();
      g.fillStyle = '#6d1020'; g.fill(); g.clip(); g.fillStyle = '#fff'; g.fillRect(0, y, 512, h * .27); g.fillStyle = '#e4606c'; g.beginPath(); g.ellipse(256, y + h, w * .6, h * .4, 0, 0, 7); g.fill(); g.restore();
      g.strokeStyle = '#2b0a10'; g.lineWidth = 9; g.stroke();
    };
    if (kind === 'shout') mouth(318, 82, 125); else if (kind === 'angry') mouth(345, 62, 40); else if (kind === 'happy' || kind === 'closed') mouth(335, 72, 78);
    else { g.lineWidth = 13; g.beginPath(); g.arc(256, 325, 50, .35, Math.PI - .35); g.stroke(); }
  });
  const m = new THREE.MeshStandardMaterial({ map: colorMap(c), transparent: true, roughness: .7, polygonOffset: true, polygonOffsetFactor: -2 });
  faces.set(kind, m); return m;
}

// person({ shirt, trousers, skin, hair, hairStyle: short|long|spiky|cap, mood: happy|smile|shout|angry|closed })
// userData: legL legR armL armR head body (rotate them; arms hang down, rotation.x = -3 lifts), mood(kind)
export function person({ shirt, trousers = '#23262f', skin = '#efc8a0', hair = '#241a18', hairStyle = 'short', zip = '#f3efe6', mood = 'happy', height = 1 }) {
  const g = new THREE.Group(), r = {};
  const body = put(new THREE.Group(), 0, 2, 0, g);
  put(box(2, 2, 1.05, mat(shirt, true), .13), 0, 1, 0, body);
  put(box(.3, 1.9, .06, mat(zip), .02), 0, 1, .53, body);
  put(box(1.5, .3, 1.1, mat(shirt, true), .12), 0, 2.02, -.05, body);
  for (const [n, s] of [['legL', -1], ['legR', 1]]) { const p = r[n] = put(new THREE.Group(), s * .5, 2, 0, g); put(box(.97, 2, 1, mat(trousers, true), .1), 0, -1, 0, p); put(box(1, .36, 1.12, mat('#f4f4f4'), .1), 0, -1.83, .06, p); }
  for (const [n, s] of [['armL', -1], ['armR', 1]]) { const p = r[n] = put(new THREE.Group(), s * 1.5, 1.75, 0, body); put(box(.95, 1.7, 1, mat(shirt, true), .13), 0, -.6, 0, p); put(box(.86, .45, .9, mat(skin), .14), 0, -1.55, 0, p); }
  const headGroup = r.head = put(new THREE.Group(), 0, 2.05, 0, body);
  put(box(.7, .3, .7, mat(skin), .08), 0, .08, 0, headGroup);
  put(box(1.55, 1.45, 1.4, mat(skin), .17), 0, .92, 0, headGroup);
  const f = r.face = put(new THREE.Mesh(new THREE.PlaneGeometry(1.3, 1.3), face(mood)), 0, .9, .712, headGroup);
  const mp = mat(hair);
  put(box(1.72, .42, 1.6, mp, .14), 0, 1.68, -.04, headGroup); put(box(1.72, 1.1, .4, mp, .14), 0, 1.15, -.68, headGroup);
  put(box(1.25, .26, .28, mp, .1), -.12, 1.52, .72, headGroup);
  if (hairStyle === 'long') { put(box(.26, 1.75, 1.05, mp, .1), -.84, .85, -.2, headGroup); put(box(.26, 1.75, 1.05, mp, .1), .84, .85, -.2, headGroup); put(box(1.72, 1.9, .4, mp, .14), 0, .65, -.7, headGroup); }
  if (hairStyle === 'spiky') for (let i = 0; i < 5; i++) { const p = put(box(.32, .5, .4, mp, .08), -.6 + i * .3, 1.98, .1 - (i % 2) * .35, headGroup); p.rotation.z = (2 - i) * .18; }
  if (hairStyle === 'cap') { put(box(1.78, .5, 1.66, mat(shirt), .16), 0, 1.76, 0, headGroup); put(box(1.4, .14, .7, mat(shirt), .06), 0, 1.6, 1, headGroup); }
  g.scale.setScalar(height);
  g.userData = { ...r, body, mood: t => { f.material = face(t); } };
  return g;
}

// dog(vest, fur) — userData: legs[4], head, jaw (rotation.x opens it), tail
export function dog(vest, fur = '#c98a4b') {
  const g = new THREE.Group(), m = mat(fur);
  put(box(1.1, 1, 2.1, m, .16), 0, 1.35, 0, g); put(box(1.2, 1.08, 1.1, mat(vest, true), .14), 0, 1.37, .05, g);
  const legs = [[-.35, .75], [.35, .75], [-.35, -.75], [.35, -.75]].map(([x, z]) => { const p = put(new THREE.Group(), x, 1, z, g); put(box(.36, 1, .4, m, .08), 0, -.5, 0, p); return p; });
  const headGroup = put(new THREE.Group(), 0, 1.95, 1.05, g); put(box(1.1, 1, .95, m, .16), 0, .25, .15, headGroup);
  put(box(.62, .36, .55, mat('#f0dcc0'), .1), 0, .08, .8, headGroup); put(box(.24, .18, .14, mat('#1c1518'), .06), 0, .25, 1.09, headGroup);
  const jawGroup = put(new THREE.Group(), 0, -.12, .5, headGroup); put(box(.52, .15, .52, mat('#8d2430'), .05), 0, 0, .28, jawGroup);
  for (const s of [-1, 1]) { put(box(.13, .2, .06, mat('#15121a'), .03), s * .29, .45, .63, headGroup); put(box(.24, .6, .42, mat('#7b4d25'), .1), s * .62, .3, .1, headGroup); }
  const tail = put(new THREE.Group(), 0, 1.7, -1, g); put(box(.22, .8, .22, m, .08), 0, .35, 0, tail); tail.rotation.x = -.5;
  g.userData = { legs, head: headGroup, jaw: jawGroup, tail }; return g;
}

export function tree(s = 1) { const g = new THREE.Group(); put(box(.8, 3, .8, mat('#7a4a2b'), .15), 0, 1.5, 0, g); const m = mat('#3fa344'); for (const [x, y, z, r] of [[0, 4, 0, 1.9], [1.1, 3.6, .3, 1.3], [-1.1, 3.7, -.2, 1.35], [.1, 5.2, -.1, 1.25]]) { const e = new THREE.Mesh(new THREE.SphereGeometry(r, 28, 20), m); e.castShadow = e.receiveShadow = true; put(e, x, y, z, g); } g.scale.setScalar(s); return g; }

export function cloud(r = random(1)) { const g = new THREE.Group(), m = new THREE.MeshStandardMaterial({ color: '#fff', roughness: 1, emissive: '#bcd3e6', emissiveIntensity: .35 }); for (let i = 0; i < 5; i++) { const e = new THREE.Mesh(new THREE.SphereGeometry(1, 24, 16), m); const a = (i - 2) / 2; e.scale.set(2.6 - Math.abs(a), 1.25 - Math.abs(a) * .55, 1.5); put(e, a * 3.2 + r() * .5, r() * .3, 0, g); } return g; }

export function stand(color, label) {
  const g = new THREE.Group();
  for (const [x, z] of [[-1.9, 1], [1.9, 1], [-1.9, -1], [1.9, -1]]) put(box(.2, 4.2, .2, mat('#8a5a36'), .05), x, 2.1, z, g);
  put(box(4.2, 1.5, .5, mat('#a87246'), .08), 0, .75, 1, g); put(box(4.5, .2, .9, mat('#d8a873'), .06), 0, 1.55, 1.05, g);
  for (let i = 0; i < 8; i++) { const p = put(box(.6, .16, 3.2, mat(i % 2 ? '#fbf7ee' : color), .04), -2.1 + i * .6, 4.35, .25, g); p.rotation.x = .28; const b = put(box(.6, .5, .12, mat(i % 2 ? '#fbf7ee' : color), .05), -2.1 + i * .6, 3.7, 1.78, g); b.castShadow = true; }
  const t = colorMap(makeCanvas(512, 160, (c, w, h) => { c.fillStyle = '#fbf7ee'; c.fillRect(0, 0, w, h); c.fillStyle = color; c.font = '900 120px "Arial Black",Arial'; c.textAlign = 'center'; c.textBaseline = 'middle'; c.fillText(label, w / 2, h / 2 + 6); }));
  put(new THREE.Mesh(new THREE.PlaneGeometry(2.7, .85), new THREE.MeshStandardMaterial({ map: t, roughness: .8 })), 0, .78, 1.262, g);
  for (let i = 0; i < 4; i++) { const v = new THREE.Mesh(new THREE.CylinderGeometry(.2, .15, .42, 20), mat(i % 2 ? '#fff' : color)); v.castShadow = true; put(v, -1.3 + i * .85, 1.86, 1.1, g); }
  return g;
}

// Billboard. userData.paint((g, w, h) => ...) draws its face; call it again whenever it changes.
export function billboard() {
  const g = new THREE.Group(), c = makeCanvas(1280, 720, () => { }), t = colorMap(c);
  put(box(11.6, 6.8, .4, mat('#2a2d3a'), .12), 0, 6.6, 0, g); put(box(11.1, 6.3, .42, mat('#fbfaf5'), .1), 0, 6.6, .03, g);
  put(new THREE.Mesh(new THREE.PlaneGeometry(10.7, 6.02), new THREE.MeshStandardMaterial({ map: t, roughness: .75 })), 0, 6.6, .25, g);
  for (const s of [-1, 1]) put(box(.5, 4, .5, mat('#8f96a3'), .1), s * 4, 1.8, -.1, g);
  g.userData.paint = f => { f(c.getContext('2d'), c.width, c.height); t.needsUpdate = true; }; return g;
}
