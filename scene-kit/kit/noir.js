// Dark cinema documentary: figures against the light, shafts, mist, dust and a camera that passes between
// everything. Use it with layer() and particles() of flip/collage.js and cinemaCamera of flip/common.js.
import * as THREE from 'three';
import { clamp, colorMap, fbm, makeCanvas, mix, random, smooth } from 'flip/common.js';

const canvasOf = s => s instanceof HTMLCanvasElement ? s : makeCanvas(s.naturalWidth, s.naturalHeight, g => g.drawImage(s, 0, 0));

// noir(source, { from, rim, width, power, dark, contrast, color }): the cut-out almost black, with a bright line on
// the edge that faces the light. from: [x, y] where the light is (-1..1, y up). dark: 0 black .. 1 as it was.
export function noir(source, { from = [1, .6], rim = '#ffd9a0', width = .008, power = 1, dark = .4, contrast = 1.35, color = 0 } = {}) {
  const c = canvasOf(source), w = c.width, h = c.height, d = Math.max(2, h * width), dx = -from[0] * d, dy = from[1] * d;
  const edge = (reach, blur, alpha) => makeCanvas(w, h, g => { g.drawImage(c, 0, 0); g.globalCompositeOperation = 'source-in'; g.fillStyle = rim; g.fillRect(0, 0, w, h); g.globalCompositeOperation = 'destination-out'; g.filter = `blur(${blur}px)`; g.drawImage(c, dx * reach, dy * reach); g.filter = 'none'; g.globalCompositeOperation = 'destination-in'; g.globalAlpha = alpha; g.drawImage(c, 0, 0); });
  return makeCanvas(w, h, g => {
    g.filter = `grayscale(${1 - color}) contrast(${contrast}) brightness(${dark})`; g.drawImage(c, 0, 0); g.filter = 'none';
    if (power > 0) { g.globalCompositeOperation = 'lighter'; g.drawImage(edge(3.2, d * 1.8, .38 * power), 0, 0); g.drawImage(edge(1, d * .35, Math.min(1, power)), 0, 0); }
  });
}

// graded(picture, { tint, bright, contrast }): a background in one tint. tint: colour of its light parts.
export function graded(source, { tint = '#ffe2bd', bright = .8, contrast = 1.25, keep = 0 } = {}) {
  const c = canvasOf(source); return makeCanvas(c.width, c.height, g => { g.filter = `grayscale(${1 - keep}) contrast(${contrast}) brightness(${bright})`; g.drawImage(c, 0, 0); g.filter = 'none'; g.globalCompositeOperation = 'multiply'; g.fillStyle = tint; g.fillRect(0, 0, c.width, c.height); g.globalCompositeOperation = 'destination-in'; g.drawImage(c, 0, 0); });
}

const additive = (map, color, opacity) => new THREE.MeshBasicMaterial({ map, color, opacity, transparent: true, depthWrite: false, toneMapped: false, blending: THREE.AdditiveBlending, side: THREE.DoubleSide });
const place = (mesh, z) => { mesh.renderOrder = 1000 + z * 10; return mesh; };

// A shaft of light that leaves (x, y) and opens downwards. angle turns it; userData.light(v), userData.at(t).
export function shaft({ x = 0, y = 4, z = -1, length = 12, top = .5, bottom = 4, angle = 0, color = '#ffdca8', opacity = .5, seed = 1 } = {}) {
  const wide = Math.max(top, bottom) * 1.3, c = makeCanvas(256, 512, (g, w, h) => { const d = g.createImageData(w, h); for (let j = 0; j < h; j++) { const k = j / h, half = mix(top, bottom, k) / wide / 2; for (let i = 0; i < w; i++) { const u = Math.abs(i / w - .5) / half, a = smooth(1.18 - u) * smooth(k / .04) * (1 - k) ** 1.15 * (.55 + .75 * fbm(i * .035 / half + seed * 7, k * 1.4 + seed, 3)); d.data.set([255, 255, 255, 255 * clamp(a)], (j * w + i) * 4); } } g.putImageData(d, 0, 0); });
  const geometry = new THREE.PlaneGeometry(wide, length); geometry.translate(0, -length / 2, 0); const m = place(new THREE.Mesh(geometry, additive(colorMap(c), color, opacity)), z); m.position.set(x, y, z); m.rotation.z = angle; let base = 1;
  m.userData.light = v => { base = v; }; m.userData.at = t => { m.material.opacity = opacity * base * (.9 + .1 * Math.sin(t * .8 + seed)); m.rotation.z = angle + Math.sin(t * .27 + seed) * .012; }; return m;
}

// Mist: wide soft banks that drift at several depths. userData.at(t), userData.light(v).
export function mist(n = 5, { width = 26, height = 7, y = -4, near = 2, far = -12, color = '#c9b79a', opacity = .22, speed = .25, seed = 3 } = {}) {
  const r = random(seed), map = colorMap(makeCanvas(512, 192, (g, w, h) => { const d = g.createImageData(w, h); for (let j = 0; j < h; j++) for (let i = 0; i < w; i++) { const a = fbm(i * .016 + seed, j * .03 + seed * 3, 5), e = smooth(Math.min(i, w - i) / w * 5) * smooth(Math.min(j, h - j) / h * 2.6); d.data.set([255, 255, 255, 255 * clamp((a - .34) * 2.1) * e], (j * w + i) * 4); } g.putImageData(d, 0, 0); })), group = new THREE.Group(); let base = 1;
  const all = Array.from({ length: n }, (_, i) => { const z = mix(far, near, n > 1 ? i / (n - 1) : .5), m = place(new THREE.Mesh(new THREE.PlaneGeometry(width, height), additive(map, color, opacity)), z + .3), q = { m, x: (r() - .5) * width * .4, y: y + (r() - .5) * height * .25, z, v: (r() > .5 ? 1 : -1) * (.6 + r() * .7), p: r() * 6.3 }; m.scale.x = r() > .5 ? 1 : -1; group.add(m); return q; });
  group.userData.light = v => { base = v; }; group.userData.at = t => all.forEach(q => { q.m.position.set(q.x + t * speed * q.v, q.y + Math.sin(t * .3 + q.p) * .18, q.z); q.m.material.opacity = opacity * base * (.8 + .2 * Math.sin(t * .5 + q.p)); }); return group;
}

// A soft light: sun, moon, lamp or the glow behind somebody. userData.light(v).
export function halo({ x = 0, y = 0, z = -4, size = 8, color = '#ffcf8a', core = .12, opacity = 1 } = {}) {
  const map = colorMap(makeCanvas(256, 256, g => { const d = g.createRadialGradient(128, 128, 0, 128, 128, 128); d.addColorStop(0, '#fff'); d.addColorStop(core, 'rgba(255,255,255,.85)'); d.addColorStop(Math.min(.9, core + .25), 'rgba(255,255,255,.22)'); d.addColorStop(1, 'rgba(255,255,255,0)'); g.fillStyle = d; g.fillRect(0, 0, 256, 256); })), m = place(new THREE.Mesh(new THREE.PlaneGeometry(size, size), additive(map, color, opacity)), z); m.position.set(x, y, z); m.userData.light = v => { m.material.opacity = opacity * v; }; return m;
}

// embers(source, { height, n }): a cut-out that turns into sparks. userData.at(k, t): k 0 whole .. 1 gone.
export function embers(source, { height = 4, n = 2600, color = '#ffd08a', rise = 5, seed = 5 } = {}) {
  const c = canvasOf(source), s = makeCanvas(160, Math.round(160 * c.height / c.width), (g, w, h) => g.drawImage(c, 0, 0, w, h)), px = s.getContext('2d').getImageData(0, 0, s.width, s.height).data, r = random(seed), w = height * c.width / c.height, from = [], meta = [];
  for (let i = 0; i < n * 40 && meta.length < n; i++) { const a = Math.floor(r() * s.width), b = Math.floor(r() * s.height); if (px[(b * s.width + a) * 4 + 3] > 140) { from.push((a / s.width - .5) * w, (.5 - b / s.height) * height, 0); meta.push({ up: 1 - b / s.height, v: .5 + r(), p: r() * 6.3, x: (r() - .35) * 1.6, z: (r() - .5) * 2.4 }); } }
  const geometry = new THREE.BufferGeometry(), at = new Float32Array(from), tone = new Float32Array(from.length); geometry.setAttribute('position', new THREE.BufferAttribute(at, 3)); geometry.setAttribute('color', new THREE.BufferAttribute(tone, 3));
  const dot = colorMap(makeCanvas(32, 32, g => { const d = g.createRadialGradient(16, 16, 0, 16, 16, 16); d.addColorStop(0, '#fff'); d.addColorStop(1, 'rgba(255,255,255,0)'); g.fillStyle = d; g.fillRect(0, 0, 32, 32); })), base = new THREE.Color(color), o = new THREE.Points(geometry, new THREE.PointsMaterial({ map: dot, size: height * .017, vertexColors: true, transparent: true, depthWrite: false, toneMapped: false, blending: THREE.AdditiveBlending })); o.frustumCulled = false; o.renderOrder = 1006;
  o.userData.at = (k, t) => { o.visible = k > 0 && k < 1; meta.forEach((q, i) => { const a = clamp(k * 1.9 - q.up * .9), e = a * a, f = a <= 0 ? 0 : Math.min(1, a * 9) * (1 - a); at[i * 3] = from[i * 3] + e * q.x + Math.sin(t * 2 + q.p) * .18 * a; at[i * 3 + 1] = from[i * 3 + 1] + e * rise * q.v; at[i * 3 + 2] = e * q.z; tone[i * 3] = base.r * f; tone[i * 3 + 1] = base.g * f; tone[i * 3 + 2] = base.b * f; }); geometry.attributes.position.needsUpdate = geometry.attributes.color.needsUpdate = true; }; return o;
}
// The same cut-out vanishing from the head down while the sparks leave: map it on a layer. k 0..1. color: the burning edge.
export const vanish = (layer, k, color = '#ffb85c') => { const m = layer.userData.mesh.material; if (!m.userData.cut) { m.userData.cut = { value: 0 }; m.userData.burn = { value: new THREE.Color(color) }; m.onBeforeCompile = s => { s.uniforms.cut = m.userData.cut; s.uniforms.burn = m.userData.burn; s.fragmentShader = s.fragmentShader.replace('void main() {', 'uniform float cut; uniform vec3 burn;\nfloat h2(vec2 p){return fract(sin(dot(p,vec2(127.1,311.7)))*43758.5);}\nfloat n2(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h2(i),h2(i+vec2(1,0)),f.x),mix(h2(i+vec2(0,1)),h2(i+vec2(1,1)),f.x),f.y);}\nvoid main() {').replace('#include <map_fragment>', '#include <map_fragment>\n float e = vMapUv.y + (n2(vMapUv*vec2(16.,26.))-.5)*.2 + (n2(vMapUv*60.)-.5)*.06, l = 1.12 - cut*1.3; diffuseColor.a *= smoothstep(l+.015, l-.015, e); diffuseColor.rgb += burn*smoothstep(l-.09, l, e)*step(.001,cut)*1.4;'); }; m.needsUpdate = true; } m.userData.cut.value = k; };

const buffers = new Map(), buffer = (n, W, H) => { const k = `${n}${W}x${H}`; if (!buffers.has(k)) buffers.set(k, makeCanvas(W, H)); return buffers.get(k); };
// lens(g, W, H, { split, bars, fade }): old lens over the finished picture. split: colours that part towards the edges.
export function lens(g, W, H, { split = .0035, bars = 0, fade = 0 } = {}) {
  if (split) { const a = buffer('a', W, H), b = buffer('b', W, H), q = a.getContext('2d'), p = b.getContext('2d'); q.globalCompositeOperation = 'copy'; q.drawImage(g.canvas, 0, 0); g.save(); g.globalCompositeOperation = 'source-over'; g.fillStyle = '#000'; g.fillRect(0, 0, W, H); [['#f00', 1 + split * 2], ['#0f0', 1 + split], ['#00f', 1]].forEach(([c, z]) => { p.globalCompositeOperation = 'copy'; p.drawImage(a, 0, 0); p.globalCompositeOperation = 'multiply'; p.fillStyle = c; p.fillRect(0, 0, W, H); g.globalCompositeOperation = 'lighter'; g.drawImage(b, W / 2 * (1 - z), H / 2 * (1 - z), W * z, H * z); }); g.restore(); }
  if (bars) { g.fillStyle = '#000'; g.fillRect(0, 0, W, H * bars); g.fillRect(0, H * (1 - bars), W, H * bars + 1); }
  if (fade > 0) { g.save(); g.globalAlpha = clamp(fade); g.fillStyle = '#000'; g.fillRect(0, 0, W, H); g.restore(); }
}

// Subtitle on a black plate, one to three words, as in investigation channels. groups: captionGroups(...).
export function plate(g, W, H, groups, t, { y = .77, px = W * .043, color = '#ffc21a', back = '#050505' } = {}) {
  const q = groups.findLast(x => t >= x[0].t); if (!q || t > groups.end + .12) return; const text = q.map(x => x.w).join(' ').toLocaleUpperCase();
  g.save(); g.font = `700 ${px}px Montserrat`; g.textAlign = 'center'; g.textBaseline = 'middle'; const w = g.measureText(text).width, k = Math.min(1, W * .88 / (w + px * 1.4)); g.translate(W / 2, H * y); g.scale(k, k); g.fillStyle = back; g.fillRect(-w / 2 - px * .7, -px * .92, w + px * 1.4, px * 1.84); g.fillStyle = color; g.fillText(text, 0, px * .06); g.restore();
}

// Letters of light that come out of focus into place. at, until: seconds. Returns nothing before `at`.
export function lit(g, text, t, { x, y, px = 90, at = 0, until = Infinity, color = '#fff3dc', glow = '#ffb95a', font = 'Montserrat', weight = 700, align = 'center', every = .035, spread = .02 } = {}) {
  if (t < at || t > until + .3) return; g.save(); g.globalAlpha = 1; g.font = `${weight} ${px}px "${font}"`; g.textBaseline = 'middle'; g.textAlign = 'left'; const L = [...text], gap = px * (spread + .01 * smooth((t - at) / 4)), wide = L.reduce((a, c) => a + g.measureText(c).width + gap, -gap), out = clamp((until - t) / .3 + 1); let p = align === 'center' ? x - wide / 2 : x;
  L.forEach((c, i) => { const k = smooth((t - at - i * every) / .3), w = g.measureText(c).width; if (k > 0) { g.globalAlpha = k * out; g.shadowColor = glow; g.shadowBlur = px * mix(.9, .3, k); g.filter = k < 1 ? `blur(${(1 - k) * px * .12}px)` : 'none'; g.fillStyle = color; g.fillText(c, p, y); } p += w + gap; }); g.restore();
}
