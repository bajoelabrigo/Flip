// Photo collage: cut-out pictures at different distances, a camera that travels between them,
// particles, words that rise into place and an iris that opens the next shot.
import * as THREE from 'three';
import { clamp, colorMap, makeCanvas, random, smooth } from 'flip/common.js';

// A picture passed in `assets`: await picture(asset('street.jpg')).
export const picture = url => new Promise((done, bad) => { const i = new Image(); i.onload = () => done(i); i.onerror = () => bad(new Error(`The picture could not be read: ${url.split('/').pop()}`)); i.src = url; });

const toCanvas = s => s instanceof HTMLCanvasElement ? s : makeCanvas(s.naturalWidth, s.naturalHeight, g => g.drawImage(s, 0, 0));

// layer(source, { height, x, y, z, foot, shadow, light }): one cut-out facing the camera. source: picture
// or canvas with transparency. z: distance, 0 is the subject, negative is behind. y: its centre, or its
// lower edge with foot: true. shadow: 0..1, a soft copy behind it. userData.turn(angle) tilts it like card.
export function layer(source, { height = 4, x = 0, y = 0, z = 0, foot = false, shadow = .45, light = 1 } = {}) {
  const c = toCanvas(source), w = height * c.width / c.height, group = new THREE.Group(), geometry = new THREE.PlaneGeometry(w, height), order = 1000 + z * 10;
  if (shadow) { const s = makeCanvas(256, Math.max(2, Math.round(256 * c.height / c.width)), (g, a, b) => { g.filter = 'blur(7px)'; g.drawImage(c, a * .1, b * .1, a * .8, b * .8); g.filter = 'none'; g.globalCompositeOperation = 'source-in'; g.fillStyle = '#000'; g.fillRect(0, 0, a, b); }); const m = new THREE.Mesh(new THREE.PlaneGeometry(w * 1.25, height * 1.25), new THREE.MeshBasicMaterial({ map: colorMap(s), transparent: true, opacity: shadow, depthWrite: false, toneMapped: false })); m.position.set(height * .03, -height * .035, -.05); m.renderOrder = order - 1; group.add(m); }
  const material = new THREE.MeshBasicMaterial({ map: colorMap(c), transparent: true, depthWrite: false, toneMapped: false, side: THREE.DoubleSide }); material.color.setScalar(light); const mesh = new THREE.Mesh(geometry, material); mesh.renderOrder = order; group.add(mesh);
  group.position.set(x, foot ? y + height / 2 : y, z); group.userData = { mesh, width: w, height, light: v => material.color.setScalar(v), turn: a => { group.rotation.z = a; } }; return group;
}

// Snow, dust or sparks through the whole depth. userData.at(t) places them.
export function particles(n = 160, { width = 14, height = 14, near = 5, far = -14, size = .05, fall = 1.1, drift = .4, color = '#fff', opacity = .8, seed = 1 } = {}) {
  const r = random(seed), dot = colorMap(makeCanvas(64, 64, g => { const d = g.createRadialGradient(32, 32, 0, 32, 32, 32); d.addColorStop(0, '#fff'); d.addColorStop(.4, 'rgba(255,255,255,.8)'); d.addColorStop(1, 'rgba(255,255,255,0)'); g.fillStyle = d; g.fillRect(0, 0, 64, 64); })), all = Array.from({ length: n }, () => ({ x: (r() - .5) * width, y: r() * height, z: far + (near - far) * r(), v: .6 + r() * .8, p: r() * 6.3, s: size * (.6 + r()) })), g = new THREE.Group(), geometry = new THREE.PlaneGeometry(1, 1), material = new THREE.MeshBasicMaterial({ map: dot, color, transparent: true, opacity, depthWrite: false, toneMapped: false });
  for (const q of all) { const m = new THREE.Mesh(geometry, material); m.scale.setScalar(q.s); m.renderOrder = 1000 + q.z * 10; g.add(m); }
  g.userData.at = t => all.forEach((q, i) => { const y = q.y - t * fall * q.v; g.children[i].position.set(q.x + Math.sin(t * .9 + q.p) * drift, ((y % height) + height) % height - height / 2, q.z); }); return g;
}

// Torn paper: a cream sheet with fibres and a ragged edge. draw(g, w, h) writes on it.
export function paper(w, h, { color = '#e9dcc0', seed = 1, edge = 14, draw } = {}) {
  const r = random(seed); return makeCanvas(w, h, g => {
    g.beginPath(); const side = (x0, y0, x1, y1) => { const n = Math.ceil(Math.hypot(x1 - x0, y1 - y0) / 9); for (let i = 0; i < n; i++) { const k = i / n; g.lineTo(x0 + (x1 - x0) * k + (r() - .5) * edge * .7, y0 + (y1 - y0) * k + (r() - .5) * edge * .7); } }; side(edge, edge, w - edge, edge); side(w - edge, edge, w - edge, h - edge); side(w - edge, h - edge, edge, h - edge); side(edge, h - edge, edge, edge); g.closePath(); g.fillStyle = '#fbf5e6'; g.fill(); g.save(); g.clip(); g.fillStyle = color; g.fillRect(edge * 1.3, edge * 1.3, w - edge * 2.6, h - edge * 2.6);
    for (let i = 0; i < w * h / 700; i++) { g.globalAlpha = r() * .09; g.fillStyle = r() > .5 ? '#6b4d25' : '#fff'; g.fillRect(r() * w, r() * h, 1 + r() * 14, 1); } g.globalAlpha = 1; draw?.(g, w, h); g.restore();
  });
}

// Opens `next` (a canvas of the same size) in a circle over what `g` already shows. k: 0..1.
export function iris(g, next, W, H, x, y, k) {
  if (k <= 0) return; const r = smooth(k) * Math.hypot(Math.max(x, W - x), Math.max(y, H - y)); g.save(); g.beginPath(); g.arc(x, y, r, 0, 7); g.clip(); g.drawImage(next, 0, 0); g.restore();
  if (k < 1) { g.save(); g.beginPath(); g.arc(x, y, r, 0, 7); g.strokeStyle = 'rgba(0,0,0,.45)'; g.lineWidth = Math.min(W, H) * .012; g.stroke(); g.restore(); }
}

// Where a world point falls on the picture, in pixels: aim the iris with it.
export const onPicture = (point, camera, W, H) => { const p = point.clone().project(camera); return [(p.x + 1) / 2 * W, (1 - p.y) / 2 * H]; };

// Words that rise one by one. lines: [{ text, at, color?, accent? }]; *word* is set in the accent face.
export function risingWords(g, lines, t, { x, y, px = 90, gap = 1.12, font = 'Montserrat', weight = 700, color = '#f3ebdd', accent = '#f2b45c', every = .12, until = Infinity } = {}) {
  if (t >= until) return; g.save(); g.textAlign = 'left'; g.textBaseline = 'alphabetic'; g.globalAlpha = clamp((until - t) / .25);
  lines.forEach((l, n) => { let at = x; l.text.split(' ').forEach((raw, i) => { const strong = /^\*.*\*[.,!?]?$/.test(raw), w = raw.replaceAll('*', ''), k = smooth((t - l.at - i * every) / .38), size = l.px ?? px, base = y + n * px * gap; g.font = strong ? `italic 700 ${size * 1.06}px "Playfair Display"` : `${weight} ${size}px ${font}`; const width = g.measureText(w + ' ').width; if (k > 0) { g.save(); g.beginPath(); g.rect(at - size * .3, base - size * 1.15, width + size * .6, size * 1.5); g.clip(); g.fillStyle = strong ? l.accent ?? accent : l.color ?? color; g.shadowColor = 'rgba(0,0,0,.6)'; g.shadowBlur = size * .25; g.fillText(w, at, base + (1 - k) * size * 1.4); g.restore(); } at += width; }); }); g.restore();
}
