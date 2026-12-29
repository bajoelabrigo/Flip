// Watches a scene the way a careful editor would, without delivering a video: texts cut, hidden, too small, too pale or
// too short to read, moments when nothing moves, an empty start and an end that is cut short.
const lum = ([r, g, b]) => { const f = v => (v /= 255) <= .03928 ? v / 12.92 : ((v + .055) / 1.055) ** 2.4; return .2126 * f(r) + .7152 * f(g) + .0722 * f(b); };
let seen = null, size = [0, 0];
// Notes every text drawn on a canvas as big as the picture; what a scene draws on its own little sheets is not seen.
export function listen() {
  for (const kind of ['fillText']) { const old = CanvasRenderingContext2D.prototype[kind]; CanvasRenderingContext2D.prototype[kind] = function (s, x, y, ...rest) {
    if (seen && this.canvas.width === size[0] && this.canvas.height === size[1] && String(s).trim()) { const m = this.getTransform(), q = this.measureText(s), at = (a, b) => { const p = m.transformPoint({ x: a, y: b }); return [p.x, p.y]; }, c = [at(x - q.actualBoundingBoxLeft, y - q.actualBoundingBoxAscent), at(x + q.actualBoundingBoxRight, y - q.actualBoundingBoxAscent), at(x + q.actualBoundingBoxRight, y + q.actualBoundingBoxDescent), at(x - q.actualBoundingBoxLeft, y + q.actualBoundingBoxDescent)], X = c.map(p => p[0]), Y = c.map(p => p[1]), px = parseFloat(/([\d.]+)px/.exec(this.font)?.[1] ?? 0) * Math.hypot(m.c, m.d);
      seen.push({ s: String(s), x0: Math.min(...X), x1: Math.max(...X), y0: Math.min(...Y), y1: Math.max(...Y), px, alpha: this.globalAlpha, color: String(this.fillStyle), base: at(x, y)[1] }); }
    return old.call(this, s, x, y, ...rest); }; }
}
// Letters drawn one by one become the line they form.
function lines(list) {
  const out = []; for (const q of list) { const l = out.at(-1), gap = l ? q.x0 - l.x1 : 0; if (l && Math.abs(q.px - l.px) < q.px * .12 && Math.abs(q.base - l.base) < q.px * .3 && gap > -q.px * .4 && gap < q.px * .75) { l.parts.push([gap / q.px, q.s]); l.x1 = Math.max(l.x1, q.x1); l.y0 = Math.min(l.y0, q.y0); l.y1 = Math.max(l.y1, q.y1); l.alpha = Math.min(l.alpha, q.alpha); l.inks[q.color] = (l.inks[q.color] ?? 0) + q.s.length; } else out.push({ ...q, parts: [[0, q.s]], inks: { [q.color]: q.s.length } }); }
  // A space is a gap wider than the ones between the letters of the same line, whatever its spacing.
  for (const l of out) { const gaps = l.parts.slice(1).map(p => p[0]).sort((a, b) => a - b), single = l.parts.reduce((n, p) => n + p[1].length, 0) < l.parts.length * 1.5, wide = !single ? .085 : gaps.length > 3 ? Math.min(.2, gaps[gaps.length >> 1]) + .1 : .13; l.s = l.parts.map(([gap, c], i) => (i && gap > wide ? ' ' : '') + c).join(''); }
  for (const l of out) l.color = Object.entries(l.inks).sort((a, b) => b[1] - a[1])[0][0];
  return out.filter(l => l.alpha > .5 && l.x1 > l.x0);
}
export async function check(scene, { width: W, height: H, fps, transparent, voice }, alive = async () => {}) {
  size = [W, H]; const D = scene.duration, n = Math.min(300, Math.max(8, Math.round(D * 8))), step = D / n, small = new OffscreenCanvas(96, Math.round(96 * H / W)), g = small.getContext('2d', { willReadFrequently: true }), full = new OffscreenCanvas(W, H), f = full.getContext('2d', { willReadFrequently: true }), problems = [], tell = (kind, t, detail, text) => problems.push({ kind, t: Math.round(t * 100) / 100, detail, ...(text ? { text: text.slice(0, 80) } : {}) });
  const moments = [], shown = new Map(); let last = null, told_at = performance.now();
  for (let i = 0; i <= n; i++) {
    if (performance.now() - told_at > 8000) { told_at = performance.now(); await alive(); }   // a slow scene is not a stuck one
    const t = Math.min(D - .5 / fps, i * step); seen = []; await scene.draw(t); const ls = lines(seen); seen = null; g.clearRect(0, 0, 96, small.height); g.drawImage(scene.canvas, 0, 0, 96, small.height); const d = g.getImageData(0, 0, 96, small.height).data; let sum = 0, sq = 0, diff = 0, clear = 0;
    for (let j = 0; j < d.length; j += 4) { const v = (d[j] + d[j + 1] * 2 + d[j + 2]) / 4; sum += v; sq += v * v; if (last) diff += (Math.abs(d[j] - last[j]) + Math.abs(d[j + 1] - last[j + 1]) + Math.abs(d[j + 2] - last[j + 2]) + Math.abs(d[j + 3] - last[j + 3])) / 3; if (d[j + 3] < 8) clear++; } const m = d.length / 4; last = d; moments.push({ t, flat: Math.sqrt(Math.max(0, sq / m - (sum / m) ** 2)), diff: diff / m, clear: clear / m });
    for (const l of ls) { const key = l.s + '|' + Math.round(l.px), at = shown.get(key) ?? shown.set(key, []).get(key); at.push({ i, t, ...l }); }
  }
  // What stays in its place in two samples in a row can be judged; what is arriving or leaving, not.
  const still = []; for (const at of shown.values()) { let run = []; const close = () => { if (run.length >= 2) still.push(run); run = []; }; for (const q of at) { const p = run.at(-1); if (p && (q.i > p.i + 1 || q.i !== p.i && Math.hypot(q.x0 - p.x0, q.y0 - p.y0) > W * .012)) close(); if (!run.length || q.i !== run.at(-1).i) run.push(q); } close(); }
  const all = new Map(); for (const at of shown.values()) for (const q of at) (all.get(q.s) ?? all.set(q.s, []).get(q.s)).push(q.i);
  const side = Math.min(W, H), told = new Set(), once = (k, f) => { if (!told.has(k)) { told.add(k); f(); } };
  for (const run of still) {
    const q = run[run.length >> 1], from = run[0].t, to = run.at(-1).t, words = q.s.split(/\s+/).length, key = q.s;
    if (q.x0 < -3 || q.y0 < -3 || q.x1 > W + 3 || q.y1 > H + 3) once('cut' + key, () => tell('text_cut', q.t, `goes ${Math.round(Math.max(-q.x0, -q.y0, q.x1 - W, q.y1 - H))} px out of the picture`, q.s));
    else if (Math.min(q.x0, W - q.x1) < W * .03) once('edge' + key, () => tell('text_at_edge', q.t, 'less than 3 % from the side', q.s));
    if (q.px < side * .026) once('small' + key, () => tell('text_small', q.t, `${Math.round(q.px)} px; at least ${Math.round(side * .026)} to be read on a phone`, q.s));
    if (H > W && q.y0 > H * .82) once('app' + key, () => tell('text_under_app_buttons', q.t, 'in the bottom 18 %, where TikTok, Reels and Shorts put theirs', q.s));
    // Captions last what the voice takes to say them.
    const plain = x => x.toLowerCase().replace(/[^\p{L}\p{N} ]/gu, '').trim(), said = voice?.words?.length && plain(voice.words.map(w => w.w).join(' ')).includes(plain(q.s));
    const at = (all.get(q.s) ?? []); let a = q.i, b = q.i; while (at.includes(a - 1)) a--; while (at.includes(b + 1)) b++;
    // One that settles with a small bounce is read while it moves: all the time it is seen counts, less its coming and going.
    const seconds = Math.max(to - from + step, (b - a + 1) * step - .5); if (!said && words > 1 && seconds < .25 + words * .16 && to < D - step * 2) once('fast' + key, () => tell('text_too_short', from, `still for ${seconds.toFixed(1)} s, ${words} words`, q.s));
  }
  // Colours and what lies on top, looked at in the finished picture.
  const looks = still.map(r => r[r.length >> 1]).filter(q => q.x1 - q.x0 > 4 && q.px >= 8).slice(0, 80).sort((a, b) => a.t - b.t); let now = -1;
  for (const q of looks) {
    if (q.t !== now) { await scene.draw(now = q.t); f.clearRect(0, 0, W, H); f.drawImage(scene.canvas, 0, 0, W, H); } const x = Math.max(0, Math.floor(q.x0)), y = Math.max(0, Math.floor(q.y0)), w = Math.min(W - x, Math.ceil(q.x1 - x)), h = Math.min(H - y, Math.ceil(q.y1 - y)); if (w < 4 || h < 4) continue;
    f.save(); f.fillStyle = q.color; const own = /^#/.test(f.fillStyle) ? [1, 3, 5].map(i => parseInt(f.fillStyle.slice(i, i + 2), 16)) : f.fillStyle.match(/[\d.]+/g)?.slice(0, 3).map(Number); f.restore(); if (!own) continue; const d = f.getImageData(x, y, w, h).data, bg = []; let mine = 0, all = 0;
    for (let j = 0; j < d.length; j += 4 * Math.max(1, Math.floor(w * h / 20000))) { all++; if (d[j + 3] < 128) continue; const e = Math.abs(d[j] - own[0]) + Math.abs(d[j + 1] - own[1]) + Math.abs(d[j + 2] - own[2]); if (e < 60) mine++; else if (e > 110) bg.push([d[j], d[j + 1], d[j + 2]]); }
    if (mine / all < .05) once('hidden' + q.s, () => tell('text_hidden', q.t, 'its colour is hardly seen where it was drawn: something covers it, or it has no contrast', q.s));
    else if (bg.length > all * .1) { bg.sort((a, b) => lum(a) - lum(b)); const b = lum(bg[bg.length >> 1]), a = lum(own), c = (Math.max(a, b) + .05) / (Math.min(a, b) + .05); if (c < (q.px > side * .045 ? 2.2 : 3)) once('pale' + q.s, () => tell('low_contrast', q.t, `contrast ${c.toFixed(1)} with what is behind; at least ${q.px > side * .045 ? 2.2 : 3}`, q.s)); }
  }
  for (const a of still) for (const b of still) { if (a === b || a[0].s >= b[0].s) continue; const p = a.find(q => b.some(r => r.i === q.i)); if (!p) continue; const r = b.find(q => q.i === p.i), w = Math.min(p.x1, r.x1) - Math.max(p.x0, r.x0), h = Math.min(p.y1, r.y1) - Math.max(p.y0, r.y0); if (w > 0 && h > 0 && w * h > .15 * Math.min((p.x1 - p.x0) * (p.y1 - p.y0), (r.x1 - r.x0) * (r.y1 - r.y0))) once('over' + p.s + r.s, () => tell('texts_overlap', p.t, `with "${r.s.slice(0, 40)}"`, p.s)); }
  // Movement. The end may rest: that is where the message is read.
  const quiet = moments.map(m => m.diff < .12); let a = 1; const ends = moments.length - 1; let tail = ends; while (tail > 1 && quiet[tail]) tail--;
  for (let i = 1; i <= tail + 1; i++) if (i > tail || !quiet[i]) { const long = moments[Math.min(i, ends) - 1].t - moments[Math.max(0, a - 1)].t; if (long > 1) tell('nothing_moves', moments[a - 1].t, `for ${long.toFixed(1)} s`); a = i + 1; }
  const texts = still.filter(r => r.at(-1).t > D - 2 * step), rest = texts.length ? D - Math.max(...texts.map(r => r[0].t)) : D; if (texts.length && rest < 1) tell('short_ending', D - rest, `the last text is still for only ${rest.toFixed(1)} s; give it at least 1`);
  const empty = moments.map(m => transparent ? m.clear > .998 : m.flat < 1.2); if (empty[0] && empty[1]) tell('empty_start', 0, 'the first picture is empty: people swipe on it'); if (empty[ends]) tell('empty_end', D, 'the last picture is empty'); for (let i = 2, from = -1; i <= ends; i++) { if (empty[i] && from < 0) from = i; if ((!empty[i] || i === ends) && from > 0) { if (moments[i].t - moments[from].t > .6 && i < ends) tell('empty_picture', moments[from].t, `for ${(moments[i].t - moments[from].t).toFixed(1)} s`); from = -1; } }
  if (transparent && moments.every(m => m.clear < .02)) tell('not_transparent', 0, 'asked for a transparent background and the scene paints all of it: leave its background out when `transparent` is true');
  return { seconds: D, looked_at: moments.length, texts: [...new Set(still.map(r => r[0].s))].slice(0, 60), problems: problems.sort((x, y) => x.t - y.t) };
}
