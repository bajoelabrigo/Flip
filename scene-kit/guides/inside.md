# How something works, cut open

An object that works for real, sawn open while it works: a lock, a pen, a lighter, a tap. `flip/inside.js` (bench, drone, slide, METALS), `flip/mechanism.js` (spring, ride, lean, clashes), `flip/shape.js` (solids), `flip/trace.js` (light and cut).

## The film
- A conflict, not an explanation: the wrong key against the right one. The question in the first 3 seconds, the inside before second 5, 15 to 25 seconds in all, and a last sentence that answers it.
- Two parts that meet have different colours, so the meeting line is read at a glance. Close on the part that decides most of the time; wide only at the start and at the end.
- Find out how it really works (an expired patent is good) and write first what touches what, in order. A fact that cannot be checked is not said.

## Order of work
1. **Solids.** Each part is a closed solid in its own coordinates, in one unit (cm). A hole is `carve`, never a drawing. Leave .01 to .02 between parts that slide. Build whole parts: the cut is made by the light.
2. **Causes.** Only say where the hand is: how far the key is in, how much it turns. All the rest is worked out from that: `ride(edge, y, tip, half)` pushes a pin with the teeth that pass under it, `lean(outline, r)` rests a ball on a cam, `spring().fit(length)` fills the room that is left. Nobody moves a pin by hand.
   Also by their measures: `crank` (piston and rod), `bars` (four joined bars), `meshes` of shape.js (gears), `thread` + `screwed` (a screw that climbs what it turns).
3. **Clashes.** `clashes(parts, place, times)` says what goes into what, how deep and when. `times`: ten a second. Fix it in the solids or in the causes, not by hiding it. Zero before going on.
4. **Draft** with a plain renderer (or `n: 6`): is it understood without words?
5. **Light and cut.** Below.
6. **Voice, sounds of the metal** (`flip/sound.js`), captions.

```js
import { tracer } from 'flip/trace.js';
import { bench, drone, slide, METALS } from 'flip/inside.js';
const look = tracer(width, height), scene = new THREE.Scene(), cam = new THREE.PerspectiveCamera(30, width / height, .1, 200);
bench(scene, { size: 5, at: [0, 2, 0] });                          // size: its largest side
body.userData.cut = true; barrel.userData.cut = 'own';             // 'own': the cut turns with that part
const open = slide(scene, [3.2, 4.9], { from: -2.7, to: 2.7 });    // the front half goes, from left to right, down to z = 0
const fly = drone([[0, [5, 3.6, 19], [0, 1.6, 0]], [3, [2.6, 2.7, 17], [0, 2, 0]], [5.4, [2.4, 1.9, 9.6], [.8, 1.4, 0]]]);
const place = t => { machine(t); open(t); fly(cam, t); };
draw: t => look(scene, cam, t, place, { n: 24, bounces: 5, grain: .01 })
```

- Cut the case and the barrel. Leave pins, balls, springs, keys and hooks whole: they are the ones that act.
- `n: 24, bounces: 5` is enough for metal; fewer bounces make the insides dark. Look at one frame of the largest close-up before drawing it all.
- `solid(f, { fine: 150, sharp: true })` for everything with an edge; without `sharp` rims come out bitten.
- `holes(geometry)` must be 0 for what is cut and for glass. A model from a file enters `clashes` with `solid: solidOf(mesh.geometry)`.
- Liquid in glass: the liquid a hair wider than the hole, with `attenuationColor`, and `bounces: 8` or more.
- `bench` has lamps behind the object so that the rim of chrome shows. With a floor in the scene, `rim: 0`: they would light its far end.
- Parts with sharp edges: `solid(f, { sharp: true })`, and a rounding either 0 / .001 or wider than one cell.
- What does not change shape is uploaded once. Move things with position and rotation; keep live geometry (springs, cloth) small.
- A dark flat face is not badly lit: it has nothing to reflect. Turn the big panel behind the camera, not the exposure.

## A whole one
`events` shows the clashes while it is being made; empty means that nothing goes through anything.
```js
import * as THREE from 'three';
import { tracer } from 'flip/trace.js'; import { bench, drone, slide, METALS } from 'flip/inside.js';
import { drum, carve, melt, put, solid } from 'flip/shape.js'; import { spring, clashes } from 'flip/mechanism.js';
// A push button with its spring.
export default async function ({ width: W, height: H }) {
  const at = (f, y) => put(f, { at: [0, y, 0] }), box = [drum(1.02, 1.6, { round: .001 }), at(drum(.62, 2, { round: .001 }), 1.5)].reduce((b, hole) => carve(b, hole), drum(1.4, 2.6, { round: .08 })), cap = melt(0, at(drum(.6, 1.6, { round: .06 }), .9), at(drum(1, .2, { round: .03 }), .1)), coil = spring({ r: .7, wire: .06, coils: 5 });
  const S = new THREE.Scene(), cam = new THREE.PerspectiveCamera(30, W / H, .1, 200), look = tracer(W, H), mesh = (g, m) => { const o = new THREE.Mesh(g, m); S.add(o); return o; };
  const body = mesh(solid(box, { fine: 90, sharp: true }), METALS.dark()), top = mesh(solid(cap, { fine: 80, sharp: true }), METALS.paint('#d8321f')), wire = mesh(coil.geometry, METALS.wire()); wire.rotation.z = Math.PI / 2; wire.position.y = -.79; body.userData.cut = top.userData.cut = true; bench(S, { size: 3 });
  const open = slide(S, [.3, 1.6], { from: -1.5, to: 1.5 }), fly = drone([[0, [2, 2.5, 11], [0, .2, 0]], [3, [-1.5, 1.6, 9], [0, .1, 0]]], { size: 3 });
  const machine = t => { const y = .58 - .55 * Math.sin(Math.min(1, Math.max(0, (t - 1.8) / 1)) * Math.PI) ** 2; top.position.y = y; coil.fit(y + .78); }, place = t => { machine(t); open(t); fly(cam, t); };
  const r = clashes({ body: { mesh: body, solid: box }, button: { mesh: top, solid: cap }, spring: { mesh: wire } }, machine, Array.from({ length: 30 }, (_, i) => i / 10));
  return { canvas: look.canvas, duration: 3, events: r, draw: t => look(S, cam, t, place, { n: 24, bounces: 5, grain: .01 }) };
}
```
