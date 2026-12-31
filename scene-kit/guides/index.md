# Writing a scene for render_scene

A scene is one JavaScript module. It describes the picture at any instant; the app draws frame after frame.

```js
import * as THREE from 'three';
import { makeRenderer, smooth } from 'flip/common.js';
export default async function ({ width, height, fps, captions, data, asset }) {
  // build everything once
  return { canvas, duration: 6, draw(t) { /* the whole picture at t seconds */ } };
}
```

## Rules
- `draw(t)` depends only on `t`: frames may be drawn out of order. No `Math.random()`, `Date`, `requestAnimationFrame`, timers or state carried between frames. Use `random(seed)`. Set every position on every call, also what a shot hides or what stays still.
- `canvas` may be 2D or WebGL. A WebGL canvas needs `preserveDrawingBuffer: true` (makeRenderer sets it).
- No internet and no storage. A file is only readable when passed in `assets` ({"photo.jpg": "C:/…"}); load it with `asset('photo.jpg')`. Kinds: images, .hdr, .glb/.gltf/.bin, fonts, and sounds: `await song(asset('song.mp3'))` of `flip/sound.js` gives its beats, levels, bands and wave to move things with. Do not fetch from any CDN.
- Put texts, times and colours in `data` so the video can be changed without rewriting code.
- Draw text only when `captions` is true: the same scene then also gives a clean version.
- `transparent` is true when it goes over a video (render_scene with `transparent`): paint no background, sky, grain or vignette, and leave the rest of the canvas empty.
- `brand` is the user's saved brand, or null: `{name, colors: ['#…' main, second, accent, text], font, tone, logo}`. Use its colours and its logo (`brand.logo && asset(brand.logo)`), and write the texts in its tone. `voice` is what a character says (render_scene with `voice`): `{duration, rate, levels, words: [{t, end, w}]}`. `track` is where a clip of the timeline is (render_scene with `track`), to pin drawings to something that moves in the video: `track.at(t)` → `{x, y, w, h, turn}` in pixels, x, y its centre, t from the start of that clip; put the scene where that clip starts.
- With several `formats` the same code draws each size: measure everything from `width` and `height`, and move things round when it is wide.
- The video file has no sound: voice and music go on the timeline. A scene can bring its own effects, made from what moves in it: `flip/sound.js`, returned as `audio` (see `real`); add_scene_sounds then lays that track. Otherwise return also `events: [{t, what, until}…]` (`until` only for what lasts: wind, water, a pen), written from the same numbers that move the picture ("paper lands", "page crumples"): preview_scene and render_scene give the list back, and add_scene_sounds puts each sound on its event. It guesses from `what`; to choose, add `sound` (whoosh, swoosh, slide, pop, click, type, ding, success, error, hit, boom, rise, fall, magic, camera, glitch, boing, cash, applause, wind, heartbeat, none) and `gain`. Vary them: the same click ten times sounds like a machine.

## Way of working
1. Script first. For a true story of about 50 seconds: 110 to 120 words. It opens with somebody doing something, in under 15 words, never "did you know". At most three numbers. The surprise waits for the end, and the last sentence is short enough to quote. Find a source for every fact and keep its nuance ("one of the first", "according to legend"). Show the user the script and the sources before drawing.
   One idea per shot, a change every 2–4 seconds, and each thing is on screen when the voice names it. Dates and names go inside the world: a sign, a plaque, a page.
2. Make the voice (local_tts_generate) and read its word times (transcribe, get_transcript). Write those times in `data`; the picture follows the voice.
3. `scene_guide({style})`, start from its example.
4. `preview_scene` (without `times` it picks 8, on your events). `around: 2.4` shows the instant and the 4 pictures each side: use it on every hit and every join. `crop` looks close at a corner, `beside` puts a picture to compare with next to them, and `slice: 0.5` one column of the picture through all of the time (teeth: it trembles; a step: it jumps). `render_scene` with `draft: true` is a quick video to judge the movement; `from` and `seconds` draw only a stretch. Look: is anything cut, floating, crossing another object, hidden by a caption? Is the subject lit? Fix and look again. Show the user one finished frame before drawing the rest.
5. `check_scene`: fix what it finds, and check again. It does not see bad taste: step 4 does.
6. `render_scene`, `get_job({id, wait})`, `add_scene_sounds`, music, and `review_timeline`. To change a text or a colour later, `edit_scene`: do not write the scene again.
7. Before delivering, look at one frame of every shot and answer for each: do you see what the voice says at that moment? is it understood without sound? is anything tiny, cut, floating, crossed or physically impossible? do two things that are compared share the scale? Fix every "no", then show it.

## Script for an explanation (board, mannequin, pixel, object, cutaway, map, dossier, crumple)
Open with something that contradicts what one expects, then the question it raises, the cause step by step joined by "but" and "so", and end with the consequence or another question. A story about people (story, paper, shadow, collage, a Bible passage) does not open like that: it opens with someone doing something.

## Documentaries (noir, dossier, crumple, board, map)
- Script of 60 to 90 words for 25 to 40 seconds: something that contradicts what one expects, the question it raises, the cause step by step, and at the end another question or the consequence. Told to one person, sentences joined by "but", "so", "and that is why". Two sources for each figure and a comparison people know.
- Write a list before drawing: words said → what is seen → what happens at that instant. Show the thing that is named, not a symbol of it: "it drops a metre a year" is the water going down a metre, not an arrow.
- Three movements at once: the camera travels the whole shot (2 to 8 %), something happens on a word every half second or so, and small pieces stay alive. Nothing still for more than a second.
- Each shot: background, one sharp subject at least half the width, something blurred in front. If the subject cannot be named in one second, it is too small or there is too much.
- At most two texts at a time, three words each, on a support (strip, label, tape), after the picture and never instead of it. The first three seconds must work without sound.
- Pictures: the user's own; NASA Earth Observatory, Library of Congress, Wikimedia Commons and archive.org have many free ones, but read the licence of each file, keep the credit in a text file, and ask before downloading. A generated picture is a recreation: say so when it could pass for a document. Real people only with a photo the user may use.
- Sound: voice first; music about 18 dB under it and lower while it speaks; one effect per action, 12 to 18 dB under the voice.

A 6 s test takes from seconds to a few minutes; `cinemaCamera` with many exposures is the slow part (n: 8 while testing).

## Imports
`three`, `three/addons/…` (RoomEnvironment, RoundedBoxGeometry, TextGeometry, DecalGeometry, GLTFLoader, HDRLoader, SVGLoader, FontLoader, TTFLoader, BufferGeometryUtils, SkeletonUtils, SimplexNoise, ImprovedNoise, MeshSurfaceSampler, EffectComposer, RenderPass, OutputPass, UnrealBloomPass, BokehPass, SMAAPass, ShaderPass, RenderPixelatedPass).

`flip/common.js`
- `random(seed)()`, `clamp(x,a,b)`, `mix(a,b,k)`, `smooth(x)`, `ramp(x,from,to)` 0..1 eased, `spring(x)` overshoot
- `makeCanvas(w,h,(g,w,h)=>…)`, `colorMap(canvas,[rx,ry])`, `dataMap(…)` for bump/roughness, `fbm(x,y,octaves)`, `ridge(…)` 0..1
- `timeline([{id,start}…], duration).at(t)` → `{id, s, k, from, to, length}`
- `makeRenderer(w,h)`; `cinemaCamera(gl,w,h)` → `cinema(scene, camera, t, place, {n, shutter, lights})`: depth of field (`camera.userData.aperture`, `.target`, `.focus`), motion blur, soft shadows (`light.userData.size`). `place(tt)` sets the scene; clamp tt to the shot's from..to
- `finish(g, gl, w, h, t, {glow, vignette, grain})` copies the picture to a 2D canvas with film finish
- `captionGroups(line, from, to)` or `captionGroups([{w,t}…], from, to)`; `caption(g,w,h,groups,t,{px,y,font,active})`

`flip/cubes.js`: `person`, `pose`, `stand`, `step`, `reach`, `rest`, `blink`, `talk`, `carve`, `heap`, `pictureCubes`, `cubesOf`, `pour`, `letters`. `flip/ink.js`: `inkPerson`. `flip/pixel.js`: `pixelScreen`, `toon`, `outlined`. `flip/mannequin.js`: `mannequin`, `walk`, `stand`, `reach`. `flip/collage.js`: `picture`, `layer`, `particles`, `paper`, `iris`, `onPicture`, `risingWords`. `flip/story.js`: `stage`, `hero`, `handAt`, `paintedSky`, `stars`, `hill`, `house`, `littleStar`, `tail`, `jar`, `glow`, `weather`, `fog`, `living`, `filmed`. `flip/paper.js`: `cut`, `poly`, `seaShape`, `cloudShape`, `starShape`, `windowFrame`. `flip/shadow.js`: `shadowStage`, `puppet`, `stride`, `limb`, `hole`. `flip/map.js`: `reliefMap`, `cargoShip`, `clouds`, `pin`. `flip/cutaway.js`: `cutaway`. `flip/noir.js`: `noir`, `graded`, `shaft`, `mist`, `halo`, `embers`, `vanish`, `lens`, `plate`, `lit`. `flip/dossier.js`: `printed`, `sheet`, `tape`, `slab`, `badge`, `scribble`, `count`, `whip`. `flip/crumple.js`: `stepped`, `boil`, `swift`, `crumpled`, `torn`, `band`, `scissors`, `taped`, `headline`, `paperMap`, `pool`, `thread`, `curve`, `along`, `screwUp`. `flip/motion.js`: `ease`, `tween`, `keys`, `damped`, `arc`, `recoil`, `beats`, `stagger`, `motionBlur`, `setType`, `drawType`, `figure`, `enter`, `behindEdge`, `outline`, `morph`, `trace`, `trim`, `wordDots`, `burst`, `pass`, `card`, `blend`, `shade`, `stage`, `chain`, `camera`, `stretch`, `swap`, `swapWidth`, `odometer`, `pointer`, `handwriting`, `diagram`. `flip/screen.js`: `screen`. `flip/speech.js`: `speech`, `spaced`. `flip/puppet.js`: `person`, `people`, `puppet`, `acting`, `painted`. `flip/figures.js`: `icon`, `iconNames`, `reaction`, `reactionNames`; icons: heart star chat share play pause check close plus minus search home bell user users camera video image music mic sound book cross flame sun moon cloud clock calendar pin phone laptop gear lock download upload arrow bolt gift cart chart scissors globe mail trophy text wand; reactions: love like pray joy wow sad fire party clap. `flip/film.js`: `film`, `track`, `after`, `hang`, `rise`, `facing`, `from`, `walk`, `proof`.

Kits for any style (each function has its options written above it in the file; read the topic first: `scene_guide({style: "light" | "physics" | "directing"})`):
`flip/trace.js`: `tracer`, real light on any three.js scene. `flip/inside.js` and `flip/mechanism.js`: an object that works, sawn open (topic `inside`). `flip/physics.js`: `physics`, bodies that push and fall. `flip/sound.js`: `sound` (`strike hits roll whoosh riser boom ui hum engine note drum tune air`), `song` and `music` (beats, levels), `MATERIALS`. `flip/shape.js`: `solid`, `melt`, `carve`, `relief` (a logo in 3D), `ribbon`, `path`, `gear`, `explode`, `scatter`. `flip/surface.js`: `surface`, `wrap`, `printOn`. `flip/lens.js`: `studio`, `daylight`, `softbox`, `shoot`, `crane`, `focusPull`, `hand`, `fit`, `pinTo`. `flip/looks.js`: `grader`, `LOOKS`, `exactColor`, `measure`. `flip/fx.js`: `fx`, effects on a finished layer. `flip/sim.js`: `record`, `timeMap`, `soft` (cloth, rope, jelly, balloon, hair), `shatter`, `pane`, `vase`, `emit`, `grow`, `grass`, `dents`, `bendy`. `flip/smoke.js`: `puffs`, `fire`, `blast`, `smoke`, `bolt`. `flip/water.js`: `ripples`, `ocean`, `pour`, `crown`, `liquid`, `wetGlass`, `frost`, `sand`.
`flip/type.js`: `glide` `impulse` `kick` `readTime` `onFrame`; letters `drawLetters` `spread` `heavier` `wash` `glint`; selectors `range` `animator`; entrances `climb` `land` `through` `scatter` `typewriter` `decode` `tighten`; `onPath` `wrap` `fitType` `hang` `prose`; numbers `counter` `wheels`; `subtitle` `phrases` `halation`. `flip/draw.js`: shapes `svg` `path` `lay` `cut` `combine` `grow` `comet` `arrow` `strike`; `callout` `redact` `stamp` `comment`; charts `barChart` `lineChart` `donut` `spectrum` `waveform`; screens `frame` `terminal` `editor` `menu` `dialog` `cursor` `chips`; `say` `grid` `reorder` `shutter`.
`flip/hand.js`: `hand`, a human hand with bones, skin and nails; `POSES`, `blend`. `flip/car.js`: `car` (sports), `rally` (square, eighties), `ride` (springs over any ground: jumps, landings, their hits). `flip/terrain.js`: `land` `coat` `ground` (mountains, snow), `woods`, `bushes`, `road`.
Not sure which one does it? `scene_guide({search: "smoke wind"})` finds the function.

Fonts: Poppins 800/900, Montserrat 700, Inter 600, Playfair Display 700, Special Elite, "Press Start 2P", Anton 400 (condensed), Caveat 700 (handwriting).

## Framing
A vertical picture is narrow: a camera at distance d with field of view f sees d·tan(f/2)·2·(width/height) across. Step back when width < height. Keep faces and captions out of the bottom 20 % and the right 12 % (app buttons).
