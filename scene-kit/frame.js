// Runs one scene inside Flip Studio's render_scene. Talks only to the app's own local server.
// The page has no origin of its own, so a picture given to the scene counts as foreign and would
// taint the canvas. Asked for with CORS (our server allows it), it can be drawn like any other.
const src = Object.getOwnPropertyDescriptor(HTMLImageElement.prototype, 'src');
Object.defineProperty(HTMLImageElement.prototype, 'src', { ...src, set(url) { this.crossOrigin ??= 'anonymous'; src.set.call(this, url); } });

const say = async (call, body, query = '') => (await fetch(`${call}${query}`, { method: 'POST', body })).json();
const text = x => (x instanceof Error ? x.stack || x.message : typeof x === 'object' ? JSON.stringify(x) : String(x)).replaceAll(location.origin, '').replace(/\/[0-9a-f]{32}/g, '');
const fail = x => say('error', text(x)).catch(() => {});
for (const kind of ['error', 'warn', 'log']) { const old = console[kind]; console[kind] = (...a) => { old(...a); say('log', `${kind}: ${a.map(text).join(' ')}`).catch(() => {}); }; }
addEventListener('error', e => fail(e.error ?? e.message)); addEventListener('unhandledrejection', e => fail(e.reason));
addEventListener('securitypolicyviolation', e => say('log', `blocked: ${e.violatedDirective} ${e.blockedURI}`).catch(() => {}));

const FONTS = { Anton: ['Anton-Regular', '400'], 'Press Start 2P': ['PressStart2P-Regular', '400'], 'Special Elite': ['SpecialElite-Regular', '400'], 'Playfair Display': ['PlayfairDisplay-Bold', '700'], Poppins: ['Poppins-ExtraBold', '800 900'], Montserrat: ['Montserrat-Bold', '700'], Inter: ['Inter-SemiBold', '600'], Caveat: ['Caveat-Bold', '700'] };
try {
  await Promise.all(Object.entries(FONTS).map(async ([name, [file, weight]]) => document.fonts.add(await new FontFace(name, `url(fonts/${file}.ttf)`, { weight }).load())));
  const request = (await import('./request.js')).default, { mode, ...given } = request;
  // Two things the kit needs to know wherever it draws: whether there is a background, and whether this is only a check.
  globalThis.flip = { transparent: request.transparent, quick: mode === 'check', draft: !!request.draft };
  const check = mode === 'check' ? await import('./check.js') : null; check?.listen();
  // Where a followed thing is, in pixels of this picture: track.at(t) -> { x, y (its centre), w, h, turn in degrees }.
  if (given.track) { const { points, rate, duration } = given.track, W = given.width, H = given.height; given.track = { duration, rate, at(t) { const k = Math.min(points.length - 1, Math.max(0, t * rate)), i = Math.floor(k), a = points[i], b = points[Math.min(i + 1, points.length - 1)], m = j => a[j] + (b[j] - a[j]) * (k - i); return { x: m(0) * W, y: m(1) * H, w: m(2) * W, h: m(3) * H, turn: m(4) }; } }; }
  const build = (await import('./scene.js')).default;
  if (typeof build !== 'function') throw new Error('The scene must have a default export: async ({ width, height, fps, captions, data, asset }) => ({ canvas, duration, draw(t) })');
  const scene = await build({ ...given, asset: name => new URL(`assets/${name}`, document.baseURI).href });
  if (!scene?.canvas?.getContext || typeof scene.draw !== 'function') throw new Error('The scene must return { canvas, duration, draw(t) }');
  const { canvas } = scene;
  if (check && !(scene.duration > 0 && scene.duration <= 600)) throw new Error('The scene must return a duration in seconds, up to 600');
  // Sound the scene made for itself (kit/sound.js): a WAV that goes beside the video.
  if (!check && scene.audio) await say('sound', scene.audio);
  let job = await say('ready', JSON.stringify({ duration: scene.duration, events: scene.events }));
  if (check) {
    const alive = () => say('ready', JSON.stringify({ duration: scene.duration })); let report;
    if (typeof request.slice === 'number') { const c = await check.slice(scene, given, { at: request.slice, row: request.sliceRow, alive }), b = await c.convertToBlob({ type: 'image/jpeg', quality: .9 }); report = { seconds: scene.duration, slice: await new Promise(done => { const r = new FileReader(); r.onload = () => done(r.result); r.readAsDataURL(b); }) }; }
    else { report = await check.check(scene, given, alive); if (request.inspect?.length) report.inspected = await check.inspect(scene, given, request.inspect.map(t => Math.min(t, scene.duration - 1e-3))); }
    await say('report', JSON.stringify(report)); job = { done: true };
  }
  let told = false;
  while (!job.done && job.i !== undefined) {
    await scene.draw(job.t);
    const blob = await new Promise(done => canvas.toBlob(done, request.transparent ? 'image/png' : 'image/jpeg', 0.96));
    if (!blob) throw new Error('The canvas could not be read');
    if (request.transparent && !told) { told = true; const spot = new OffscreenCanvas(32, 32).getContext('2d'); spot.drawImage(canvas, 0, 0, 32, 32); const a = spot.getImageData(0, 0, 32, 32).data; if (a.every((v, i) => i % 4 !== 3 || v > 250)) console.warn('asked for a transparent background, but the scene paints all of it: it will cover the video under it'); }
    job = await say('frame', await blob.arrayBuffer(), `?i=${job.i}`);
  }
} catch (x) { fail(x); }
