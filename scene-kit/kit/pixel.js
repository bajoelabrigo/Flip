// Pixel-art look for 3D: a small picture with few colours and a dither, enlarged without smoothing.
import * as THREE from 'three';
import { clamp, makeCanvas } from 'flip/common.js';

const BAYER = [0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5];
const steps = new THREE.DataTexture(new Uint8Array([70, 125, 195, 255]), 4, 1, THREE.RedFormat); steps.minFilter = steps.magFilter = THREE.NearestFilter; steps.needsUpdate = true;
export const toon = color => new THREE.MeshToonMaterial({ color, gradientMap: steps });

const ink = new THREE.MeshBasicMaterial({ color: '#0c0a1c', side: THREE.BackSide });
ink.onBeforeCompile = s => { s.vertexShader = s.vertexShader.replace('#include <begin_vertex>', 'vec3 transformed = position + normalize(normal) * .045;'); };
// A mesh with a dark outline around it.
export function outlined(geometry, material) { const o = new THREE.Mesh(geometry, material); o.castShadow = o.receiveShadow = true; o.add(new THREE.Mesh(geometry, ink)); return o; }

// pixelScreen(width, height, scale): draw on `g` (small, w x h) and call show() to fill `canvas`.
export function pixelScreen(W, H, scale = 4) {
  const w = Math.round(W / scale), h = Math.round(H / scale), small = makeCanvas(w, h), canvas = makeCanvas(W, H), g = small.getContext('2d', { willReadFrequently: true }), G = canvas.getContext('2d'); g.imageSmoothingEnabled = G.imageSmoothingEnabled = false;
  const letters = new Map(), ACCENTS = { Á: 'A', É: 'E', Í: 'I', Ó: 'O', Ú: 'U' };
  const letter = (s, c) => { const key = s + c; if (!letters.has(key)) letters.set(key, makeCanvas(Math.max(1, s.length * 8), 12, (q, a, b) => { q.font = '8px "Press Start 2P"'; q.textBaseline = 'alphabetic'; q.fillStyle = c; [...s].forEach((x, i) => { q.fillText(ACCENTS[x] ?? x, i * 8, 11); if (ACCENTS[x]) { q.fillRect(i * 8 + 4, 1, 2, 1); q.fillRect(i * 8 + 3, 2, 2, 1); } }); const d = q.getImageData(0, 0, a, b); for (let i = 3; i < d.data.length; i += 4) d.data[i] = d.data[i] > 110 ? 255 : 0; q.putImageData(d, 0, 0); })); return letters.get(key); };
  const rect = (x, y, a, b, c) => { g.fillStyle = c; g.fillRect(Math.round(x), Math.round(y), Math.round(a), Math.round(b)); };
  return {
    canvas, g, w, h, rect,
    // Capitals read best. size: whole number of small pixels per dot.
    text(s, x, y, color = '#fff', size = 1, centred = true) { const l = letter(s, color); g.drawImage(l, Math.round(centred ? x - l.width * size / 2 : x), Math.round(y), l.width * size, l.height * size); },
    panel(x, y, a, b, fill = '#fff3d6', edge = '#f0a524') { rect(x - 2, y - 2, a + 4, b + 4, '#0c0a1c'); rect(x, y, a, b, edge); rect(x + 1, y + 1, a - 2, b - 2, fill); },
    // Puts the WebGL picture (rendered at w x h) in the drawing.
    picture(gl) { g.drawImage(gl.domElement, 0, 0, w, h); },
    // Fewer colours with an ordered dither. Call it before the text, so letters stay clean.
    dither(levels = 10, amount = 22) { const d = g.getImageData(0, 0, w, h), D = d.data; for (let y = 0; y < h; y++) for (let x = 0; x < w; x++) { const o = (y * w + x) * 4, u = (BAYER[(y & 3) * 4 + (x & 3)] / 16 - .5) * amount; for (let n = 0; n < 3; n++) D[o + n] = Math.round(clamp((D[o + n] + u) / 255) * (levels - 1)) / (levels - 1) * 255; D[o + 3] = 255; } g.putImageData(d, 0, 0); },
    show() { G.drawImage(small, 0, 0, W, H); },
  };
}
