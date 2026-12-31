// Sound made by code, exactly on the picture: knocks of wood, glass or metal, rolling, whooshes, risers, notes, a small room.
//   const s = sound(duration, { seed: 3 });
//   s.strike(1.2, { material: 'glass', pitch: 900, force: .8, pan: -.3 });      // force 0 to 1: harder is louder AND brighter
//   s.hits(run.hits, { when: t => filmTime(t), of: h => ({ material: 'wood', pitch: 1800 }) });   // everything physics.js hit
//   s.air(); return { canvas, duration, draw, audio: s.audio() };                // Flip puts it on the timeline as one track
// No recordings and no chance: the same scene always sounds the same. Times are in seconds of the finished film.
import { random, clamp } from './common.js';
const RATE = 48000, TAU = Math.PI * 2, db = x => 10 ** (x / 20);

// How each material rings: its partials, how loud they are, how fast each dies, its bite, and seconds of ringing.
export const MATERIALS = {
  wood: [[1, 2.756, 5.404, 8.933, 13.344, 18.64], [1, .58, .34, .22, .14, .1], [1, 1.9, 3.2, 5, 7.2, 9.8], 9600, .24, .085],
  glass: [[1, 2.32, 3.87, 5.71, 7.89, 10.42, 13.18], [1, .72, .5, .36, .26, .19, .13], [1, 1.3, 1.75, 2.3, 3, 3.9, 5], 11200, .3, .42],
  metal: [[1, 1.59, 2.14, 2.92, 4.16, 6.28, 9.47, 13.82], [.95, .8, .65, .52, .4, .3, .22, .16], [1, 1.25, 1.55, 1.95, 2.5, 3.2, 4.1, 5.3], 10800, .34, .24],
  bell: [[.5, 1, 1.189, 1.502, 2, 3.004, 5.42, 9.86], [.42, 1, .68, .46, .72, .34, .22, .14], [.75, 1, 1.35, 1.7, 2.1, 3.1, 4.8, 7.2], 10400, .1, 2.65],
  felt: [[1, 1.86, 3.12, 4.78, 6.95, 9.8], [1, .42, .2, .11, .06, .04], [1, 2.6, 5, 8.2, 12, 16.5], 8600, .1, .145],
  plastic: [[1, 2.2, 3.9, 6.3, 9.1], [1, .7, .42, .25, .15], [1, 1.5, 2.4, 3.6, 5], 7200, .3, .05],
  marimba: [[1, 3.93, 9.2], [1, .3, .1], [1, 4.5, 9], 6000, .05, .7],
};

export function sound(duration, { seed = 1, room = .5 } = {}) {
  const N = Math.ceil(duration * RATE), L = new Float32Array(N), R = new Float32Array(N), send = new Float32Array(N), rnd = random(seed * 7919 + 13), moments = []; let air = null;
  const place = pan => { const a = (clamp(pan, -1, 1) + 1) * Math.PI / 4; return [Math.cos(a) * 1.414, Math.sin(a) * 1.414]; };
  // Adds `n` samples of make(i) from second t on. `wet` is how much of it the room answers.
  function add(t, n, make, { pan = 0, gain = 1, wet = .25 } = {}) { if (![t, n, pan, gain].every(Number.isFinite)) throw new Error(`sound: a time, pan or gain is not a number (t ${t}, pan ${pan}, gain ${gain})`); const at = Math.round(t * RATE), [l, r] = place(pan); for (let i = 0; i < n; i++) { const k = at + i, v = make(i) * gain; if (k < 0 || k >= N) continue; L[k] += v * l; R[k] += v * r; send[k] += v * wet; } }
  // Noise through a band that may move: hz(u) and level(u), u from 0 to 1.
  function band(t, length, hz, level, { q = 1.6, pan = 0, gain = 1, wet = .3 } = {}) { const n = Math.floor(length * RATE); let lo = 0, bd = 0, f = 0, a = 0; add(t, n, i => { if (i % 32 === 0) { const u = i / n; f = 2 * Math.sin(Math.PI * Math.min(hz(u), RATE / 7) / RATE); a = level(u); } lo += f * bd; const hi = (rnd() * 2 - 1) - lo - bd / q; bd += f * hi; return bd * a; }, { pan, gain, wet }); }

  const api = {
    duration, moments,
    // One knock. pitch in Hz, force 0 to 1, far 0 (at the lens) to 1 (across the room), length in seconds if not the material's own.
    strike(t, { material = 'wood', pitch = 700, force = .7, pan = 0, far = 0, length, gain = 1 } = {}) {
      const [ratio, level, decay, biteHz, bite, ring] = MATERIALS[material] ?? MATERIALS.wood, T = length ?? ring, bright = clamp(force * (1 - .55 * far)), out = gain * db(-26 + 26 * clamp(force)) * (1 - .6 * far) * .5, modes = [];
      let sum = 0; ratio.forEach((m, k) => { const hz = pitch * m * (1 + (rnd() - .5) * .006); if (hz > .43 * RATE) return; const a = level[k] * (.4 + .6 * bright) ** (.8 * k); sum += a; modes.push({ w: TAU * hz / RATE, r: Math.exp(-6.91 * decay[k] / (T * RATE)), a, k }); });
      const n = Math.floor(Math.min(T * 1.3, 6) * RATE), soft = Math.max(8, .0004 * RATE * (1.6 - bright)), osc = modes.map(m => ({ c: 2 * m.r * Math.cos(m.w), d: m.r * m.r, y1: 0, y2: -m.a * Math.sin(m.w) / m.r / sum }));
      add(t, n, i => { let v = 0; for (const o of osc) { const y = o.c * o.y1 - o.d * o.y2; o.y2 = o.y1; o.y1 = y; v += y; } return v * Math.min(1, i / soft); }, { pan, gain: out, wet: .18 + .5 * far });
      band(t, .012 + .01 * (1 - bright), () => biteHz * (.45 + .55 * bright), u => (1 - u) ** 3, { q: .8, pan, gain: out * bite * 1.4 * bright, wet: .2 }); moments.push({ t, force, material }); return api;
    },
    // Everything that touched in physics.js. when(t) turns its time into film time (undefined leaves it out); of(hit) gives the strike.
    // Weak touches are dropped, and of a burst only the strongest twelve in 50 ms are heard.
    hits(list, { when = t => t, of = () => ({}), loudest, quiet = .02 } = {}) {
      const top = loudest ?? Math.max(1e-6, ...list.map(h => h.force)), kept = []; for (const h of [...list].sort((a, b) => b.force - a.force)) { const t = when(h.t), k = h.force / top; if (t === undefined || k < quiet) continue; if (kept.some(o => o.h.a === h.a && o.h.b === h.b && Math.abs(o.t - t) < .03) || kept.filter(o => Math.abs(o.t - t) < .025).length >= 12) continue; const s = of(h, t); if (s) kept.push({ h, t, s, force: clamp(1 + 20 * Math.log10(k) / 34) }); }
      for (const { t, s, force } of kept.sort((a, b) => a.t - b.t)) api.strike(t, { force, ...s, pitch: (s.pitch ?? 700) * (1 + (rnd() - .5) * .05) }); return api;
    },
    // Rolling or sliding: speed(t) from 0 to 1 is heard as pitch and level; 0 is silence (in the air).
    roll(from, to, { speed = () => .6, pitch = 260, pan = () => 0, gain = 1, rough = .5 } = {}) {
      const n = Math.floor((to - from) * RATE), at = Math.round(from * RATE); let a1 = 0, b1 = 0, a2 = 0, b2 = 0, v = 0, bump = 0, phase = 0, l = 1, r = 1, f1 = 0, f2 = 0;
      for (let i = 0; i < n; i++) { const t = from + i / RATE; if (i % 64 === 0) { v += (clamp(speed(t)) - v) * .12; [l, r] = place(pan(t)); f1 = 2 * Math.sin(Math.PI * pitch * (.6 + .9 * v) / RATE); f2 = 2 * Math.sin(Math.PI * pitch * 5.2 * (.6 + .9 * v) / RATE); }
        phase += (5 + 26 * v) / RATE; if (phase > 1) { phase -= 1; bump = .5 + rnd(); } bump *= .9992; const x = (rnd() * 2 - 1) * (1 - rough + rough * bump); a1 += f1 * b1; b1 += f1 * (x - a1 - b1 / 2.4); a2 += f2 * b2; b2 += f2 * (x - a2 - b2 / 1.6); const y = (b1 * .5 + b2 * .16) * v ** 1.4 * gain * .5, k = at + i; if (k >= 0 && k < N) { L[k] += y * l; R[k] += y * r; send[k] += y * .15; } } return api;
    },
    // A car: engine, exhaust and tyres. rpm(t) in turns a minute, load(t) 0 (coasting) to 1 (foot down), near(t) 1 beside us to 0 far away.
    engine(from, to, { rpm = () => 4200, load = () => .7, near = () => 1, pan = () => 0, cylinders = 8, tyres = .5, gain = 1 } = {}) {
      const n = Math.floor((to - from) * RATE), at = Math.round(from * RATE), uneven = Array.from({ length: cylinders }, () => 1 + (rnd() - .5) * .22); let turn = 0, w = 0, k = 1, q = 0, a1 = 0, b1 = 0, a2 = 0, b2 = 0, h1 = 0, h2 = 0, l = 1, r = 1, low = 0, dark = 0, road = 0, slow = 0;
      for (let i = 0; i < n; i++) { const t = from + i / RATE; if (i % 64 === 0) { w = Math.max(300, rpm(t)) / 60 / 2 * (1 + slow * .012); slow += ((rnd() * 2 - 1) - slow) * .02; k = clamp(load(t)); q = clamp(near(t)); [l, r] = place(pan(t)); }
        turn += w / RATE; if (turn >= 1) turn -= 1; const x = turn * cylinders, c = Math.floor(x) % cylinders, u = x - Math.floor(x), push = uneven[c] * Math.exp(-u * (5 + 5 * (1 - k))) * (1 - Math.exp(-u * 40)), hiss = (rnd() * 2 - 1);
        const f1 = 2 * Math.sin(Math.PI * 185 / RATE), f2 = 2 * Math.sin(Math.PI * (620 + 500 * k) / RATE), src = push - .13 + hiss * push * .22; a1 += f1 * b1; b1 += f1 * (src - a1 - b1 / 2.2); a2 += f2 * b2; b2 += f2 * (src - a2 - b2 / 1.8);
        const v = Math.tanh((a1 * .8 + b1 * .9 + b2 * (.35 + .55 * k)) * (1.3 + 1.4 * k)); low += ((rnd() * 2 - 1) - low) * .05; road += (low - road) * .25; const y = v * (.34 + .5 * k) + (low - road * .4) * tyres * 1.1; dark += (y - dark) * (.04 + .75 * q * q); h1 = dark - h2 + .996 * h1; h2 = dark;
        const g = h1 * gain * .42 * (.04 + .96 * q ** 1.6) * Math.min(1, i / 900, (n - i) / 900), p = at + i; if (p >= 0 && p < N) { L[p] += g * l; R[p] += g * r; send[p] += g * .12; } } return api;
    },
    // Air pushed by something fast. t is the instant it passes closest.
    whoosh(t, { length = .5, low = 300, high = 2400, pan = [-.5, .5], gain = 1, peak = .6 } = {}) { const n = 6; for (let j = 0; j < n; j++) band(t - length * peak, length, u => low + (high - low) * Math.exp(-(((u - peak) / .22) ** 2)), u => Math.exp(-(((u - peak) / .2) ** 2)) * clamp(Math.min(u, 1 - u) * 12) * Math.max(0, 1 - Math.abs(u * (n - 1) - j)), { q: 1.1, pan: pan[0] + (pan[1] - pan[0]) * j / (n - 1), gain: .35 * gain }); return api; },
    // Grows and stops dead at `until`, where the cut or the hit is.
    riser(until, { length = 1.6, gain = 1 } = {}) { const k = u => (Math.exp(4.6 * u) - 1) / (Math.exp(4.6) - 1) * clamp((1 - u) * length / .0035); band(until - length, length, u => 380 * (7200 / 380) ** u, k, { q: 1.4, gain: .3 * gain, wet: .1 }); let p = 0; const n = Math.floor(length * RATE); add(until - length, n, i => { p += TAU * (36 + 36 * i / n) / RATE; return Math.sin(p) * k(i / n) * .4; }, { gain, wet: 0 }); return api; },
    // A cinema hit: falling low note, body and crack. tail: seconds of rumble after it.
    boom(t, { gain = 1, tail = 1.2 } = {}) { let p = 0; const n = Math.floor((.14 + tail) * RATE); add(t, n, i => { const s = i / RATE; p += TAU * (36 + 56 * Math.exp(-s / .028)) / RATE; return Math.tanh(1.6 * Math.sin(p)) * (Math.exp(-s / .09) + .3 * Math.exp(-4 * s / Math.max(.1, tail))) * Math.min(1, i / 60); }, { gain: .75 * gain, wet: .1 }); api.strike(t, { material: 'felt', pitch: 165, force: .95, gain }); api.strike(t, { material: 'wood', pitch: 280, force: .85, gain, length: .05 }); api.strike(t, { material: 'metal', pitch: 2100, force: .6, gain: .5 * gain, length: .02 }); band(t, tail, u => 700 * (1 - .8 * u), u => (1 - u) ** 3, { gain: .1 * gain, wet: .8 }); return api; },
    // Small everyday sounds: click, tap, key, pop, stamp, page, tick, switch, spark.
    ui(t, kind = 'click', { pan = 0, gain = 1 } = {}) {
      const k = (dt, o) => api.strike(t + dt, { pan, gain, ...o });
      if (kind === 'pop') { let p = 0; const n = .055 * RATE | 0; add(t, n, i => { const u = i / n; p += TAU * (300 + 650 * u) / RATE; return Math.sin(p) * Math.sin(Math.PI * u) ** .7 * .4; }, { pan, gain }); }
      else if (kind === 'key') { k(0, { material: 'plastic', pitch: 1500, force: .55 }); k(.07, { material: 'plastic', pitch: 1900, force: .35 }); }
      else if (kind === 'stamp') { k(0, { material: 'felt', pitch: 120, force: 1 }); k(.004, { material: 'wood', pitch: 330, force: .7 }); }
      else if (kind === 'page') band(t, .22, u => 2600 + 2600 * Math.sin(u * 5), u => Math.sin(Math.PI * u) ** 1.5, { pan, gain: .22 * gain });
      else if (kind === 'switch') { k(0, { material: 'plastic', pitch: 780, force: .9 }); k(.018, { material: 'metal', pitch: 2300, force: .55, length: .05 }); k(.02, { material: 'felt', pitch: 150, force: .8 }); }
      else if (kind === 'spark') { for (let i = 0; i < 9; i++) band(t + rnd() * .16, .004 + rnd() * .012, () => 5200, u => 1 - u, { pan, gain: .5 * gain }); }
      else if (kind === 'tick') k(0, { material: 'wood', pitch: 2400, force: .4, length: .03 }); else if (kind === 'tap') k(0, { material: 'wood', pitch: 900, force: .5, length: .05 }); else { k(0, { material: 'plastic', pitch: 1700, force: .6, length: .02 }); k(.045, { material: 'plastic', pitch: 2300, force: .35, length: .015 }); } return api;
    },
    // A steady hum with its harmonics: a lamp, a machine. Comes and goes in `fade` seconds.
    hum(from, to, { pitch = 100, gain = 1, fade = .15, pan = 0 } = {}) { const n = Math.floor((to - from) * RATE); add(from, n, i => { const s = i / RATE, w = TAU * pitch * s; return (Math.sin(w) + .5 * Math.sin(2 * w + 1) + .3 * Math.sin(3 * w + 2) + .16 * Math.sin(5 * w)) * clamp(s / fade) * clamp((n / RATE - s) / fade) * .03; }, { gain, pan, wet: .1 }); return api; },
    // A note. voice: marimba, bell, glass, pluck, bass, pad (pad holds for `length`).
    note(t, pitch, { voice = 'marimba', length = 1, force = .6, pan = 0, gain = 1 } = {}) {
      if (voice === 'pad' || voice === 'bass') { const n = Math.floor(length * RATE), up = voice === 'pad' ? .35 : .012, down = voice === 'pad' ? .6 : .15; for (const [d, side] of voice === 'pad' ? [[-.0025, -.6], [.0025, .6], [0, 0]] : [[0, 0]]) { const w = TAU * pitch * (1 + d) / RATE; add(t, n, i => { const s = i / RATE, env = clamp(s / Math.min(up * length, up)) * clamp((length - s) / Math.min(down, length / 2)); return (Math.sin(w * i) + .35 * Math.sin(2 * w * i) + .14 * Math.sin(3 * w * i)) * env * env * .12 * force; }, { pan: pan + side, gain, wet: .4 }); } return api; }
      if (voice === 'pluck') { const m = Math.max(2, Math.round(RATE / pitch)), ring = Float32Array.from({ length: m }, () => rnd() * 2 - 1); for (let j = 0; j < 3; j++) for (let i = 0; i < m; i++) ring[i] = (ring[i] + ring[(i + 1) % m]) / 2; const n = Math.floor(length * RATE); add(t, n, i => { const k = i % m, v = ring[k]; ring[k] = (v + ring[(k + 1) % m]) * .4985; return v * clamp((n - i) / 2000); }, { pan, gain: .5 * gain * force, wet: .3 }); return api; }
      return api.strike(t, { material: voice, pitch, force, pan, gain, length: voice === 'marimba' ? Math.min(1.2, 260 / pitch + .25) : undefined });
    },
    // One drum: kick, snare, hat, clap, tom.
    drum(t, what = 'kick', { force = .8, pan = 0, gain = 1 } = {}) {
      const g = gain * force * force, fall = (from, to, slide, long, k) => { let w = 0; add(t, Math.floor(long * RATE), i => { const x = i / RATE; w += TAU * (to + (from - to) * Math.exp(-x / slide)) / RATE; return Math.sin(w) * Math.exp(-x * 6 / long) * Math.min(1, i / 60) * k; }, { pan, gain: g, wet: .08 }); };
      if (what === 'kick') { fall(150, 46, .035, .42, .62); band(t, .008, () => 2600, u => 1 - u, { gain: g * .25, pan }); } else if (what === 'tom') fall(190, 96, .06, .5, .45);
      else if (what === 'hat') band(t, .05, () => 9200, u => (1 - u) ** 4, { q: .7, gain: g * .35, pan, wet: .1 });
      else if (what === 'clap') for (const d of [0, .011, .023]) band(t + d, d > .02 ? .16 : .012, () => 1500, u => (1 - u) ** 3, { q: .9, gain: g * .6, pan, wet: .35 });
      else { fall(240, 170, .02, .16, .3); band(t, .17, () => 3600, u => (1 - u) ** 3, { q: .5, gain: g * .55, pan, wet: .25 }); } return api;
    },
    // A written line. Each word is one step: 'C4 E4 G4 - . C5+E5' ('-' holds the note before, '.' is silence, '+' a chord). For drums 'kick . hat snare'. step: seconds (or bpm: a quarter of a beat).
    // It goes round until `until`. For a whole song a real one from the library sounds better: this is for a motif, a pulse, a cue that must fit the picture.
    tune(t, line, { bpm = 120, step = 15 / bpm, until = 0, voice = 'marimba', up = 0, ...o } = {}) {
      const words = line.trim().split(/\s+/), names = { C: 0, D: 2, E: 4, F: 5, G: 7, A: 9, B: 11 }, hz = w => { const m = /^([A-G])([#b]?)(\d)$/.exec(w); if (!m) throw new Error(`tune: "${w}" is not a note (C4, F#3, Bb2), a drum, "-" or "."`); return 440 * 2 ** ((names[m[1]] + (m[2] === '#') - (m[2] === 'b') + up + (m[3] - 4) * 12 - 9) / 12); };
      for (let i = 0; until ? t + i * step < until - .01 : i < words.length; i++) { const w = words[i % words.length]; if (w === '-' || w === '.') continue; let long = 1; while (long < words.length && words[(i + long) % words.length] === '-') long++;
        for (const q of w.split('+')) /^(kick|snare|hat|clap|tom)$/.test(q) ? api.drum(t + i * step, q, o) : api.note(t + i * step, hz(q), { voice, length: long * step * (voice === 'pad' ? 1.15 : .96), ...o }); }
      return api;
    },
    // Quiet air of the room under everything, so that silence is never dead. level in dB.
    air(level = -58) { air = level; return api; },
    // The finished sound: room, loudness (LUFS) and a limiter that keeps every peak under -1 dB. Call it once, last.
    finish({ loudness = -16, tail = 1.1 } = {}) {
      if (api.done) return api.done; const lines = [1433, 1801, 2179, 2503, 2917, 3271, 3739, 4111].map(n => ({ b: new Float32Array(n), i: 0, g: 10 ** (-3 * n / RATE / tail), lp: 0 })), early = [[331, .32, -.5], [571, .26, .6], [877, .2, -.8], [1303, .15, .8], [1669, .1, 0]].map(([n, g, p]) => [n, g * room, ...place(p)]);
      let low = 0; if (room > 0) for (let i = 0; i < N; i++) { low += (send[i] - low) * .45; let sum = 0; const y = lines.map(o => { const v = o.b[o.i]; o.lp += (v - o.lp) * .55; sum += o.lp; return o.lp; }); for (let j = 0; j < 8; j++) { const o = lines[j]; o.b[o.i] = low * .6 + (y[j] - sum / 4) * o.g; o.i = (o.i + 1) % o.b.length; } L[i] += (y[0] - y[2] + y[4] - y[6]) * room * .55; R[i] += (y[1] - y[3] + y[5] - y[7]) * room * .55; for (const [n, g, l, r] of early) if (i >= n) { L[i] += send[i - n] * g * l; R[i] += send[i - n] * g * r; } }
      for (const c of [L, R]) { let x1 = 0, y1 = 0; for (let i = 0; i < N; i++) { const y = c[i] - x1 + .9974 * y1; x1 = c[i]; y1 = y; c[i] = y; } }   // nothing under 20 Hz
      let gain = 1; for (let k = 0; k < 3; k++) { const now = loudnessOf(L, R); if (!isFinite(now)) break; const g = db(clamp(loudness - now, -30, 30)); gain *= g; for (const c of [L, R]) for (let i = 0; i < N; i++) c[i] *= g; limit(L, R, db(-2.5)); }
      if (air !== null) for (const c of [L, R]) { let a = 0, b = 0; for (let i = 0; i < N; i++) { a += ((rnd() * 2 - 1) - a) * .03; b += (a - b) * .2; c[i] += b * 9 * db(air); } }
      const edge = Math.min(N / 4, 480); for (const c of [L, R]) for (let i = 0; i < edge; i++) { c[i] *= i / edge; c[N - 1 - i] *= i / edge; }
      return api.done = { left: L, right: R, rate: RATE, gain, ...listen(L, R) };
    },
    // What the scene returns as `audio`: a WAV file in memory.
    audio(o) { const { left, right } = api.finish(o), b = new DataView(new ArrayBuffer(44 + N * 4)), s = (p, x) => [...x].forEach((c, i) => b.setUint8(p + i, c.charCodeAt(0))); s(0, 'RIFF'); b.setUint32(4, 36 + N * 4, true); s(8, 'WAVEfmt '); b.setUint32(16, 16, true); b.setUint16(20, 1, true); b.setUint16(22, 2, true); b.setUint32(24, RATE, true); b.setUint32(28, RATE * 4, true); b.setUint16(32, 4, true); b.setUint16(34, 16, true); s(36, 'data'); b.setUint32(40, N * 4, true); for (let i = 0; i < N; i++) { b.setInt16(44 + i * 4, clamp(left[i], -1, 1) * 32767, true); b.setInt16(46 + i * 4, clamp(right[i], -1, 1) * 32767, true); } return b.buffer; },
  };
  return api;
}
function limit(L, R, top) { const N = L.length, look = 240, need = new Float32Array(N); for (let i = 0; i < N; i++) { const p = Math.max(Math.abs(L[i]), Math.abs(R[i])); need[i] = p > top ? top / p : 1; } let g = 1; const low = new Float32Array(N); { const q = []; let h = 0; for (let i = 0; i < N + look; i++) { if (i < N) { while (q.length > h && need[q[q.length - 1]] >= need[i]) q.pop(); q.push(i); } if (i >= look) { while (q[h] < i - look) h++; low[i - look] = need[q[h]]; } if (h > 1e5) { q.splice(0, h); h = 0; } } } for (let i = 0; i < N; i++) { g = low[i] < g ? Math.max(low[i], g - (1 - low[i]) / look * 1.2) : g + (low[i] - g) * .0002; const k = Math.min(g, need[i]); L[i] *= k; R[i] *= k; } }
// Loudness as broadcasters measure it (ITU-R BS.1770, gated), in LUFS.
export function loudnessOf(L, R) {
  const step = 4800, sums = []; for (const c of [L, R]) { let a1 = 0, a2 = 0, b1 = 0, b2 = 0, c1 = 0, c2 = 0, d1 = 0, d2 = 0, e = 0, k = 0; for (let i = 0; i < c.length; i++) { const x = c[i], y = 1.53512485958697 * x - 2.69169618940638 * a1 + 1.19839281085285 * a2 + 1.69065929318241 * b1 - .73248077421585 * b2; a2 = a1; a1 = x; b2 = b1; b1 = y; const z = y - 2 * c1 + c2 + 1.99004745483398 * d1 - .99007225036621 * d2; c2 = c1; c1 = y; d2 = d1; d1 = z; e += z * z; if ((i + 1) % step === 0) { sums[k] = (sums[k] ?? 0) + e / step; k++; e = 0; } } }
  const win = []; for (let i = 0; i + 4 <= sums.length; i++) win.push((sums[i] + sums[i + 1] + sums[i + 2] + sums[i + 3]) / 4); const lufs = x => -.691 + 10 * Math.log10(x), mean = a => a.reduce((p, q) => p + q, 0) / a.length; let g = win.filter(x => lufs(x) > -70); if (!g.length) return -Infinity; const gate = lufs(mean(g)) - 10; g = g.filter(x => lufs(x) > gate); return lufs(mean(g));
}
// What is wrong or worth knowing about a finished sound: peak in dB, loudness, clicks, cut ends.
export function listen(L, R) { let peak = 0, clicks = 0, slope = 0; for (let i = 1; i < L.length; i++) { const d = Math.abs(L[i] - L[i - 1]); if (d > .3 && d > 14 * slope && [-3, -2, 1, 2, 3, 4, 5, 6].every(k => Math.abs((L[i + k] ?? 0) - (L[i + k - 1] ?? 0)) < .1 * d)) clicks++; slope += (d - slope) * .002; peak = Math.max(peak, Math.abs(L[i]), Math.abs(R[i])); } const rms = (a, b) => { let s = 0; for (let i = a; i < b; i++) s += L[i] ** 2 + R[i] ** 2; return 10 * Math.log10(s / (2 * (b - a)) + 1e-12); }; return { peak: 20 * Math.log10(peak + 1e-9), loudness: loudnessOf(L, R), clicks, cutAtEnd: rms(L.length - 1440, L.length - 480) > -40 }; }
// A sound given in assets, ready to be seen and to move things: await song(asset('song.mp3')).
//   everything of music(), and: duration, samples, peaks (for waveform of draw.js), bands: { rate, rows } (for bandsAt and spectrum)
export async function song(url, { bands = 32, low = 45, high = 14000 } = {}) {
  const file = await fetch(url); if (!file.ok) throw Error('song: that sound was not given in assets'); const buf = await new OfflineAudioContext(1, 1, RATE).decodeAudioData(await file.arrayBuffer()), n = buf.length, x = new Float32Array(n); for (let c = 0; c < buf.numberOfChannels; c++) { const d = buf.getChannelData(c); for (let i = 0; i < n; i++) x[i] += d[i] / buf.numberOfChannels; }
  const peaks = []; let top = 1e-6; for (let i = 0; i < n; i += RATE / 100) { let lo = 0, hi = 0; for (let j = i; j < Math.min(n, i + RATE / 100); j++) { lo = Math.min(lo, x[j]); hi = Math.max(hi, x[j]); } peaks.push([lo, hi]); top = Math.max(top, -lo, hi); } for (const p of peaks) { p[0] /= top; p[1] /= top; }
  const N = 2048, rate = 30, win = Float32Array.from({ length: N }, (_, i) => .5 - .5 * Math.cos(TAU * i / N)), edge = Array.from({ length: bands + 1 }, (_, i) => low * (high / low) ** (i / bands) * N / RATE), re = new Float32Array(N), im = new Float32Array(N), rows = [];
  for (let f = 0; f * RATE / rate < n; f++) {
    const at = Math.round(f * RATE / rate) - N / 2; for (let i = 0, j = 0; i < N; i++) { re[j] = (x[at + i] ?? 0) * win[i]; im[j] = 0; let b = N >> 1; while (j & b) { j ^= b; b >>= 1; } j |= b; }
    for (let s = 2; s <= N; s *= 2) for (let k = 0; k < s / 2; k++) { const c = Math.cos(TAU * k / s), d = -Math.sin(TAU * k / s); for (let i = k; i < N; i += s) { const j = i + s / 2, a = re[j] * c - im[j] * d, b = re[j] * d + im[j] * c; re[j] = re[i] - a; im[j] = im[i] - b; re[i] += a; im[i] += b; } }
    rows.push(Array.from({ length: bands }, (_, b) => { const from = Math.max(1, Math.floor(edge[b])), to = Math.max(from + 1, Math.ceil(edge[b + 1])); let e = 0; for (let k = from; k < to; k++) e = Math.max(e, re[k] ** 2 + im[k] ** 2); return 10 * Math.log10(e + 1e-9) + b * .35; }));
  }
  // 0 to 1 over the 45 dB under the loudest; they rise at once and fall slowly, as an eye expects.
  let max = -1e9; for (const r of rows) for (const v of r) max = Math.max(max, v); rows.forEach((r, f) => r.forEach((v, b) => { r[b] = Math.max(clamp((v - max + 45) / 45), f ? rows[f - 1][b] - .09 : 0); }));
  return { ...music(x), duration: buf.duration, samples: x, peaks, bands: { rate, rows } };
}
// Beats and levels of a song or a voice, to move things with. samples: Float32Array of one channel.
//   const m = music(samples, rate); m.level(t) and m.bass(t) go from 0 to 1; m.onsets = [t...]; m.bpm, m.beat(t) = beats passed
export function music(samples, rate = RATE) {
  const hop = Math.round(rate / 100), n = Math.floor(samples.length / hop), all = new Float32Array(n), low = new Float32Array(n), high = new Float32Array(n); let a = 0, b = 0; const k = 1 - Math.exp(-TAU * 150 / rate); for (let i = 0; i < n; i++) { let e = 0, l = 0, h = 0; for (let j = 0; j < hop; j++) { const x = samples[i * hop + j]; a += (x - a) * k; b += (a - b) * k; e += x * x; l += b * b; h += (x - a) ** 2; } all[i] = Math.sqrt(e / hop); low[i] = Math.sqrt(l / hop); high[i] = Math.sqrt(h / hop); }
  const top = v => { const s = [...v].sort((p, q) => p - q); return s[Math.floor(s.length * .97)] || 1; }, read = v => { const m = top(v); return t => { const x = clamp(t * 100, 0, n - 1), i = Math.floor(x); return clamp((v[i] + ((v[i + 1] ?? v[i]) - v[i]) * (x - i)) / m); }; };
  const flux = new Float32Array(n), m1 = top(low), m2 = top(high); for (let i = 1; i < n; i++) flux[i] = Math.max(0, (low[i] - low[i - 1]) / m1) + Math.max(0, (high[i] - high[i - 1]) / m2); const onsets = []; for (let i = 3; i < n - 3; i++) { let s = 0, c = 0; for (let j = Math.max(0, i - 40); j < Math.min(n, i + 40); j++) { s += flux[j]; c++; } if (flux[i] > .12 + 2 * s / c && flux[i] >= Math.max(flux[i - 1], flux[i - 2], flux[i + 1], flux[i + 2]) && i / 100 - (onsets.at(-1) ?? -1) > .09) onsets.push(i / 100); }
  let best = 0, bpm = 120, first = 0; for (let q = 70; q <= 180; q += .25) { const p = 6000 / q; let s = 0; for (let j = 1; j <= 4; j++) for (let i = 0; i + j * p < n; i++) s += flux[i] * flux[Math.round(i + j * p)] / (n - j * p); s *= Math.exp(-.5 * (Math.log2(q / 120) / .7) ** 2); if (s > best * (q % 1 ? 1.03 : .985)) { best = Math.max(best, s); bpm = q; } } best = -1; for (let o = 0; o < 6000 / bpm; o++) { let s = 0; for (let i = o; i < n; i += 6000 / bpm) s += flux[Math.round(i)] ?? 0; if (s > best) { best = s; first = o / 100; } }
  return { level: read(all), bass: read(low), treble: read(high), onsets, bpm, first, beat: t => (t - first) * bpm / 60 };
}
