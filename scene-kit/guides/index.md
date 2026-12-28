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
- No internet and no storage. A file is only readable when passed in `assets` ({"photo.jpg": "C:/…"}); load it with `asset('photo.jpg')`. Kinds: images, .hdr, .glb/.gltf/.bin, fonts. Do not fetch from any CDN.
- Put texts, times and colours in `data` so the video can be changed without rewriting code.
- Draw text only when `captions` is true: the same scene then also gives a clean version.
- The video has no sound: add voice, music and effects on the timeline.

## Way of working
1. Script first. For a true story of about 50 seconds: 110 to 120 words. It opens with somebody doing something, in under 15 words, never "did you know". At most three numbers. The surprise waits for the end, and the last sentence is short enough to quote. Find a source for every fact and keep its nuance ("one of the first", "according to legend"). Show the user the script and the sources before drawing.
   One idea per shot, a change every 2–4 seconds, and each thing is on screen when the voice names it. Dates and names go inside the world: a sign, a plaque, a page.
2. Make the voice (local_tts_generate) and read its word times (transcribe, get_transcript). Write those times in `data`; the picture follows the voice.
3. `scene_guide({style})`, start from its example.
4. `preview_scene` at one moment per shot. Look: is anything cut, floating, crossing another object, hidden by a caption? Is the subject lit? Fix and look again.
5. `render_scene`, `get_job({id, wait})`, then sound on the timeline and `review_timeline`.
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

`flip/blocks.js`: `person`, `dog`, `tree`, `cloud`, `stand`, `billboard`, `box`, `mat`. `flip/ink.js`: `inkPerson`. `flip/pixel.js`: `pixelScreen`, `toon`, `outlined`. `flip/mannequin.js`: `mannequin`, `walk`, `stand`, `reach`. `flip/collage.js`: `picture`, `layer`, `particles`, `paper`, `iris`, `onPicture`, `risingWords`. `flip/story.js`: `stage`, `hero`, `handAt`, `paintedSky`, `stars`, `hill`, `house`, `littleStar`, `tail`, `jar`, `glow`, `weather`, `fog`, `living`, `filmed`. `flip/paper.js`: `cut`, `poly`, `seaShape`, `cloudShape`, `starShape`, `windowFrame`. `flip/shadow.js`: `shadowStage`, `puppet`, `stride`, `limb`, `hole`. `flip/map.js`: `reliefMap`, `cargoShip`, `clouds`, `pin`. `flip/cutaway.js`: `cutaway`. `flip/noir.js`: `noir`, `graded`, `shaft`, `mist`, `halo`, `embers`, `vanish`, `lens`, `plate`, `lit`. `flip/dossier.js`: `printed`, `sheet`, `tape`, `slab`, `badge`, `scribble`, `count`, `whip`.

Fonts: Poppins 800/900, Montserrat 700, Inter 600, Playfair Display 700, Special Elite, "Press Start 2P", Anton 400 (condensed).

## Framing
A vertical picture is narrow: a camera at distance d with field of view f sees d·tan(f/2)·2·(width/height) across. Step back when width < height. Keep faces and captions out of the bottom 20 % and the right 12 % (app buttons).
