// Pixel explainer: how a gear pair changes speed. 6 s on a 100 BPM beat, vertical, no voice.
import * as THREE from 'three';
import { makeRenderer, clamp, mix, smooth, spring } from 'flip/common.js';
import { pixelScreen, toon, outlined } from 'flip/pixel.js';

export default async function ({ width: W, height: H, captions, data }) {
  await document.fonts.load('8px "Press Start 2P"');
  const BEAT = .6, screen = pixelScreen(W, H, 4), { w, h, rect } = screen, gl = makeRenderer(w, h); gl.toneMapping = THREE.NoToneMapping;
  const world = new THREE.Scene(), cam = new THREE.PerspectiveCamera(35, w / h, .1, 100), sun = new THREE.DirectionalLight('#fff', 2.6); sun.position.set(-4, 7, 9); sun.castShadow = true; sun.shadow.mapSize.set(1024, 1024); sun.shadow.bias = -.002; world.add(sun, new THREE.HemisphereLight('#a8b4ff', '#40305c', 1.5));
  const gear = (teeth, r, color) => { const s = new THREE.Shape(), p = Math.PI * 2 / teeth; for (let i = 0; i < teeth; i++) for (const [a, q] of [[-.27, r - .22], [-.15, r + .22], [.15, r + .22], [.27, r - .22]]) { const an = (i + a) * p, x = Math.cos(an) * q, y = Math.sin(an) * q; i + a < -.2 ? s.moveTo(x, y) : s.lineTo(x, y); } s.closePath(); const hole = new THREE.Path(); hole.absarc(0, 0, .3, 0, 6.3); s.holes.push(hole); const o = outlined(new THREE.ExtrudeGeometry(s, { depth: .6, bevelEnabled: true, bevelSize: .04, bevelThickness: .06, bevelSegments: 1 }), toon(color)); const mark = new THREE.Mesh(new THREE.BoxGeometry(.24, .24, .1), toon('#fff')); mark.position.set(r * .62, 0, .68); o.add(mark); world.add(o); return o; };
  const big = gear(24, 2, '#f5b52e'), little = gear(12, 1, '#4fe0c0'); big.position.set(-.85, -.3, 0); little.position.set(2.15, -.3, 0);
  const titles = data.titles ?? [['TWO GEARS'], ['24 TEETH', 'AND 12 TEETH'], ['HALF THE TEETH', 'TWICE AS FAST!']];
  // What happens and when, for the sounds. until: how long it lasts.
  const events = [...titles.map((_, i) => ({ t: i * 3.3 * BEAT, what: 'title opens' })), { t: 1.2, until: 6, what: 'gears turn' }];
  return { canvas: screen.canvas, duration: 6, events, draw(t) {
    const beat = t / BEAT, pulse = Math.exp(-(beat % 1) * 5), n = Math.min(titles.length - 1, Math.floor(beat / 3.3)), s = t - n * 3.3 * BEAT, turn = smooth((t - 1.2) / 1) * (t - 1.2) * .9;
    big.rotation.z = turn; little.rotation.z = Math.PI + Math.PI / 12 - turn * 2; cam.position.set(mix(-5, 2, smooth(t / 5)), 2.4, (W < H ? 20 : 13.6) - pulse * .2); cam.lookAt(.6, .3, 0);
    rect(0, 0, w, h, '#17163a'); for (let y = 0; y < h; y += 24) for (let x = (y / 24 % 2) * 24; x < w; x += 48) rect(x, y, 24, 24, '#1e1d4a');
    gl.setClearColor(0, 0); gl.render(world, cam); screen.picture(gl); screen.dither();
    if (captions) { const l = titles[n], a = (w - 40) * smooth(s / .16); screen.panel(w / 2 - a / 2, 66, a, l.length * 22 + 14); l.forEach((x, i) => { const q = x.slice(0, Math.max(0, Math.floor((s - .1 - i * .12) * 45))); screen.text(q.padEnd(x.length, ' '), w / 2, 71 + i * 22, '#241c3d', 2); }); }
    screen.show();
  } };
}
