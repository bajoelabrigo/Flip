# Coverage added after the other tables: trace.js, shape.js, physics.js, sound.js, the app

These rows replace what cubre-imagen.md and cubre-sim.md say about the same ones. Own code; nothing copied.

## inv-imagen.md
| Rows | Where |
|---|---|
| A4, A6, A7, A8, A9 | trace `camera.userData` blades, squeeze, tilt, shift |
| A21 | trace `open: 'soft'` |
| B4, B19 | trace `light.userData.soft`; sky map |
| B17 | trace `light.userData.matt`, `mesh.userData.shadow = false`, `unseen` |
| B24, B25, B26, B27, B28 | trace `haze` with density, height, floor, box, banks, glow |
| C7, C14, C15, C19 | trace anisotropy, iridescence, wax, opacity and cut-out maps |
| E1 | trace `tone: 'soft'` |
| F6 | trace `adapt`: error 2.17 to 1.98, flicker 1.99 to 1.65, about 20 % slower |
| H1, H2, H3, H4, H5, H6, H8, H9, H15, H16, H17 | shape: solids by distance, `melt carve common hollow swell rows ring twist crack flakes`, `solid`, `relief`, `path`, `ribbon` |
| H7, H10, H11, H12, H13, H14, H19, H20, H23, H24, H26 | film.js, three.js, lens `sweep`, water.js, sim.js, as cubre-imagen.md says |
| H21, H22, H25 | shape `seat scatter gear nut grille explode` |
| B18, B34, C4, C6, C12, C13, C18, C23 | OUT: a layer for each lamp, light focused by glass, varnish that darkens, glass that splits, liquid touching glass, two-yarn cloth, very fine sparkle. Each needs more rays for a small difference |
| F4, F5 | OUT: they reuse other frames; ours must be able to be drawn alone and in any order |
| F9 | tried and measured: blue noise 2.24, shuffled Sobol the same with 25 % more time. Not kept |
| F11 | OUT: fixed strips have not hung any card so far |
| H18 | OUT: low |

## inv-movimiento.md
| Rows | Where |
|---|---|
| B1, B2, B3, B4, B5, B6, B7 | physics `box ball rod drum body`, friction, piles, tape read at any instant, `hits`, sleeping |
| B8 | `grip`, `bounce`, `density` for each body; no list of ground names |
| B9 | physics `pin`, `hinge` (from, to), `strong` that lets go; `slide`; no bending |
| B10 | inside sim `shatter` (`holds`) |
| B11 | cheaper: contacts looked for ahead of the movement, and `rate` |
| B12 | physics `body` + shape `letters`, `piecesOf`: up to 63 boxes for a letter or a logo, not its exact hull |
| B13 | cheaper: fixed boxes and bodies of several pieces; no terrain |
| B14 | OUT: a car led by `move`; no tyres nor suspension |
| I1, I2, I3, I5 | sound `strike`, `hits` (level, pitch, pan and material of each hit), a scale by piece (see `real`) |
| I4 | sound `roll` |
| I6, I7, I8, I9, I10 | sound `boom`, `riser`, `whoosh`, `ui`, `air` and the room |
| I11 | partly: `strike` bell with a long ring, `note` pad. No stretching of a recording |
| I12, I16, I17 | the app: `add_scene_sounds`, `duck_under`, `normalize_volume`; sound `finish` has room, loudness and limiter |
| I13, I14 | sound `tune`, `drum`, `note` (marimba, bell, glass, pluck, bass, pad) |
| I15, I19 | OUT: an orchestra made by code sounds worse than the library and the songs of ComfyUI |
| I18 | sound `music` (bpm, beats, hits, three bands) |
| I20 | the app: remove silence, speed, clean voice |
| I21 | sound `listen`; in the app `analyze_loudness` and `review_timeline` tell clicks, cut ends, voice buried under music |

## Second look, for things seen from inside (0.43, 2026-12-31)
| What | Where |
|---|---|
| inv-imagen C13 liquid touching glass (was OUT) | trace.js: the ray remembers up to four solids it is in |
| inv-flujo 148 open mesh, 149 one thing inside another (were OUT) | mechanism.js `holes`, `solidOf`, `clashes` |
| motion accelerated apart from what stands still | trace.js sends again only live shapes |
| not in Bloodshot, needed here | trace.js `scene.userData.cut`; mechanism.js `spring ride lean crank bars thread screwed`; inside.js |
| 203 a stopped render goes on where it was | not yet: it is in the app (McpScene.cpp). Worth it for real light, hours long |
| 185, 187, F4, F5, F10, B34 | still OUT, same reasons |
| simplifying a mesh (`decimate`) | still OUT: rays look at boxes, fewer triangles save little; not measured |

Third pass (same day), looking at the finished picture at full size:
| What | Where |
|---|---|
| C4 rough metal loses light (18 % at .6, 44 % at .8): measured, fitted, given back; white balls under an even sky vanish | trace.js `again` |
| F11 strips by measured time (128 to 8 px) | trace.js `strip` |
| hold of identical frames | trace.js `hold`: a still moment takes 5 ms |
| 203 a stopped render goes on where it was | SceneRenderer `partsDir`, McpScene `partsFolder` |
| cracks between thin triangles | trace.js: rays measured from the model's box, with a hair of tolerance |
| saw teeth on sharp edges, facets on cylinders | shape.js `solid(…, { sharp: true })`: true crossing, better diagonal, normals of the right side |
| chrome that melts into the wall | inside.js `bench` rim lamps (`rim: 0` when there is a floor) |
| C6 varnish that darkens | OUT: it would change every painted thing already approved; pick a darker colour |
| C12, B34, C18, C23 | OUT, as above: more rays for a small difference |

