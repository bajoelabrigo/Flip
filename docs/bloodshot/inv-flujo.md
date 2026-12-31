# Bloodshot against scene-kit: 2D motion graphics, checking, way of working

Source: C:\bs (read only, 2026-12-30). Ours: ...\Flip-041\scene-kit (kit/*.js, check.js, frame.js, guides/*.md) and the MCP tools in ...\Flip-041\src\mcp.
Paths in "where" are relative to C:\bs\src unless they start with tools/, skills/ or docs/. "page" = can live in the browser page with JS / Canvas 2D / WebGL2. "MCP" = better in our C++ tools.
Values: H high, M medium, L low. A line number marks the declaration, not always the whole method.
Nothing was run in either repo: every "yes / partly / no" about our side comes from reading the code and guides.

## 1. Text: layout, reveals, per-letter motion

| # | Feature | What it does | Where | Do we have it | Page or MCP | Value |
|---|---|---|---|---|---|---|
| 1 | Per-letter pose record, composable | One record per letter (move, scale x/y, rotate, skew, pitch, zoom, alpha, tint); several effects multiply into one | stage/text/display_line.blood:14,40; glyph_effects.blood:519,541 | partly: motion.js drawType has x,y,size,sx,sy,turn,alpha,color; no skew, pitch, zoom about the line, and effects do not combine | page yes | H |
| 2 | Stagger orders | left to right, right to left, centre out, edges in, seeded random | display_line.blood:69,94 | partly: motion.js `stagger` is by index only | page yes | H |
| 3 | Range selectors (After Effects style) | Weight per letter from start/end/offset, 6 shapes, 6 combining modes, by character, word or line | text/text_animator_range.blood:21,98,131 | no | page yes | H |
| 4 | Text animator properties | position, anchor, scale, rotate, skew, opacity, tracking, fill, each multiplied by the selector weight | text/text_animator.blood:15 | partly: `enter` presets only | page yes | H |
| 5 | Text on a path with animator | Letters follow a curve and still accept the animator | stage/text_animator.blood:68 | partly: crumple.js `along`, position and rotation only, no animator, fixed font | page yes | M |
| 6 | Masked rise | Letters climb out of a feathered baseline window; line starts out of focus and is sharp before the first letter seats; exit too | glyph_effects.blood:48,92,116 | partly: `enter.rise` with hard clip, no feather, no focus, no exit | page yes | H |
| 7 | Word landing | Whole word settles from 1.16 scale (or slide, wide tracking, tilt), nearly together | glyph_effects.blood:179 | partly: can be written with `tween`; no preset | page yes | H |
| 8 | Camera kick and flare tied to the landing | Envelopes that peak just after the last letter lands | glyph_effects.blood:220,227 | partly: `recoil`; not derived from the text's landing time | page yes | M |
| 9 | Push through a word | Camera accelerates through the word while it blurs and thins, next line behind | glyph_effects.blood:237,270 | no | page yes | H |
| 10 | Scatter / assemble letters | Burst or gather with gravity and spin, seeded | glyph_effects.blood:279 | no (motion.js `burst` is for shapes) | page yes | M |
| 11 | Typewriter with uneven rhythm and caret | Variable step, fade per letter, blinking caret at the pen | glyph_effects.blood:339,395 | partly: screen.js `type` and dossier typewriter, even rhythm | page yes | M |
| 12 | Typing rhythm by character | Longer on spaces and punctuation, faster on repeats | stage/kit/terminal.blood:32 | no | page yes | M |
| 13 | Caret that breathes when idle | Solid 115 ms, then soft pulse, no hard blink | transitions/impulse.blood:194 | no | page yes | L |
| 14 | Scramble / decode | Random glyphs lock one by one, seeded per step | glyph_effects.blood:432,465,498 | no | page yes | H |
| 15 | Kerning snap | Letters start widely spaced, close taut, glint, become one normal line | text/reveal.blood:202; glyph_effects.blood:193 | no | page yes | M |
| 16 | Ink sweep | Still line inked left to right behind a soft bright front | text/reveal.blood:202 | partly: crumple highlighter and caption colour; no soft front | page yes | M |
| 17 | Roll up in a fixed slot | Line springs out of a line-height slot | text/reveal.blood:202; stage/draw.blood:363 | yes: `enter.rise`, `swap` (motion.js) | page | M |
| 18 | One letter rolls into another | "hide" to "Hide", rest of the word slides by the width change | transitions/impulse.blood:128 | partly: `swap` and `swapWidth` change the whole word | page yes | L |
| 19 | Settled time of each reveal | Function that says when a reveal is completely still | text/reveal.blood:226,253 | no | page yes | H |
| 20 | Odometer: carry, blur, lock times | Real 9 to 0 carry, limited wheel speed, vertical blur by speed, lock instant per digit for ticks | text/odometer.blood:71,155-222 | partly: motion.js `odometer` turns digits by value; no speed limit, no blur, no lock times | page yes | H |
| 21 | Equal-width digits | Digits in one cell width so numbers do not shake sideways | text/odometer.blood:40 | yes inside our odometer; no for ordinary `drawType` numbers | page yes | M |
| 22 | Counter read on whole frames | Under motion blur, a counter uses the frame's time, not each exposure's | transitions/timing.blood:27 | no: with `motionBlur` a changing number double-prints | page yes | H |
| 23 | Halation on type | Tight and wide warm glow in linear light behind a crisp second pass of the letters | text/type_passes.blood:136,202 | partly: noir.js `halo` for lights; not for type | page yes | M |
| 24 | Reflection under type | Mirrored, squashed, fading, blurred, optional ripple | text/type_passes.blood:8 | no | page yes | M |
| 25 | Optical left edge | Hangs a leading 1, quote or bracket so the edge looks straight | display_line.blood:133 | no | page yes | M |
| 26 | Baseline seat for round letters | Text placed by its true ink bottom, not the font box | display_line.blood:155 | partly: `setType` measures widths; vertical by font box | page yes | L |
| 27 | Exact ink box of a line | Real drawn bounds for centring, masks and redaction | display_line.blood:350; text/metrics.blood:473 | partly: canvas `measureText` actualBoundingBox is used in check.js, not offered to scenes | page yes | M |
| 28 | Optical centring and x-height line | Vertical centre and strike line from letters, not the box | text/metrics.blood:547,558,574 | no | page yes | L |
| 29 | Prose with inline badges | One line mixing text and coloured capsules, measured exactly | stage/rich_line.blood:17,94,105 | no | page yes | M |
| 30 | Font has the letter? | Reports letters the font lacks | text/type_style.blood:204,286; font_collection.blood | no: a missing glyph silently falls to another font | page yes: compare width/pixels against a tofu glyph | M |
| 31 | Captions: ink, underline or tint highlight, plate | Three states (said, saying, to come), word progress, optional plate behind | text/captions.blood:31,60,108,643 | partly: common.js `caption` 1-3 words with active colour; no underline, plate or three states | page yes | M |
| 32 | Caption phrase breaking | Break at sentence end, pause, 9 words or 3.6 s; back off to a clause | project/text/captions.blood:529 | partly: `captionGroups` by count and characters, not by pause or clause | page yes | M |
| 33 | SRT and VTT with word times | Export of cues | text/captions.blood:285,310 | yes in the app (export subtitles) | MCP | L |
| 34 | Anchors for alignment | Left/centre/right and top/baseline/centre in one record | text/reveal.blood:78,86 | yes: canvas align plus `setType` | page | L |

## 2. Shapes, strokes, SVG

| # | Feature | What it does | Where | Do we have it | Page or MCP | Value |
|---|---|---|---|---|---|---|
| 35 | Union, intersection, difference, exclusion of paths | Combined outlines that can be stroked, trimmed, morphed | shape/merge.blood:12,39; merge_edges.blood:9 | no | page yes: flattened polygons, or cheaper: canvas composite for fills only | M |
| 36 | Offset path | Outline grown or shrunk, miter/round/bevel | shape/offset.blood:9,131 | no | page yes | M |
| 37 | Round corners of any polygon | Radius back along each leg | shape/round.blood:29 | partly: canvas roundRect for rectangles | page yes | M |
| 38 | Star and polygon with animated points | Fractional number of tips, roundness | shape/parametric.blood:73,93 | no | page yes | M |
| 39 | Trim path, all together or one after another | Draw-on for compound outlines | shape/trim.blood:8,18 | partly: motion.js `trim`/`trace` for one line; no sequence over contours, no wrap | page yes | M |
| 40 | Trim with filleted polyline | Draw-on line with rounded turns, uniform speed | stage/sketch_path.blood:101,110 | partly: `trim`; corners stay sharp | page yes | M |
| 41 | Point and direction at a distance | To move an object along an outline | shape/geometry.blood:162 | partly: used inside `along` and `trace`, not exported | page yes | M |
| 42 | Path length, area, bounds | Measuring | shape/path.blood:38-55 | partly: `outline` resamples 192 points | page yes | L |
| 43 | Morph | Shape into shape | (core; not in stage/shape) | yes: motion.js `outline`/`morph` | page | - |
| 44 | SVG file drawn and animated | Fills with holes, strokes, own colours or one tint, fitted to a box | stage/svg.blood:13,344; docs graphics.md | partly: SVGLoader is in vendor but no 2D helper, no guide line | page yes: Path2D + DOMParser | H |
| 45 | Comet pulse along a curve | Lit window with fading tail | stage/sketch.blood:83,92 | partly: map.js / diagram dots; no feathered tail | page yes | M |
| 46 | Twin comets round a card | Two lights leave the top and meet below | transitions/transitions_shapes.blood:87,109 | no | page yes | M |
| 47 | Ripple ring | Ring that slows, thins and fades | sketch.blood:441,452 | yes: motion.js `pointer` clicks | page | - |
| 48 | Arrow head that draws | Chevron by progress and direction | sketch.blood:466 | partly: story.js/diagram arrows, not by progress | page yes | L |
| 49 | Clean strike-through | Straight, on the pixel, no dot at the start | transitions_shapes.blood:140 | partly: dossier scribble (hand-made look) | page yes | L |
| 50 | Snap to the pixel | Hairlines and resting edges on whole pixels | transitions/timing.blood:12 | no | page yes | M |
| 51 | Callout with leader | Label tied to a point or a thing, leader draws on and retracts, follows with no delay | stage/overlay.blood:48,64 | partly: screen.js `ring`, dossier `badge`; no leader, no retract | page yes | H |
| 52 | Screen vignette | Edge darkening | overlay.blood:286 | yes: common.js `finish`, noir | page | - |

## 3. Layers, effects, compositing

| # | Feature | What it does | Where | Do we have it | Page or MCP | Value |
|---|---|---|---|---|---|---|
| 53 | Layer with a stack of effects | Up to 16 effects in order, then one transform and blend | stage/layer/transform.blood:26,104,321,335 | no general system: each kit paints its own canvases | page yes: WebGL2 pass chain on canvases | H |
| 54 | Adjustment layer | Effect stack on everything below | effects/contract.blood:35 | partly: `finish` on the whole frame, once at the end | page yes | M |
| 55 | Nine blend modes in linear light | normal, multiply, screen, overlay, add, difference, soft light, darken, lighten | layer/transform.blood:38 | partly: canvas modes in sRGB | page yes | M |
| 56 | Nested compositions with own clock | Pre-comp, time shift, stretch, reverse, freeze, parent and null | comp/stack.blood:33-112; comp/world.blood:27-109; comp/plan.blood:61 | partly: `draw(t)` can be called with another t; no parent helper | page yes: small `layer(parent)` helper | M |
| 57 | Directional blur | Streak along an angle, one-sided if wanted, by velocity | effects/directional_blur.blood:7,24 | partly: motionBlur by exposures only | page yes | H |
| 58 | Fill between exposures | Streak added when copies are more than 1.5 px apart | effects/directional_blur.blood:48 | no: our exposures show copies on fast moves | page yes | H |
| 59 | Drop shadow with spread, and outline | Blur, dilation up to 12 px, shadow only | effects/drop_shadow.blood:7 | partly: canvas shadowBlur; no spread | page yes | M |
| 60 | Glow with threshold and knee | Many-octave halo, tint, decay | effects/glow.blood:8 | partly: `finish` glow for the full frame | page yes | M |
| 61 | Turbulent displacement with ramp | Warps a layer by animated noise, strength changing along x or y | effects/turbulent_displace.blood:34,55 | no | page yes | H |
| 62 | Animated fractal noise layer | fBm with evolution and seed | effects/fractal_noise.blood:8,36 | partly: common.js `fbm` on CPU | page yes (shader) | M |
| 63 | Analytic mask with separate feathers | Ellipse or rounded box, inner and outer feather, expand, invert | effects/mask.blood:10 | partly: clip, or gradients by hand | page yes | M |
| 64 | Layer frame | Rounded inset, border, soft shadow for a clip | effects/frame.blood:7 | yes: motion.js `card`, collage `picture` | page | - |
| 65 | Chroma key | Key by colour proportion, spill, view matte | effects/chroma_key.blood:8 | yes in the app; no in scenes | page yes | M |
| 66 | Luma key | Key by brightness band | effects/luma_key.blood:6 | no in scenes | page yes | L |
| 67 | Matte clean-up | Choke or grow by fractions of a pixel, feather that respects the edge | effects/matte_cleanup.blood:7 | no in scenes | page yes | M |
| 68 | Light wrap | Background light spills on the cut-out's edge | effects/light_wrap.blood:7 | no | page yes | H |
| 69 | Grade per layer | Stops, kelvin, lift/gamma/gain, contrast at a pivot, saturation | effects/grade.blood:12 | partly: noir `graded` uses CSS filters | page yes | M |
| 70 | Correct one colour | Hue range + saturation and exposure limits, shift, view matte | effects/hsl_secondary.blood:7 | no in scenes | page yes | M |
| 71 | LUT | .cube with strength | effects/lut.blood:7 | yes in the app; no in scenes | page yes | L |
| 72 | Film grain tied to brightness | Two sizes, protected ends, held within the frame | effects/film_grain.blood:9 | partly: `finish` grain uniform | page yes | M |
| 73 | Invert | Colour inversion | effects/invert.blood:4 | yes: canvas | page | - |
| 74 | Corner pin / project a plane | Picture on four points or on a 3D plane | effects/project.blood:43,50 | partly: three.js plane; motion.js `stage` is flat 3D by affine | page yes | M |
| 75 | Printed material on tracked cloth | Ink, embroidery, vinyl, foil with grid warp | effects/surface_grid.blood:13,41; docs/cloth.md | no | cheaper: static displacement by the photo's brightness | L |
| 76 | Tilted screen lens | Flat picture filmed as a tilted display with focus plane, 64-tap blur, always covers the frame | stage/camera/lens.blood:21,161,228,259; lens_shot.blood:60-143 | partly: motion.js `stage`/`camera` tilt without focus; common.js camera has DOF for 3D | page yes | H |
| 77 | Focus pull on flat graphics | Blur racks from one value to another on a slightly tilted plane | lens_shot.blood:97,109 | no for 2D | page yes | M |
| 78 | Photograph cards with real lens blur | Up to 12 cards at depths, blur by 1/z, colour fringe, passes of light and smoke over the plate | layer/lens_cards.blood:9,26,102 | partly: collage.js layers, noir plates; no true lens | page yes | M |
| 79 | 2D camera with pan, push, reset | Moves everything, returns by the same move, can sample position of any point | camera/rig2d.blood:36-166 | yes: motion.js `camera`/`stage`; screen.js | page | - |
| 80 | Camera breath with a freeze | Two slow sines, still at the important moment | transitions/timing.blood:41 | partly: `drift`; does not stop | page yes | M |
| 81 | Handoff instead of a crossfade | Old leaves before new enters, opposite vertical travel | transitions/timing.blood:61 | partly: `chain`, `pass`; no simple helper | page yes | H |
| 82 | Declared bleed | An element may leave the frame on purpose without a fault | stage/bleed.blood:32,94,113 | partly: check.js tolerates some; no declaration | page yes | M |
| 83 | Puppet mesh warp | Pins and bones bend a flat picture | stage/puppet.blood:11,117; sim/rig (other area) | partly: puppet.js rigid joints only | page yes: triangle mesh in three.js | M |
| 84 | Up to a million seeded particles | Closed-form motion, up to 16 force intervals, one bounce plane, streaks | stage/particles_draw.blood:21-203 | partly: collage `particles`, noir `embers`, dust; hundreds to thousands | page yes: instancing, 100k is safe on ordinary PCs | M |
| 85 | Motion capture as 2D graphics | Joints of a take projected to the page | stage/performer.blood:9-75 | no | page yes, needs data | L |
| 86 | Video as a texture at an exact source time | Frame by time, no drift | stage/video.blood:6; host/io/video_plate.blood | partly: collage/onPicture use images; clips are laid by the app below a transparent scene | MCP yes: hand frames of the clip as assets | M |
| 87 | Image reduced correctly | Premultiplied linear area average, no dark fringe | host/capture/mip_cache.blood; transitions_shapes.blood:157 | partly: imageSmoothingQuality only | page yes | M |
| 88 | HDR EXR plate | 32-bit background | stage/exr_plate.blood:10 | no | no: users have no such files | L |

## 4. Ready-made pieces (kits)

| # | Feature | What it does | Where | Do we have it | Page or MCP | Value |
|---|---|---|---|---|---|---|
| 89 | Bar chart | Common zero, staggered growth, one highlighted bar, hairline grid, value labels | stage/kit/charts.blood:185,245 | partly: dossier `tape`/`slab`, motion guide; no chart function | page yes | H |
| 90 | Sparkline / price line | Line that draws, last value, change with sign, colour by direction | kit/charts.blood:13-68 | no | page yes | H |
| 91 | Terminal | Commands typed, output appears, ok lines | kit/terminal.blood:87,127 | no | page yes | M |
| 92 | Code change step by step | Lines removed flash, fade, close; new ones open room, then fade in | kit/explainer.blood:473,479,505,549 | no | page yes | M |
| 93 | Token stream | Speech breaks into word chips, a scan tags them, rejects fall, the rest closes into a clean sentence | kit/token_stream.blood:12-299; explainer.blood:249 | no | page yes | M |
| 94 | macOS desktop, windows, tabs, menu bar | Full drawn system | kit/macos.blood:51-465 | no: we use the real capture (screen.js), which is better for our own app | page yes | L |
| 95 | Context menu and modal sheet | Generic | kit/menus.blood:107,238 | no | page yes | L |
| 96 | Cursor: arrow, text, hand, pen; press and ring | Vector, exact hot spot, 0.86 on press | kit/cursor.blood:11,20,45 | partly: motion.js `pointer` arrow, press, ring; no text cursor or hand | page yes | M |
| 97 | Redaction bar | Black bar runs over exact ink, tiny settle | kit/annotate.blood:20,43 | partly: dossier `tape`/`scribble` | page yes | M |
| 98 | Rubber stamp | Falls from 1.7 to 1 on a short spring, double border | kit/annotate.blood:290,311 | partly: dossier `badge` appears; no stamp fall | page yes | M |
| 99 | Comment card | Avatar, name, text, highlight | kit/annotate.blood:412 | no | page yes | M |
| 100 | Thumbnail grid that reorders | Cells travel to their new places | kit/annotate.blood:536,565 | partly: motion.js `card` + `tween` | page yes | M |
| 101 | Spectrum, bars or ring | Log bands from a cached analysis | kit/audio_draw.blood:26,100,105 | no in scenes (the app has its own) | page + MCP: pass band table in data | H |
| 102 | Waveform window | True min and max in every column | kit/audio_draw.blood:135,202 | no in scenes | same | M |
| 103 | Elevation rims, traffic colours, traffic-safe palette | Edge light for dark cards | kit/palette.blood:108 | partly: motion.js `shade` | page yes | L |

## 5. Motion laws and transitions

| # | Feature | What it does | Where | Do we have it | Page or MCP | Value |
|---|---|---|---|---|---|---|
| 104 | Spring by length and bounce, exact rest | Value is exactly the target after the tail | transitions/impulse.blood:50; reveal.blood:226 | partly: `damped` ratio/speed; no exact rest, no rest time | page yes | H |
| 105 | Short impulse with a window | Damped sine that is exactly zero at the end | impulse.blood:11,20 | partly: `recoil` | page yes | M |
| 106 | One-bump recoil | x·e^(1-x), one reversal | reveal.blood:169 | yes: `recoil` close | page | - |
| 107 | Flash envelope | Attack, exponential, forced to zero | reveal.blood:157 | partly: written by hand in scenes | page yes | M |
| 108 | Motion blur adapted to speed | 1, 2, 4, 8 or 16 exposures from measured pixels | core/shot_window.blood:179; host/capture/shutter.blood | partly: fixed n 12 or 16 for every frame | page yes: large saving of time | H |
| 109 | Bell-weighted shutter | Hann weights instead of equal ones | host/capture/shutter.blood:30 | no: equal weights | page yes | M |
| 110 | Shutter never crosses a cut | Exposure window is clipped to its shot, wraps in a loop | core/shot_window.blood; shutter.blood | partly: `motionBlur` takes `cuts`; `cinemaCamera` does not | page yes | H |
| 111 | Exposure plan per range | Different exposures in chosen seconds | host/commands/command.blood:147,191 | no | page yes: n as function of t | L |
| 112 | Skip identical frames | Hash of what is drawn; the still frame is reused | host/capture/frame_hash.blood:3 | no | page yes: compare canvas with the last or let the scene declare a hold | M |

## 6. Checks (src/verify, src/host/qa). "Ours" is check.js, 8 samples a second

### 6a. Between consecutive frames
| # | Check | Threshold | Where | Do we have it | Page or MCP | Value |
|---|---|---|---|---|---|---|
| 113 | pop in | new or transparent (≤.004) thing at ≥.95 opacity in 1 frame | verify/temporal.blood; thresholds verify/rules.blood:250 | no | page yes | H |
| 114 | pop out | thing at >.15 disappears | temporal.blood | no | page yes | H |
| 115 | fade cut short | opacity >.5 to ≤.001 in 1 frame | temporal.blood | no | page yes | H |
| 116 | jump | step > 14 pt + 2400 pt/s × dt (page 960×540 pt) | temporal.blood | no (3D only: film.js `proof`) | page yes | H |
| 117 | teleport | >300 pt in 1 frame | temporal.blood | no | page yes | H |
| 118 | snap | change of speed >2800 pt/s | temporal.blood | no | page yes | H |
| 119 | jiggle | goes, returns, goes within 4 frames, each over .5 pt | temporal.blood | no | page yes | H |
| 120 | oscillation | two reversals in 4 frames, steps between .6 px and 8 pt, opacity >.15 | temporal.blood | no | page yes | H |
| 121 | not a number | any NaN or infinite position | temporal.blood | no (nothing is drawn, silently) | page yes | H |
| 122 | repeated name | two things with one key | temporal.blood | no | page yes | L |
| 123 | clip closes before the text goes | clip height falls 2 frames running below 60 % of the text while still visible | temporal.blood | no | page yes, needs clip hook | L |
| 124 | text jumps by pixels | moving >.02 px while locked to whole pixels | temporal_track.blood | not needed: canvas text is sub-pixel | - | - |
| 125 | text size in steps | font size changes by steps | temporal_track.blood | no | page yes | M |
| 126 | text sub-pixel shake | reversals >.04 px | temporal_track.blood | no | page yes | M |
| 127 | text snap on release | >.35 px jump when it stops | temporal_track.blood | no | page yes | L |
| 128 | strobe risk | >48 px per frame unblurred, or >6 px between exposures | temporal_blur.blood | no | page yes | H |
| 129 | ghost while blurred | still-snapped text under motion blur | temporal_blur.blood | no | page yes (counter case, row 22) | M |
| 130 | declared cuts, whips, holds | Named instants where the checks are silent | verify/rules.blood; stage Scene.cuts | partly: motion.js takes `cuts`; check.js does not read them | page yes | H |

### 6b. One frame
| # | Check | Threshold | Where | Do we have it | Page or MCP | Value |
|---|---|---|---|---|---|---|
| 131 | outside page | >.5 pt unless declared | visual.blood; temporal.blood | partly: text only (`text_cut` >3 px) | page yes | M |
| 132 | near the edge | <4 pt | rules.blood | yes: `text_at_edge` 3 % | page | - |
| 133 | siblings overlap | >1 pt² | visual.blood | partly: texts over 15 % of the smaller | page | L |
| 134 | crowded (off by default) | gap <4 pt | rules.blood | no | page yes | L |
| 135 | contrast | 4.5:1; 3:1 from 24 pt; opacity ≥.85; against the real picture | visual.blood:57 | partly: 3 and 2.2 | page yes: report 4.5 as advice | M |
| 136 | text wider than its box | +1.5 pt | visual.blood | no (canvas has no boxes); `text_cut` for the page | page: card helper could declare | L |
| 137 | clip violation, zero size, dropped shapes, GPU limits, font missing | exact limits 4096 triangles/quads/strokes, 256 shader boxes | visual.blood | partly: font missing no | font missing: page yes | M |
| 138 | sharp thing outside a tilted lens view | focus blur ≤4 px at 1080 and past the frame | visual_lens.blood | no | page yes with row 76 | L |
| 139 | words collide on one line | overlap >.05 pt, or gap <.5 pt when misaligned; heights within 18 %, vertical overlap ≥55 % | visual_text.blood | partly: `texts_overlap` | page yes | M |
| 140 | badges crowded | gap <4 pt, overlap >12 pt, height 16-72 | visual_text.blood | no | page yes | L |
| 141 | text against badge | <3 pt | visual_text.blood | no | page yes | L |
| 142 | smallest font and uneven card padding | advisory minimum and maximum | visual_text.blood | partly: `text_small` 2.6 % | page | L |
| 143 | hidden behind another | occluder opacity .5 | audit_view.blood | yes: `text_hidden` | page | - |
| 144 | luminance audit of areas | mean, clipping of chosen areas | audit_luminance.blood | no | page yes | L |
| 145 | 3D records valid | material ranges (IOR 1-3, film 1-4, dispersion 0-.1…), meshes, transforms, spheres, plumes | scene/scene3d_material.blood:80-388, scene3d_mat_ext.blood, scene3d_spheres.blood, scene3d_transform.blood | no | cheaper: warn on NaN transforms and unknown material keys | M |
| 146 | lit surface that hides its own colour | glowing opaque object with other settings ignored | scene3d_material.blood:547 | no; three.js adds, does not ignore | not needed | - |

### 6c. Bodies in 3D
| # | Check | Threshold | Where | Do we have it | Page or MCP | Value |
|---|---|---|---|---|---|---|
| 147 | two meshes apart, touching or through | signed distance, count of points inside, worst point | scene/clearance3d.blood:24,310; clearance3d_pair.blood:599 | partly: film.js `proof` camera in stone, feet sliding | cheaper: boxes, spheres and rays per frame; exact version with a BVH in JS only in check | H (domino, robots, hands) |
| 148 | open mesh | reports a shell that is not closed before testing "inside" | clearance_closed.blood:75 | no | page yes | L |
| 149 | speed and acceleration per vertex | user limits, three poses | clearance3d.blood:392 | partly: `proof` turns and jerks of the actor | page yes for any marked object | M |
| 150 | simulated mesh | stretch ≤4, speed ≤100 m/s, crossings 0, non-finite 0, orphans, unsolved step, gap ≥0; worst code and what to do | scene/sim_qa.blood:14-120 | no (no simulator yet) | page yes when we add one | M |
| 151 | fluid gates | film flow 5 %, resting pool 25 %, thread break-up 30 %, hanging bar 10 %, volume 1 %, mass 1e-6; missing report counts as failed | scene/fluid_gates.blood:66-163 | no | only volume and mass rules are useful | L |

### 6d. The finished picture
| # | Check | Threshold | Where | Do we have it | Page or MCP | Value |
|---|---|---|---|---|---|---|
| 152 | flashes | ≥.10 change with darker side <.80, more than 3 pairs in any 1 s, on ≥25 % of the frame or of a 341×256 window at 1024×768 | picture/flash_qa.blood:47; picture_qa_flash.blood | no | page yes; also MCP over any video | H |
| 153 | saturated red flashes | red share ≥.8 and change of (R-G-B)·320 ≥20 | same | no | page yes | H |
| 154 | small flashing patch | ≥2 % of the window: warning | same | no | page yes | L |
| 155 | black at head or tail | ≥15 frames, mean ≤.002, peak ≤.02 | picture/picture_qa.blood | partly: `empty_start/end/picture` by contrast | page yes | M |
| 156 | almost dark span | ≥10 frames, mean ≤.015, peak ≤.10 | picture_qa.blood | partly | page yes | M |
| 157 | frozen | ≥30 frames with mean difference ≤.0005 outside declared holds | picture_qa.blood | partly: `nothing_moves` >1 s | page | L |
| 158 | loop or join seam | mean difference, PSNR, blurred differences; join at most 2.0 times the neighbours' step | picture/seam_qa.blood | no | page yes + MCP between two clips | H |
| 159 | flicker of a patch | 32×18 grid: change ≥.04 and ≥3 times its own normal span | picture/flicker_qa.blood; host/qa/qa_flicker.blood | no | page yes | H |
| 160 | shimmer of fine detail | second difference of brightness, worst 8×8 tiles, after removing motion | flicker_qa.blood | no | page yes without the motion step | M |
| 161 | golden pictures | 960×540, 30 px tiles, 1 code | picture/golden.blood; host/capture/golden.blood; tools/picture_check.blood | partly: our render tests by eye | CI: yes, for the example of each style | M |
| 162 | flash limiter | dims only the guilty zone until ≤2 a second, feather 16 | host/image/flash_limit*.blood | no | MCP, as an effect: possible; better to warn | L |
| 163 | deflicker | averages static zones over 3 frames, gain ≤2, stops at cuts | picture/deflicker.blood | no | app effect, not scenes | M (for AI video) |
| 164 | blood thickness card | 11 reference patches | picture/blood_ref_card.blood | no | not needed | L |
| 165 | alpha over black and white | View transparent work on both | references/qa.md; graphics.md | no: preview shows one ground | page yes | M |

### 6e. Sound
| # | Check | Threshold | Where | Do we have it | Page or MCP | Value |
|---|---|---|---|---|---|---|
| 166 | loudness, true peak, clipping | -24 to -12 LUFS, ≤-1 dBTP, 0 | audio/audio_qa.blood | yes: analyze_loudness, normalize_volume | MCP | - |
| 167 | DC, clicks, channel correlation, sub in the sides | ≤.005; step >.42 and >14 times the running slope; ≥.15; <120 Hz | audio_qa.blood | no | MCP yes | M (clicks) |
| 168 | sound cut at start or end | edge 20 ms above -45 dBFS | audio_qa.blood | no | MCP yes | H |
| 169 | hiss floor steps | >6 dB above 4 kHz in quiet parts | audio_qa_hf.blood | no | MCP yes | M (voice joins) |
| 170 | sound loop seam | step ≤.05 or 1.25 times its neighbour, slope ≤.05, ends within 6 dB; advises crossfade length | audio_sync.blood | no | MCP yes | L |
| 171 | picture event against sound event | strongest frame change against strongest onset, ±150 ms | host/qa/qa_cli_extra; references/qa.md | no: `events` place the sounds, nobody measures the result | page + MCP yes | H |
| 172 | cuts against onsets | median, p90, worst | host/qa/qa_sync.blood | no (`detect_beats` exists) | MCP yes | M |
| 173 | voice above the bed | local windows 250 ms every 100, gate -40 dBFS, minimum dB asked | host/qa/qa_dialogue_snr.blood | no (duck_under acts, does not measure) | MCP yes | H |
| 174 | spectrum, bands, stems masking, key of the harmony | tables and picture | audio_sections.blood; audio_spec.blood | no | MCP possible | L |
| 175 | sound length equals picture | ±100 ms | references/qa.md (--check-audio) | partly: review_timeline | MCP yes | L |

### 6f. Comparing with a reference
| # | Feature | What it does | Where | Do we have it | Page or MCP | Value |
|---|---|---|---|---|---|---|
| 176 | Compare two pictures | Aligned by whole pixels, tiles, worst crops, ×N difference, light/dark map, outline mask | verify/measure/compare.blood:174; measure_align.blood; measure_viz.blood | no (done by hand in our reels work) | MCP yes | M |
| 177 | SSIM, colour difference ΔE00 | Perceptual numbers | host/measure/measure_metrics.blood | no | MCP yes | L |
| 178 | Read a colour, profile line, grid with coordinates | Eyedropper by area, not one pixel | compare.blood:355; measure_profile.blood; measure_viz.blood:203 | no | MCP yes: grid over a reference picture | M |
| 179 | Fit outline of a reference shape | Superellipse exponent 1.5-16 and corner radius | measure_contour.blood:473 | no | page yes | L |
| 180 | Fit camera to points or to a box | Puts a thing at a pixel | host/measure/measure_fit.blood | no | page yes: small closed form | M |
| 181 | Before/after of named controls | Lists what changed in the layout | tools/state_diff.blood | no | page yes with row 191 | L |

## 7. Tracking and footage

| # | Feature | What it does | Where | Do we have it | Page or MCP | Value |
|---|---|---|---|---|---|---|
| 182 | Follow points in video | Corners, 11×11 patch in a pyramid, both directions | stage/tracking/klt.blood:145; corners.blood:8; pyramid.blood | partly: the app has tracking and face tracks; scenes do not receive them | MCP yes: pass track data into `data` | H |
| 183 | Fit move, turn+size, affine or perspective | Robust fit always to the first frame, no drift | tracking/estimate.blood:276; anchor.blood:32 | partly (app: point tracking) | page yes for the fit | M |
| 184 | Track a surface and pin art to it | Hold, hide or fail when lost; polygon masks with keys | host/tracking/track_pin.blood; track_surface.blood; tracking/support.blood | no perspective pin | MCP larger job | M |
| 185 | Find again after being covered | Search key of the first frame, confirmed twice | host/tracking/track_recovery.blood | no | larger job | L |
| 186 | Camera from a tracked rectangle | Focal known, pose per frame | project/schema/camera.blood | no | page yes | M |
| 187 | Remove a thing with a moving clean patch | Donor taken on the same tracked plane; ranks three candidates | project/cleanup/clone*.blood | no | app feature, not scenes | L |
| 188 | Text behind a person by colour/brightness fit | Fits a matte from samples | project/cleanup/occlude*.blood, color_holdout.blood | yes, better: AI cut-out in the app | MCP | - |
| 189 | Speed ramp exact, with sound | Integer clocks, sound resampled | project/schema/ramp.blood, varispeed.blood; edit/ramp.blood | yes in the app | - | - |
| 190 | Timeline edits, inverse, diff, packages, delivery size cap, scopes | Full editor | src/project, src/edit | yes in the app (scopes: partly) | - | L |

## 8. Way of working and tools

| # | Feature | What it does | Where | Do we have it | Page or MCP | Value |
|---|---|---|---|---|---|---|
| 191 | Layout dump at a frame | Every text, box and camera value as data, without looking at a picture | host/viewer/preview_dump.blood | no: check.js knows the texts but only lists faults | page yes | H |
| 192 | Named subjects and automatic frames | Report per subject: first/last seen, tightest margin, fastest frame, zoom to fill 90 % and the frames worth looking at | host/capture/scout.blood; frame.blood:220,225 | no | page yes | H |
| 193 | Named tags of boxes | Any box can be measured by name | stage/frame.blood:236,245 | no | page yes | M |
| 194 | Controls with name, range, unit and what they affect | Listed as JSON, changed without touching code, relative time `+20ms` | host/commands/params.blood, params_json.blood | partly: `data` + edit_scene; no declared ranges or names | page + MCP yes | H |
| 195 | Undo of a control in a live session | set, render, undo | host/commands/session.blood | no | MCP possible | L |
| 196 | Render only a rectangle, at size | Real pixels of the detail, 1 to 4 times | render_loop (`render_crop`); session_region | no: preview is reduced | page yes | H |
| 197 | Strip across a shot or round an event | N frames across a range, or ± around a moment | host/viewer/preview.blood; tools/review_modes.blood | partly: preview_scene with own times (max 12) | MCP yes: `around`, `from/to` | H |
| 198 | Frame at every named beat and halfway | Automatic board of the film | host/viewer/preview.blood:5 | no | page yes from `events` | M |
| 199 | Frames read back from the finished file | Sheet of f±4 from the encoded video with the sound's peak | tools/frames/*; tools/review_modes.blood | partly: app capture; no strip from a file | MCP yes | H |
| 200 | Slices through time | One line of every frame stacked: shakes and slides become visible | tools/flow_strip.blood | no | page yes, very cheap | M |
| 201 | Draft and rough passes | 960×540 30 fps no blur; 12 fps for timing | references/iteration.md | partly: render_scene fps from 10; no size or blur option | page + MCP yes | H |
| 202 | Render a range | from/to, or one beat | cli_parse (--from --to --beat) | no | MCP yes | H |
| 203 | Continue a stopped render | Finished frames kept, stamp of settings | host/capture/render_resume.blood | no | MCP yes | M |
| 204 | Order proof | Frames drawn in another order must be the same | tools/proof_slice.blood; references/qa.md | no: rule only in words | page yes | H |
| 205 | Check without drawing, up to 64 faults | Runs on numbers; range, stop at first | verify/check.blood | partly: ours draws a small version, 8 a second | page yes: dry pass at all frames | H |
| 206 | View from many angles | Grid of yaw and height for a 3D object | host/capture/view_sheet.blood | no | page yes | M |
| 207 | Pick: what is at this pixel | Object name under a point | host/viewer/viewer_pick.blood | no | page yes: raycaster + text list | L |
| 208 | Notes on the picture sent to the assistant | Pins and strokes with frame and position | host/viewer/viewer_annotate.blood | no | app: possible later | M |
| 209 | Live viewer | Scrub, orbit, library | host/viewer/*.blood | partly: app preview after rendering | app window: large | M |
| 210 | Search of functions and examples | One question finds signature, example, recipe | tools/catalog*.blood | partly: scene_guide gives a whole style | MCP yes: `scene_guide(search)` | M |
| 211 | Shot calculator | Settle times, exposures, size of a thing in the lens, render time | tools/shot/main.blood:106,134,148 | no | page yes (functions) | M |
| 212 | Landmarks of a clip | Cuts (threshold .3), onsets, beats | references/iteration.md, editing.md | yes: detect_beats, app scene cuts | MCP | - |
| 213 | Presets of output | Size, codec, loop | host/encode/encoder.blood | yes: formats, app export | - | - |
| 214 | Loop film | Exposure and sound wrap; last frame leads to the first | core/shot_window.blood; references/qa.md | no option; our guide does not say how | page yes | H |
| 215 | Rolls: separate shots, one sound, join | Shots drawn apart and resumed, compared with an approved copy | tools/rolls.blood | partly: several scenes on the timeline | MCP | L |
| 216 | Many machines | Remote render | tools/farm | no | no: our users have one PC | L |
| 217 | Sound of the file against the master | Offset in samples by correlation at named times | tools/score_sync.blood | no | MCP yes | L |
| 218 | Contact print 4×4 | Presentation sheet | tools/contact_print.blood | partly: preview grid | - | L |
| 219 | Engine limits listed by the tool | One command prints all limits | host/measure/probe_cli.blood | no | MCP yes in the guide | L |
| 220 | Name rules enforced | Fixed words for code | tools/lexicon.blood; docs/GLOSSARY.md; docs/style.md | not for scenes | no: internal | L |

## How to do it

Units: Bloodshot measures on a page of 960×540 points for 1080p. `u = short side / 540`; multiply point values by u.

**1, 4 Composable letters.** Keep our `setType` glyph list. An effect is a function `(i, n, t) => pose`; `join(a, b)` adds moves, rotations and skews, multiplies scales and alpha, takes the last tint. Add skew, `zoom` (moves letters away from the line's centre as it scales them) and fake pitch (scale y by the cosine). `drawType(line, pose1, pose2…)`.

**2 Stagger orders.** rank: i; n-1-i; distance to the centre |2i-(n-1)|/2; its complement; a seeded shuffle. Delay = rank × gap. Gaps .010-.018 s for whole words; more reads as separate letters.

**3 Range selector.** a, b = (start+offset, end+offset) as % of n or as indices. Square weight = part of the cell [i, i+1] covered by [a, b]. For others x = (i+.5-a)/(b-a): ramp up x, ramp down 1-x, triangle 1-|2x-1|, round sqrt(1-(2x-1)²), smooth (1-cos 2πx)/2, zero outside (ramps keep 1 beyond their full end). Weight × amount/100, limits -1 to 1. Combine: add, subtract, multiply (intersect), min, max, |difference|. Count by character, by character without spaces, by word or line. Final value = 1 + (target-1)·w for scale and opacity, target·w for moves.

**6 Masked rise.** Each letter: critically damped spring s = 1-e^(-ωt)(1+ωt), ω = 2π/.60; gap .018 s; travel .92 em; alpha is a smoothstep of s/.76, so it depends on travel, not on time. Window: clear over the ink, feather of about ±.1-.2 em, not a hard clip. Whole-line blur = clamp(.10 em, 2, 22 px)·(1-s of the first letter)². Exit: gap .006, .64 s, up .56 em.

**7, 8 Landing.** From scale 1.16 (or 700 pt sideways, or tracking) to 1 with the same spring at .62 s and gap .010; no bounce for heavy type. Kick = u·e^(1-u), u = 6·time/length, starting when the last letter seats (gap·(n-1)+ .5·response).

**9 Push through.** scale = 4.2^p (exponential, so it accelerates), alpha falls from p = .20, blur up to 28 px, extra spread between letters. Next line is already in place, small, behind.

**14 Scramble.** Integer step k of about 12 to 20 a second. Letter shows glyph hash(seed, i, k) from a set of similar widths until its turn (order over 55 % of the length), then the right one for good. Never use the frame number: preview and final would differ.

**15 Kerning snap.** Extra tracking spread_em·(1-s)·(i-(n-1)/2); colour cools from hot to ink; a glint when it closes; draw the finished line as one text at the end.

**19, 104 Settling.** Define a spring by length D and bounce. Critical residual: (1+ωt)e^(-ωt), ω = 2π/D. At t = D there is still about 1.4 % left (5.7 px of 420). Rest time = 2.5·D/ζ for ζ ≤ 1; return exactly 1 from there. Export `settled(effect, n)` and use it: do not begin a hold, a reading time or the next action before it.

**20-22 Odometer.** Top wheels share one value with carry: each upper wheel moves only while the lower goes 9 to 0, by c - sin(2πc)/2π. Lower wheels make a whole number of turns chosen so that they never pass .14 digits a frame. Curve: 1-(1-x^1.5)^3.2. Locks spread over the last fifth, left to right; export those times as sound ticks. Vertical blur = speed·shutter/fps·cell height, opening to a full cell between .022 and .090 digits a frame. For any other changing number under motion blur, round t to its frame before reading the value.

**23, 24 Halation and reflection.** Draw text off screen; blurred copies 7 px (.30) and 92 px (.20), red-orange, added in linear light; then the crisp text on top. Reflection: flip about the baseline, alpha .34, fades over 1 cap height, blur 2.5 px, optional sideways ripple.

**25, 27, 50 Edges.** Use actualBoundingBoxLeft of the first glyph and shift the line by it. Export `ink(line)` = real box, for centring, bars and masks. Hairlines and resting positions: round to whole output pixels; never round while moving.

**12, 31, 32 Typing and captions.** Weights: letter 1, space 1.65, . , ; : | 1.85, - / _ 1.35, repeated letter .68; time shared by weight. Captions: new phrase at sentence end, silence ≥ .4 s, 9 words or 3.6 s; when forced, go back to the last comma that leaves 3 words; do not leave one word alone. States: said .92, saying full, to come .72; colour passes in 60 ms, cue fades in 80 ms.

**29, 30** Inline badge: measure each part with the canvas, badge text smaller, capsule = its width + 2 pads, next part begins exactly there. Font check: `document.fonts.check` plus comparing each used character with a glyph known to be missing; report `letter_missing` with the character.

**35-41 Paths.** Work on closed point lists (flattened to .1 px). Booleans: a small polygon clipper (Martinez or Greiner-Hormann, own or MIT) with nonzero winding; for fills without outline, canvas `clip`, `destination-out`, `xor` are enough. Offset: move each edge along its normal, meet neighbours at n/(1+cos), miter only up to 4 times, else bevel or arc; when the inset is bigger than the box, return nothing. Round corner: leave r along each leg, at most half of the leg, cubic with k = .5523. Star: n tips, radii alternate, fractional n grows one new tip from an inner point. Trim: total length first, then window [start, end] with offset and wrap; "one after another" uses the summed length of all contours. Export `at(path, k)` giving point and tangent.

**44 SVG.** `svg(text)`: DOMParser, take `path`, `rect`, `circle`, `ellipse`, `line`, `polygon`, transforms and viewBox; Path2D for fills (evenodd kept), `getTotalLength` and lineDashOffset for draw-on; one path after another by length; optional single tint. Refuse scripts, external links and embedded images.

**45, 46 Comets.** Head = 1-(1-p/.72)^5, tail = smooth((p-.18)/.82), alpha in over .08, out from .76 to .99; paint the segment tail-head in 12-20 pieces with growing alpha, wide pale under narrow bright. Two of them, mirrored, from the top centre of the card.

**51 Callout.** Label chip + elbow line + dot at an anchor function `() => [x, y]` read after the camera, so that it never lags. Leader draws first, then chip, then text; leaves in reverse. Declare the anchor in the check so that a callout pointing at nothing is a fault.

**53-55, 57-72 Effect chain.** One WebGL2 helper: `fx(canvas, [effect…])`, two half-float targets, premultiplied linear colour, sRGB back at the end; each effect a small fragment shader. Order: key, matte clean-up, light wrap, grade, blur/glow, grain.
- Directional blur: length = speed·exposure (ignore <.5 px, limit 160), 16-32 samples along the angle, outside counted as empty. For 2D scenes the length comes from pos(t+ε)-pos(t-ε).
- Bridge between exposures: step = travel/n; if >1.5 px blur 1.15·step along the move.
- Displacement: offset = strength·(dx·noise(x/64, y/64, t/4), dy·same with another seed), 4 octaves; strength may run from 0 to 1 along y (flags, heat, water edges) and rest at exactly 0.
- Shadow/outline: dilate alpha 0-12 px, blur sigma = r/2, offset, tint, paint behind.
- Glow: keep only what exceeds threshold .55 with a soft knee .2, several blurred sizes, screen.
- Mask: signed distance of ellipse or rounded box, separate inner and outer feather.
- Key: compare r,g,b divided by their sum; distance/√2: remove ≤.08, keep ≥.28; neutralise .75 of the excess hue.
- Matte: choke -12…12 px by min/max of alpha, then feather that does not mix fully clear with fully solid.
- Light wrap: blurred background (24 px) × (1-blurred alpha within 12 px) × .75, only lighten. This is the cheapest way to seat a cut-out in our noir, collage and dossier scenes.
- One colour: weight = hue distance (18° + 12° feather) × saturation limits × exposure limits; show the weight when tuning.
- Grain: noise scaled by brightness, 25 % of it in cells 2.4 times larger, less in blacks (.65) and whites (.85); one pattern per output frame, the same in all exposures.

**56 Parent and nested clock.** `node({x, y, scale, turn, parent})` with a 3×3 matrix; children follow in space, not in time. A nested scene is `draw((t-start)/stretch)`; negative stretch plays backwards; hold its own frame rate with floor(t·fps)/fps.

**76-78 Tilted screen lens.** Draw the page to a texture; plane with pitch, yaw, roll in front of a pinhole (focal 1.9 heights). Raise the zoom until the four output corners fall inside the page (+.2 %). Blur radius = clamp((|depth-focus|-.07)·2.6)·bokeh, bokeh 24-34 px at 1080, 64 golden-angle samples in linear light. Labels that must be read are painted after, flat. Focus pull: pitch -8°, smooth bokeh change. Cards at depth z: radius = 58·|1/z-1/focus|.

**80, 81** Breath: dx = .55·a·sin(4.08 t), dy = a·cos(2.89 t); stop the clock during the key moment. Handoff: old alpha gone by .42 and moved -20 pt, new from .50 to .94 coming from +20 pt; no moment with both half visible.

**83 Puppet mesh.** Triangulated grid over the cut-out alpha; vertices weighted by inverse distance to pins or by two nearest bones (weights sum 1); move, turn, keep triangles from flipping (area sign) and report if they do.

**84 Particles.** Seed gives birth, direction, life, size. Position closed-form: x0 + v·(1-e^(-kt))/k + g·t term; vertex shader with instancing. One plane bounce solved for its instant. No state from frame to frame.

**89, 90 Charts.** One scale from zero for all bars; spring .45 s, bounce .08, gap 40 ms; order by value or by time, never random; grey bars, one highlighted; numbers written on the bars instead of a full axis; widest number reserves its place. When bars change order, move the bars and check the frame before, at and after the crossing. Line: `trim` + dot at the tip + number that ends exactly on the true figure. Source line at the foot.

**91-93** Terminal: type by weights, 150-300 ms before the answer, answers appear whole. Code change: removed line washes red 160 ms, fades 180, closes 320-380; new line opens first, fades in 220, green wash until +1 s. Word chips: open from prose to chips on one spring (.56 s), forward light marks each, backward pass gives the verdict, rejected ones struck (90 ms later), drop 5 pt and dissolve; survivors close sideways first (.44 s, 26 ms apart) and rows join 210 ms later, so words never cross.

**96-100** Cursor: hot spot exactly on the target; press .86; what was pressed answers before the cursor leaves. Redaction: ink box +2/+1 px, ease-out, settle 1.15 pt for .16 s. Stamp: 1.7 to 1 in .22 s, bounce .14, ink slightly uneven, sound on contact, page recoils. Grid: compute both layouts, move each card by index, start with the ones that travel most.

**101, 102 Spectrum.** In MCP: analyse the clip once (2048 samples, Hann, hop 1/8, 64 log bands 20 Hz-20 kHz, RMS) and give the scene a compact table; the scene interpolates two rows. Waveform: min and max per column, both channels.

**108-110 Shutter.** Two cheap passes with t at the open and close of the shutter give the travel L in pixels; use the largest of this frame and .88 of its neighbours. n: <.35 px 1; <2 2; <6 4; <14 8; else 16. Weights: Hann. The window never passes a cut; at a loop it wraps. For `cinemaCamera` keep a minimum for depth of field. Still stretches become many times faster.

**112 Holds.** If the scene lists `holds: [[a, b]]`, or two frames have the same list of draw calls, send the last JPEG again.

**113-130, 205 The motion check (first thing to build).**
1. Run draw(t) at every real frame in a dry mode with a 2D context that records instead of painting (small size, no 3D exposures). Text comes from fillText. Other things: a `mark(name, x, y, w, h, alpha)` that kits call themselves (card, figure, pointer, badge, actor, camera).
2. Follow each name through a window of 4 frames. Texts without a name: match by same string and nearest place.
3. Apply the table 6a in units u. Convert: jump 14u + 2400u·dt; teleport 300u; snap 2800u per s; strobe 48 px at 1080.
4. Silence only at declared `cuts`, `whips` and `holds`; report every use so that it is not a way of hiding faults.
5. Answer: at most 64 faults grouped by rule and span, with frame, time, name, numbers and what to do. NaN is always a fault.
Our stepped styles (crumple, dossier) must declare the 14 fps clock, or they fail "snap" everywhere.

**135, 137** Add 4.5:1 as advice and 3:1 as fault for small text; add missing letters.

**145, 147-150 Bodies.** `solid(name, mesh)` marks what must not pass through what. Each frame: spheres, then oriented boxes, then for pairs that touch, vertices of one against triangles of the other (small BVH of 4 triangles a leaf) and a ray count for inside. Report worst depth, frame, point. Limits by default: penetration >1 % of the smaller body; speed jump as 118. When we have a simulator: stretch, speed, crossings, "did not converge", and always a sentence with the remedy.

**152, 153 Flashes.** Grid 64×48 (or less), average in linear light. Per cell keep the last extreme; a change counts when it is ≥.10 and the darker side is <.80; count ups and downs in a ring of one second; flashes = min(ups, downs). Fail when more than 3 in cells covering 25 % of the frame or of any window of a third by a third (sums with an integral table). Advice from 2. Red: R/(R+G+B) ≥.8 on one side and change of max(0, R-G-B)·320 ≥20. Must run at all frames, so do it in render as well as in check.

**155-160, 214 Joins and flicker.** Loop: frame N drawn (not delivered) against frame 0 in position, speed, light; deliver 0…N-1. Join number = difference at the join / mean of the two neighbour steps; more than 2 is visible. Flicker: 32×18 patches; fault when the change is ≥.04 and ≥3·(half the patch's normal range + .01). Shimmer: |I(t) - (I(t-1)+I(t+1))/2| in 8×8 tiles, list the worst.

**161** Keep one small picture of each style's example; compare mean and spread per tile with a tolerance measured on two different graphics cards (ours will not be exact between GPUs).

**165** For `transparent`, preview each time twice: over black and over white.

**168, 169, 171-173 Sound.** Cut sound: first or last 20 ms louder than -45 dBFS. Hiss steps: high-pass 4 kHz, windows of 100 ms where the voice is quiet, step >6 dB for 3 windows: this finds joins of generated voice. Sync: for each `event`, the picture's largest change within ±150 ms and the sound's largest onset; report the difference; allow one frame early, two late. Voice against bed: 250 ms windows, only where the voice exceeds -40 dBFS, report the tenth percentile; aim ≥10-12 dB (our figure, theirs is asked by the user).

**176, 178, 180 References.** A tool that places ours and the original side by side at the same times with a ×4 difference and a coordinate grid would serve reels and Stock as well. Camera: distance = radius·f/pixels, f = H/(2·tan(fov/2)); shift the target for the wanted pixel.

**182-186 Tracking.** Give the scene the app's track as `data.track = {fps, first, points}`; helper `follow(name, t)` interpolates; when lost, hide with a fade, never guess. Perspective pin needs four points: solve the 3×3 and draw as a WebGL quad with proper division. Always fit to the first frame, never chain frame to frame.

**191-193, 196-206 Tools.**
- `inspect_scene(times)`: texts, marks, camera, as JSON. `subjects`: for each mark first and last visible frame, tightest margin, fastest step, zoom to fill 90 %, and the list {start, first, tightest, fastest, last, end} that preview_scene accepts as `times: "auto"`.
- `controls` exported by the scene: `{name, value, min, max, unit, affects}`; edit_scene checks the range and accepts "+0.02 s".
- preview_scene: `around: t` (±4 real frames), `from/to`, `crop: [x, y, w, h]` drawn at final size, `size: phone`, `both_grounds`.
- render_scene: `draft` (half size, 1 exposure, 30 fps), `from/to`, keep frames on failure and continue if code, data and settings are the same.
- Order proof: draw five frames in order, then backwards after other times; compare; difference = the scene has memory. Cheap; run it always inside check_scene.
- Time slice: take one row (or column) of every small frame and stack them: smooth motion is a clean curve, shakes are teeth.
- `video_strip(file, time)`: ±4 frames from the finished file with the loudest instant marked.
- `turntable`: 3 heights × 4 turns of a 3D object before staging it.

**211** Offer functions: `settle(D, px)`, `readTime(text)`, `exposures(px)`, `sizeInLens`.

## Directing and writing advice worth adding to our guides

1. Begin with the last frame: the one that proves the idea. Then write the frame just before it. The film is the way between both.
2. Cause and effect in one picture. If the cause is outside, let us hear it and see a late reaction.
3. Strongest contrast, sharpest edge and biggest movement belong to the event, nothing else. Look at the scene as a black shape first, then with three greys.
4. Watch it without sound, then listen only to the main hit. Each must tell the story.
5. Time to read: at least .6 s, or words/3.5, counted from when the last word is clear, not from when the text begins. Entrance = (letters-1)·gap + settle.
6. The stressed word lands on the voice; the hold begins after it is still.
7. Something continues over every cut: a direction, a speed, an edge, a colour, a height. A cut added to hide a bad join is still a bad join: look at f-2…f+2.
8. Do not slow down before a hit: fall accelerates (½·g·t²) and stops at contact; the slowing belongs after, in the thing that receives it. Smoothstep is for light, opacity and blur, not for position, size or camera.
9. A spring's named length is not its end. Ask for the settled time.
10. Weight: preparation, delay between body parts, late release. Drawings may be held at 12-14 a second while the camera stays smooth.
11. One clock. Compute the time of item i from i, never by adding rounded steps. Packet and trail use the same distance.
12. Fast moves: more than about 2 px between exposures needs directional blur, not more alpha copies.
13. Loops: position, speed, light and sound of the end lead into the start.
14. Type: big titles -.04 em, small capitals +.08 em; inner radius = outer radius - margin; reserve the widest number; align decimals.
15. Cursor and interface: reach the hot spot, press, answer, only then leave. Type in bursts.
16. Charts: same zero, true figures, check the frames where the order changes. The conclusion is the title.
17. Look at the smallest size at which it will be seen.
18. Change one thing at a time; say beforehand what should improve; choose the cheapest look that can prove you wrong.
19. Report honestly: what was watched, what was heard, what was only measured, what was not checked.
20. No more than two flashes a second. Silence that was planned stays silent.
21. What gives away a machine: grey flat boxes in a grid, cards with three window dots, blurry light balls, stacked transparent copies, everything entering in the same way.
22. Seat a cut-out in its place: same light direction, grain, black level and light on its edge.
23. Before a pin or label follows something, decide what happens when it is lost: hide.

## Suggested order for our engine
(1) motion check + marks + declared cuts, order proof, flash check; (2) adaptive shutter with directional bridge; (3) text system (letters, orders, selectors, seven effects, settled time); (4) preview options: around, crop, auto times, draft and range; (5) effect chain with displacement, light wrap, shadow/outline, tilted lens; (6) SVG, path operations, callout, charts, spectrum; (7) sound checks; (8) track data into scenes.

## Gaps of this survey

Read whole or nearly whole: references direction, first-film, graphics, type-effects, iteration, footage, qa, SKILL.md; docs films, style, editing; verify temporal*, visual*, picture_qa*, flash, flicker, seam, audio_*, sim_qa; stage transitions/impulse, timing (part), effects headers.

Seen only through public functions, comments or constants (bodies not read): most of src/stage (comp/, camera/, tracking/, puppet, particles_draw, svg, macos, menus, explainer, token_stream, text_animator layout); verify/scene/clearance*, fluid_gates, scene3d_*; verify/measure; src/host capture, commands, image, measure, qa, tracking, viewer; src/project (headers of 37 files); tools (headers).

Not opened at all:
- src/host: ffi/, character/, most of io/ (asset_cache, sfz_loader, material_*, png16, take_source, video_source), encode/ beyond headers, worker/viewer_ipc, viewer_interrupt, viewer_child_proto.
- src/cli/* except names (install, release, sky_meter, liquid_benchmark, performance_sample, picture_host, project_render, track_points).
- src/project: cli/ beyond a partial look at help, doc/ except two headers, plate/, host/ except three headers, ops/ except two headers, media probe*, conform_*, render pack*, preview*, runner, mux, metal_exec; schema/sample*, place, effects, transform, curve_diff, varispeed body. The full list of `project` verbs was therefore not verified against the dispatcher; it comes from docs/editing.md and references/iteration.md.
- scripts/ and scripts/bloodshot (command list), tools/farm, tools/transport, tools/layouts, tools/linux_*, tools/pipes*, tools/bench_render, tools/fetch_materials body.
- skills/bloodshot/examples and src/examples/flagship: not opened in this area. References acting, camera, grade, lighting, sound, materials, geometry, simulation, sim-limits, liquid, rendering, engine: only headings of five of them (other surveys' area).
- docs/cloth.md, docs/setup.md, docs/GLOSSARY.md (headings only), docs/brand, changelog, ARCHITECTURE.md.
- All *_tests.blood files.
- Ours: kit files other than check, frame, common, screen and motion were read by their exports and guide, not line by line; a "partly" there may be a little unfair.
