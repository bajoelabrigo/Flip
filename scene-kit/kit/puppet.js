// A painted person who speaks and acts: one illustration cut into parts (the person without background, the mouth painted
// in eight shapes, the eyes shut, loose hands), moved the way a character animator would. Nothing of it is redrawn.
// const who = await person('vera');  who.draw(g, x, y, h, t, { say, play })  x, y: bottom centre.
// play = acting(say, cues) decides brows, eyes, head and body from what is said; cues add what the words cannot tell.
import * as THREE from 'three';
import { clamp, makeCanvas, mix, random } from './common.js';
import { chain, damped, ease } from './motion.js';

// How each painted mouth is made, on the scale of speech().mouth.
const SHAPES = { a: [1, .62, 0, 0, 0], e: [.6, .85, 0, .1, 0], i: [.32, 1, 0, .5, 0], o: [.75, .25, .8, 0, 0], u: [.32, 0, 1, 0, 0], f: [.14, .55, 0, 1, 0], l: [.42, .6, 0, 0, 1], m: [.03, .5, 0, 0, 0] };
const WEIGHT = [2.2, .8, 1, .7, .8], STEP = 1 / 15;
export function painted(say, t) {
  // On twos, as drawn animation: a mouth every 1/15 s, never one that lasts less.
  const s = say.mouth((Math.floor(t / STEP) + .5) * STEP), v = [s.open, s.wide, s.round, s.teeth, s.tongue]; 
  // Lips pressed only for the instant of an m, b or p: in a pause the face goes back to its smile.
  if (s.open < .06 && (!say.talking(t) || [-.13, .13].some(x => say.mouth(t + x).open < .06 && say.mouth(t + x * .5).open < .06))) return 'rest';
  let best = 'm', low = 1e9; for (const [k, q] of Object.entries(SHAPES)) { const d = q.reduce((n, x, i) => n + WEIGHT[i] * (x - v[i]) ** 2, 0); if (d < low) { low = d; best = k; } } return best;
}

// Expressions. brows: up; worry: inner ends up; frown: inner ends down; one: only one brow; squint: cheeks push the lower lid;
// lids: how far the upper lid falls; tilt, turn, nod: the head; lean: towards the viewer; shrug: shoulders; look: where the eyes go.
export const MOODS = {
  neutral: {}, happy: { brows: .35, squint: .8, tilt: .3 }, ask: { brows: .9, worry: .35, tilt: -.75, lean: .5, shrug: .45 }, surprise: { brows: 1.25, lids: -.5, lean: -.6, nod: -.4 },
  think: { one: .8, squint: .35, look: [.8, -.8], tilt: .7, turn: .5 }, sure: { brows: -.15, squint: .45, nod: .35, lean: .4 }, sad: { worry: 1, lids: .3, nod: .6, tilt: .4 }, wink: { squint: .7, one: .6, tilt: -.6, wink: 1 }, proud: { brows: .3, squint: .55, nod: -.55 },
};
const KEYS = ['brows', 'worry', 'frown', 'one', 'squint', 'lids', 'tilt', 'turn', 'nod', 'lean', 'shrug', 'wink'], full = m => ({ ...Object.fromEntries(KEYS.map(k => [k, 0])), look: [0, 0], ...(typeof m === 'string' ? MOODS[m] : m) });
// A pose is reached as a body does it: a small move the other way, the arrival a little too far, and the rest.
const pose = (list, get, how) => { const v = list.map(c => get(c.m)), move = chain(v[0] ?? 0, ...list.slice(1).map((c, i) => [c.t, v[i + 1], how]).filter((q, i) => Math.abs(v[i + 1] - v[i]) > .001)); return t => { let x = move(t); for (let i = 1; i < list.length; i++) { const d = v[i] - v[i - 1], s = (t - list[i].t + .30) / .22; if (d && s > 0 && s < 1) x -= d * .16 * Math.sin(Math.PI * s); } return x; }; };

// Acting from the words. Sentences that ask lift the brows and tilt the head; the word said hardest gets the nod; eyes go away
// to think and come back to the viewer before the point; blinks fall between ideas and hide the turns of the head.
// cues: [{ t, mood: 'happy' | {...}, look: [x, y], blink: true }] in seconds. look: -1..1, x to the right, y down.
// { t, pose: 'hello', to } brings a whole painted gesture, hands and face, from t to `to`; wave: true shakes the hand.
export function acting(say, cues = [], { seed = 3 } = {}) {
  const r = random(seed), W = say.words, parts = []; for (const [i, q] of W.entries()) { const p = parts.at(-1); if (p && !/[.!?…]["»”]?$/.test(W[i - 1].w)) p.push(q); else parts.push([q]); }
  const list = [{ t: -9, m: full('neutral') }], poses = cues.filter(c => c.pose).map(c => ({ ...c, to: c.to ?? c.t + 1.6 })), blinks = [], eyes = [[-9, [0, 0]]], breaths = [];
  parts.forEach((p, i) => {
    const from = p[0].t, to = p.at(-1).end ?? from + .5, text = p.map(q => q.w).join(' '), asks = /[?？]/.test(text), shouts = /[!！]/.test(text), side = i % 2 ? 1 : -1, last = i === parts.length - 1; breaths.push(from);
    if (asks) list.push({ t: from - .05, m: full('ask') }); else if (shouts || (i === 0 && p.length < 3)) list.push({ t: from - .05, m: full('happy') }); else list.push({ t: from - .02, m: full({ brows: .12, tilt: .28 * side, turn: .35 * side, lean: .15 }) });
    if (last && !asks) list.push({ t: mix(from, to, .55), m: full('happy') });
    // Long sentences change their weight in the middle, on a word.
    if (p.length > 7 && !last) { const q = p[Math.round(p.length * .55)]; list.push({ t: q.t - .04, m: full({ brows: .3, tilt: -.32 * side, turn: -.3 * side, squint: .2, lean: .3 }) }); blinks.push(q.t - .10); }
    if (i && from - (parts[i - 1].at(-1).end ?? from) > .22) { blinks.push(from - .16); eyes.push([from - .5, [.45 * side, -.35]], [from - .12, [0, 0]]); }
  });
  for (const c of cues) { if (c.mood) { const at = list.findIndex(q => Math.abs(q.t - c.t) < .4 && q.t > -9); if (at > 0) list.splice(at, 1); list.push({ t: c.t, m: full(c.mood) }); const m = full(c.mood); if (m.look[0] || m.look[1]) eyes.push([c.t - .06, m.look]); } if (c.look) { eyes.push([c.t, c.look]); if (Math.hypot(...c.look) > .5) blinks.push(c.t - .02); } if (c.blink) blinks.push(c.t); if (c.pose) { if (c.t > .4) blinks.push(c.t - .06); c.to && blinks.push(c.to + .04); if (!c.mood) list.push({ t: c.t, m: full({ tilt: .25 }) }); } }
  list.sort((a, b) => a.t - b.t); eyes.sort((a, b) => a[0] - b[0]);
  const end = (W.at(-1)?.end ?? 0) + 6; for (let t = 1.1; t < end; t += 2.2 + r() * 1.9) if (!blinks.some(b => Math.abs(b - t) < .9)) blinks.push(t); blinks.sort((a, b) => a - b);
  // Two blinks closer than this look like a tic.
  for (let i = blinks.length - 1; i > 0; i--) if (blinks[i] - blinks[i - 1] < .8) blinks.splice(i, 1);
  const slow = { ratio: .72, speed: 1.25 }, quick = { ratio: .72, speed: 2.3 }, at = Object.fromEntries(KEYS.map(k => [k, pose(list, m => m[k], ['tilt', 'turn', 'nod', 'lean', 'shrug'].includes(k) ? slow : quick)])), gaze = [0, 1].map(i => chain(eyes[0][1][i], ...eyes.slice(1).map(([t, v]) => [t, v[i], { ratio: 1, speed: 5.5 }])));
  // The nod of a stressed word: up a little before it, down on it, and a slow way back. Few and chosen: one every second
  // at most, and only the loudest, or the head never rests.
  const nods = []; for (const p of [...say.peaks].sort((a, b) => say.level(b) - say.level(a))) if (nods.every(q => Math.abs(q - p) > 1.1)) nods.push(p);
  const beat = t => { let v = 0; for (const p of nods) { const x = t - p; if (x > -.30 && x < 1.1) v += x < -.11 ? -.30 * Math.sin(Math.PI * (x + .30) / .19) ** 2 : ease.soft(clamp((x + .11) / .27)) * (1 - ease.move(clamp((x - .18) / .8))); } return v; };
  const lid = t => { let k = 0; for (const b of blinks) { const x = t - b; if (x > -.11 && x < .26) k = Math.max(k, x < 0 ? ease.move(clamp((x + .11) / .11)) : x < .04 ? 1 : 1 - ease.soft(clamp((x - .04) / .20))); } return k; };
  const breath = t => { let v = .5 + .5 * Math.sin(t * 1.7 + seed); for (const b of breaths) { const x = t - b; if (x > -.42 && x < .6) v += x < 0 ? 1.4 * Math.sin(Math.PI / 2 * (x + .42) / .42) : 1.4 * (1 - x / .6); } return v; };
  return { blinks, at(t) { const o = {}; for (const k of KEYS) o[k] = at[k](t); const s = Math.sin; o.beat = beat(t); o.blink = lid(t); o.breath = breath(t);
    // A gesture: the face changes at once while the eyes are shut (a dissolve shows four brows), the hands come up with their own weight, pass a little and settle; they leave faster.
    o.poses = poses.filter(p => t > p.t - .3 && t < p.to + .3).map(p => { const x = t - p.t + .22, out = clamp((t - p.to + .04) / .24); return { name: p.pose, k: damped(x, .66, 1.9) - ease.in(out) * 1.04, face: t > p.t - .06 && t < p.to + .05 ? 1 : 0, sway: (1 - damped(x - .05, .5, 1.5)) * .14 * (x > 0 ? 1 : 0) + (p.wave ? Math.sin((x - .2) * 2 * Math.PI * 2.3) * .15 * clamp((x - .2) / .15) * (1 - out) : .012 * Math.sin(t * 2.3)) }; }); o.eyes = [gaze[0](t) + .05 * s(t * 1.9 + Math.floor(t * 1.3) * 2.1), gaze[1](t)];
    // Alive while still, never the same twice: three slow waves that do not repeat together.
    o.tilt += .16 * s(t * .83 + seed) + .09 * s(t * 1.71); o.turn += .16 * s(t * .72 + 2); o.nod += .10 * s(t * 1.1); return o; } };
}

const load = src => new Promise((ok, no) => { const i = new Image(); i.onload = () => ok(i); i.onerror = () => no(new Error('missing picture ' + src)); i.src = src; });
// The people that come with Flip: people/people.js says where each one's mouth, neck and eyes are.
const home = new URL('../people/', import.meta.url);
export const people = async () => (await import(new URL('people.js', home).href)).default;
export async function person(name, how) { const all = await people(); if (!all[name]) throw new Error(`no person called ${name}: ${Object.keys(all).join(', ')}`); return puppet(file => new URL(file, home).href, name, all[name], how); }

export async function puppet(asset, name, meta) {
  const { w: W, h: H, parts, poses = {}, neck = [.5, .74], chin = .62, face = [.5, .45], ears = .17, brows = .33, brow = .08, eyes = [[.42, .48], [.58, .48]], iris = .028, glasses = 0 } = meta, base = await load(asset(`${name}/base.webp`)), part = {}, look = {}, hand = {}, all = Object.keys(parts);
  await Promise.all([...all.map(async k => { part[k] = await load(asset(`${name}/${k}.webp`)); }), ...Object.keys(poses).flatMap(k => [["cara", look], ['mano', hand]].map(async ([f, to]) => { to[k] = await load(asset(`${name}/${f}-${k}.webp`)); }))]);
  const flat = makeCanvas(W, H), pen = flat.getContext('2d'), texture = new THREE.CanvasTexture(flat); texture.colorSpace = THREE.NoColorSpace; texture.premultiplyAlpha = true; texture.generateMipmaps = true; texture.minFilter = THREE.LinearMipmapLinearFilter; texture.anisotropy = 4;
  const gl = new THREE.WebGLRenderer({ alpha: true, antialias: false, premultipliedAlpha: true, preserveDrawingBuffer: true }); gl.setPixelRatio(1); gl.outputColorSpace = THREE.LinearSRGBColorSpace; gl.setClearColor(0, 0);
  const V = (x, y) => new THREE.Vector2(x, y), u = Object.fromEntries(Object.entries({ map: texture, neck: V(...neck), face: V(...face), eyeL: V(...eyes[0]), eyeR: V(...eyes[1]), size: V(W, H), chin, ears, brows, brow, iris, angle: 0, move: V(0, 0), turn: V(0, 0), lag: V(0, 0), gaze: V(0, 0), raise: V(0, 0), bend: 0, cheek: V(0, 0), breath: 0, shrug: 0, stretch: 0, grow: 0 }).map(([k, value]) => [k, { value }]));
  // Where each point of the picture came from: body, neck, head, hair that arrives late, face that slides over the head, features.
  const quad = new THREE.Mesh(new THREE.PlaneGeometry(2, 2), new THREE.ShaderMaterial({ uniforms: u, transparent: true, blending: THREE.NoBlending, depthTest: false, vertexShader: 'varying vec2 p; void main() { p = vec2(uv.x, 1. - uv.y) * 1.16 - .08; gl_Position = vec4(position.xy, 0., 1.); }',
    fragmentShader: `uniform sampler2D map; uniform vec2 neck, face, move, turn, lag, gaze, raise, cheek, size, eyeL, eyeR; uniform float chin, ears, brows, brow, iris, angle, bend, breath, shrug, stretch, grow; varying vec2 p;
      float spot(vec2 q, vec2 c, vec2 r) { vec2 d = (q - c) / r; return exp(-dot(d, d)); }
      void main() { vec2 q = p; q = vec2(.5, 1.) + (q - vec2(.5, 1.)) / (1. + grow);
        float s = smoothstep(chin, 1., q.y); q.y += (breath + shrug * smoothstep(.10, .34, abs(q.x - neck.x))) * s * (1. - .35 * s); q.x = mix(q.x, neck.x + (q.x - neck.x) * (1. - breath * .9), s);
        float k = smoothstep(neck.y, chin, q.y), a = angle * k; vec2 d = (q - neck) * size; d = vec2(d.x * cos(a) + d.y * sin(a), d.y * cos(a) - d.x * sin(a)); d.y /= mix(1., 1. + stretch, k); d.x *= mix(1., 1. + stretch * .6, k); q = neck + d / size - move * k;
        float far = smoothstep(ears * .95, ears * 2.3, length((q - face) * vec2(1., .85))); q -= lag * far * k;
        float r = length((q - face) / vec2(ears, ears * 1.25)); q -= turn * k * exp(-r * r * 1.1);
        for (int i = 0; i < 2; i++) { float side = i == 0 ? -1. : 1.; vec2 c = vec2(face.x + side * brow, brows); float up = (i == 0 ? raise.x : raise.y) - bend * side * (q.x - c.x) / brow; q.y += up * exp(-pow((q.y - brows) / .034, 4.) - pow((q.x - c.x) / (brow * .82), 6.));
          vec2 e = i == 0 ? eyeL : eyeR; q.y += (i == 0 ? cheek.x : cheek.y) * spot(q, e + vec2(0., iris * 2.1), vec2(iris * 2.6, iris * 1.35)); vec2 o = (q - e) / iris; q -= gaze * exp(-pow(dot(o, o) / 1.75, 2.)); }
        if (p.y <= 1.) q.y = min(q.y, .996); gl_FragColor = (q.x < 0. || q.x > 1. || q.y < 0. || q.y > 1.) ? vec4(0.) : texture2D(map, vec2(q.x, 1. - q.y)); }` })), scene = new THREE.Scene(), eye = new THREE.OrthographicCamera(); scene.add(quad); let last = '';
  // The lid has three painted places: open, halfway and shut. Between two of them the picture of the lower one is
  // uncovered from the brow down along a curve, as a lid that slides over a ball. Each eye has its own.
  const lids = k => { const shut = part.ojos, mid = part.medio ?? shut; if (!shut) return; k.forEach((v, n) => { if (v < .22) return; const i = v > .62 ? shut : mid, [x, y] = v > .62 ? parts.ojos : parts.medio ?? parts.ojos, half = i.width / 2; pen.drawImage(i, n * half, 0, half, i.height, x + n * half, y, half, i.height); }); };
  const place = (o, t) => { u.angle.value = .058 * o.tilt; u.move.value.set(.010 * o.turn, .016 * o.beat + .010 * o.nod); u.turn.value.set(.020 * o.turn + .006 * o.eyes[0], .012 * o.beat + .012 * o.nod + .004 * o.eyes[1]); return [u.angle.value, u.move.value.x, u.move.value.y]; };
  return { ratio: W / H, meta, draw(g, x, y, h, t, { say, play, mouth } = {}) {
    const o = play?.at(t) ?? { ...full('neutral'), beat: 0, blink: 0, breath: 0, eyes: [0, 0], poses: [] }, m = mouth ?? (say ? painted(say, t) : 'rest'), lid = [0, 1].map(i => { const v = Math.max(o.blink, o.lids > .15 ? clamp(o.lids * .5) : 0, i ? 0 : clamp(o.wink * 1.1)); return v > .93 ? 1 : Math.round(v * 12) / 12; }), acts = o.poses.filter(p => poses[p.name]), key = m + lid + acts.map(p => p.name + p.k.toFixed(3) + p.face.toFixed(2) + p.sway.toFixed(3));
    if (key !== last) { last = key; pen.clearRect(0, 0, W, H); pen.drawImage(base, 0, 0, W, H); for (const p of acts) if (p.face > 0) { pen.globalAlpha = p.face; pen.drawImage(look[p.name], ...poses[p.name].cara); pen.globalAlpha = 1; } if (part[m]) pen.drawImage(part[m], ...parts[m]); lids(lid);
      for (const p of acts) if (p.k > .005) { const q = poses[p.name], px = q.x * W, down = (1 - p.k) * (1 - q.top) * H * 1.05; pen.save(); pen.translate(px, H * 1.04 + down); pen.rotate(p.sway * (q.x < .5 ? 1 : -1)); pen.drawImage(hand[p.name], -px, -H * 1.04, W, H); pen.scale(1, -1); pen.drawImage(hand[p.name], 0, H * .78, W, H * .22, -px, H * -.18 + 1.5, W, H * .22); pen.restore(); }
      texture.needsUpdate = true; }
    // The hair and the earrings arrive a few hundredths after the head.
    const past = play ? place(play.at(t - .075), t) : [0, 0, 0], now = place(o, t); u.lag.value.set((past[1] - now[1]) * 1.5 - (past[0] - now[0]) * .30, (past[2] - now[2]) * 1.6);
    u.gaze.value.set(clamp(o.eyes[0], -1, 1) * iris * .68, clamp(o.eyes[1], -1, 1) * iris * .52); const up = .016 * o.brows - .010 * o.beat * .8; u.raise.value.set(up, up + .016 * o.one); u.bend.value = -.010 * o.worry + .010 * o.frown; u.cheek.value.setScalar(glasses ? 0 : .010 * Math.max(0, o.squint)) /* the rims must stay round */; u.breath.value = .0042 * o.breath; u.shrug.value = .014 * o.shrug; u.stretch.value = -.014 * o.beat + .010 * Math.max(0, o.brows - .5) - .006 * o.blink; u.grow.value = .022 * o.lean;
    const ph = Math.max(2, Math.round(h * 1.16)), pw = Math.round(ph * W / H); if (gl.domElement.width !== pw || gl.domElement.height !== ph) gl.setSize(pw, ph, false); gl.render(scene, eye); g.drawImage(gl.domElement, x - pw / 2, y - h * 1.08);
  } };
}
