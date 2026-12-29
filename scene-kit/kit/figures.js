// Our own drawings, so that no scene depends on the emoji or icon font of a computer: icons, reactions
// and people. Everything is drawn on a 2D canvas, centred on x, y.
import { clamp, mix } from './common.js';

// ---- Icons ---- on a square of 24, line of 2. A path between ! is filled instead of outlined.
const ICONS = {
  heart: 'M12 20.4C4.6 14.6 2.6 11.6 2.6 8.3A4.9 4.9 0 0 1 12 6.3a4.9 4.9 0 0 1 9.4 2c0 3.3-2 6.3-9.4 12.1Z',
  star: 'M12 2.8l2.8 5.9 6.4.9-4.7 4.5 1.2 6.4L12 17.4l-5.7 3.1 1.2-6.4L2.8 9.6l6.4-.9Z', chat: 'M5 4h14a2.4 2.4 0 0 1 2.4 2.4v8A2.4 2.4 0 0 1 19 16.8h-7.4L6.8 21v-4.2H5a2.4 2.4 0 0 1-2.4-2.4v-8A2.4 2.4 0 0 1 5 4Z',
  share: 'M8.4 10.6l7.2-4.1M8.4 13.4l7.2 4.1M6 14.8a2.8 2.8 0 1 0 0-5.6 2.8 2.8 0 0 0 0 5.6ZM18 8a2.8 2.8 0 1 0 0-5.6A2.8 2.8 0 0 0 18 8ZM18 21.6a2.8 2.8 0 1 0 0-5.6 2.8 2.8 0 0 0 0 5.6Z',
  play: '!M7.5 4.2v15.6a1 1 0 0 0 1.5.9l12.2-7.8a1 1 0 0 0 0-1.8L9 3.3a1 1 0 0 0-1.5.9Z', pause: '!M6 4h4v16H6ZM14 4h4v16h-4Z', check: 'M4.5 12.8l5 5L19.8 6.6', close: 'M6 6l12 12M18 6L6 18', plus: 'M12 5v14M5 12h14', minus: 'M5 12h14',
  search: 'M10.8 17.6a6.8 6.8 0 1 0 0-13.6 6.8 6.8 0 0 0 0 13.6ZM15.8 15.8L21 21', home: 'M3.4 11.2L12 3.6l8.6 7.6M5.6 9.4V20h12.8V9.4M10 20v-5.6h4V20', bell: 'M5.6 16.6c1.4-1.6 1.6-3 1.6-6.2a4.8 4.8 0 0 1 9.6 0c0 3.2.2 4.6 1.6 6.2ZM10.2 19.6a2 2 0 0 0 3.6 0',
  user: 'M12 11.4a4.2 4.2 0 1 0 0-8.4 4.2 4.2 0 0 0 0 8.4ZM4 21c.4-4.4 3.4-6.6 8-6.6s7.6 2.2 8 6.6', users: 'M9 11a3.8 3.8 0 1 0 0-7.6A3.8 3.8 0 0 0 9 11ZM2 20c.3-4 2.9-6 7-6s6.7 2 7 6M16 3.8a3.8 3.8 0 0 1 0 6.9M18.4 14.5c2.2.8 3.4 2.6 3.6 5.5',
  camera: 'M4.6 7h3L9.2 4.4h5.6L16.4 7h3A1.8 1.8 0 0 1 21.2 8.8v9A1.8 1.8 0 0 1 19.4 19.6H4.6A1.8 1.8 0 0 1 2.8 17.8v-9A1.8 1.8 0 0 1 4.6 7ZM12 16.4a3.6 3.6 0 1 0 0-7.2 3.6 3.6 0 0 0 0 7.2Z', video: 'M4 6h9.6A1.8 1.8 0 0 1 15.4 7.8v8.4A1.8 1.8 0 0 1 13.6 18H4A1.8 1.8 0 0 1 2.2 16.2V7.8A1.8 1.8 0 0 1 4 6ZM15.4 10.8l6-3.6v9.6l-6-3.6',
  image: 'M4.6 4h14.8A1.8 1.8 0 0 1 21.2 5.8v12.4A1.8 1.8 0 0 1 19.4 20H4.6A1.8 1.8 0 0 1 2.8 18.2V5.8A1.8 1.8 0 0 1 4.6 4ZM3 17l5.4-5.4 4.2 4.2 2.8-2.8 5.6 5.6M15.8 9.2a1.2 1.2 0 1 0 0-2.4 1.2 1.2 0 0 0 0 2.4Z',
  music: 'M9 17.6V5.2l11-2.2v12.4M6.2 20.4a2.8 2.8 0 1 0 0-5.6 2.8 2.8 0 0 0 0 5.6ZM17.2 18.2a2.8 2.8 0 1 0 0-5.6 2.8 2.8 0 0 0 0 5.6Z', mic: 'M12 14.4a3.4 3.4 0 0 0 3.4-3.4V6A3.4 3.4 0 0 0 8.6 6v5a3.4 3.4 0 0 0 3.4 3.4ZM5.4 11a6.6 6.6 0 0 0 13.2 0M12 17.6V21',
  sound: 'M4 9.4h3.4L12 5v14l-4.6-4.4H4ZM15.4 9a4.2 4.2 0 0 1 0 6M18 6.4a8 8 0 0 1 0 11.2', book: 'M12 6.2C10 4.7 7 4.2 3 4.4v14c4-.2 7 .3 9 1.8 2-1.5 5-2 9-1.8v-14c-4-.2-7 .3-9 1.8ZM12 6.2v14', cross: '!M10 2.6h4v5.6h5.4v4H14v9.2h-4v-9.2H4.6v-4H10Z',
  flame: 'M12 2.8c.6 4 5.8 6 5.8 11.6a5.8 5.8 0 0 1-11.6 0c0-2.6 1.4-4 2.4-5.6.8 1.2 1.4 1.8 2.2 2.2C11.6 8.6 11 5.4 12 2.8Z', sun: 'M12 16.4a4.4 4.4 0 1 0 0-8.8 4.4 4.4 0 0 0 0 8.8ZM12 2v2.4M12 19.6V22M2 12h2.4M19.6 12H22M4.9 4.9l1.7 1.7M17.4 17.4l1.7 1.7M4.9 19.1l1.7-1.7M17.4 6.6l1.7-1.7', moon: 'M20 14.4A8.4 8.4 0 1 1 9.6 4a6.8 6.8 0 0 0 10.4 10.4Z',
  cloud: 'M7 18.6a4.4 4.4 0 0 1-.4-8.8 5.8 5.8 0 0 1 11.2 1.4 3.8 3.8 0 0 1-.4 7.4Z', clock: 'M12 21a9 9 0 1 0 0-18 9 9 0 0 0 0 18ZM12 7v5.4l3.6 2', calendar: 'M4.6 5.4h14.8v14.8H4.6ZM4.6 10h14.8M8.4 3v4.4M15.6 3v4.4', pin: 'M12 21.4c5-5.2 7-8.4 7-11.6a7 7 0 0 0-14 0c0 3.2 2 6.4 7 11.6ZM12 12.4a2.6 2.6 0 1 0 0-5.2 2.6 2.6 0 0 0 0 5.2Z',
  phone: 'M7.6 2.6h8.8A1.6 1.6 0 0 1 18 4.2v15.6a1.6 1.6 0 0 1-1.6 1.6H7.6A1.6 1.6 0 0 1 6 19.8V4.2A1.6 1.6 0 0 1 7.6 2.6ZM10.6 18.6h2.8', laptop: 'M5 5h14v10.4H5ZM2.4 19h19.2', gear: 'M10.2 5.1L10.4 2.5L13.6 2.5L13.8 5.1L15.6 5.9L17.5 4.2L19.8 6.5L18.1 8.4L18.9 10.2L21.5 10.4L21.5 13.6L18.9 13.8L18.1 15.6L19.8 17.5L17.5 19.8L15.6 18.1L13.8 18.9L13.6 21.5L10.4 21.5L10.2 18.9L8.4 18.1L6.5 19.8L4.2 17.5L5.9 15.6L5.1 13.8L2.5 13.6L2.5 10.4L5.1 10.2L5.9 8.4L4.2 6.5L6.5 4.2L8.4 5.9ZM12 15.2a3.2 3.2 0 1 0 0-6.4 3.2 3.2 0 0 0 0 6.4Z', lock: 'M5.6 10.6h12.8v10H5.6ZM8.2 10.6V7.4a3.8 3.8 0 0 1 7.6 0v3.2',
  download: 'M12 3.6v11.6M6.8 10.4l5.2 5.2 5.2-5.2M4 20.4h16', upload: 'M12 16V4.4M6.8 9.2L12 4l5.2 5.2M4 20.4h16', arrow: 'M4 12h15.4M13 5.4l6.6 6.6-6.6 6.6', bolt: '!M13.6 2.2L4.4 13.4h6L9.2 21.8l10.4-12.6h-6.8Z', gift: 'M4 11h16v9.6H4ZM2.8 7.2h18.4V11H2.8ZM12 7.2v13.4M12 7.2C9 7.2 7 6 7.4 4.2 8 2.2 11.4 2.8 12 7.2ZM12 7.2c3 0 5-1.2 4.6-3C16 2.2 12.6 2.8 12 7.2Z',
  cart: 'M2.6 4h2.8l2.4 11.2h10.6L20.8 7H6M9.2 20.2a.8.8 0 1 0 0-1.6.8.8 0 0 0 0 1.6ZM17 20.2a.8.8 0 1 0 0-1.6.8.8 0 0 0 0 1.6Z', chart: 'M4 20.4h16.4M6.8 20V13M12 20V8.4M17.2 20V4', scissors: 'M6.2 9a2.8 2.8 0 1 0 0-5.6A2.8 2.8 0 0 0 6.2 9ZM6.2 20.6a2.8 2.8 0 1 0 0-5.6 2.8 2.8 0 0 0 0 5.6ZM8.4 7.8L20.4 18M8.4 16.2L20.4 6', globe: 'M12 21a9 9 0 1 0 0-18 9 9 0 0 0 0 18ZM3 12h18M12 3c3 2.6 4 5.6 4 9s-1 6.4-4 9c-3-2.6-4-5.6-4-9s1-6.4 4-9Z', mail: 'M3.4 5.4h17.2v13.2H3.4ZM3.8 6l8.2 7 8.2-7',
  trophy: 'M7.4 3.6h9.2v5.8a4.6 4.6 0 0 1-9.2 0ZM7.4 5.2H4c0 3 1.2 4.8 3.8 5.2M16.6 5.2H20c0 3-1.2 4.8-3.8 5.2M12 14v4M8 20.4h8M9.6 18h4.8', text: 'M5 6.6V4.6h14v2M12 4.6v15M9 19.6h6', wand: 'M4 20L15 9M14 4v3M12.5 5.5h3M19.5 9.5v3M18 11h3M18.4 3.6l.01.01',
};
export const iconNames = Object.keys(ICONS);
const paths = new Map();
// icon(g, 'heart', x, y, 80, '#ff3b5c', { fill: true, line: 2, k: 1 }). k from 0 to 1 draws it as with a pen.
export function icon(g, name, x, y, size, color = '#ffffff', { fill = false, line = 2, k = 1, turn = 0 } = {}) {
  const d = ICONS[name]; if (!d) throw new Error(`icon "${name}" is not one of ${iconNames.join(', ')}`); if (k <= 0 || size <= 0) return;
  if (!paths.has(name)) paths.set(name, new Path2D(d.replace('!', ''))); const p = paths.get(name), solid = d[0] === '!';
  g.save(); g.translate(x, y); g.rotate(turn); g.scale(size / 24, size / 24); g.translate(-12, -12); g.lineJoin = g.lineCap = 'round'; g.lineWidth = line; g.strokeStyle = g.fillStyle = color;
  if (k < 1) { g.setLineDash([90 * k, 200]); g.stroke(p); g.setLineDash([]); if (solid || fill) { g.globalAlpha *= clamp(k * 3 - 2); g.fill(p); } } else { if (solid || fill) g.fill(p); if (solid) g.lineWidth = 1; g.stroke(p); }
  g.restore();
}

// ---- Reactions ---- love, like, pray, joy, wow, sad, fire, party, clap. badge: white disc behind.
export const reactionNames = ['love', 'like', 'pray', 'joy', 'wow', 'sad', 'fire', 'party', 'clap'];
export function reaction(g, name, x, y, size, { badge = true, turn = 0, skin = '#ffc83d', t = 0 } = {}) {
  if (!reactionNames.includes(name)) throw new Error(`reaction "${name}" is not one of ${reactionNames.join(', ')}`); if (size <= 0) return;
  const S = size / 100, dark = '#c98a10', path = (c, d) => { g.fillStyle = c; g.fill(new Path2D(d)); }, ink = (c, w, d) => { g.strokeStyle = c; g.lineWidth = w; g.stroke(new Path2D(d)); }; g.save(); g.translate(x, y); g.rotate(turn); g.scale(S, S); g.lineCap = g.lineJoin = 'round';
  if (badge) { g.save(); g.shadowColor = 'rgba(20,26,51,.32)'; g.shadowBlur = 12 * S; g.shadowOffsetY = 4 * S; g.fillStyle = '#fff'; g.beginPath(); g.arc(0, 0, 50, 0, 7); g.fill(); g.restore(); g.scale(.7, .7); }
  const face = () => { const c = g.createRadialGradient(-12, -18, 6, 0, 0, 50); c.addColorStop(0, '#ffe168'); c.addColorStop(1, '#ffb91f'); g.fillStyle = c; g.beginPath(); g.arc(0, 0, 48, 0, 7); g.fill(); };
  if (name === 'love') { g.scale(4.1, 4.1); g.translate(-12, -12); path('#f5304e', ICONS.heart); g.globalAlpha *= .5; ink('#ffffff', 1.5, 'M5.6 8.4a2.2 2.2 0 0 1 1.7-2'); }
  if (name === 'like') { path('#2e6cf0', 'M-46 -2h18v44h-18Z'); path(skin, 'M-24 0C-14 -6 -8 -18 -6 -36C-4 -48 12 -46 12 -30C12 -22 10 -16 8 -10H32C44 -10 44 4 36 6C44 8 42 20 34 21C40 24 37 34 30 34C34 39 30 44 24 44H-8C-16 44 -20 40 -24 40Z'); ink(dark, 3, 'M36 6H22M34 21H22M30 34H20'); }
  if (name === 'pray') { for (const s of [-1, 1]) { g.save(); g.scale(s, 1); path('#7a5cf0', 'M8 26L30 14L46 40L22 50Z'); path(skin, 'M2 -46C9 -46 11 -38 12 -28L16 -4C20 0 30 12 32 18L14 32C6 26 2 20 2 10Z'); ink(dark, 3, 'M2 -44V12'); g.restore(); } for (let i = 0; i < 3; i++) { const a = -Math.PI / 2 + (i - 1) * .75; ink('#ffc21a', 5, `M${Math.cos(a) * 58} ${Math.sin(a) * 52 - 4}L${Math.cos(a) * 68} ${Math.sin(a) * 62 - 4}`); } }
  if (name === 'clap') { const o = 5 * Math.abs(Math.sin(t * 9)); for (const s of [-1, 1]) { g.save(); g.scale(s, 1); g.translate(5 + o, 6); g.rotate(-.10); path(skin, 'M0 -30C0 -40 10 -40 11 -30C12 -40 22 -38 22 -28C24 -34 32 -32 32 -24V14C32 32 22 42 8 42C-2 42 -4 30 -2 16Z'); ink(dark, 3, 'M11 -28V-6M22 -26V-4'); g.restore(); } ink('#ffc21a', 5, 'M0 -44V-52M-20 -42L-25 -49M20 -42L25 -49'); }
  if (name === 'joy') { face(); ink('#5b3410', 6, 'M-30 -8C-26 -18 -14 -18 -10 -8M10 -8C14 -18 26 -18 30 -8'); path('#7a2f12', 'M-28 6H28C28 26 16 36 0 36S-28 26 -28 6Z'); path('#fff', 'M-24 6H24L22 14H-22Z'); path('#ff6a5f', 'M-14 30C-8 22 8 22 14 30C6 37 -6 37 -14 30Z'); }
  if (name === 'wow') { face(); g.fillStyle = '#5b3410'; for (const s of [-1, 1]) { g.beginPath(); g.ellipse(s * 17, -10, 6, 9, 0, 0, 7); g.fill(); } g.beginPath(); g.ellipse(0, 22, 11, 14, 0, 0, 7); g.fill(); ink('#5b3410', 5, 'M-27 -29C-22 -34 -14 -34 -10 -30M27 -29C22 -34 14 -34 10 -30'); }
  if (name === 'sad') { face(); g.fillStyle = '#5b3410'; for (const s of [-1, 1]) { g.beginPath(); g.ellipse(s * 17, -6, 6, 8, 0, 0, 7); g.fill(); } ink('#5b3410', 6, 'M-15 26C-8 17 8 17 15 26'); ink('#5b3410', 5, 'M-29 -20L-13 -27M29 -20L13 -27'); path('#4fb4ff', 'M26 4C33 14 34 18 34 22A8 8 0 0 1 18 22C18 18 20 14 26 4Z'); }
  if (name === 'fire') { path('#ff5a1f', 'M2 -50C6 -28 38 -18 38 14C38 36 20 50 0 50S-38 36 -38 14C-38 0 -30 -10 -24 -20C-20 -12 -16 -8 -10 -6C-10 -22 -8 -38 2 -50Z'); path('#ffc21a', 'M2 -8C4 6 20 10 20 27C20 40 11 48 0 48S-20 40 -20 27C-20 18 -14 14 -12 8C-9 12 -7 14 -3 15C-4 6 -3 0 2 -8Z'); }
  if (name === 'party') { path('#7a5cf0', 'M-44 46L-18 -16L18 20Z'); ink('#ffc21a', 6, 'M-34 24L-14 38M-26 4L4 28'); for (const [a, b, c] of [[4, -34, '#ff4d6d'], [30, -24, '#19c37d'], [38, 6, '#2e6cf0'], [-6, -46, '#ffc21a'], [22, -46, '#2e6cf0'], [46, -8, '#ff4d6d']]) { g.fillStyle = c; g.beginPath(); g.arc(a, b, 5.5, 0, 7); g.fill(); } ink('#ff4d6d', 5, 'M4 -8C8 -20 18 -14 14 -26'); ink('#19c37d', 5, 'M20 6C32 0 30 14 44 16'); }
  g.restore();
}
