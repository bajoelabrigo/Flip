// Shared pieces: easing, textures, noise, shot timing and a film camera that averages several
// exposures per frame (real depth of field, motion blur and soft shadows).
import * as THREE from 'three';

// Seeded random numbers: the same seed always gives the same sequence. Never use Math.random().
export const random = s => { let a = s >>> 0; return () => { a = a + 0x6D2B79F5 | 0; let t = Math.imul(a ^ a >>> 15, 1 | a); t = t + Math.imul(t ^ t >>> 7, 61 | t) ^ t; return ((t ^ t >>> 14) >>> 0) / 4294967296; }; };
export const makeCanvas = (w, h, f) => { const c = document.createElement('canvas'); c.width = w; c.height = h; f?.(c.getContext('2d', { willReadFrequently: false }), w, h); return c; };

export const clamp = (x, a = 0, b = 1) => Math.min(b, Math.max(a, x));
export const smooth = x => { x = clamp(x); return x * x * (3 - 2 * x); };
export const mix = (a, b, k) => a + (b - a) * k;
export const ramp = (x, a, b) => smooth((x - a) / (b - a));
export const spring = x => x <= 0 ? 0 : 1 - Math.exp(-7 * x) * Math.cos(11 * x);
export const colorMap = (c, rep) => { const t = new THREE.CanvasTexture(c); t.colorSpace = THREE.SRGBColorSpace; t.anisotropy = 8; if (rep) { t.wrapS = t.wrapT = THREE.RepeatWrapping; t.repeat.set(...rep); } return t; };
export const dataMap = (c, rep) => { const t = colorMap(c, rep); t.colorSpace = THREE.NoColorSpace; return t; };

// Natural noise for terrain, paper and wood grain: soft (fbm) and with ridges.
const table = (() => { const r = random(4242); return Float32Array.from({ length: 65536 }, () => r()); })();
const val = (x, y) => { const X = Math.floor(x), Y = Math.floor(y), a = x - X, b = y - Y, u = a * a * (3 - 2 * a), v = b * b * (3 - 2 * b), q = (i, j) => table[((X + i) & 255) + (((Y + j) & 255) << 8)]; return mix(mix(q(0, 0), q(1, 0), u), mix(q(0, 1), q(1, 1), u), v); };
export const fbm = (x, y, n = 5) => { let s = 0, a = .5, t = 0; for (let i = 0; i < n; i++) { s += a * val(x, y); t += a; a *= .5; x = x * 2.03 + 17.3; y = y * 2.03 + 9.1; } return s / t; };
export const ridge = (x, y, n = 5) => { let s = 0, a = .5, t = 0; for (let i = 0; i < n; i++) { s += a * (1 - Math.abs(2 * val(x, y) - 1)); t += a; a *= .5; x = x * 2.03 + 11.7; y = y * 2.03 + 5.3; } return s / t; };

// Shots: [{ id, start }...] in seconds plus the total. at(t) -> { id, shot, s: seconds into it,
// k: 0..1 along it, length, from, to }. Keep `place` inside one shot by clamping to from..to.
export function timeline(shots, duration) {
  const list = shots.map((q, i) => ({ ...q, end: shots[i + 1]?.start ?? duration }));
  return { duration, shots: list, at(t) { const q = list.findLast(x => t >= x.start) ?? list[0], length = q.end - q.start; return { id: q.id, shot: q, s: t - q.start, k: clamp((t - q.start) / length), length, from: q.start, to: q.end - 1e-4 }; } };
}

export function makeRenderer(W, H) {
  const gl = new THREE.WebGLRenderer({ antialias: true, preserveDrawingBuffer: true, alpha: !!globalThis.flip?.transparent });
  gl.setPixelRatio(1); gl.setSize(W, H); gl.shadowMap.enabled = true; gl.shadowMap.type = THREE.PCFShadowMap;
  gl.toneMapping = THREE.ACESFilmicToneMapping;
  return gl;
}

// Averages `n` exposures of one frame. `place(tt, j)` must set the whole scene for the instant tt.
// cinema(scene, camera, t, place, { n, shutter, lights }). camera.userData = { target: Vector3,
// aperture: lens size (0 = everything sharp), focus?: distance }. light.userData.size softens shadows.
export function cinemaCamera(gl, W, H) {
  const o = { type: THREE.HalfFloatType }, shot = new THREE.WebGLRenderTarget(W, H, { ...o, samples: 4 }), sum = new THREE.WebGLRenderTarget(W, H, { type: THREE.FloatType });
  const quad = new THREE.Mesh(new THREE.PlaneGeometry(2, 2)), flat = new THREE.Scene().add(quad), ort = new THREE.OrthographicCamera(-1, 1, 1, -1, 0, 1); quad.frustumCulled = false;
  const vs = 'varying vec2 v;void main(){v=uv;gl_Position=vec4(position.xy,0.,1.);}';
  const addPass = new THREE.ShaderMaterial({ vertexShader: vs, fragmentShader: 'varying vec2 v;uniform sampler2D a;uniform float p;void main(){gl_FragColor=vec4(min(texture2D(a,v).rgb,vec3(12.))*p,1.);}', uniforms: { a: { value: shot.texture }, p: { value: 1 } }, blending: THREE.CustomBlending, blendSrc: THREE.OneFactor, blendDst: THREE.OneFactor, depthTest: false, depthWrite: false });
  const endPass = new THREE.ShaderMaterial({ vertexShader: vs, fragmentShader: 'varying vec2 v;uniform sampler2D a;void main(){gl_FragColor=vec4(texture2D(a,v).rgb,1.);\n#include <tonemapping_fragment>\n#include <colorspace_fragment>\n}', uniforms: { a: { value: sum.texture } }, depthTest: false, depthWrite: false });
  const d = new THREE.Vector3(), u = new THREE.Vector3(), p0 = new THREE.Vector3();
  return (scene, cam, t, place, { n = 16, shutter = .5 / 30, lights = [], cuts = [] } = {}) => {
    if (globalThis.flip?.draft) n = Math.min(n, 5); if (globalThis.flip?.quick) n = Math.min(n, 2);
    gl.setRenderTarget(sum); gl.setClearColor(0, 1); gl.clear();
    for (let i = 0; i < n; i++) {
      const tt = t + (i / n - .5) * shutter; place(cuts.some(c => (tt < c) !== (t < c - 1e-4)) ? t + 1e-4 : tt, i);   // no exposure from the other side of a cut
      const { target, aperture = 0, focus } = cam.userData, r = Math.sqrt((i + .5) / n) * aperture, a = i * 2.39996323;
      cam.lookAt(target); cam.updateMatrixWorld(); p0.copy(cam.position);
      const focal = d.subVectors(target, p0).normalize().multiplyScalar(focus ?? p0.distanceTo(target)).add(p0).clone();
      d.setFromMatrixColumn(cam.matrixWorld, 0); u.setFromMatrixColumn(cam.matrixWorld, 1);
      cam.position.addScaledVector(d, Math.cos(a) * r).addScaledVector(u, Math.sin(a) * r); cam.lookAt(focal);
      const l0 = lights.map(l => l.position.clone()); lights.forEach((l, q) => { const s = l.userData.size ?? .3; l.position.x += Math.cos(a * 1.7 + q) * s * Math.sqrt((i + .5) / n); l.position.z += Math.sin(a * 1.7 + q) * s * Math.sqrt((i + .5) / n); });
      gl.setRenderTarget(shot); gl.render(scene, cam); cam.position.copy(p0); lights.forEach((l, q) => l.position.copy(l0[q]));
      addPass.uniforms.p.value = 1 / n; quad.material = addPass; gl.setRenderTarget(sum); gl.autoClear = false; gl.render(flat, ort); gl.autoClear = true;
    }
    quad.material = endPass; gl.setRenderTarget(null); gl.render(flat, ort);
  };
}

const grains = new Map();
// Copies the WebGL picture into the 2D canvas `g` with light bloom, vignette and film grain.
export function finish(g, gl, W, H, t, { glow = .35, contrast = 1.9, vignette = .4, grain = .06 } = {}) {
  g.globalCompositeOperation = 'source-over'; g.globalAlpha = 1; g.drawImage(gl.domElement, 0, 0, W, H);
  if (glow) { g.save(); g.globalCompositeOperation = 'screen'; g.globalAlpha = glow; g.filter = `brightness(.62) contrast(${contrast}) blur(${H / 42}px)`; g.drawImage(gl.domElement, 0, 0, W, H); g.restore(); }
  if (vignette) { const v = g.createRadialGradient(W / 2, H / 2, Math.min(W, H) * .35, W / 2, H / 2, Math.hypot(W, H) * .56); v.addColorStop(0, 'rgba(0,0,0,0)'); v.addColorStop(1, `rgba(0,0,0,${vignette})`); g.fillStyle = v; g.fillRect(0, 0, W, H); }
  if (grain) {
    const q = Math.round(t * 30) % 6; if (!grains.has(q)) grains.set(q, makeCanvas(512, 512, (c, w, h) => { const d = c.createImageData(w, h), r = random(90 + q); for (let i = 0; i < d.data.length; i += 4) { d.data[i] = d.data[i + 1] = d.data[i + 2] = r() * 255; d.data[i + 3] = 255; } c.putImageData(d, 0, 0); }));
    g.save(); g.globalCompositeOperation = 'overlay'; g.globalAlpha = grain; g.fillStyle = g.createPattern(grains.get(q), 'repeat'); g.fillRect(0, 0, W, H); g.restore();
  }
}

// Splits a spoken line into caption groups of one to three words spread over from..to. When the
// real word times are known (get_transcript), pass them instead: words = [{ w, t }...].
export function captionGroups(line, from, to, { max = 3, chars = 14 } = {}) {
  let words = line; if (typeof line === 'string') { const w = line.trim().split(/\s+/), weight = w.map(x => x.length + 2), all = weight.reduce((a, b) => a + b, 0); let at = 0; words = w.map((x, i) => { const t = from + (to - from) * at / all; at += weight[i]; return { w: x, t }; }); }
  const out = []; let g = []; for (const q of words) { g.push(q); if (g.length === max || /[,.!?]$/.test(q.w) || g.map(x => x.w).join(' ').length > chars - 1) { out.push(g); g = []; } } if (g.length) out.push(g); out.end = to; return out;
}

// Draws the group being spoken at t. { px, y: 0..1, font, weight, color, active, outline, pop }
export function caption(g, W, H, groups, t, { px = 84, y = .78, font = 'Poppins', weight = 900, color = '#fff', active, outline = 18, pop = true } = {}) {
  const gr = groups.findLast(q => t >= q[0].t); if (!gr || t > groups.end + .15) return;
  const z = pop ? .86 + .14 * clamp(spring((t - gr[0].t) * 3.5), 0, 1.15) : 1; g.save(); g.translate(W / 2, H * y); g.scale(z, z); g.font = `${weight} ${px}px ${font}`; g.textBaseline = 'middle'; g.lineJoin = 'round'; g.textAlign = 'left';
  const gap = px * .28, an = gr.map(q => g.measureText(q.w).width), tot = an.reduce((a, b) => a + b + gap, -gap), fit = Math.min(1, W * .9 / tot); g.scale(fit, fit); let x = -tot / 2;
  g.shadowColor = 'rgba(0,0,0,.55)'; g.shadowBlur = px * .22; g.shadowOffsetY = px * .06; if (outline) { g.strokeStyle = '#0d0b10'; g.lineWidth = outline; gr.forEach((q, i) => { g.strokeText(q.w, x, 0); x += an[i] + gap; }); g.shadowColor = 'transparent'; }
  x = -tot / 2; gr.forEach((q, i) => { g.fillStyle = active && t >= q.t && (i === gr.length - 1 || t < gr[i + 1].t) ? active : color; g.fillText(q.w, x, 0); x += an[i] + gap; }); g.restore();
}
