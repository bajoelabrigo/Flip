// Living map: relief from hand-drawn coasts, a sea that moves, a ship, clouds and pins.
import * as THREE from 'three';
import { makeCanvas, colorMap, dataMap, fbm, ridge, random, mix, clamp, smooth } from 'flip/common.js';

// reliefMap({ bounds: [west, south, east, north], coasts, ranges, green })
// coasts: closed lines of [longitude, latitude]; about .3 degrees between points is enough, the detail is added.
// ranges: [lon, lat, lon, lat, width, height 0..1.2], mountains along a line. green(lon, lat): 0 desert .. 1 forest.
// Returns { group, x(lon), z(lat), height(lon, lat), clock, storm }: set clock.value = t and storm.value = 0..1 every frame.
export function reliefMap({ bounds, coasts, ranges = [], green = () => .6 }) {
  const [X0, Y0, X1, Y1] = bounds, CX = (X0 + X1) / 2, CY = (Y0 + Y1) / 2, S = 37.5 / (X1 - X0), tall0 = 1 / Math.cos(CY * Math.PI / 180), NX = 1500, NY = Math.round(NX * (Y1 - Y0) / (X1 - X0) * tall0), wx = lon => (lon - CX) * S, wz = lat => -(lat - CY) * S * tall0;
  // Land mask, then distance to the coast on both sides (two passes over the grid).
  const px = lon => (lon - X0) / (X1 - X0) * NX, py = lat => (Y1 - lat) / (Y1 - Y0) * NY, mask = makeCanvas(NX, NY, g => { g.fillStyle = '#000'; g.fillRect(0, 0, NX, NY); g.fillStyle = '#fff'; for (const c of coasts) { g.beginPath(); const fine = []; c.forEach((p, i) => { const q = c[(i + 1) % c.length], n = Math.max(1, Math.ceil(Math.hypot(q[0] - p[0], q[1] - p[1]) / .06)); for (let k = 0; k < n; k++) { const u = k / n, x = mix(p[0], q[0], u), y = mix(p[1], q[1], u), e = Math.sin(u * Math.PI) * (n > 4 ? 1 : .3); fine.push([px(x + (fbm(x * 3, y * 3, 5) - .5) * .5 * e), py(y + (fbm(x * 3 + 40, y * 3 + 9, 5) - .5) * .42 * e)]); } }); fine.forEach((p, i) => i ? g.lineTo(...p) : g.moveTo(...p)); g.closePath(); g.fill(); } });
  const bits = mask.getContext('2d').getImageData(0, 0, NX, NY).data, far = land => { const d = new Float32Array(NX * NY); for (let i = 0; i < d.length; i++) d[i] = (bits[i * 4] > 127) === land ? 1e5 : 0; const go = (i, j, w) => { if (d[j] + w < d[i]) d[i] = d[j] + w; }; for (let y = 1; y < NY; y++) for (let x = 1; x < NX - 1; x++) { const i = y * NX + x; go(i, i - 1, 1); go(i, i - NX, 1); go(i, i - NX - 1, 1.414); go(i, i - NX + 1, 1.414); } for (let y = NY - 2; y >= 0; y--) for (let x = NX - 2; x > 0; x--) { const i = y * NX + x; go(i, i + 1, 1); go(i, i + NX, 1); go(i, i + NX + 1, 1.414); go(i, i + NX - 1, 1.414); } return d; };
  const inland = far(true), offshore = far(false), height = new Float32Array(NX * NY), ppd = NX / (X1 - X0);
  const tall = (x, y) => { let m = .1; for (const [a, b, c, d, r, h] of ranges) { const vx = c - a, vy = d - b, k = clamp(((x - a) * vx + (y - b) * vy) / (vx * vx + vy * vy)), q = Math.hypot(x - a - vx * k, y - b - vy * k) / r; m = Math.max(m, h * Math.exp(-q * q)); } return m; };
  for (let j = 0; j < NY; j++) for (let i = 0; i < NX; i++) { const n = j * NX + i, lon = X0 + i / ppd, lat = Y1 - j / NY * (Y1 - Y0), a = inland[n] / ppd; if (a > 0) { const up = 1 - Math.exp(-a * 5.5), m = tall(lon, lat); height[n] = .035 + up * (.03 + m * (.12 + .95 * Math.pow(ridge(lon * 1.7, lat * 2, 6), 1.7)) + .06 * fbm(lon * 4, lat * 4, 4)); } else height[n] = -.05 - .25 * (1 - Math.exp(-offshore[n] / ppd * 1.3)); }
  const sampleH = (lon, lat) => height[clamp(Math.round(py(lat)), 0, NY - 1) * NX + clamp(Math.round(px(lon)), 0, NX - 1)];

  // Colours of the land by height, dryness and slope light; the sea clears towards the shore.
  const tone = (c, d) => c.map(v => v * d), hex = s => [1, 3, 5].map(i => parseInt(s.slice(i, i + 2), 16)), lerp = (a, b, k) => a.map((v, i) => mix(v, b[i], k));
  const sand = hex('#e6cd98'), dune = hex('#d8b274'), olive = hex('#93a35c'), forest = hex('#5f7f48'), rock = hex('#a68a68'), snow = hex('#f7f3ea'), shore = hex('#7fe0d4'), mid = hex('#1f9fb4'), deep = hex('#0d5f8d');
  const paint = makeCanvas(NX, NY, g => { const d = g.createImageData(NX, NY); for (let j = 0; j < NY; j++) for (let i = 0; i < NX; i++) { const n = j * NX + i, lon = X0 + i / ppd, lat = Y1 - j / NY * (Y1 - Y0), h = height[n]; let c; if (inland[n] > 0) {  c = lerp(lerp(dune, sand, fbm(lon * 2, lat * 5, 4)), lerp(olive, forest, fbm(lon * 3, lat * 3, 3)), clamp(green(lon, lat))); c = lerp(c, rock, smooth((h - .3) / .3)); c = lerp(c, snow, smooth((h - .66) / .13)); c = tone(c, .9 + .2 * fbm(lon * 9, lat * 9, 3)); c = lerp(sand, c, smooth(inland[n] / 7)); } else { const q = offshore[n] / ppd; c = lerp(lerp(shore, mid, smooth(q / .42)), deep, smooth((q - .25) / 1.7)); } d.data.set([...c, 255], n * 4); } g.putImageData(d, 0, 0); });
  const LW = (X1 - X0) * S, LH = (Y1 - Y0) * S * tall0, geo = new THREE.PlaneGeometry(LW, LH, 1100, 700); geo.rotateX(-Math.PI / 2); const P = geo.attributes.position; for (let i = 0; i < P.count; i++) { const u = clamp((P.getX(i) + LW / 2) / LW), v = clamp((P.getZ(i) + LH / 2) / LH), x = u * (NX - 1), y = v * (NY - 1), a = Math.min(NX - 2, x | 0), b = Math.min(NY - 2, y | 0), fx = x - a, fy = y - b, q = (m, n) => height[(b + n) * NX + a + m]; P.setY(i, mix(mix(q(0, 0), q(1, 0), fx), mix(q(0, 1), q(1, 1), fx), fy)); } geo.computeVertexNormals();
  const grit = dataMap(makeCanvas(512, 512, (g, w, h) => { const d = g.createImageData(w, h); for (let y = 0; y < h; y++) for (let x = 0; x < w; x++) { const v = fbm(x * .09, y * .09, 5) * 255; d.data.set([v, v, v, 255], (y * w + x) * 4); } g.putImageData(d, 0, 0); }), [14, 9]);
  const land = new THREE.Mesh(geo, new THREE.MeshStandardMaterial({ map: colorMap(paint), bumpMap: grit, bumpScale: 1.1, roughness: .95 })); land.receiveShadow = land.castShadow = true; land.position.set(0, 0, 0);
  // Water: clear enough to see the shallows, with waves that move and a foam line that comes and goes at the shore.
  const foamMap = new THREE.DataTexture(Uint8Array.from(offshore, v => Math.min(255, v / ppd * 200)), NX, NY, THREE.RedFormat); foamMap.minFilter = foamMap.magFilter = THREE.LinearFilter; foamMap.flipY = false; foamMap.needsUpdate = true;
  const clock = { value: 0 }, storm = { value: 0 }, water = new THREE.MeshPhysicalMaterial({ color: '#1a86a8', transparent: true, opacity: .62, roughness: .42, metalness: 0 });
  water.onBeforeCompile = s => { Object.assign(s.uniforms, { clock, storm, foamMap: { value: foamMap } });
    s.vertexShader = s.vertexShader.replace('#include <common>', '#include <common>\nvarying vec2 vMap;varying vec3 vPos;').replace('#include <begin_vertex>', '#include <begin_vertex>\nvMap=uv;vPos=position;');
    s.fragmentShader = s.fragmentShader.replace('#include <common>', `#include <common>
      varying vec2 vMap;varying vec3 vPos;uniform float clock,storm;uniform sampler2D foamMap;
      float h2(vec2 p){p=fract(p*vec2(123.34,456.21));p+=dot(p,p+45.32);return fract(p.x*p.y);}
      float n2(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h2(i),h2(i+vec2(1,0)),f.x),mix(h2(i+vec2(0,1)),h2(i+vec2(1,1)),f.x),f.y);}
      float sea(vec2 p){float t=clock,a=0.;vec2 q=p+vec2(n2(p*.9+t*.12),n2(p*.9-t*.1))*.8;a+=(1.-abs(2.*n2(q*vec2(1.6,2.6)+vec2(t*.5,t*.22))-1.))*.5;a+=(1.-abs(2.*n2(q*vec2(4.1,6.2)-vec2(t*.62,-t*.3))-1.))*.27;a+=n2(q*13.+t*.9)*.12;return a;}`)
      .replace('#include <normal_fragment_maps>', `#include <normal_fragment_maps>
      vec2 wp=vPos.xz;float e=.02,amp=mix(.1,.3,storm),s0=sea(wp);vec3 wn=normalize(vec3(-(sea(wp+vec2(e,0.))-s0)/e*amp,1.,-(sea(wp+vec2(0.,e))-s0)/e*amp));normal=normalize((viewMatrix*vec4(wn,0.)).xyz);`)
      .replace('#include <color_fragment>', `#include <color_fragment>
      float d0=texture2D(foamMap,vec2(vMap.x,1.-vMap.y)).r*255./200.;float wv=n2(vPos.xz*6.+clock*.4)*.05;
      float line=smoothstep(.035,.0,abs(d0-.05-.03*sin(clock*1.7+n2(vPos.xz*2.)*6.)-wv))*.8+smoothstep(.02,.0,d0)*.7;
      float caps=smoothstep(mix(.86,.62,storm),mix(.95,.8,storm),sea(vPos.xz))*mix(.2,.42,storm);
      diffuseColor.rgb=mix(diffuseColor.rgb,vec3(.03,.13,.2),storm*.8);diffuseColor.a=mix(mix(.25,.62,smoothstep(0.,.5,d0)),.95,storm*.85);
      float fo=clamp(line+caps,0.,1.);diffuseColor.rgb=mix(diffuseColor.rgb,vec3(1.),fo);diffuseColor.a=max(diffuseColor.a,fo*.9);`); };
  const wgeo = new THREE.PlaneGeometry(LW, LH); wgeo.rotateX(-Math.PI / 2); const waterMesh = new THREE.Mesh(wgeo, water); waterMesh.position.copy(land.position); waterMesh.receiveShadow = true;
  const group = new THREE.Group(); group.add(land, waterMesh);
  return { group, x: wx, z: wz, height: sampleH, clock, storm };
}

// cargoShip(): an old cargo ship, bow towards +x. fill(t, storm) fills the sail.
export function cargoShip() {
  // Ship: hull, deck, mast and a square sail that fills with the wind.
  const M = (c, o = {}) => new THREE.MeshStandardMaterial({ color: c, roughness: .7, side: THREE.DoubleSide, ...o }), ship = new THREE.Group(), hs = [], rows = 22, cols = 14; { const pos = [], idx = []; for (let i = 0; i <= rows; i++) { const u = i / rows * 2 - 1, wide = Math.pow(1 - Math.pow(Math.abs(u), 2.6), .6) * .3, keel = -.2 + Math.pow(Math.abs(u), 3) * .22, rim = .12 + Math.pow(Math.abs(u), 2.4) * (u > 0 ? .3 : .24); for (let j = 0; j <= cols; j++) { const a = (j / cols - .5) * Math.PI, y = mix(rim, keel, Math.pow(Math.cos(a), .75)); pos.push(u * .92, y, Math.sin(a) * wide); if (i < rows && j < cols) { const n = i * (cols + 1) + j; idx.push(n, n + 1, n + cols + 1, n + 1, n + cols + 2, n + cols + 1); } } } const q = new THREE.BufferGeometry(); q.setAttribute('position', new THREE.Float32BufferAttribute(pos, 3)); q.setIndex(idx); q.computeVertexNormals(); hs.push(new THREE.Mesh(q, M('#8a4d28'))); }
  const deck = new THREE.Shape(); deck.absellipse(0, 0, .8, .26, 0, Math.PI * 2); const dk = new THREE.Mesh(new THREE.ShapeGeometry(deck, 24), M('#c48f58')); dk.rotation.x = -Math.PI / 2; dk.position.y = .1; const mast = new THREE.Mesh(new THREE.CylinderGeometry(.022, .03, 1.35, 8), M('#5f3a1f')); mast.position.set(.08, .72, 0); const yard = new THREE.Mesh(new THREE.CylinderGeometry(.018, .018, 1.12, 8), M('#5f3a1f')); yard.rotation.x = Math.PI / 2; yard.position.set(.1, 1.28, 0);
  const sg = new THREE.PlaneGeometry(1.02, .92, 14, 10); sg.rotateY(Math.PI / 2); const sail0 = Float32Array.from(sg.attributes.position.array), sailMap = colorMap(makeCanvas(256, 256, (g, w, h) => { g.fillStyle = '#fbf1da'; g.fillRect(0, 0, w, h); g.fillStyle = '#c2452e'; for (const x of [26, 98, 170]) g.fillRect(x + 16, 0, 28, h); g.strokeStyle = 'rgba(120,80,40,.35)'; for (let i = 1; i < 6; i++) { g.beginPath(); g.moveTo(0, i * h / 6); g.lineTo(w, i * h / 6); g.stroke(); } })), sail = new THREE.Mesh(sg, M('#ffffff', { map: sailMap, emissive: '#fff', emissiveMap: sailMap, emissiveIntensity: .16 })); sail.position.set(.12, .8, 0); const cabin = new THREE.Mesh(new THREE.BoxGeometry(.3, .2, .3), M('#a3632f')); cabin.position.set(-.56, .22, 0);
  ship.add(...hs, dk, mast, yard, sail, cabin); ship.traverse(o => { if (o.isMesh) o.castShadow = o.receiveShadow = true; });
  const fill = (t, st = 0) => { const a = sg.attributes.position.array; for (let i = 0; i < a.length; i += 3) { const z = sail0[i + 2] / .51, y = sail0[i + 1] / .46; a[i] = sail0[i] + (1 - z * z) * (1 - y * y * .6) * (.26 + .03 * Math.sin(t * 7 + y * 3)) + Math.sin(t * 12 + z * 5) * .02 * st; } sg.attributes.position.needsUpdate = true; sg.computeVertexNormals(); };
  return { group: ship, fill };
}

// clouds(seed)(x, y, z, width, lumps): a soft cloud that throws a shadow; its sprites take opacity and colour.
export function clouds(seed = 21) {
  const rc = random(seed), puff = colorMap(makeCanvas(256, 256, (g, w, h) => { const d = g.createImageData(w, h); for (let y = 0; y < h; y++) for (let x = 0; x < w; x++) { const r = Math.hypot(x - w / 2, y - h / 2) / (w / 2), a = clamp((1 - r) * 1.5 + (fbm(x * .028, y * .028, 5) - .62) * 1.7) * smooth((1 - r) * 3), v = 205 + 50 * smooth((h * .62 - y) / h + .5); d.data.set([v, v, v, a * 255], (y * w + x) * 4); } g.putImageData(d, 0, 0); }));
  const makeCloud = (x, y, z, w, n) => { const c = new THREE.Group(); for (let i = 0; i < n; i++) { const s = new THREE.Sprite(new THREE.SpriteMaterial({ map: puff, transparent: true, depthWrite: false, opacity: .9, rotation: rc() * 6.28, fog: true })); s.position.set((rc() - .5) * w, (rc() - .3) * w * .13, (rc() - .5) * w * .5); s.scale.setScalar(w * (.32 + rc() * .3)); c.add(s); } const shade = new THREE.Mesh(new THREE.SphereGeometry(w * .36, 12, 8), new THREE.MeshBasicMaterial({ colorWrite: false, depthWrite: false })); shade.scale.y = .2; shade.castShadow = true; c.add(shade); c.position.set(x, y, z); c.userData = { x, w }; return c; };
  return makeCloud;
}

// pin(color): a map pin, 0.47 tall.
export function pin(color = '#d8402c') { const M = (c, o = {}) => new THREE.MeshStandardMaterial({ color: c, roughness: .7, ...o }), group = new THREE.Group(), ball = new THREE.Mesh(new THREE.SphereGeometry(.075, 20, 14), M(color, { roughness: .35, emissive: color, emissiveIntensity: .35 })), rod = new THREE.Mesh(new THREE.CylinderGeometry(.013, .013, .4, 8), M('#f6ead0')); ball.position.y = .4; rod.position.y = .2; ball.castShadow = true; group.add(ball, rod); return group; }
