# Inventory: things that move and sound (Bloodshot vs. scene-kit)

Read-only survey. Nothing in either repo was built or run, so speeds and looks marked "estimate" are untested.
Paths are relative to `C:\bs` and to `C:\Users\bajoe\Downloads\FlipStudio\codigo\Flip-041\scene-kit` (ours).
"Browser": yes / cheaper (which version) / no (why). Value: H / M / L.

Rule that shapes everything: our `draw(t)` depends only on t and frames may be asked out of order. So every simulation below is
**baked once while the scene is built** and `draw(t)` only samples the recording. That is also Bloodshot's Take idea.

## Table

### A. Shared base
| # | Feature | What it does | C:\bs | Do we have it | Browser | Value |
|---|---|---|---|---|---|---|
| A1 | Take: record once, sample at any t | Bakes a sim at a fixed rate (60 Hz default, with pre-roll), then samples it, cached | src/core/take.blood:40, :130 | no (every kit motion is closed-form; `hang` in kit/film.js bakes one spring only) | yes | H |
| A2 | Looped take | Blends the end of a recording into its start | src/core/take.blood | no | yes | M |
| A3 | Time map | Slow motion, reverse, freeze, loop, ramps over any recording; blur follows the local time speed | src/core/time_map.blood:30 | partly: `keys`/`bezier` in kit/motion.js can remap t by hand; no shared object, blur not adjusted | yes | H |
| A4 | Shared event list | Time, point, normal, velocity, energy, radius, kind and seed of each hit, break, splash; one list drives sound, dust, sparks, light, camera | src/core/events.blood:191 | partly: scenes return `events` for sound names only, written by hand; no energy or position | yes | H |
| A5 | Velocity fields | Wind, curl noise, vortex, radial push, usable by any system | src/core/vec_field.blood:52 | partly: `fbm` in kit/common.js, wind only in `hill` (kit/story.js) | yes | M |
| A6 | Scalar fields | Distance shapes, noise, ramps, fields made from events (for masks, dissolves, wetness) | src/core/field.blood:122 | partly: distance formulas in film worlds and `fbm`; no field from events | yes | M |
| A7 | Common colliders + moving colliders | Plane, sphere, box, capsule, cylinder, sampled distance shape; friction, bounce, adhesion; interpolated per substep | src/sim/collider.blood:30; src/sim/collider_interp.blood | no | yes | H |
| A8 | Simulation checks | Fails on interpenetration, broken mesh, bodies outside bounds | src/verify/scene/sim_qa.blood | partly: `proof` (kit/film.js) checks camera and feet only | yes | M |
| A9 | Save/resume of simulation state | Checkpoints and sealed cache files | src/sim/fluid/sim_cache.blood; xpbd/codec.blood:107 | no | cheaper: keep the baked arrays in memory for the render | L |

### B. Rigid bodies
| # | Feature | What it does | C:\bs | Do we have it | Browser | Value |
|---|---|---|---|---|---|---|
| B1 | Rigid world (boxes, spheres, capsules, convex) | Falling, stacking, sliding, toppling; 480 Hz | src/sim/rigid/world.blood:96, step :600, bake :646 | no | yes, plain JS | H |
| B2 | Box-box contact with stable manifold | 15-axis test, face clipping, 4 points, feature ids | src/sim/rigid/collide_obb.blood | no | yes | H |
| B3 | Warm-started impulse solver with friction cone | Stable piles and dominoes | src/sim/rigid/solver.blood | no | yes | H |
| B4 | Stack stabiliser | Extra iterations by number of layers | src/sim/rigid/stack.blood | no | yes | M |
| B5 | Recorded track with shutter sampling | Pose at any t, slerped, plus open/close pose for blur | src/sim/rigid/world.blood:8, :25, :55 | no | yes | H |
| B6 | Contact events (impulse, slip, point) | Merged within 16 ms; feed for sound and dust | src/sim/rigid/types.blood:333 | no | yes | H |
| B7 | Sleep and "start asleep" | Pieces wait untouched until hit | src/sim/rigid/types.blood:84 | no | yes | H |
| B8 | Surface kinds | Friction/bounce for asphalt, sand, gravel, steel, dirt, concrete, rubber, glass (no wood or plastic) | src/sim/rigid/types.blood:9 | no | yes | M |
| B9 | Joints | Fixed, ball, hinge with limits, slider, 6-axis; break or bend plastically | src/sim/rigid/types.blood:349, :384 | no | yes (ball + hinge first) | M |
| B10 | Glue graph | Shards held together until the load breaks the bond; reports detached groups | src/sim/rigid/glue_graph.blood:15, :154, :230 | no | yes | H |
| B11 | Continuous collision, squeeze relief | Fast or thin objects do not tunnel | src/sim/rigid/ccd.blood; squeeze.blood | no | cheaper: extra substeps when travel exceeds a fraction of the size | M |
| B12 | Convex hull of any mesh + GJK | Letters, logos, shards as bodies | src/sim/rigid/convex_hull.blood:20 | no | yes (hull at build, or boxes per letter stroke) | M |
| B13 | Triangle-mesh and height-field ground | Terrain, stairs, set pieces | src/sim/rigid/types.blood:127, :272 | no | cheaper: planes, boxes, height function | L |
| B14 | Vehicles | Wheels, suspension, tyre slip | src/sim/rigid/vehicle.blood:8, :66 | no | cheaper: kinematic car with rolling wheels and body lean | L |
| B15 | Crumpling metal | Cage around a model dents from impacts, buckles, damage mask | src/sim/deform/cage.blood:74, :248; mesh.blood:269, :416 | no (`crumple.js` crumples 2D paper only) | yes for a mesh; no in the ray-marcher | M |
| B16 | Marks on the ground | Skids, ruts, footprints, clods from contact events | src/sim/surface_marks.blood:162 | no | yes (paint in a texture) | M |

### C. Breaking
| # | Feature | What it does | C:\bs | Do we have it | Browser | Value |
|---|---|---|---|---|---|---|
| C1 | Voronoi fracture of a solid | Closed shards, seeds clustered at the hit, neighbour areas, mass and centre | src/sim/fracture/voronoi_solid.blood:75 | no (`carve` in kit/cubes.js removes cubes) | yes | H |
| C2 | Wood splinters | Same cells, squashed metric, long along the grain; also single splinters | voronoi_solid.blood:75 (anisotropy); splinter3d.blood | no | yes | M |
| C3 | Rough inside faces | fbm bump on new faces, rim fixed so pieces still fit | voronoi_solid.blood (cap_*) | no | yes | M |
| C4 | Rough concrete/stone break | Shared relief on both halves, stones in the break, chipped edges | src/sim/fracture/spall.blood:37, :630 | no | cheaper: C3 plus texture | L |
| C5 | Curved glass/ceramic shells | Shards of a glass, vase, ball; radial and ring seeds | voronoi_shell.blood; shell3d.blood; ceramic.blood | no | yes for lathe shapes | M |
| C6 | Simple ballistic shards | Closed-form-like flight with bounce and spin, no body-body contact | voronoi_shell_seeds.blood:65 | no (`burst` in kit/motion.js is 2D lines) | yes, cheapest good breakage | H |
| C7 | Spider-web cracked glass | Rays, rings, crazed cells; laminated, tempered, hybrid; grows with a progress value | glass_craze.blood:46, :424 | no | yes, one shader | H |
| C8 | Printed panel that shatters | Photo or poster breaks and keeps its picture | fractured_panel.blood:69, :205 | no (`pictureCubes`, `embers` are other looks) | yes | H |
| C9 | Tumbling pieces in a box | Light solver for many small pieces, support points, hit log | tumble3d.blood:18, :34 | no | yes | M |
| C10 | Energy-based ejecta | Speeds shared by energy, momentum kept | ejecta.blood | no | cheaper: total momentum corrected after random speeds | L |
| C11 | Cut gems, rocks, scree | Convex rocks by cutting planes; fallen rock slopes | cleave3d.blood; stone3d.blood:9; talus.blood | partly: rocks by distance formula in the film example | yes | L |

### D. Cloth, soft things, hair
| # | Feature | What it does | C:\bs | Do we have it | Browser | Value |
|---|---|---|---|---|---|---|
| D1 | Cloth sheet | Flags, curtains, capes, drapes, unveiling a product | src/sim/xpbd/world.blood:102; builders.blood:19 | no (`hang` sways one angle; `hill` grass) | yes to about 64x64 | H |
| D2 | Fabric presets | Chiffon, silk, velvet, wool, linen, denim, canvas, leather, rubber, cotton, jersey | xpbd/types.blood:49-174; presets.blood:42 | no | yes | H |
| D3 | Moving pins | A hand pulls the cloth; pins glide per substep | world.blood:38, :60 | no | yes | H |
| D4 | Wind with lift and gusts | Drag, lift, travelling turbulence | xpbd/aero.blood; types.blood (XpbdWind) | no | yes | H |
| D5 | Cloth over shapes, self-contact | Friction, thickness, hash grid | xpbd collision, self_collision | no | yes; self-contact cheaper (particle distance only) | M |
| D6 | Tearing and frayed threads | Splits seams past a strain; loose yarn fringe | xpbd/tearing.blood; fray.blood:213, :466 | no (`torn` in crumple.js is a 2D edge) | tearing yes; fraying cheaper (short curves) | M |
| D7 | Weave, hems, thickness | Stiff along threads, soft on the bias, weighted hem | weave.blood:11; tailoring.blood:227, :359 | no | cheaper: thickness and heavier hem row | L |
| D8 | Small wrinkles from lost length | Fine ripples where cloth is compressed | wrinkles.blood:58, :104 | no | yes, in the shader | M |
| D9 | One-shot static drape | Cloth at rest on an object without a film of it | src/sim/drape3d.blood:391 | no | yes (run D1 to rest) | M |
| D10 | Ropes, cables, chains | Rods with bend and twist | builders.blood:412; types.blood:246 | partly: `chain` (kit/motion.js) follows, `tail` (story.js) | yes (points without twist) | M |
| D11 | Jelly, foam, rubber | Volume-preserving soft bodies | builders.blood:210; types.blood:186; src/sim/solid/world.blood:92 | partly: `stretch` squash in motion.js | yes, coarse lattice | M |
| D12 | Inflatables | Balloons, cushions with gas pressure, seams that burst | src/sim/avbd/chamber.blood:181; seam.blood:128 | no | cheaper: shell plus one pressure constraint | M |
| D13 | Clothes on a moving body | Cloth against animated mesh, untangling, pinching | src/sim/avbd/types.blood:514; src/sim/contact | no | cheaper: capes and skirts against capsules | L |
| D14 | Hair and fur dynamics | Strands with volume | src/sim/hair/world.blood:72; organic/groom3d.blood:45 | no | cheaper: a few guide strands, or shader fur with a delayed lean | M |
| D15 | Artwork on filmed cloth | Tracks a real shirt/flag, prints ink, embroidery, vinyl on it | docs/cloth.md | no | no (needs optical tracking; partly macOS only) | L |

### E. Water and other liquids
| # | Feature | What it does | C:\bs | Do we have it | Browser | Value |
|---|---|---|---|---|---|---|
| E1 | Full 3D liquid solver | Pours, fills, sloshing, honey to water, surface tension | src/sim/liquid/types.blood:181 | no (`pour` in cubes.js throws cubes on arcs) | cheaper: 64^3 or less at bake, or E2 | M |
| E2 | Pour/jet/splash by particles | Continuous stream thinning as it speeds up, breaks to drops | liquid/types.blood:145; fluid/spill3d.blood:31 | no | yes | H |
| E3 | Smooth skin over particles | One liquid surface, not balls | fluid/surface_aniso.blood:48; liquid_skin; surface_filter | no | yes: screen-space, or smooth union in the ray-marcher | H |
| E4 | Crown splash | Impact crater, rim that breaks into drops | src/sim/impact/impact_grid.blood:50; impact_rim.blood | no | cheaper: shaped crown + ballistic drops | H |
| E5 | Ripples on a surface | Dispersive rings, wakes, obstacles | src/sim/waves/iwave.blood:60, :353, :382 | partly: sea shapes in paper.js, wet looks in the film example; no interactive rings | yes | H |
| E6 | Ocean | Multi-scale wind sea, choppy crests, foam mask, seamless loop | src/sim/waves/ocean_fft.blood:42, :104 | partly: stylised sea in kit/paper.js | yes, 128-256 FFT | H |
| E7 | Ocean views, coast, spray | Horizon-filling mesh, surf, crest spray and mist | ocean_view.blood:527; ocean_coast.blood:59, :298; ocean_spray.blood:232 | no | cheaper: far-field normal map, surf as shaped wave | M |
| E8 | Drops running down glass | Condensation grows, joins, slides, wipes a trail | src/sim/waves/rivulet.blood:110, :409; rivulet_bake.blood:11 | no | yes | H |
| E9 | Wet marks | Absorb, bleed, drip, dry from the rim | src/sim/fluid/wetmap.blood:69 | no | yes | M |
| E10 | Drips and thin film on objects | Deposits, drips, meniscus, torn sheets | fluid/wet_plate.blood:17; wet_film; wet_shell; liquid_web | no | cheaper: E8 + E9 maps | M |
| E11 | Foam, spray and bubbles | Born from trapped air, crests and energy | fluid/whitewater.blood:60 | no | yes, reduced | M |
| E12 | Liquid presets | Water, sea, blood, honey, whiskey, milk, oil, mercury: viscosity, tension, colour, index | fluid/liquid_presets.blood:12 | no | yes (a table) | M |
| E13 | Boat wake, local wave patch | Ready wave forms behind a moving object | fluid/wake3d.blood:7; wave_patch.blood:7 | no | yes (E5 covers it) | L |
| E14 | Rivers and rapids | Shallow water, flow-advected texture, erosion | src/sim/river/rapids.blood:11; flow_field.blood:44; watershed.blood:123 | no | cheaper: flow map with two blended phases | L |

### F. Fire, smoke, dust, electricity, ice
| # | Feature | What it does | C:\bs | Do we have it | Browser | Value |
|---|---|---|---|---|---|---|
| F1 | Fire | Solved gas, heat colours, soot | src/sim/pyro/plume3d.blood:52, :162 | no (`glow`, `embers` are 2D) | cheaper: rising noise volume with heat colour | H |
| F2 | Smoke plume, steam, incense | Rising, curling, self-shadowed | plume3d.blood:52, :257, :299 | partly: `fog` (story.js), `mist` (noir.js), film fog; none is emitted by an object | cheaper: PuffJet puffs in the ray-marcher | H |
| F3 | Puff jets | Closed-form puffs: slow down, widen, thin, roll, flatten on floor | src/sim/particles/puff_jet.blood:19, :97 | no | yes, ideal for draw(t) | H |
| F4 | Billowing cauliflower detail | Lobes fixed to each puff, so they roll instead of boiling | particles/billow.blood:67; billow_bake.blood:154 | no | yes, bounded steps | H |
| F5 | Dust solver | Dust knocked out by hits, settles on floor | src/sim/pyro/dust.blood:170, :247 | no | cheaper: F3 driven by events | M |
| F6 | Explosion/fireball | Burst, expansion, then dark smoke | plume3d.blood (burst, combustion) | no | cheaper: F1 + F3 + flash | M |
| F7 | Embers and sparks | Thrown, dragged by the gas, spiral; stretched streaks | pyro/ember3d.blood:9; particles/debris3d.blood | partly: `embers` 2D (noir.js), `weather` fireflies | yes, closed form | H |
| F8 | Lightning and arcs | Branching tree with leader, flash, restrikes; lights | pyro/dbm_arc.blood:126 | no | yes | M |
| F9 | Simple arc between two contacts | Midpoint-displaced line with forks | pyro/discharge3d.blood:8 | no | yes | M |
| F10 | Cold jets, vapour shells | CO2 style blasts, rocket venting | pyro/cryo3d.blood:14 | no | yes via F3 | L |
| F11 | Frost ferns, ice inclusions | Crystals grow on glass; cracks and bubbles in ice | pyro/frost_ice.blood:464; frost_ice_inclusions.blood | no | cheaper: distance-to-branches map revealed by time | M |

### G. Particles, sand, plants
| # | Feature | What it does | C:\bs | Do we have it | Browser | Value |
|---|---|---|---|---|---|---|
| G1 | Stateless emitters | Bursts, trails, loops, from events; drag, wind, bounce | particles/emitter.blood:147, :399, :417, :452, :518 | partly: `weather`, `particles` (collage.js), `burst`; ambient, 2D, no forces or triggers | yes | H |
| G2 | Large particle windows | Only live particles are computed; curves for size and colour | particles/system.blood:55, :122 | partly: same 2D particles, computed all at once | yes | M |
| G3 | Debris types | Glass flakes that flutter, cubes, dirt clods, metal scrap that settle | particles/debris3d.blood | no | yes, instanced | M |
| G4 | Sand heaps and slides | Repose angle, avalanches, pour, slump | src/sim/sand/slope.blood:107; slope_init.blood:84, :145 | no | yes (2D height map) | M |
| G5 | Wind ripples in sand | Dunes with moving ripples | src/sim/sand/ripples.blood:175 | no | yes | L |
| G6 | Snow, mud, wet sand, jelly as matter | Material point solver | src/sim/mpm/world.blood:116; constitutive.blood:19 | no | cheaper: up to about 30k particles at bake | L |
| G7 | Trees and leaves | Branch growth, five species, foliage | organic/growth3d.blood:544; tree_species.blood:69 | partly: drawn trees in story/shadow styles | yes | M |
| G8 | Wind in trees | Trunk, branch, flutter bands; loopable | organic/tree_wind.blood:17, :123 | partly: `hill` grass only | yes, vertex shader | M |
| G9 | Vines/roots filling a shape | Space colonisation | growth3d.blood:544 | no | yes | M |
| G10 | Loopable volume recipes | Mix of density shapes and noise | particles/volume.blood:72 | partly: film fog function | yes | L |

### H. Characters
| # | Feature | What it does | C:\bs | Do we have it | Browser | Value |
|---|---|---|---|---|---|---|
| H1 | Two-bone reach, planted feet | Hands hold, feet do not slide | character/rig/bones.blood:77, :133 | yes: `reach`, `step` (cubes.js), `walk` (film.js), mannequin.js, shadow.js | yes | - |
| H2 | Picture puppet | Bends a drawing or cut-out photo with handles | character/rig/puppet.blood:44, :163, :189 | no (`painted` swaps pictures, does not bend them) | yes | H |
| H3 | Lip sync | 12 mouth shapes, 50 ms lead, blinks | character/rig/viseme.blood:7, :194, :356 | yes: kit/speech.js + puppet.js (9 pictures, 45 ms lead); missing Th, Ch and the "aside" (off-screen voice) track | yes | L |
| H4 | Recorded performance | Sampled joints with contact spans | character/rig/performance.blood:35 | no | yes | M |
| H5 | Motion-capture import | BVH files (CMU library) onto our figure | character/mesh/bvh | no | yes | M |
| H6 | Balance and jumps | Centre of mass over feet, ballistic flight, contact forces | character/motion (flight, dynamics, physics) | partly: `walk` hips and dip; no jump or balance rule | cheaper: parabola + crouch/land + balance check | M |
| H7 | Phrase style and effort | Same move heavy, light, tired | character/rig/style | partly: `MOODS`, `acting` (puppet.js) | yes | M |
| H8 | Capture from video | One-camera pose to 3D, foot planting | character/solve | no | no in kit (pose model, hard) | L |
| H9 | Acting rules | Verb first, heavy beat, moving hold, eyes before head, blink timing | skills/bloodshot/references/acting.md | partly: `beats`, `blink`, guides; not written as rules | yes (guide text) | M |

### I. Sound
| # | Feature | What it does | C:\bs | Do we have it | Browser | Value |
|---|---|---|---|---|---|---|
| I1 | Struck material | Wood, glass, metal, bell, felt from 8 resonances | pkg/audio/sfx/modal.blood:11, :83 | no (library sounds by name, src/mcp/McpScene.cpp ~658, ~729) | yes | H |
| I2 | Sound from contacts | Level, pitch, pan and material from each hit | src/core/events.blood:191 + modal.blood | no | yes | H |
| I3 | Several quick clacks | Slowing or gathering row of hits | modal.blood:198 | no | yes | M |
| I4 | Friction / rolling / sliding | Gliding filtered noise with flutter | modal.blood:243 | no | yes | M |
| I5 | Cascade ticks in tune | Each piece one step up a pentatonic scale | pkg/audio/sfx/foley.blood:52 | no | yes | H |
| I6 | Cinema impact | Falling sub + body + wood + metal crack | cinema_sfx.blood:511; src/audio/sampler.blood:25 | partly: library "boom", "hit" | yes | H |
| I7 | Riser | Noise and sub sweep that ends exactly on the cut | cinema_sfx.blood:334 | partly: library "rise"; its length is not fitted | yes | H |
| I8 | Whoosh and brush | Swept noise with bell-shaped level | pkg/audio/sfx/synth.blood:224, :273; foley.blood:59 | partly: library whoosh; fixed length | yes | M |
| I9 | Interface sounds | Tap, key, mouse, stamp, zip, pop, page, till, highlighter | synth.blood:28-448 | partly: click, type, pop, ding in the library | yes | M |
| I10 | Room tone and early echoes | Quiet bed, small-room feel | synth.blood:477, :585; cinema_sfx.blood:164 | no | yes | M |
| I11 | Gong, swell, granular stretch | Long atmospheres | velvet.blood:130, :203; grains.blood:35 | no | yes | L |
| I12 | Sample player aligned to its loudest point | Hit lands on the frame | sfx/sampler.blood:98, :113 | yes: `add_scene_sounds` aligns the peak, cycles variants; missing pan and pitch | yes (app) | M |
| I13 | Score sequencer | Drums, bass, pluck, chords, braam, loops, stems | pkg/audio/score/score.blood:25; bounce.blood:182, :205 | partly: music library and own ComfyUI songs; none composed to the scene | cheaper: small sequencer over OfflineAudioContext | M |
| I14 | Synth voices | FM, plucked string, chip, choir, analogue, brass hit, drums | pkg/audio/dsp/synth | no | yes (few voices) | L |
| I15 | Acoustic ensemble | Bowed, sung, brass, drum, bronze, hall | src/audio/ensemble.blood:288-525 | no | cheaper; library music sounds better | L |
| I16 | Mix and ducking | Voice level, music lowered under voice, loudness target | src/audio/mix.blood:27; mix_duck.blood:208, :222 | partly: loudness and ducking tools in the app timeline, not in the kit | yes (app) | M |
| I17 | Reverb, limiter, compressor | Space and safe peaks | dsp/fx/space.blood:74; dsp/dynamics.blood:115 | partly: app audio effects | yes | L |
| I18 | Beats and levels to motion | Beat times, 32 bands, level curves as keyframes | audio_analysis_beats.blood:103; audio_analysis.blood:144; audio_analysis_levels.blood:55, :140 | partly: `beats(bpm)` needs the bpm; voice levels in speech.js; the app detects beats | yes | H |
| I19 | Pitch and partial tracking | Follows a note; resynthesis | src/audio/partial_tracker.blood:69, :321 | no | yes | L |
| I20 | Speech tools | Click repair, pauses, voice detection, pitch and time shift | pkg/audio/dsp/speech | partly: app silence removal and speed | app | L |
| I21 | Sound report | Peaks, loudness, silence, clicks at loop seams | src/audio/meter.blood:220; score/bounce.blood:11 | partly: app loudness; `check_scene` does not check sound | yes | M |

## How to do it

Conventions: metres, kilograms, seconds, double precision, fixed step, seeded `random` from kit/common.js, bodies and pairs always
visited in index order. Results are then identical on a given browser. `Math.sin/exp/pow` may differ in the last bit between
engines, so bake once per render and never re-bake per frame. Numbers marked (est.) are mine, not from Bloodshot.

**A1 Take.** `bake({seconds, fps:120, preroll, substeps, step, write})` runs the sim and stores Float32 rows. `at(t)` clamps t, mixes two rows
(lerp positions, slerp quaternions after flipping sign when the dot is negative). Loop: over the last b seconds mix row(t) with row(t-T)
by a smooth step. Near an impact, linear mixing rounds the corner: store 240 Hz for small props.
**A3 Time map.** A list of (output time, source time) with monotone Hermite between; reverse = falling source. Motion blur must open the
shutter in source time: shutter x local slope, so slow motion has less blur. Sound events move through the inverse map; reversed hits are dropped.
**A4 Events.** `{t, at:[x,y,z], normal, speed, energy, radius, kind, id, seed}`. Energy = half x effective mass x closing speed squared.
Merge the same pair within 16 ms, keeping the strongest. Everything downstream (sound, dust, sparks, camera shake, light) reads this list.
**A7 Colliders.** Each gives distance and normal at a point; box = length(max(q,0))+min(max q,0) with q=|p|-half. Moving ones: pose at fraction
(sub+1)/n of the frame, and surface speed taken from the pose difference.

### B1-B8 Rigid bodies and a long domino line
1. **Settings (source):** gravity 9.81, 480 substeps/s, 12 velocity and 4 position passes, position gain 0.25, slop 2 mm, bounce only above
   1 m/s, warm start 0.85, linear damping 0.02, angular 0.05, max turn 45 rad/s.
2. **Order in a substep:** apply gravity; find pairs (sort by x, sweep); contacts; reapply last impulses x0.85; velocity passes alternating
   forward and backward; position passes; move; turn; sleep. Position error goes into a separate shift (at most 5 cm a contact), never into
   velocity: otherwise pieces jump.
3. **Normal impulse:** change = -(vn - target) x effective mass, total kept >= 0. Target = -bounce x approach speed when above threshold.
   Effective mass = 1/(1/ma + 1/mb + turning terms (r x n)·I^-1(r x n)). Box inertia = m/12 x (sum of squares of the two other sides).
4. **Friction:** two tangents, then shorten the pair's vector to mu x normal total; static mu while slip < 0.05 m/s. Mix mu = sqrt(a·b),
   bounce = the larger.
5. **Box-box:** 15 axes (3+3 faces, 9 edge crosses). Prefer a face unless an edge is clearly shallower (edge depth + 1 mm < 95 % of face).
   Clip the opposite face by the side planes, keep touching points (within 0.5 mm), reduce to 4: deepest, farthest, largest triangle, opposite.
   Give every point an id (faces + corner) so last step's impulse is found. Keep last step's axis unless a new one wins by 1e-4: no flicker.
6. **Sleep:** 0.35 s with v² < 0.0025 and w² < 0.0064; wake a neighbour only when the mover has v² > 0.0064 or w² > 0.0144.
7. **Domino recipe (est., test it; Bloodshot has no domino example):** pieces 48 x 24 x 7.5 mm, or the same shape 20 times larger with
   gravity also x20, which gives identical motion and kinder numbers. Spacing 0.35-0.6 of the height, measured face to face. Slop about
   thickness/50 (0.15 mm at real size; the 2 mm default is far too big), bounce threshold lowered in the same proportion, contact margin likewise.
   Friction table 0.5-0.6, piece to piece 0.2-0.3 (high values make the line stall), bounce 0-0.1. All start asleep; an impulse high on the first
   piece or an initial tilt just past its balance angle atan(thickness/height) = 8.9 degrees starts it.
8. **Long lines stay cheap:** only the moving front is awake (about 6-12 pieces); behind it pieces rest and sleep. Sort once, test each awake piece
   only with neighbours in the sorted list. Cost is then per wave, not per line, so thousands are feasible in JS (est.).
9. **Must look right:** pieces lean on the next one and stay in a slanted row, not flat; the front reaches a steady speed after 5-10 pieces;
   in curves set each piece perpendicular to the path and reduce spacing. Checks at bake: no piece moves before the front arrives; front speed
   varies < 10 % on a straight; deepest overlap < 5 % of thickness; every piece ends asleep; otherwise the scene fails with the piece's number.
10. **Fallback if one piece must obey the script:** guide angle by theta'' = (3/2)(g/L)·sin(theta - balance), capped at the angle where it touches the next.
    It is good for thousands of far pieces in a picture mosaic, while the near ones use the solver.
11. **Drawing:** instanced rounded boxes in three.js (as `heap` in kit/cubes.js). In the ray-marcher hundreds of boxes are too slow
    unless a cell grid gives each pixel only its 1-3 nearby pieces.
12. **Sound:** first contact of each pair -> I1/I2.

**B4 Piles.** Extra passes = layers² x min(1, dt·sqrt(g/(0.001·h))), at most 96, from 4 layers up. Sheets more than 50 times wider than thick: 20 or more.
**B9 Joints.** Ball: hold two points together (3x3 effective mass). Hinge: ball + two angular rows, limit as one-sided row. Break when impulse in a step > limit.
**B10 Glue.** Bond strength = shared area x (tension 1200, shear 720, torque 400 N·s per m²; compression x4). Treat the glued group as one body.
On a hit, share the impulse to nearby bonds falling with distance, remove those over the limit, find connected groups with union-find, and give each its
own mass, centre, and velocity v + w x r. It is cheaper and steadier than simulating every shard from the start.
**B11 Fast pieces.** If a step moves a body > 0.25 m (or > 40 % of its smallest radius), split that step, up to 4 times.
**B12 Hull/letters.** Hull by adding farthest points; face test = hull normals + edge crosses. For letters, several boxes per letter in one body give a truer shape than a hull.
**B15 Dents.** Lattice 10x6x16 around the model. Per hit: nodes within 0.65 m get a smooth falloff; push = (impulse - yield 400) / stiffness, hardening 1 + 1.4·strain,
limit 0.65 m, and 0.45 of the crush goes sideways as buckling (max 0.20 m). Vertices move by trilinear mix; recompute normals. Scale the metres to the prop.
**B16 Marks.** Paint contacts into a ground texture: depth, darkness, direction; at time t draw only marks with event time <= t (store the time in a channel).

### C Breaking
**C1 Solid.** Convex shape as a list of polygons. For each seed, cut it by the middle plane between it and every other seed
(nearest first, stop when the other seed is over twice the farthest corner). Close each cut with a cap. Volume and centre by summing tetrahedra.
Seeds: up to 80 % near the hit, share = 12/(12+2), distance = -0.65·radius·ln(u) with radius 0.25 m, others uniform; default 24 pieces.
Density 2400 concrete, 2500 glass, 700 oak. Keep neighbour, shared area and normal for B10.
A non-convex object: cut it into convex parts first, or use the distance formula "object and cell" in the ray-marcher.
Before the hit draw the whole object, so no seams show; the exchange happens on the hit frame.
**C2 Wood.** Measure distance with one axis x 0.125: long splinters. **C3 Rough faces.** Split the cap into 1-3 rings; push along the common normal by fbm (frequency 6 per metre),
fading to 0 at the rim; both sides use the same function of position.
**C5 Shells.** Do the cells in 2D (angle, height) on the lathe surface, then lift inner and outer skins and join the edges.
**C6 Flight.** Per shard: speed 6 m/s along the hit x falloff(distance/0.5 m) x random 0.75-1.25, + 0.45 of it radial, + 2.5 m/s outward, + spin up to 14 rad/s,
gravity 9.81, drag 0.15. Floor at 35 % of shard radius: bounce 0.35, friction 0.45, spin x0.55 a bounce, stop under 0.15 m/s. Step at 120 Hz and bake.
To rest convincingly, turn the shard to its largest flat face during the last bounce.
**C7 Cracked glass.** Polar coordinates around the hit: 18 rays with jittered angle, bent by noise; 7 rings with radius growing geometrically, each segment between rays missing with
probability 0.28 and set at its own radius. Tempered: also a cell pattern (48 cells) everywhere. Distance to the nearest line: core 0.0018, white halo 0.007 of the width. Every facet tilts its
normal by 0.14, which breaks the reflection: this sells it. Growth: show rays where radius < progress·R, rings a little later, over 2-4 frames.
**C8 Picture panel.** 2D cells of the panel, extruded; front UV from original position, edge and back a plain stock. Release time = distance/crack speed + small random.
**C9 Many small pieces.** Each piece = sphere core against others + up to 26 outermost points against floor and walls. Values in source units: bounce 0.43, friction 0.245, 8 passes, sleep after 18 quiet steps.
Ignore overlap between neighbours during the first 34 ms, else the object explodes.

### D Cloth
**D1 Method (XPBD).** 60 steps/s x 12 substeps x 1 pass; 20 for 64x64; 24 with 2 passes for a hero cloth. Per substep: air forces; v += g·h; p = x + v·h; pins; solve bending, then distances
(forward and backward, over-relax 1.5, twice, then once plain); v = (p - x)/h; then collisions. Distance rule: C = |a-b| - rest; correction = -(C + s·L)/(wa+wb+s), s = compliance/h², L the running
total. One-way sweeps make fine cloth shiver; the two-way sweep matters. Collision push-out must not enter velocity.
**D1 Mesh.** Links along threads, both diagonals, and bending between second neighbours (or the angle between triangles). Alternate the diagonal of the quads. Long tethers from each point to its nearest pin, 1 % slack,
stop stretching cheaply. Damp only the deformation velocity: subtract the cloth's average move and turn, reduce the rest about 6 % a frame.
Start clear of the objects, 1-2 s pre-roll so the first frame already hangs.
**D2 Presets (kg/m², stretch m/N, shear, bend compliance, friction):** chiffon .04, 2.5e-5, .10, 1.25e6, .22 | silk .07, 1.5e-5, .04, 2.5e5, .22 | velvet .35, 1e-5, .025, 2.85e4, .58 |
wool .28, 3e-5, .016, 1.5e4, .55 | linen .18, 8e-6, .02, 3.5e4, .42 | denim .40, 3e-6, .008, 7e3, .55 | canvas .42, 2e-6, .006, 3.5e3, .52 | leather .85, 1e-6, .002, 50, .62 | rubber 1.1, 4e-3, 6e-3, 40, .78.
Bend is per hinge angle, multiplied by hinge area/(3·edge²). Thickness 2-6 mm, always less than the grid spacing. Grid spacing about 1.25 x cube root(B/(rho·g)): 1.6 cm chiffon, 5 cm canvas.
**D3 Pins.** Weight 0, position mixed by (sub+1)/n between frames, velocity = real displacement/dt.
**D4 Wind.** Per triangle, relative velocity u: drag = 0.5·1.225·Cd·area·(cos+0.05)·|u|, applied implicitly as v/(1+k·h) so strong wind never explodes; lift along n - d·cos, with Cl about 0.35, only turning the
velocity. Gust = 2-3 sines of position (1.5 per metre) and time (1.5 Hz); always add spatial variation or a flag moves like a board.
**D5 Contact.** Keep points at half a thickness outside each collider; remove tangential move up to mu x push. Self: hash grid with cell = thickness, push pairs apart that are not neighbours at rest, friction 0.25.
**D6 Tear.** Link longer than (1 + tear strain 0.12) → split the vertex along the most loaded edge; at most 32 a step. Pre-weaken a line to choose where it opens.
**D8 Wrinkles.** Compression e along a thread: ripple of wavelength L and height a, where (pi·a/L)² = e; add as normal map perpendicular to the compression.
**D9 Drape.** Run D1 with heavy damping until fastest point < 1 mm/s; keep the last pose.
**D10 Rope.** Same distance rule along points, plus weak second-neighbour links; draw as tube; hang weights at the end as heavier points.
**D11 Jelly.** Lattice of 4x4x4 to 6x6x6: links (compliance 5e-3) + volume of each tetrahedron (1e-6), density 1020, bounce .45, friction .35; the visible mesh is carried by the lattice. Rubber 2.5e-4; foam volume 1.5e-4.
**D12 Balloon.** Closed cloth + one constraint: volume = pressure x rest volume, gradient = sum of triangle crosses/6. Overpressure 1.05-1.3; seams as stiff links that vanish on burst.
**D14 Hair.** 100-300 guide ropes of 8-12 points following the head, each pulled to its rest shape; interpolate the rest.

### E Liquid
**E2 Stream.** Speed at fall h: v = sqrt(v0² + 2·g·h); radius = r0·sqrt(v0/v). Emission = area x speed. Until it breaks, draw a tapered tube along the parabola with travelling bulges; after a length, spheres on
ballistic paths. Drops stretch by k along the flight and 1/sqrt(k) across. Filling: level = poured volume/area, delayed by the fall time.
**E1/E2 Particle version.** Position-based fluid, 5-15k particles at bake: density by kernel, 3-4 passes, pull it to rest density, small tension term, viscosity mix 0.01 (water) to 0.3 (syrup).
With the grid version: cell 1 cm, 8 particles a cell, one cell of travel a step, velocities transferred with their local gradient (APIC), pressure by conjugate gradient. 64³ takes minutes in JS (est.): only for hero shots.
**E3 Skin.** (a) Raster: draw spheres into a depth buffer, smooth it edge-aware (radius about 3 particle sizes), get normals, then refraction with thickness-based colour exp(-absorption·depth).
(b) Ray-marcher: smooth union of spheres through a 3D texture baked per frame. (c) Mesh: average centres x0.9 toward neighbours, flatten the kernel along the surface (ratio limit 4, 12 neighbours or more),
marching cubes at level 0.5, two smooth/unsmooth passes (+0.5, -0.53).
**E4 Crown.** Thin wall ring: radius grows as sqrt(t), height a parabola up-down, wall leans out about 20-30 degrees, 12-20 rim lobes by angular noise; each lobe pinches one drop at its peak, which then flies ballistically.
Follow with a centre jet and rings (E5). (est. shape; the source solves it on a grid.)
**E5 Rings.** Grid 128-256, cell 2 cm, damping 0.35/s, absorbing 8-cell border. Simplest: wave equation h'' = c²·laplacian(h) - 0.35·h' with c·dt/dx <= 0.7.
Better: in Fourier space each wave turns with w² = (g·k + (tension/density)·k³)·tanh(k·depth), 0.0728/998: fine ripples run ahead of the long ones. A drop pushes a Gaussian dip with a raised ring of equal volume.
Bake heights as a stack of textures, or repeat the steps in a fixed order.
**E6 Ocean.** Spectrum: JONSWAP with peak factor 3.3 from wind (10 m/s) and fetch (100 km), direction spread; random complex amplitudes with a seed. Any t directly: h(k,t) = h0(k)·e^(iwt) + conj(h0(-k))·e^(-iwt),
then inverse FFT: perfect for draw(t). Tiles of 250, 47, 9.3, 1.7 m do not repeat visibly. Horizontal shift -i·(k/|k|)·h gives sharp crests; foam where the shift folds the surface (determinant below 0.5).
Loop: round w to multiples of 2·pi/T. Colour: Fresnel 0.02 + 0.98·(1-cos)^5, sky mirror, turquoise light in thin crests.
**E7.** Fade the small tiles with distance and move their slope into roughness; otherwise the horizon glitters.
**E8 Glass drops.** Drop slides when m·g·sin(tilt) > tension·width·(cos 0.52 - cos 1.05). Speed from extra force/(25·viscosity·radius). Volume grows by condensation; two that touch join (volumes add).
A sliding drop wipes a trail (0.75 radius wide, wet 0.9, dries 0.02/s), leaves a small drop every 12 mm, is drawn to old trails (0.25) and wanders by noise (0.08). Draw as height map: normals refract the blurred background,
trail = clear strip in the fog.
**E9 Wet map.** Two channels: water on top, water inside. Absorb 2/s, spread with D = 2e-4 m²/s (edge moves as sqrt(D·t)), dry 0.02/s faster at the rim. Wet = darker colour (x0.5-0.7) and lower roughness.
**E10.** Drip: bead grows at the edge until its weight beats tension, falls, then E5/E9. **E11 Foam.** Chance of birth from closing speed (5-20), crest speed (2-8), energy 0.5·v² (0.5-12.5); fewer than 6 neighbours = spray (ballistic),
more than 20 = bubble (rises), between = foam (moves with the surface); lives 2-3 s.
**E12 Table (density, viscosity Pa·s, tension N/m, index, absorption per metre r,g,b):** water 998, .001, .0728, 1.333, (.35,.06,.02) | honey 1420, 6, .065, 1.49, (6,28,110) | whiskey 940, .0024, .028, 1.356, (4.5,19,68) |
oil 915, .081, .032, 1.468, (3.5,9,58) | milk 1030, .002, .050, 1.348, scattering (260,320,420) | mercury 13534, .0015, .486, metal, contact angle 2.44.

### F Fire, smoke, dust
Bloodshot's best fire and smoke run a 3D gas solver on Apple's GPU API (one plume and fewer features on Windows). We need closed forms.
**F3 Puff.** Launch radius r0, speed v0, widening a = 0.25: distance s(t) = ((r0⁴ + 4·a·v0·r0³·t)^¼ - r0)/a; radius r = r0 + a·s + 0.05·sqrt(t). Position = start + dir·s + wind·t - settle(0.12)·t + curl noise x0.1.
Density = (r0/r)^1.2·exp(-t/6 s). Roll angle = ln(1 + a·s/r0)/a about the horizontal axis across the flight, so the outer edge turns back. Birth: 0.25 → 1 of the radius with a smooth step.
On floor: keep the centre above floor + 0.28·r, spread outward, flatten up to 0.75 with width x 1/sqrt(1 - flat). A blast = 20-60 puffs in a ring; a plume = a puff every 0.05-0.1 s.
**F4 Billows.** In the puff's own turned coordinates: distance = |p| - r·(1 + 0.42·n), n = 5 octaves, the first two inverted cell noise (2 lobes a radius), each octave x2.07 finer and x0.52 weaker. Edge width 0.07·r young, softer
with age, thin edge erosion 0.35. The noise travels with the puff: never scroll noise through a still cloud.
**Lighting (F1-F4).** March 32-64 steps inside bounds; light passes exp(-density·distance). 4-6 steps toward the lamp; add 2-3 weaker octaves (each strength, extinction and directionality x0.5) for the bright soft core; two-lobe phase.
Dust colour .88/.78/.62, extinction 1.5-3.5 per metre; haze 0.3-1; fire soot colour .11. Offset the first step with blue noise that stays fixed per frame, and average it through the 24 exposures of kit/film.js.
**F1 Fire (est. recipe).** Teardrop density around an axis; sample noise at p - (0, rise·t, 0) with displacement growing with height; make heat = 1 - height/H - |x|/w(height) + noise. Colour by black body from heat: 1200 K red edge → 1900-2300 K bonfire body;
candle 1700-2000 K with very little turbulence (0-0.08) and a blue base; brightness proportional to heat^4. Bonfire pulses 1.5-4 Hz; frequency about 1.5/sqrt(diameter in m). Smoke (F3) starts at the flame tip. The lamp must flicker with
the same function: strength of the light = mean heat at t. That link matters more than the flame's detail.
**F5 Dust from hits.** Per event: 6-12 puffs, speed 4 m/s outward along the floor, amount proportional to energy, spread over 35 ms; more on broken area (2.5 per m²); trails from bodies above 1.2 m/s.
**F6 Fireball.** 1-2 frames white flash (2600-3600 K); 30 puffs with v0 high, heat falling with own age 0.2-0.6 s, then the same puffs turn to dark smoke; shock ring of dust on the floor; sparks (F7); sound I6 at distance/343 s later if realism is wanted.
**F7 Sparks/embers.** Drag k = 3: position = start + gas·t + (v0 - gas)·(1 - e^(-k·t))/k, minus gravity for sparks; embers add a spiral, radius x(1 - e^(-3t))², 6 rad/s. Draw as line from position(t - shutter/2) to position(t + shutter/2);
colour cools yellow → orange → dark red over life. Metal sparks: k small, bounce once, may split.
**F8/F9 Lightning.** Fast: halve the line repeatedly, sideways shift 0.128 of the length x(0.33-1.15), each level x0.6, 7 forks from interior points, thinner x0.48 each order. Better: grow on a lattice, choosing the next cell with probability field^2.7
(1.6 bushy, 5 single line). Time: leader 25 ms creeping down at 6 % light, flash in 2 ms, decay 60 ms, two restrikes at 75 ms with 55 % (main channel only). Light the scene and clouds with it. At 30 fps this is 1 dark-ish frame, 1 white, 2-3 fading.
**F11 Frost.** Branches at 60 degrees with shrinking side needles; store the arrival time of growth in a texture; show where arrival < t; also use as roughness.

### G Particles, sand, plants
**G1 Emitter.** Particle i of event e: seed = hash(e,i); birth, direction in a cone, speed, life from the seed; position with drag k: p = p0 + w·t + (v0 - w)(1 - e^(-kt))/k - g·(t/k - (1 - e^(-kt))/k²). Floor bounce: solve the landing time once at build,
then restart with reduced speed (2-3 bounces). Everything is a function of t, so no bake. Size and colour are curves of age. Trails: emit by distance, not by time.
**G2.** With births sorted, live ones are births in [t - longest life, t]: binary search. **G3.** Flake flutter: spin plus sideways slide x sin(turn angle); on the floor use C6.
**G4 Sand.** Height map: fixed + rolling layer. Where slope > 35 degrees start rolling, stop at 32; roll 0.45 m/s downhill, exchange 40/s. Pour adds to the rolling layer. Simple form: move part of the excess between neighbours until no slope exceeds
32 degrees. Falling stream = G1 grains; hourglass, drawings and logos in sand come free.
**G7/G9 Growth.** Scatter targets in a crown (or logo shape); every tip steps toward the mean direction of the targets nearest to it; remove reached targets. Thickness: r^2.3 = sum of children's. Leaves turn 137.5 degrees each. Reveal by birth order.
**G8 Tree wind.** Trunk 0.25 Hz bending with height², branches 1.4 Hz with random phase, leaves 8.5 Hz; steady lean proportional to speed²/64; slow gust multiplies all. Loop: round each frequency to whole cycles.

### H Characters
**H2 Picture puppet.** Mesh over the cut-out (about 20-40 cells across) with handles. For each vertex weights w = 1/distance² to the handles; weighted centres of rest and moved handles; best rotation between them (rigid moving least squares, 2D closed form); vertex = moved
centre + rotated offset. Precompute at rest. Distances should go through the figure, not through the air (graph), so an arm near the body does not drag it. Add layer order for limbs in front.
**H3.** Add Th and Ch, and a flag "voice is off-screen" that keeps the mouth shut.
**H4/H5.** Read BVH: skeleton + channels per frame; convert to quaternions; map joint names; scale root by leg length; replant feet with our `reach` where foot speed and height are both low. Sample like A1. Check the licence of each library used.
**H6 Jump.** Crouch 6-10 frames, take-off speed sqrt(2·g·h), centre of mass on a pure parabola, land with knees absorbing 4-8 frames. Check at every held pose that the centre of mass falls between the feet.
**H7.** One set of keys + style: speed, overshoot, delay between body parts, amplitude; heavy = longer anticipation and late arms.
**H9 Text for guides.** Verb and thought before pose; one heavy beat a phrase; never a dead hold; eyes lead head by 2-4 frames; blink close 2-3, shut 0-1, open 4-6 frames at 60 fps; M/B/P fully closed.

### I Sound
Run plain JS over Float32 stereo at 48 kHz in the kit, write a 16-bit WAV, and hand it to Flip as one ready track (scene returns `audio`), beside today's library `events`. No live AudioContext is needed. The hand-over needs a small change in McpScene.cpp.
**I1 Strike.** Eight resonators: y = 2r·cos(w)·y1 - r²·y2 + input, w = 2·pi·f·ratio/sr, r = exp(-1/(tau_k·sr)), tau_k = (length/6.91)/decay_k. Input: half-sine push of 0.6 ms + a little band noise; also add straight "air" noise (material Hz, share). Mode level = amp x sin(w) x
(0.45 + 0.85·brightness)^(0.45k); divide the sum by max(0.55·total, 1). Skip modes above 0.45·sr. Even modes slightly left, odd right.
| Material | Ratios | Levels | Decay factors | Air Hz, share |
|---|---|---|---|---|
| wood | 1 2.756 5.404 8.933 13.344 18.64 24.8 31.9 | 1 .58 .34 .22 .14 .10 .075 .055 | 1 1.9 3.2 5 7.2 9.8 13 16.5 | 9600 .24 |
| glass | 1 2.32 3.87 5.71 7.89 10.42 13.18 16.35 | 1 .72 .5 .36 .26 .19 .135 .095 | 1 1.3 1.75 2.3 3 3.9 5 6.4 | 11200 .30 |
| metal | 1 1.59 2.14 2.92 4.16 6.28 9.47 13.82 | .95 .8 .65 .52 .4 .3 .22 .16 | 1 1.25 1.55 1.95 2.5 3.2 4.1 5.3 | 10800 .34 |
| bell | .5 1 1.189 1.502 2 3.004 5.42 9.86 | .42 1 .68 .46 .72 .34 .22 .14 | .75 1 1.35 1.7 2.1 3.1 4.8 7.2 | 10400 .26 |
| felt | 1 1.86 3.12 4.78 6.95 9.8 13.4 17.8 | 1 .42 .2 .11 .06 .038 .025 .018 | 1 2.6 5 8.2 12 16.5 21 26 | 8600 .10 |

Ring times: wood .085 s, metal .24, glass .42, skin .145, bell 2.65. The wood ratios are those of a free bar, a good domino.
**I2 Contact to sound.** Loudness (dB) = 20·log10(speed/reference), limited to a 24 dB range; harder = brighter as well as louder (that is what makes it real). Pitch = base x (reference size/size), +-3 % by seed; pan from screen x times 0.6; distance lowers level and brightness.
Under 0.05 m/s nothing. Limit to about 12 strikes in 50 ms: keep the strongest, add the others as a quiet noise bed. Hollow table: add a felt strike at 120-180 Hz at -12 dB. Domino: wood or a wood/glass mix, 1.5-2.6 kHz, 30-60 ms (est.).
For long lines, let level breathe by groups and follow the camera or it becomes a machine gun.
**I3.** Times span·u^1.7; pitch 445 → 393 Hz +-18; 28-38 ms; last one 338 Hz, 58 ms. **I4.** Noise through a band-pass (Q 2.2) gliding with speed, plus another at 2.35 times the frequency at .42; 55 Hz flutter. Rolling: level follows speed and is silent in flight.
**I5.** Wood 110 ms on 440, 523.25, 587.33, 659.25, 783.99 Hz; up an octave every 5; ceiling 3520 Hz. For long lines map the whole cascade to 3 octaves instead of the piece number.
**I6 Impact.** Sub: 36 + 56·e^(-t/.028) Hz, level e^(-t/.06), driven tanh(1.6x), 135 ms; felt 165 Hz 68 ms .95; wood 280 Hz 48 ms .65; metal 2100 Hz 18 ms .38. Add a 1-2 s room tail for "cinema". Leave 60-120 ms of near silence before.
**I7 Riser.** Noise band 380 → 7200 Hz and sine 36 → 72 Hz, level = exponential with power 4.6, ends in 3.5 ms exactly on the cut. Compute backwards from the cut.
**I8 Whoosh.** Swept band noise, level sin(pi·u)^1.5 with the peak at the moment of highest speed; frequency follows the object's speed curve; pan follows its screen x.
**I9.** Tap = short wood + 1 ms click; key = two taps 60-90 ms apart; stamp = felt + low sine; pop = sine 300 → 900 Hz in 40 ms.
**I10.** Low-passed noise at -50 to -60 dBFS across the scene, so silence is never digital; 4-6 early echoes of 7-35 ms at -14 to -24 dB bind the synthetic hits to one room.
**I13.** Small step sequencer reusing I1, a sine bass and noise drums; its beat list is given to `beats`, so picture and music share a clock.
**I16.** Voice at -18 dBFS while active; lower the music 8-12 dB starting 100-200 ms before the voice; total -16.5 LUFS in the source (use Flip's own target for networks), peak -1.6 dBTP.
**I18 Beats.** FFT 2048, hop 512; 32 log bands; onset = sum of rises of log energy; tempo = autocorrelation peak (60-180) ; beats by dynamic programming that favours equal spacing. Levels: rise 10 ms, fall 120-200 ms; normalise to the 95th percentile. `speech.js` already receives levels, so pass
`{beats, low, mid, high}` the same way.
**I21 Check.** Fail when: peak > -1 dBTP, a hit lies > 1 frame from its event, a sample jump > 0.5 between neighbours (click), or a loop seam jumps.

## Suggested order
1. A1 + A4 + B1-B7 + I1-I2 + I5: the whole domino film. 2. C1/C6/C7/C8 + B10 + F3/F5 + I6. 3. D1-D4. 4. G1 + F7 + F1/F4. 5. E5, E8, E2/E3, E6. 6. H2, I7/I8/I18.

## Not opened, or opened only in part
- Never opened: all `*_tests.blood` and fuzz files; `src/mac` and every Metal shader and `src/gpu`, where the real fire/smoke solver runs; `src/stage/performer.blood`, `puppet.blood`, `particles_draw.blood`; `src/sim/film_window.blood`, `terrain_light.blood` beyond their headers; the CLI (`performance mocap`).
- `src/sim`: only headers, public functions and settings of avbd, hair, solid, contact, liquid, fluid, impact, mpm, waves, river, sand, organic, deform, drape3d, and the pyro solvers; the bodies were not read. Methods given for them rest on those headers, the reference documents and general knowledge.
- Read in the body: xpbd world step, start of the distance solve, and aero; puff_jet; part of tumble3d; ballistic shards; ember3d; discharge channel. Not read: xpbd bending, self-collision, tearing, fraying, wrinkles.
- `src/sim/rigid`: world, solver, box collision and stack were read; joints, vehicle, ccd, squeeze, glue_equilibrium, convex hull, GJK, capsule/sphere shapes, inertia, broadphase and triangle meshes only by header.
- `src/character`: rig signatures only; motion, mesh, solve and eval by header.
- `pkg/audio`: sfx modal, foley, cinema_sfx and parts of synth, velvet and grains were read; score, dsp and sample packages and verify only by signature; `src/audio` by signature.
- `src/core`: signatures only. `references/sim-limits.md`: part of its top table and its last lines were not seen.
