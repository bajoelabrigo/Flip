Real light, a real lens, materials and a film look. Four files that work with `flip/trace.js` (rays) and, except where said, with `flip/film.js` and plain canvases: `flip/lens.js`, `flip/surface.js`, `flip/looks.js`, `flip/fx.js`. Each function has its options written above it.

```js
import * as THREE from 'three';
import { tracer } from 'flip/trace.js';
import { surface, wrap } from 'flip/surface.js';
import { studio, shoot, crane, travel, hand } from 'flip/lens.js';
import { grader } from 'flip/looks.js';
export default async function ({ width: W, height: H }) {
  const look = tracer(W, H), film = grader(W, H), scene = new THREE.Scene(), cam = new THREE.PerspectiveCamera(35, W / H, .01, 50);
  const oak = surface('oak', { planks: 8, scratches: .4, material: { clearcoat: .2, clearcoatRoughness: .3 } });
  scene.add(new THREE.Mesh(wrap(new THREE.BoxGeometry(2.4, .05, 1.4), oak), oak));   // 1 unit = 1 metre
  studio(scene, { at: [0, .1, 0], size: .3, style: 'soft' });
  const fly = crane({ eye: [.5, .5, 1.6], at: [0, .1, 0], mm: 50, f: 2.8 }, { eye: [-.1, .2, .7], at: [0, .1, 0], mm: 50, f: 2.8 });
  return { canvas: film.canvas, duration: 4, draw(t) {
    look(scene, cam, t, s => shoot(cam, fly(travel(s / 4)), hand(s)), { n: 64, grain: 0, vignette: 0 });
    film(look.canvas, t, 'warm print');
  } };
}
```

## Light
- One light tells the story, the others only help. Key to one side and above, 3 to 8 times brighter than the fill; a rim behind separates the subject. If everything is lit, nothing is.
- `studio(scene, {at, size, style})`: soft, drama, product, top, neon. `softbox({at, to, w, h, color, lit})`: `lit` 3 makes a white card white at `to`. A panel as big as the subject and close is soft; small or far is hard.
- Shiny things show the lamps, not the light: `shineOn` moves a panel until its reflection falls on the point you choose. Bottles and phones want a long narrow panel on each side and a dark room.
- `kelvin(2700)` lamp, 5600 day, 8000 shade. Warm lamp against blue window: two temperatures give depth.
- `gobo('blinds' | 'window' | 'leaves' | 'bars')` between lamp and wall: use a small or far lamp, or the shadow melts. `doors(lamp, …)` cuts a panel; do not close a flap longer than the lamp.
- Outdoors: `daylight(scene, 'golden', {turn})`: noon, morning, golden, sunset, blue hour, overcast, night. Sun beside or behind the subject, never behind the camera. Night and blue hour need a warm lamp in the picture.
- Beams need air: `scene.userData.haze` .01 to .04. `storm(t, [2.1])` multiplies a cold lamp for lightning.

## Camera
- Real sizes first: a cup is .1 m. With other units pass `unit`. mm: 24 a place, 35 to 50 people and tables, 85 to 135 detail. f 2.8 on a small thing already melts the background; f 8 for text that must be read.
- `shoot(cam, view, ...shakes)`, then `pinTo(cam, point, u, v)` to put a thing exactly under a title. `fit` frames a whole model. `onScreen` gives the pixel for a label.
- `crane(a, b)(travel(x))` for moves, `landing` to arrive softly, `focusPull` to pass the attention from one thing to another. One move per shot. `hand` .5 to 1 is enough; `hit(t, [[2.3, 1]])` when something heavy lands.
- `facing(cam, screen)` sees a flat screen full frame: end a crane there and cut to the 2D scene.

## Materials
- `surface(name, options)` then `wrap(geometry, material)`, or the drawing is stretched. Names: oak, walnut, pine, ebony, driftwood, one board, marble, black marble, concrete, brushed, rust, gold leaf, leather, linen, denim, satin, wool, knit, paper, kraft, wall, plaster, tiles, hand tiles, brick, stone floor, terrazzo, asphalt, sand, earth.
- Wall of boards, light and dark by turns: `surface('oak', {up: true, planks: 10, across: 1.4, alternate: .8, gap: .003})`.
- Nothing real is perfect: a little of scratches, prints, grime, dust, edges or wet (.2 to .5). Without them it looks like a computer. A new `seed` for each object.
- `printOn(material, (g, S) => …, {rough, raise})` for logos and labels. Build materials once, never inside `draw`.

- `trace.js` also has: wax, skin, milk (`material.userData.wax`), soap and oil (`iridescence`), brushed metal and satin (`anisotropy`), cut-out photos and leaves (a map with `transparent: true`), things without shadow or that only mirrors see (`mesh.userData.shadow`, `unseen`), lamps without reflection (`light.userData.matt`). Its first lines list everything.
- Air with shape: `scene.userData.haze = {density: .4, height: .4, banks: .8, drift: [.06, 0, .02], sky: 1}` is morning mist that lies on the ground and drifts; with `box` it stays inside a room.

## Shapes
`flip/shape.js`, when no box or ball will do. Solids are melted and cut like clay: `solid(melt(.06, carve(drum(.32, .7), put(drum(.27, .7), {at: [0, .06, 0]})), handle))`; also `limb`, `hoop`, `hollow`, `crack`, `flakes`, `ring`, `rows`, `twist`. `sharp: true` for stone and metal.
- `relief(logo, {deep, puff})`: a logo or a word drawn on an empty canvas becomes a thing with its own colours; `puff: 1` is a balloon. Best way to put a brand in a 3D scene.
- `ribbon(points, {show, curl})` unrolls; `path(points).at(k)` moves anything at an even speed. `gear`, `meshes`, `nut`, `grille`. `explode(group, {axis: 'y'})(k)` opens a product layer by layer. `scatter` + `seat` put grass, stones or screws on a model.

## Look
- `film(canvas, t, name, {stops, over, …})`: clean, film, warm print, cool print, seventies, home movie, blue night, silver, black and white, candy. One look per video. Turn off the grain and vignette of trace.js. Titles go in `over`, so they stay clean.
- `measure(canvas).notes` says if it is too dark, burnt or flat. Middle between 25 and 55 for most scenes. Fix light first, `stops` second, look last.
- A brand colour must be exact: `exactColor('#ff5a1f', 'warm print').color` to paint in 2D, `lightFor` for a glowing panel in trace.js.

## Effects on layers
`fx(canvas).glow({size: 30}).to(g)`: any number in order, `.to` ends it. Units are pixels.
- Cut-out over a photo: `.key` or `.edge`, then `.wrap(background)`, then `.shadow`. The three together are what stops it looking pasted.
- Fast 2D movement: `.streak(speedOf(move, t))`. Never leave copies.
- Glass: `.pane` for cards, `.through(relief)` for textured glass, `.wave` for a ring that passes. Air and energy: heat, noise, ink, beam, bolt, comet. Lamps: `.flare({at})`.
- `.macro({at, tilt, turn, focus})` films a flat screen or a page like an object: move `at` and `focus` slowly. Good for interfaces and maps.
- `.glitch` for under half a second and on a sound. One strong effect per shot; it needs a cause and must fade.

## Cost
trace.js: about half a second for a 960x540 picture with n 48; look with n 24, deliver with 64 to 96. looks: about 10 ms. Each effect: a few ms; `bokeh` and `ink`, more.
