# Things that fall, break, flow and burn

Four files: `flip/physics.js` (rigid things), `flip/sim.js` (cloth, soft things, breaking, particles), `flip/smoke.js` (smoke, dust, fire, lightning), `flip/water.js` (liquids, sand, frost). All of them work with three.js and with `trace.js`.

**One rule:** work everything out while the scene is built (`run`, `fall`), then in `draw(t)` only call `place(t)`. Inside `cinemaCamera` or `tracer`, call it in the `place(tt)` callback: the motion blur comes by itself. Sizes in metres; if one unit of your scene is not a metre, pass `unit`.

## Events tie it together
Every blow is `{ t, at: [x, y, z], force, what }` (force = m/s). `run.hits` of physics.js, `b.events` of a break, `drops.landings` of `emit`. Feed one list to sound, dust, sparks, rings, light and camera, so nothing is out of step:
```js
const w = physics(), floor = w.box([0,-.5,0], [20,1,20], { fixed: true }), ball = w.ball([0,2,0], .1, { density: 7800 });
const run = w.run(4), hits = calm(run.hits, { apart: .05, least: .5 });
const dust = puffs('dust', { events: hits }), sparks = emit('spark', { events: hits }); scene.add(sparks.group);
// draw: camera push = shake(hits, t), a lamp that answers = pulse(hits, t)
```
Slow motion, freeze, reverse: `const slow = timeMap([[0,0],[1,1],[3,1.15],[4,2.15]])`, use `slow.at(tt)` inside `place`, and `slow.events(hits)` for the sounds.

## Words, logos, coins, things of several pieces (physics.js)
```js
const w = physics(); w.box([0,-.5,0], [20,1,20], { fixed: true });
const L = letters('Flip', { size: .3 }).map((l, i) => ({ mesh: new THREE.Mesh(l.geometry, paint), id: w.body([l.at[0], .6 + i*.16, 0], l.pieces, { awake: true, turn: [.1,0,.1] }) }));  // letters, piecesOf: shape.js
const coin = w.drum([0,2,0], .09, .018, { density: 8000, awake: true }), table = w.body([0,1,0], [{ size: [1,.05,.8] }, { at: [-.4,-.35,0], size: [.05,.7,.7] }]);
const run = w.run(4);  // draw: L.forEach(l => run.place(l.mesh, l.id, t))
```
A body sleeps until something touches it; `awake: true` lets it fall from the start. `piecesOf(picture, { size, deep })` with `relief(picture, { size, deep })` does it for a logo. `pin(a, b, at, { strong: 20 })` lets go under 20 times the weight (`run.broken`); `hinge(…, { from: 0, to: 1.6 })` is a door that stops. Very fast small things: `physics({ rate: 480 })`.

## Breaking (sim.js)
```js
const b = shatter(block(.4,.4,.4), { pieces: 40, hit: [0,-.2,0], rough: .02 }).fall({ at: [0,1.2,0], turn: [.4,.2,0], holds: 1.5 });
scene.add(b.make([outside, inside])); b.place(t); b.events
```
Solids: `block globe rod gem`; `vase(profile)` for bowls; wood: `rod` with `grain: [1,.13,1]`; glass, screens, printed cards: `pane(w, h, { crack: 'web' | 'dice' | 'shards' })`, and `.lines()` for cracks that grow first. Something from physics.js that hits it: `solids: [{ floor: 0 }, solidOf(w, run, ball)]` (one way: the ball feels nothing). Without a hit: `until: t` or `blows`. `.into(w, …)` puts the loose pieces in physics.js. Less is more: 30 to 60 pieces, small ones near the hit.

## Cloth and soft things (sim.js)
```js
const w = soft({ solids: [{ floor: 0 }, { ball: [0,.5,0], r: .3 }], wind: breeze({ to: [3,0,0] }) });
const c = w.cloth({ size: [1.4,1.4], cells: 36, fabric: 'silk', at: [0,1.2,0], turn: [-Math.PI/2,0,0] });   // without turn it hangs upright
w.run(4); scene.add(c.mesh(fabric('silk', '#a3273a'))); w.place(t);
```
`pins: [{ where: (u,v) => u === 0, move, until }]`, `tear`, `self: true` (thick folds, slower), `run(s, { settle: 3 })` to start already draped. Also `.rope .jelly .balloon .hair`. Start clear of the solids, never inside one.

## Particles, smoke, fire
`emit(kind, { events } or { at, area, rate })`: spark ember debris confetti leaf dust snow rain drop (`wind`: `[x, y, z]`, or a field: `vortex breeze swirl push`, several with `together`).
`smoke(W, H).draw(scene, cam, t, items, { from: towards the light })` is a picture to lay **over** the finished one. Items: `puffs('dust|smoke|soot|steam|jet|mist|fireball')`, `fire({ at, tall, wide, kind })` (add `.lamp`), `...blast({ t, at }).items`. It goes behind and in front of things, but casts no shadow and is not seen in mirrors. `bolt()` for lightning.

## Water
- `ripples({ round or area, events })`: rings; `wake()`; `height(x,z)` for what floats.
- `pour()` thin clean stream (cheap); `liquid({ solids, pour, fill, drop })` real slosh in a `{ cup, r, h }`. A finer `drop` costs much more: 1000 drops, about .5 s of waiting per second.
- `crown()` for the drop of milk; add `ripples` with its `events`.
- `ocean({ wind })`: put a bright sky with a sun in the environment, or it looks like oil. With trace.js `detail: false`.
- `wetGlass(W,H)`, `frost(W,H)`: last step, over the finished picture.
- `liquidMaterial('water|whiskey|milk|honey…')`. Clear liquid in a glass with trace.js: `bounces: 14`, or it turns black.

## Looks right when
It starts still, one thing causes the next, heavy things barely bounce, dust stays low, and the camera answers after the blow, not before. Use one or two effects in a shot.
