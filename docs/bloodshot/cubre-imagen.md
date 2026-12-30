# Coverage of inv-imagen.md (A1-I22) and inv-flujo.md (53-88)

`name` = new, in scene-kit/kit (lens, looks, fx, surface). trace = already in trace.js. TRACE+ = works only with the change to trace.js proposed in the report. OUT = left out, with the reason.
sim, smoke, water, draw, type: files of the other two people, read by their headers only, not tested here.

## A. Camera
| Rows | Where |
|---|---|
| A1 | lens `photo`, `shoot` |
| A2 | lens `focusPull` |
| A3 | lens `shoot({roll})` (camera.up, which trace.js reads) |
| A4, A6 | TRACE+ `userData.blades`, `squeeze`; for flat layers fx `.bokeh({blades, squeeze})` |
| A5 | OUT: low |
| A7 | TRACE+ `userData.tilt`; flat: fx `.macro` |
| A8, A9 | OUT: trace.js reads only fov and the camera matrix; it needs a shift in its projection. For another format draw the scene at that size |
| A10, A11, A12 | lens `pinTo`; `onScreen`, `boundsOn`; `fit` |
| A13, A14, A15 | lens `crane`; `travel`; `landing` |
| A16, A17, A18, A19 | lens `hand`; `hit`; `rumble`; they add up in `shoot` |
| A20 | lens `exposures` (up to 64; you pass it as n) |
| A21 | OUT: trace.js averages exposures with equal weight |
| A22, A25, A32, A33 | already: motion.js, motion.js, story.js, film.js |
| A23 | flat: fx `.streak(speedOf(...))`. In 3D: `exposures` raises the count, no blur between them |
| A24 | real, by exposures |
| A26, A27, A28 | fx `.macro` (`cover`, animated `focus`) |
| A29 | looks `film(..., {over})` |
| A30 | lens `facing` + `crane` |
| A31 | lens `blurAt` + fx `.bokeh` for each card; no reflection of the card |
| A34 | OUT: low |
| A35 | fx `.pin`; no sorting of layers |

## B. Light
| Rows | Where |
|---|---|
| B1 | trace, up to 12 lamps |
| B2, B6, B7, B11, B13 | trace; lens `softbox`, `studio` |
| B3, B5 | a white plane / a plane with `userData.through`, trace; no helper |
| B4 | TRACE+ `light.userData.soft`; without it the panel is even |
| B8, B9 | lens `doors`; `gobo` (real geometry) |
| B10 | lens `softbox({lit})` |
| B12, B33, B36 | OUT: low |
| B14, B15, B16 | lens `kelvin`; `shineOn`; `studio('product')` |
| B17, B18 | OUT: need changes in the rays of trace.js |
| B19, B21, B22 | lens `daylight` computes sky and clouds; as a picture TRACE+ `sky.map`, without it three colours. Clouds are blurry (1024 px for the whole turn). A .hdr file is not read |
| B20 | `daylight` gives the sun as a separate lamp; HDR files OUT |
| B23 | trace, `haze`, all lamps |
| B24, B25, B26, B27, B28 | OUT: haze in trace.js is even and has one lobe. Local mist: smoke.js |
| B29, B30, B38 | smoke.js; lens `storm` for the light of lightning |
| B31, B32, B35 | trace |
| B34 | OUT: only what paths find by chance |
| B37 | surface overlays `prints`, `dust` on a glass material |

## C, D. Materials and textures
| Rows | Where |
|---|---|
| C1, C2, C3, C8, C9, C10, C11 | trace |
| C5 | trace: coat with its own roughness; ior and colour of the coat fixed |
| C4, C6, C13, C14, C18, C19 | OUT: need changes in trace.js |
| C7 | approximation: surface `brushed` by relief; no true anisotropy |
| C12 | OUT: glass that splits; breaking is in sim.js |
| C15, C16 | trace `through`: light crosses thin things; no scattering inside a solid (wax, skin) |
| C17 | trace `sheen` |
| C20, D7 | surface linen, denim, satin, wool, knit (drawn, not in the shader) |
| C21 | surface paper, kraft, leather, rust; bark, agate, glaze OUT |
| C22 | trace: drawings lose detail with distance |
| C23 | OUT: a very shiny fine relief can sparkle |
| C24, C25, C26 | surface overlays grime, dust, scratches, prints; edges (one drawing per face); wet |
| C27 | surface `earth`, `concrete` |
| C28, C29 | trace maps + surface `wrap` (box projection written in the uv). normalMap is not read |
| C30 | surface `printOn` |
| C32, C33 | surface: 30 materials; sheet luz-muestras |
| C34 | the colours of LIST stay within real limits; nothing checks the user's |
| C35 | smoke.js |
| C31, C36, C37, C38, C39 | OUT: low |
| D1, D2, D3, D4 | surface drawings and `layers`, `cell`, `curl`; GLSL `NOISE` |
| D5, D6 | surface `gold leaf`; marble, terrazzo, stone floor |
| D10 | trace works out the slope from bumpMap |
| D11, D12 | fx `.blur`, `.streak`; bilateral OUT |
| D13 | fx `.fill`: smooth, good behind a person in parallax, not for removing something in full view |
| D8, D9, D14, D15 | OUT: low |

## E. Look
| Rows | Where |
|---|---|
| E1 | TRACE+ `tone: 'soft'` |
| E3, E17, E18, E20, E28, E31, E32, E33 | looks: stops and contrast, density, split and fade, soft and corner, `lookOver`, lift/gamma/gain, curve, cube |
| E4, E19 | looks `LOOKS`, ten, with plain names |
| E5 | looks glow, fx `.glow` |
| E6 | trace limits fireflies; no extra guard |
| E7, E8 | looks halo; three depths OUT |
| E9, E10, E11 | fx `.flare` (`rays`, `ghosts`) |
| E12, E22, E23 | looks fringe, bend, weave, flicker |
| E14 | looks vignette |
| E15, E16, E29, E30 | looks grain by density, `loop`, dither, `over` |
| E21 | looks glow low with glowFrom 0 |
| E26 | fx `.glow({from: 0})`, large |
| E27 | surface `paper` |
| E34 | looks warm, tint; lens `kelvin` |
| E35, E36, E37, E38 | looks `tones`; fx `.recolor`; looks `exactColor`, `lightFor`; fx `.uncover` |
| E39, E40 | OUT: the app's export decides |
| E2, E13, E24, E25 | OUT: low |

## F. Noise and speed (all of trace.js)
| Rows | Where |
|---|---|
| F1, F2, F3 | trace |
| F7, F8 | trace: fixed limits, softer after a rough bounce |
| F13 | looks `measure` (exposure, clipping, bands, contrast of the subject); no SSIM nor flicker |
| F4, F5, F6, F9, F11 | OUT of these files: they belong inside trace.js. F6 and F9 would gain most |
| F10, F12, F14, F15 | OUT: low |

## G. Drawn effects
| Rows | Where |
|---|---|
| G1 | fx `lab().pass(source, uniforms)` |
| G2, G3, G4 | fx `.ink`; `.wave`; `.wave({width: 22, split: 1})` |
| G6, G7, G8, G11, G12 | fx `.comet`; `.beam`; `.flare`; `.bolt`; `.glitch` |
| G13, G14 | fx `.pane`; brushed panel: surface `brushed` |
| G16 | fx `echo` (recomputed from the last moments, so any t is right) |
| G17, G18 | shared exposure in every light of fx; `.glow` |
| G19, G20, G21, G22 | fx `.wrap`; `.displace({from, until})`; `.noise`; `.shadow .mask .edge .key .keyLight` |
| G24 | fx `.foil` |
| G9 | OUT: real volumes are in smoke.js |
| G5, G10, G15, G23 | OUT: decoration, story.js has rain, low, motion.js `card` |

## H. Geometry
Not in these four files, except H13: lens `sweep`. three.js gives H10 (LatheGeometry), H11, part of H12 and H14, H23 (import), H24; film.js H7. H19 only as bumpMap. H20, H26: water.js, sim.js.
OUT: H1-H6, H8, H9 (distance fields: film.js), H15, H16, H21, H25 (medium, no owner among us), H17, H18, H22 (low).

## I. Noise, easing, time
| Rows | Where |
|---|---|
| I1, I2, I3, I4, I5, I6 | surface `gradient` (`every` repeats; no derivative), `cell`, `layers({kind, warp})`, `curl`, `looping` |
| I7, I8 | surface `wiggle`; `wind whirl push join carried` |
| I9 | looks `tones` |
| I10, I12, I13 | surface `circ`, `back`; `SPRINGS`, `springy`; `windup` |
| I17 | surface `retime`; also sim.js `timeMap` |
| I18 | sim.js `record` |
| I14, I16, I21, I22 | already in motion.js, common.js, crumple.js |
| I20 | motion.js `chain`, `morph` |
| I11, I15, I19 | OUT: low |

## inv-flujo.md 53-88
| Rows | Where |
|---|---|
| 53, 54, 55 | fx chain; over the finished canvas; `.over` with nine modes in light |
| 56 | OUT: `draw(t)` with another t, `retime` |
| 57, 58 | fx `.streak`, `speedOf` |
| 59, 60, 61, 62, 63 | fx `.shadow .outline`; `.glow`; `.displace`; `.noise`; `.mask` |
| 65, 66, 67, 68 | fx `.key`; `.keyLight`; `.edge`; `.wrap` |
| 69, 71, 72 | looks `grader` on that layer's canvas |
| 70 | fx `.recolor` |
| 74, 76, 77, 78 | fx `.pin`; `.macro`; its `focus`; lens `blurAt` + `.bokeh` |
| 80, 81 | lens `hand({still})`; fx `handoff` |
| 83 | fx `.puppet` (points, no bones); sim.js `bendy` |
| 84 | sim.js `emit`; not a million |
| 87 | fx: reductions in light, premultiplied |
| 64, 73, 79 | already in motion.js, canvas |
| 82 | check.js, not mine |
| 75, 85, 86, 88 | OUT: low, needs data, the app lays the clips, no such files |
