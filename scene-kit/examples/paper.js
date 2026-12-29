// Lit paper cut-out: layers of card in a deep box, lamps behind them. Jonah inside the fish. 6 s, vertical.
import * as THREE from 'three';
import { makeRenderer, cinemaCamera, finish, makeCanvas, colorMap, random, mix, smooth, ramp } from 'flip/common.js';
import { cut, poly, seaShape, starShape, cloudShape, windowFrame } from 'flip/paper.js';

export default async function ({ width: W, height: H, captions, data }) {
  const texts = data.texts ?? ['Three days and three nights', 'in the belly of the great fish.'];
  const gl = makeRenderer(W, H), cinema = cinemaCamera(gl, W, H), world = new THREE.Scene(), cam = new THREE.PerspectiveCamera(26, W / H, .5, 80); cam.userData.target = new THREE.Vector3();
  gl.toneMappingExposure = 1.05; world.background = new THREE.Color('#050b1c');
  const add = (o, x, y, z, parent = world) => { o.position.set(x, y, z); parent.add(o); return o; };


  // Sky: a glowing sheet, the moon, stars punched through the card, clouds hanging from threads.
  add(cut(poly([[-9, -9], [9, -9], [9, 9], [-9, 9]]), '#16336f'), 0, 0, -5.2);
  const rays = []; for (let i = 0; i < 4; i++) { const s = new THREE.Shape(); s.absarc(0, 0, 1.55 + i * .75, 0, Math.PI * 2); const h = new THREE.Path(); h.absarc(0, 0, 1.05 + i * .75, 0, Math.PI * 2, true); s.holes.push(h); rays.push(add(cut(s, ['#4f79c4', '#3a63ae', '#2a4f97', '#204183'][i], .04), 1.15, 4.05, -4.2 - i * .22)); }
  const disc = new THREE.Shape(); disc.absarc(0, 0, .98, 0, Math.PI * 2); const moon = add(cut(disc, '#f2bd62', .05, .5), 1.15, 4.05, -4.1); moon.material[0].emissive.set('#ffcf7a');
  const r = random(8), stars = Array.from({ length: 17 }, (_, i) => { const s = add(cut(starShape(.07 + r() * .1), '#ffe9b0', .02, 1.4), -3.5 + r() * 7, 2.4 + r() * 4, -4.0); if (Math.hypot(s.position.x - 1.15, s.position.y - 4.05) < 1.5) s.visible = false; s.userData.p = r() * 6; return s; });
  const clouds = [[-2.1, 4.9, 1.15, '#cfdcf4', -3.0, .5], [2.35, 2.75, .95, '#b7caec', -2.7, -.4], [-1.9, 2.55, .7, '#9fb8e2', -3.4, .3]].map(([x, y, w, c, z, v]) => { const m = add(cut(cloudShape(w), c), x, y, z); const line = new THREE.Mesh(new THREE.CylinderGeometry(.008, .008, 9), new THREE.MeshStandardMaterial({ color: '#dfe6f5' })); add(line, 0, 4.5 + w * .5, .02, m); m.userData = { x, v }; return m; });

  // The sea, from the back to the front: each sheet slides against the next one.
  const seas = [[1.15, 1.9, .34, .2, '#2b6fae', -2.4, .16], [.5, 2.3, .42, 1.1, '#2260a0', -1.7, -.2], [-3.15, 2.5, .5, .5, '#1a4f8e', .5, .24], [-3.95, 2.9, .56, 1.7, '#144178', 1.15, -.28], [-4.75, 3.2, .6, .9, '#0f3363', 1.8, .32]].map(([y, l, a, p, c, z, v]) => { const m = add(cut(seaShape(y, l, a, p), c, .06), 0, 0, z); m.userData = { v, p }; return m; });

  // The ship, thrown about on the farthest crest.
  const ship = new THREE.Group(), hull = new THREE.Shape(); hull.moveTo(-.85, .2); hull.quadraticCurveTo(-.6, -.34, -.1, -.34); hull.lineTo(.35, -.34); hull.quadraticCurveTo(.78, -.3, .95, .32); hull.quadraticCurveTo(0, .02, -.85, .2);
  add(cut(hull, '#a8522c'), 0, 0, 0, ship); add(cut(poly([[-.03, 0], [.03, 0], [.03, 1.55], [-.03, 1.55]]), '#7a3a20', .05), 0, 0, -.03, ship);
  const sail = new THREE.Shape(); sail.moveTo(-.5, .42); sail.quadraticCurveTo(.05, .3, .55, .42); sail.quadraticCurveTo(.78, .9, .5, 1.42); sail.quadraticCurveTo(0, 1.32, -.42, 1.42); sail.quadraticCurveTo(-.2, .9, -.5, .42); add(cut(sail, '#f6e7c8', .04, .1), 0, 0, .08, ship); add(ship, -1.35, 1.45, -2.05); ship.scale.setScalar(.92);

  // The fish. Its belly is a window: behind the ribs hangs a lamp, and in front of the lamp, Jonah.
  const fish = new THREE.Group(), body = new THREE.Shape(); body.moveTo(-2.75, -.1); body.bezierCurveTo(-2.7, 1.25, -1.1, 1.75, .2, 1.45); body.bezierCurveTo(1.35, 1.2, 1.9, .5, 2.6, .3); body.lineTo(2.6, -.22); body.bezierCurveTo(1.8, -.4, 1.3, -1.35, -.1, -1.5); body.bezierCurveTo(-1.6, -1.62, -2.6, -1.0, -2.68, -.42); body.bezierCurveTo(-2.2, -.38, -1.9, -.44, -1.62, -.6); body.bezierCurveTo(-1.95, -.28, -2.4, -.16, -2.75, -.1);
  const windowPath = new THREE.Path(); windowPath.absellipse(.02, -.12, 1.22, .92, 0, Math.PI * 2, true); body.holes.push(windowPath);
  for (let i = 0; i < 9; i++) { const a = i * .24 - .55, x = 1.62 + (i % 3) * .2, y = -.1 + Math.floor(i / 3) * .23 - .08; if (x > 2.05 && Math.abs(y - .06) > .2) continue; const p = new THREE.Path(); p.absarc(x, y, .065, a, a + Math.PI, false); p.closePath(); body.holes.push(p); }
  add(cut(body, '#e8674a', .07), 0, 0, 0, fish);
  const lamp = new THREE.Shape(); lamp.absellipse(0, -.1, 1.42, 1.1, 0, Math.PI * 2); const belly = add(cut(lamp, '#ffce7d', .03, 0), 0, 0, -.62, fish);
  belly.material[0].emissiveMap = colorMap(makeCanvas(512, 512, (g, w, h) => { const q = g.createRadialGradient(w * .5, h * .45, 0, w * .5, h * .5, w * .5); q.addColorStop(0, '#fff6d8'); q.addColorStop(.45, '#ffb84e'); q.addColorStop(1, '#a83a10'); g.fillStyle = q; g.fillRect(0, 0, w, h); })); const uv = belly.geometry.attributes.uv; for (let i = 0; i < uv.count; i++) uv.setXY(i, (uv.getX(i) + 1.42) / 2.84, (uv.getY(i) + 1.2) / 2.2);
  const rib = i => { const x = -.86 + i * .43, h = .9 * Math.sqrt(Math.max(0, 1 - (x / 1.24) ** 2)) + .08, b = .16 * (1 - Math.abs(x)), s = new THREE.Shape(); s.moveTo(x - .035, h - .12); s.quadraticCurveTo(x + b + .02, .2, x - .015, -.06); s.lineTo(x + .02, -.06); s.quadraticCurveTo(x + b + .1, .2, x + .05, h - .12); return s; }; for (let i = 0; i < 5; i++) add(cut(rib(i), '#b63d2b', .03), 0, 0, -.12, fish);
  const fin = new THREE.Shape(); fin.moveTo(0, 0); fin.bezierCurveTo(.35, -.12, .7, -.6, .55, -1.05); fin.bezierCurveTo(.2, -.8, -.25, -.55, -.32, -.1); const flipper = add(cut(fin, '#f58c63', .05), -.75, -1.02, .16, fish);
  const tail = new THREE.Group(), tl = new THREE.Shape(); tl.moveTo(0, .24); tl.bezierCurveTo(.4, .4, .7, .95, 1.15, 1.25); tl.bezierCurveTo(1.2, .6, 1.0, .25, .82, .03); tl.bezierCurveTo(1.05, -.25, 1.15, -.65, 1.05, -1.15); tl.bezierCurveTo(.65, -.85, .4, -.35, 0, -.24); add(cut(tl, '#d4523c', .06), 0, 0, 0, tail); add(tail, 2.42, .04, -.03, fish);
  const crest = new THREE.Shape(); crest.moveTo(-1.15, 1.42); crest.bezierCurveTo(-.7, 2.15, .1, 2.2, .75, 1.95); crest.bezierCurveTo(.5, 1.7, .55, 1.5, .62, 1.2); add(cut(crest, '#c9492f', .05), 0, 0, -.09, fish);
  const white = new THREE.Shape(); white.absarc(0, 0, .2, 0, Math.PI * 2); add(cut(white, '#fff4df', .03), -1.78, .52, .08, fish); const pupil = new THREE.Shape(); pupil.absarc(0, 0, .105, 0, Math.PI * 2); const eye = add(cut(pupil, '#2a1722', .03), -1.8, .5, .13, fish);
  // Jonah kneels, hands together; he is all shade.
  const man = new THREE.Group(), dark = '#4a1c12'; const robe = new THREE.Shape(); robe.moveTo(-.3, -.62); robe.bezierCurveTo(-.36, -.42, -.22, -.3, -.12, -.12); robe.bezierCurveTo(-.08, .12, -.04, .2, .07, .22); robe.bezierCurveTo(.2, .2, .25, .02, .24, -.16); robe.bezierCurveTo(.3, -.32, .42, -.4, .5, -.62); robe.closePath(); add(cut(robe, dark, .03), 0, 0, 0, man);
  const arm = new THREE.Shape(); arm.moveTo(.1, .14); arm.lineTo(-.2, -.02); arm.lineTo(-.34, .24); arm.lineTo(-.29, .26); arm.lineTo(-.15, .09); arm.lineTo(.14, .04); add(cut(arm, '#6b2a18', .025), 0, 0, .05, man);
  const head = new THREE.Group(), hs = new THREE.Shape(); hs.moveTo(-.02, -.12); hs.bezierCurveTo(-.17, -.14, -.2, -.05, -.15, .02); hs.lineTo(-.18, .05); hs.bezierCurveTo(-.15, .2, .04, .24, .1, .1); hs.bezierCurveTo(.13, 0, .1, -.1, .07, -.14); add(cut(hs, dark, .03), 0, 0, 0, head); add(head, .03, .32, 0, man); add(man, .02, -.28, -.34, fish);
  add(fish, 0, -1.55, -.75); fish.scale.setScalar(.86);

  // Bubbles of light that leave the fish, and the frame of the box.
  const bubbles = Array.from({ length: 12 }, (_, i) => { const s = new THREE.Shape(), q = .05 + r() * .09; s.absarc(0, 0, q, 0, Math.PI * 2); const h = new THREE.Path(); h.absarc(0, 0, q * .62, 0, Math.PI * 2, true); s.holes.push(h); const m = add(cut(s, '#cfe6ff', .02, .25), 0, 0, -.2 + r() * .9); m.castShadow = false; m.material[0].emissive.set('#8fc4ff'); m.userData = { x: -2.9 - r() * .5, s: .5 + r() * .5, p: r() }; return m; });
  add(windowFrame(3.15, 5.75, '#0c2550', 1), 0, 0, 2.5); add(windowFrame(2.95, 5.3, '#091c40', 2.4), 0, 0, 3.1);

  const key = new THREE.SpotLight('#ffe9cf', 620, 40, .62, .7, 1.6); key.position.set(-4.5, 7.5, 9.5); key.target.position.set(0, -.3, -1); key.castShadow = true; key.shadow.mapSize.set(2048, 2048); key.shadow.bias = -.0005; key.shadow.normalBias = .012; key.shadow.camera.near = 3; key.shadow.camera.far = 26; key.userData.size = .8;
  const back = new THREE.PointLight('#8db8ff', 26, 9, 1.5); back.position.set(1.15, 4.1, -3.2); const heart = new THREE.PointLight('#ff9a3d', 0, 7, 1.7); heart.position.set(0, -.1, .9); fish.add(heart); world.add(key, key.target, back, new THREE.HemisphereLight('#a9c6ff', '#1a2450', 1.15));
  const sky = world.children.at(-1);
  const canvas = makeCanvas(W, H), g = canvas.getContext('2d');
  function place(t) {
    const k = smooth(t / 6.4), swell = Math.sin(t * 1.25), on = ramp(t, 1.7, 3.1), beat = on * (1 + .1 * Math.sin(t * 3.1) + .05 * Math.sin(t * 7.3));
    cam.position.set(mix(1.3, -.7, k), mix(1.9, .3, k), mix(20.6, 17.2, k)); cam.userData.target.set(mix(.1, 0, k), mix(.9, -.25, k), -.6); cam.userData.aperture = .11; cam.userData.focus = cam.position.z + .75;
    seas.forEach((s, i) => { s.position.x = Math.sin(t * .9 + s.userData.p * 2 + i) * s.userData.v * 1.7; s.position.y = Math.sin(t * 1.2 + i * 1.1) * .09; });
    ship.position.y = 1.6 + Math.sin(t * 1.2 + .2) * .14; ship.rotation.z = Math.sin(t * 1.2 + 1.3) * .15; ship.position.x = -1.35 + t * .05;
    clouds.forEach((c, i) => { c.position.x = c.userData.x + c.userData.v * (t - 3) * .11; c.rotation.z = Math.sin(t * .8 + i * 2) * .03; });
    stars.forEach(s => { s.rotation.z = Math.sin(t * .7 + s.userData.p) * .18; s.material[0].emissiveIntensity = 1 + .55 * Math.sin(t * 2.2 + s.userData.p * 3); }); rays.forEach((q, i) => q.rotation.z = t * .02 * (i % 2 ? 1 : -1));
    fish.position.set(mix(2.9, -.02, smooth(t / 3.4)) - t * .012, -1.6 + swell * .11, -.75); fish.rotation.z = Math.cos(t * 1.25) * .035 + (1 - smooth(t / 3.4)) * -.05; tail.rotation.y = Math.sin(t * 2.6) * .55; flipper.rotation.z = Math.sin(t * 1.8) * .22; flipper.rotation.x = .25; eye.position.x = -1.8 + .03 * Math.sin(t * .9);
    key.intensity = mix(560, 215, on); sky.intensity = mix(1.05, .62, on); back.intensity = 26 + 10 * on;
    belly.material[0].emissiveIntensity = .05 + 2.1 * beat; heart.intensity = 21 * beat; man.position.y = -.28 + Math.sin(t * 1.25 + .4) * .025; head.rotation.z = mix(.28, -.2, ramp(t, 3.2, 4.8)) + Math.sin(t * 1.4) * .02;
    bubbles.forEach(b => { const q = (t * b.userData.s * .42 + b.userData.p) % 1; b.position.x = fish.position.x + b.userData.x + Math.sin(q * 9 + b.userData.p * 6) * .12 + .2; b.position.y = fish.position.y + .1 + q * 3.1; b.scale.setScalar(Math.max(.001, smooth(q * 5) * smooth((1 - q) * 4))); });
  }
  const line = (txt, y, px, a) => { g.save(); g.globalAlpha = a; g.font = `700 ${px}px "Playfair Display"`; g.textAlign = 'center'; g.fillStyle = '#fff1d2'; g.shadowColor = 'rgba(3,10,30,.85)'; g.shadowBlur = 24; g.fillText(txt, W / 2, y); g.restore(); };
  // What happens and when, for the sounds. until: how long it lasts.
  const events = [{ t: 0, until: 6, what: 'under the sea' }, { t: .1, until: 6, what: 'bubbles' }, { t: 1.7, until: 3.1, what: 'lamp comes on inside the fish' }, { t: 2.4, until: 6, what: 'slow heartbeat' }];
  return { canvas, duration: 6, events, draw(t) { cinema(world, cam, t, place, { n: 44, lights: [key] }); finish(g, gl, W, H, t, { glow: .3, vignette: .34, grain: .035 }); if (captions) { line(texts[0], H * .905, W * .068, ramp(t, 3.3, 4.1)); line(texts[1], H * .939, W * .056, ramp(t, 3.8, 4.6)); } } };
}
