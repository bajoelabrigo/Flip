// Motion graphics: one clip falls, is cut, put in order, given rhythm and depth, and ends up a video.
// 26 s on a 120 BPM beat; wide or vertical. Everything is written in beats: b(8) is the time of beat 8.
import { clamp, mix, smooth, random } from 'flip/common.js';
import { ease, tween, keys, damped, arc, recoil, beats, stagger, motionBlur, setType, drawType, enter, behindEdge, outline, morph, trace, burst, blend, shade, stage } from 'flip/motion.js';

const INK = '#17132b', CREAM = '#fff1dc', CORAL = '#ff4f7b', SUN = '#ffbf1f', TEAL = '#0b9183', VIOLET = '#5636f0';

export default async function ({ width: W, height: H, fps, captions, data }) {
  const { at: b, count, pulse } = beats(data.bpm ?? 120, data.offset ?? 0), film = motionBlur(W, H, { fps, n: data.exposures ?? 12 });
  const tall = H > W, S = W / (tall ? 1080 : 1920), VW = W / S, VH = H / S, TOP = tall ? -600 : -385, PX = tall ? 124 : 158, FLOOR = tall ? 330 : 270;
  const text = data.titles ?? ['Esto es un clip.', 'Córtalo.', 'Ordénalo.', 'Dale ritmo.', 'Dale profundidad.', 'Y ya es un video.'], fit = (s, o) => { const k = setType(s, o); return k.w > VW * .84 ? setType(s, { ...o, px: o.px * VW * .84 / k.w }) : k; }, T = text.map(s => fit(s, { px: PX })), name = fit(data.name ?? 'Flip Studio', { px: tall ? 150 : 190 }), line = fit(data.line ?? 'Gratis en getflipstudio.com', { px: tall ? 52 : 56, weight: 700, font: 'Montserrat', tracking: 0 });

  // ---- backgrounds: each one floods in from the thing that caused it: [beat, colour, x, y] ----
  const floods = [[8, SUN, 'sweep'], [14, TEAL, -90, 60], [21, INK, 0, 0], [29, VIOLET, 0, 0], [42, CREAM, 0, 0]];

  // ---- the nine pieces ----
  const U = tall ? 112 : 158, colors = [CORAL, SUN, CREAM, TEAL, CORAL, CREAM, SUN, TEAL, CORAL], heights = [1.3, 1.9, .95, 1.55, 2.15, 1.15, 1.8, .85, 1.4].map(h => tall ? h * 1.6 : h), CW = tall ? 940 : 1500, CH = 210, CY = 70, cutAt = [.27, .56, .8], edges = [0, ...cutAt, 1];
  const mine = [0, 3, 4, 7], early = [CORAL, VIOLET, INK, CREAM], late = { 1: CORAL, 2: VIOLET, 5: INK, 6: CREAM, 8: CORAL };
  const LH = tall ? 150 : 132, lane = j => (j - 1) * (LH + 26) + 90, spot = { 0: [-560, 1, 300], 3: [-150, 0, 420], 4: [190, 2, 360], 7: [620, 1, 260], 1: [-690, 2, 330], 2: [-640, 0, 260], 5: [250, 1, 330], 6: [700, 0, 360], 8: [720, 2, 300] };
  const flat = { turn: 0, tilt: 0, size: VH / U, lens: 4, target: [0, FLOOR / U, 0] };
  const bar = i => ({ x: (i - 4) * U, w: .72 * U, h: heights[i] * U });

  // The ball: lands on bar i at beat 21 + i, then hops over the towers.
  const hops = [[0, 0], [1, 0], [2, 0], [3, 0], [4, 0], [5, 0], [6, 0], [7, 0], [8, 0], [7, 1], [6, 2], [5, 1], [4, 2], [3, 1], [2, 2], [3, 3], [4, 2], [4, 2]];
  const land = i => b(21 + i), rowZ = j => -j, RISE = b(29), DOWN = b(38), CLOSE = b(39.4);
  const tower = (i, j, t) => { // height of one tower at t
    const r = random(i * 7 + j * 31), full = j === 0 ? heights[i] : (.7 + r() * 1.5 + j * .28) * (tall ? 1.3 : 1), up = j === 0 ? 1 : damped(t - RISE - .06 - .055 * Math.hypot(i - 8, j), .6, 2.2); let h = full * Math.max(0, up);
    hops.forEach(([x, z], k) => { if (x === i && z === j) h -= .32 * recoil(t - land(k), 3, 6); }); if (t > b(21) && t < b(29) + .3) h += .16 * pulse(t) * (1 - tween(t, b(28), .4)) * (((i + Math.floor(count(t))) % 3) === 0 ? 1 : .35);
    return h * (1 - ease.move(clamp((t - DOWN - .05 * Math.hypot(i - 4, j - 2)) / .8)));
  };
  const zoom = tall ? 1.95 : 1, look = {
    turn: keys([b(28.6), 0], [b(33), -.62, ease.move], [b(38), .42, ease.soft], [b(40), 0, ease.move]), tilt: keys([b(28.6), 0], [b(31.5), .5, ease.move], [b(37.6), .62, ease.soft], [b(40), 1.5705, ease.move]),
    size: keys([b(28.6), flat.size], [b(32), 10.6 * zoom, ease.move], [b(37.6), 9.4 * zoom, ease.soft], [b(40), VH / 96, ease.move]), lens: keys([b(28.6), 4], [b(31), 34, ease.move], [b(38), 34], [b(40), 12, ease.move]),
    target: keys([b(28.6), flat.target], [b(32), [0, tall ? 2.6 : 2.15, -1.6], ease.move], [b(37.6), [.1, tall ? 2.4 : 2.05, -1.8], ease.soft], [b(40), [0, 0, -2], ease.move]),
  };
  const view = t => stage(VH, Object.fromEntries(Object.entries(look).map(([k, f]) => [k, f(t)]))), RECT = [9 * 96, 5 * 96], RY = tall ? 0 : 60;
  const ballAt = t => { const k = clamp(Math.floor(count(t) - 21), -1, hops.length - 1); if (k < 0) return null; const [x, z] = hops[k], [x2, z2] = hops[Math.min(k + 1, hops.length - 1)], u = clamp((t - land(k)) / (land(k + 1) - land(k))), last = k >= hops.length - 1, h1 = tower(x, z, t), h2 = tower(x2, z2, t); return { x: mix(x, x2, u) - 4, z: mix(rowZ(z), rowZ(z2), u), y: mix(h1, h2, u) + .3 + (last ? 0 : 4 * u * (1 - u) * (z || z2 ? 1.5 : .95)), hit: t - land(k) }; };

  // ---- final frame ----
  const icon = { w: tall ? 300 : 330, h: tall ? 186 : 204 }, gap = 56, total = icon.w + gap + name.w, END = b(44.5), home = tall ? [0, -150] : [-total / 2 + icon.w / 2, -30], label = tall ? [0, 70] : [total / 2 - name.w / 2, -30], ball2play = morph(outline.circle(.3 * 96), outline.play(88)), screen = (w, h, r) => outline.box(w, h, r);

  // What each title does: [text, from, to, way in]. Never two the same.
  const titles = [
    [0, b(1), b(7.2), (s, y) => drawTitle => drawTitle(enter.drop(s), y)], [1, b(8.6), b(13.4), (s, y) => draw => draw(enter.slam(s), y)], [2, b(14.4), b(19.6), (s, y) => draw => draw(enter.rise(s, PX), y, true)],
    [3, b(21), b(28), (s, y) => draw => draw(q => { const e = enter.wave(s)(q), k = recoil((s % (60 / (data.bpm ?? 120))) - q.i * .018, 3, 9); return { ...e, y: e.y - 16 * Math.max(0, k) * clamp(s * 2 - 1) }; }, y)], [4, b(29.2), b(37.4), (s, y) => draw => draw(enter.open(s), y)], [5, b(40.2), b(44.35), (s, y) => draw => draw(enter.rise(s, PX), y, true)],
  ];
  function title(g, t, ground) { // dark letters on light grounds, light ones on the rest
    const color = ground === CREAM || ground === SUN ? INK : CREAM;
    for (const [i, a, z, way] of titles) {
      if (t < a || t > z + .22) continue; const out = ease.in(clamp((t - z) / .2)); g.save(); g.translate(0, -out * 260); g.globalAlpha = 1 - out;
      const paint = (how, y, hide) => { const go = () => drawType(g, T[i], 0, y, color, how); if (hide) behindEdge(g, T[i], 0, y, go); else go(); };
      if (i === 1 && t > b(10)) { // the blade cuts the word too
        const k = damped(t - b(10), .5, 3), dx = 8 * k; for (const s of [-1, 1]) { g.save(); g.beginPath(); g.moveTo(-VW, TOP + 64); g.lineTo(VW, TOP - 40); g.lineTo(VW, TOP + s * 400); g.lineTo(-VW, TOP + s * 400); g.closePath(); g.clip(); g.translate(s * dx, s * dx * .7); drawType(g, T[1], 0, TOP, color); g.restore(); }
      } else way(t - a, TOP)(paint);
      g.restore();
    }
  }

  function world(g, t) {
    g.setTransform(S, 0, 0, S, W / 2, H / 2); g.lineCap = 'round';
    const hits = [[b(1), 14], [b(10), 9], [b(11), 9], [b(12), 11], [b(21), 12], [b(42), 8]]; let quake = 0; for (const [h, p] of hits) quake += p * recoil(t - h, 9, 11); g.translate(0, quake);
    // Ground colour, then each flood with its own copy of the title inside: the letters change colour at the edge.
    let bg = CREAM; const last = floods.findLast(f => t >= b(f[0])); g.fillStyle = CREAM; if (last) { const i = floods.indexOf(last); bg = i ? floods[i - 1][1] : CREAM; } g.fillStyle = bg; g.fillRect(-VW, -VH, VW * 2, VH * 2); title(g, t, bg);
    if (last) { const s = t - b(last[0]); g.save(); g.beginPath(); if (last[2] === 'sweep') g.rect(-VW, -VH, t < b(9.1) ? VW + sweep(t) : VW * 2, VH * 2); else { const p = last[0] === 21 ? [bar(0).x, FLOOR - bar(0).h] : last[0] === 29 ? [bar(8).x, FLOOR - bar(8).h] : last[0] === 42 ? [0, RY] : [last[2], last[3]]; g.arc(p[0], p[1], ease.soft(clamp(s / .62)) * Math.hypot(VW, VH), 0, 7); } g.clip(); g.fillStyle = last[1]; g.fillRect(-VW, -VH, VW * 2, VH * 2); title(g, t, last[1]); g.restore(); }
    if (t < b(14.8)) first(g, t); if (t >= b(13.7) && t < b(21.2)) tracks(g, t); if (t >= b(20.98) && t < b(42)) towers(g, t); if (t >= b(40.9)) ending(g, t); if (t > b(8) && t < b(21)) playhead(g, t);
  }

  // Beats 0-14: the clip falls, bounces, stretches and is cut.
  const sweep = t => t < b(9.1) ? mix(-VW / 2 - 40, VW / 2 + 40, ease.move(clamp((t - b(8)) / .55))) : keys([b(9.1), VW / 2 + 40], [b(9.95), (cutAt[0] - .5) * CW, ease.soft], [b(10.4), (cutAt[0] - .5) * CW], [b(10.95), (cutAt[1] - .5) * CW, ease.move], [b(11.4), (cutAt[1] - .5) * CW], [b(11.95), (cutAt[2] - .5) * CW, ease.move], [b(13.6), (cutAt[2] - .5) * CW], [b(14.8), 0, ease.move])(t);
  function first(g, t) {
    const y = t < b(1) ? mix(-VH * .75, 0, (t / b(1)) ** 2) : -250 * arc(t, b(1), b(2.1)) - 84 * arc(t, b(2.1), b(2.85)) - 22 * arc(t, b(2.85), b(3.25)), squash = .30 * recoil(t - b(1), 4.4, 9) + .15 * recoil(t - b(2.1), 4.4, 10) + .06 * recoil(t - b(2.85), 5, 12), ready = .12 * arc(t, b(5), b(6)), k = damped(t - b(5.8), .68, 2.4), grow = Math.max(0, k);
    const w = mix(430 * (1 + squash) * (1 - ready), CW, grow), h = mix(250 * (1 - squash) * (1 + ready * 1.3), CH, grow), by = mix(FLOOR + y - h / 2, CY, grow), turn = .10 * arc(t, b(1), b(2.1)) * (1 - grow);
    // The floor line is drawn by the fall and leaves when the clip takes off.
    const fl = tween(t, b(1) - .02, .5) * (1 - tween(t, b(5.7), .3, ease.in)); if (fl > 0) { g.strokeStyle = INK; g.lineWidth = 8; g.beginPath(); g.moveTo(-VW * .36 * fl, FLOOR + 5); g.lineTo(VW * .36 * fl, FLOOR + 5); g.stroke(); }
    g.strokeStyle = CORAL; [[1, 235, 9], [2.1, 225, 5]].forEach(([n, r, w], i) => [-1, 1].forEach(s => burst(g, s * r, FLOOR - 6, (t - b(n)) / .42, { n: 4, from: 14, to: 120 / (i + 1), width: w, aim: s > 0 ? -.42 : Math.PI + .42, spread: .9, seed: i + 3 + s })));
    if (t < b(10)) { g.save(); g.translate(0, by); g.rotate(turn); g.fillStyle = CORAL; trace(g, outline.box(w, h, 40)); g.fill(); marks(g, 0, w, h, CREAM, tween(t, b(1.1), .3) * 1); g.restore(); return; }
    const pull = ease.in(clamp((t - b(13.5)) / .24)); // they gather strength before leaving
    for (let i = 0; i < 4; i++) { let off = 0; cutAt.forEach((c, j) => { const o = damped(t - b(10 + j), .5, 2.6) * 26; off += (i > j ? 1 : -1) * o * (Math.abs(i - j - .5) < 1 ? 1 : .55); }); const l = edges[i] * CW - CW / 2, r = edges[i + 1] * CW - CW / 2, tip = [-1, 1].reduce((a, s) => { const j = s < 0 ? i - 1 : i; return a + (j >= 0 && j < 3 ? -s * .07 * recoil(t - b(10 + j), 3.2, 7) : 0); }, 0), first = i ? b(9 + i) : b(10), hop = -46 * arc(t, first, first + .34), color = t < first ? CORAL : blend(CORAL, early[i], (t - first) / .08); if (t >= b(14)) continue; g.save(); g.translate((l + r) / 2 + off * (1 - pull * .8), by + hop); g.rotate(tip); g.scale(1 + pull * .05, 1 - pull * .16); g.fillStyle = color; trace(g, outline.box(r - l, h, i === 0 || i === 3 ? 34 : 20)); g.fill(); marks(g, i, r - l, h, color === INK || color === VIOLET || i < 1 ? CREAM : INK, 1); g.restore(); }
    cutAt.forEach((c, j) => { g.strokeStyle = INK; const x = (c - .5) * CW; [-1, 1].forEach(s => burst(g, x, by + s * h / 2, (t - b(10 + j)) / .36, { n: 5, from: 24, to: 120, width: 9, aim: s * Math.PI / 2, spread: 1.5, seed: j + 20 })); });
  }
  // Inside of a clip: a play sign on the first one, sound bars on the others.
  function marks(g, i, w, h, color, k) { if (k <= 0) return; g.fillStyle = color; if (i === 0) { holes(g, w, h, k); const r = Math.min(h * .22, w * .2) * k; trace(g, outline.play(r)); g.fill(); return; } const n = Math.floor((w - 70) / 26), r = random(i * 9 + 1); for (let q = 0; q < n; q++) { const v = (.16 + .5 * r()) * h * k; g.beginPath(); g.roundRect((q - (n - 1) / 2) * 26 - 6, -v / 2, 12, v, 6); g.fill(); } }

  // Film holes along both edges, so that the clip reads as film.
  // Always at the same step from the middle: as the clip grows, new ones are born at its ends (a count that jumps shows for one frame).
  function holes(g, w, h, k) { const s = h * .1, p = s * 2.5, n = Math.ceil(w / p / 2); g.beginPath(); for (let q = -n; q <= n; q++) { const z = s * k * clamp((w / 2 - s * 1.1 - Math.abs(q * p)) / (p * .4)); if (z > 0) for (const e of [-1, 1]) g.roundRect(q * p - z / 2, e * h * .39 - z / 2, z, z, z * .28); } g.fill(); }

  // Beats 14-21: the pieces find their track, others arrive, and all of them stand up as bars.
  function tracks(g, t) {
    const lines = tween(t, b(14.45), .6) * (1 - tween(t, b(19.4), .35, ease.in)), pan = -26 * (t - b(14)); g.fillStyle = shade(TEAL, .86); for (let j = 0; j < 3; j++) { const w = VW * lines; g.fillRect(-VW / 2 + (j % 2 ? VW - w : 0), lane(j) - LH / 2 - 7, w, LH + 14); }
    for (let i = 0; i < 9; i++) {
      const own = mine.indexOf(i), [sx, sl, sw] = spot[i], zz = tall ? .62 : 1, to = [sx * zz + pan, lane(sl), sw * zz, LH, 22], stand = ease.move(clamp((t - b(19.55) - stagger(i, 9, { step: .035 })) / .52)), q = bar(i), up = [q.x, FLOOR - q.h / 2, q.w, q.h, 0]; let r, color, k;
      if (own >= 0) { const l = edges[own] * CW - CW / 2, e = edges[own + 1] * CW - CW / 2, off = [-59, -7, 20, 66][own]; k = damped(t - b(14) - own * .05, .74, 2.1); if (t < b(14)) continue; const from = [(l + e) / 2 + off * .2, CY, (e - l) * 1.05, CH * .84, own % 3 ? 20 : 34]; r = from.map((v, n) => mix(v, to[n], k)); r[1] -= 90 * arc(t, b(14) + own * .05, b(14.8) + own * .05); color = early[own]; }
      else { const n = [1, 2, 5, 6, 8].indexOf(i), s = t - b(15 + n * .75); if (s < 0) continue; k = damped(s, .7, 2.6); r = [...to]; r[0] += (1 - k) * (n % 2 ? 1 : -1) * VW * .7; color = late[i]; }
      r = r.map((v, n) => mix(v, up[n], stand)); const c = blend(color, colors[i] === TEAL ? INK : colors[i], stand); g.save(); g.translate(r[0], r[1]); g.fillStyle = c; trace(g, outline.box(Math.max(2, r[2]), Math.max(2, r[3]), Math.max(0, r[4]))); g.fill(); if (stand < 1) { g.globalAlpha = clamp(1 - stand * 3); marks(g, own === 0 ? 0 : i + 1, r[2], r[3], color === CORAL || color === INK || color === VIOLET ? CREAM : INK, 1); } g.restore();
    }
  }
  // The playhead: it paints the background, cuts, and lets its knob go to become the ball.
  function playhead(g, t) {
    const gone = ease.in(clamp((t - b(19.4)) / .3)), x = t < b(14.8) ? sweep(t) : 0, dip = 26 * [10, 11, 12].reduce((a, n) => a + recoil(t - b(n), 3, 12), 0), top = (tall ? -330 : -175) + dip, end = tall ? 480 : 330, y1 = mix(end, top, gone);
    g.strokeStyle = INK; g.lineWidth = 10; if (gone < 1) { g.beginPath(); g.moveTo(x, top); g.lineTo(x, y1); g.stroke(); }
    // From the line to the first bar in one throw that ends exactly on beat 21.
    const k = clamp((t - b(19.7)) / (b(21) - b(19.7))), q = bar(0), bx = mix(x, q.x, k), by = mix(top, FLOOR - q.h - .3 * U, k) - 300 * 4 * k * (1 - k) * .55, r = mix(27, .3 * U, k); g.fillStyle = blend(INK, CREAM, k * 2.5); g.beginPath(); g.arc(bx, by, r, 0, 7); g.fill();
  }

  // Beats 21-42: bars, then a city, then a screen.
  function towers(g, t) {
    const v = view(t), deep = smooth((t - b(28.6)) / 1), down = smooth((t - b(38)) / 1), join = ease.move(clamp((t - CLOSE) / .5)), rows = t < RISE ? 1 : 5, list = [], dy = RY * ease.move(clamp((t - b(38)) / (b(40) - b(38)))); g.save(); g.translate(0, dy);
    if (deep > 0) { g.strokeStyle = shade(VIOLET, 1.14); g.lineWidth = 2.5; g.globalAlpha = deep * (1 - down); const e = 9; for (let i = -e; i <= e; i++) for (const l of [[[i, 0, -e - 2], [i, 0, e - 2]], [[-e, 0, i - 2], [e, 0, i - 2]]]) { const p = l.map(v.point); g.beginPath(); g.moveTo(...p[0].slice(0, 2)); g.lineTo(...p[1].slice(0, 2)); g.stroke(); } g.globalAlpha = 1; }
    else { const w = tween(t, b(20.6), .4) * (9 * U / 2 + 40); g.strokeStyle = CREAM; g.lineWidth = 8; g.beginPath(); g.moveTo(-w, FLOOR + 6); g.lineTo(w, FLOOR + 6); g.stroke(); }
    for (let j = 0; j < rows; j++) for (let i = 0; i < 9; i++) { const h = tower(i, j, t); if (h < .004 && t < DOWN) continue; const s = mix(.72, 1.012, join), c = j || colors[i] !== TEAL ? colors[(i + j * 4) % 9] : blend(INK, TEAL, (t - b(21.1)) / .25); list.push({ x: i - 4, z: rowZ(j), w: s, d: mix(.02, s, j ? 1 : smooth((t - b(28.4)) / .6)), h: Math.max(.002, h), color: blend(c, CORAL, (t - CLOSE - .035 * Math.hypot(i - 4, j - 2)) / .22), top: mix(1.16, 1, down) }); }
    v.boxes(g, list, { shadow: deep > .02 ? shade(VIOLET, 1 - .3 * deep * (1 - down)) : null });
    const p = ballAt(t); if (p && t < b(40.9)) { const [x, y, s] = v.point([p.x, p.y, p.z]), r = .3 * s, q = .3 * recoil(p.hit, 4, 13) * (1 - down); // shadow under it, squash on landing
      if (deep > .1) { const u = hops[clamp(Math.floor(count(t) - 21), 0, hops.length - 1)], f = v.point([p.x, tower(u[0], u[1], t) + .01, p.z]); g.save(); g.globalAlpha = .28 * deep * clamp(1.5 - (p.y - .3) * .3); g.fillStyle = INK; g.beginPath(); g.ellipse(f[0], f[1], .27 * f[2], .27 * f[2] * Math.max(.02, Math.sin(look.tilt(t))), 0, 0, 7); g.fill(); g.restore(); }
      g.save(); g.translate(x, y + r); g.scale(1 + q, 1 - q); g.fillStyle = CREAM; g.beginPath(); g.arc(0, -r, r, 0, 7); g.fill(); g.restore(); if (t < b(29.4)) { const n = Math.floor(count(t)) - 21; g.strokeStyle = colors[clamp(n, 0, 8)]; burst(g, x0(n), FLOOR - bar(clamp(n, 0, 8)).h, p.hit / .3, { n: 6, from: 40, to: 110, width: 8, aim: -Math.PI / 2, spread: 2.6, seed: n + 40 }); } }
    g.restore();
  }
  const x0 = n => bar(clamp(n, 0, 8)).x;

  // Beats 41-52: the squares are a screen, the ball its play sign; the screen shrinks and the name comes out of it.
  function ending(g, t) {
    const k = damped(t - END, .8, 1.9), q = Math.max(0, k), press = .05 * recoil(t - b(42), 4, 9), w = mix(RECT[0], icon.w, q) * (1 + press), h = mix(RECT[1], icon.h, q) * (1 - press), r = mix(0, 40, tween(t, b(41), .3)), x = mix(0, home[0], q), y = mix(RY, home[1], q), z = mix(1, icon.h / RECT[1] * 1.15, q);
    if (t > END) { const s = t - END - .16; g.save(); if (!tall) { g.beginPath(); g.rect(x + w / 2 + 14, -VH, VW * 2, VH * 2); g.clip(); } drawType(g, name, label[0], label[1], INK, c => { const e = ease.out(clamp((s - c.i * .022) / .55)); return tall ? { y: (1 - e) * 90, alpha: clamp((s - c.i * .022) / .1) } : { x: (e - 1) * (name.w * .8), alpha: s - c.i * .022 > 0 ? 1 : 0 }; }); g.restore(); const y2 = label[1] + (tall ? 150 : 172); behindEdge(g, line, 0, y2, () => drawType(g, line, 0, y2, '#d12652', enter.rise(t - b(46.5), 62))); }
    g.save(); g.translate(x, y); g.fillStyle = CORAL; trace(g, screen(w, h, r)); g.fill(); g.fillStyle = CREAM; holes(g, w, h, ease.pop(clamp((t - b(42)) / .4))); const m = damped(t - b(42), .55, 2.6), size = 1 + .25 * arc(t, b(40.9), b(42)); g.scale(z * size, z * size); g.fillStyle = CREAM; trace(g, ball2play(m), 8 * m, 0); g.fill(); g.restore();
    g.strokeStyle = CORAL; if (t < END) burst(g, 0, RY, (t - b(42)) / .5, { n: 16, from: 560, to: 860, width: 14, seed: 8 });
  }
  const events = [{ t: b(1), what: 'clip lands' }, { t: b(2.1), what: 'small bounce' }, { t: b(2.85), what: 'tiny bounce' }, { t: b(5.8), what: 'clip stretches' }, { t: b(8), until: b(9.1), what: 'playhead sweeps, colour floods' }, { t: b(8.6), what: 'title slams' }, ...[10, 11, 12].map(n => ({ t: b(n), what: 'cut' })), { t: b(14), what: 'pieces jump to their tracks, colour floods' }, ...[0, 1, 2, 3, 4].map(n => ({ t: b(15 + n * .75) + .12, what: 'clip slides in' })), { t: b(19.6), until: b(20.8), what: 'clips stand up' }, ...hops.slice(0, -1).map((_, i) => ({ t: land(i), what: i < 9 ? 'ball hits a bar' : 'ball hits a tower' })), { t: b(28.6), until: b(31), what: 'the picture gains depth, towers rise' }, { t: DOWN, until: b(40), what: 'camera goes over the top, towers sink' }, { t: b(39.6), what: 'squares join into a screen' }, { t: b(42), what: 'ball becomes the play sign, colour floods' }, { t: END, what: 'screen shrinks, name slides out' }, { t: b(46.5), what: 'last line' }];
  return { canvas: film.canvas, duration: b(52), events, draw: t => film.paint(t, world) };
}
