# Bloodshot vs scene-kit: picture (light, materials, camera, grade, geometry, noise, easing, time)

How to read it
- Paths in the "where" column are relative to `C:\bs\src` unless they start with `skills/`. A path without a line is a file whose content was read only through its reference page or its list of public functions.
- "Have": yes / partly (what is missing) / no. `film.js`, `common.js` and so on are in `scene-kit\kit`. "three" means the vendored three.js can do it, but no kit helper or guide offers it (or only object.md does).
- "Browser": yes / cheaper (which version) / no (why). All of it means WebGL2 fragment passes or plain JS; there are no compute shaders and no hardware ray tracing.
- "Value": for short films, ads and motion graphics.
- `*` after the value: the method is in "How to do it" below, under the same number.

## A. Camera and lens

| # | Feature | What it does | Where in C:\bs\src | Have | Browser | Value |
|---|---|---|---|---|---|---|
| A1 | Photographic camera | sensor mm + focal mm + f-stop give the field of view and the blur, instead of an abstract zoom and radius | scene/photography.blood:9, scene/scene3d.blood:58 | partly: film.js has zoom + `blur`, no mm or f-stop | yes | high* |
| A2 | Rack focus in 1/distance | focus moves evenly for the eye, not in metres | skills/bloodshot/references/camera.md | no (film.js interpolates distance) | yes | high* |
| A3 | Roll (dutch angle, bank) | camera rolls around its axis | scene/scene3d.blood:36 | no in film.js; yes in three | yes | medium* |
| A4 | Blade count and angle of the pupil | polygonal bokeh | scene/scene3d.blood:36 | no (disc only) | yes | medium* |
| A5 | Cat's-eye bokeh | bokeh clipped toward the edges | scene/scene3d.blood:36 | no | yes | low |
| A6 | Anamorphic squeeze | oval vertical bokeh | scene/scene3d.blood:36 | no | yes | medium* |
| A7 | Tilted focal plane (tilt-shift) | plane of focus tilted; miniature look | scene/scene3d.blood:36 | no | yes | medium* |
| A8 | Lens shift | keeps verticals parallel in architecture | scene/scene3d.blood (Trace3D.shift_x/y) | no | yes | medium* |
| A9 | Reframe / crop of a finished camera | same view, other format or cut-in, without moving the eye | scene/photography.blood:131 | no | yes | medium* |
| A10 | Pin a subject to a screen point | solves the zoom or the aim so a 3D point stays at (u,v) | scene/camera/viewfinder.blood:87,144 | no | yes | high* |
| A11 | World to screen projection, bounds of a group | labels on 3D, "does it fit" | scene/camera/viewfinder.blood:9,53,65 | partly: three `project`; none in film.js | yes | high* |
| A12 | Fit the camera to a box | measures and places the camera | host/measure (measure_fit) | no | yes | medium* |
| A13 | Crane shot with constant magnification rate | height, yaw, tilt; zoom progress is geometric and the detail stays pinned | scene/camera/crane3d.blood:8,66 | partly: motion.js 2D camera has log zoom; none in 3D | yes | high* |
| A14 | `crane_travel` | start and stop ramps with cosine velocity, constant speed between | scene/camera/crane3d.blood:21 | no | yes | high* |
| A15 | `crane_spring` | two dampers in series that finish exactly on time | scene/camera/crane3d.blood:39 | no | yes | medium* |
| A16 | Handheld | sum of sines with irrational ratios, operator lag and compensation | scene/camera/support.blood:76,89 | no | yes | high* |
| A17 | Camera impulse (hit, step, explosion) | calibrated damped wave; first peak is exactly what you asked | scene/camera/support.blood:36,49 | partly: `recoil` in motion.js, 2D | yes | high* |
| A18 | Tripod shake with acoustic delay | micro drift + random bursts that arrive at the speed of sound | scene/camera/support.blood:196,213 | no | yes | medium* |
| A19 | Layered camera offsets | truck, lift, dolly, pan, tilt, roll add up in camera space | scene/camera/support.blood | no | yes | high* |
| A20 | Adaptive shutter | 1, 2, 4, 8 or 16 exposures by measured displacement | core/shot_window.blood:7, host/capture/shutter.blood | partly: fixed n in motion.js and common.js | yes | high* |
| A21 | Shutter kernels | box, trapezoid, hann weights | core/time.blood:71,311 | no (box) | yes | medium* |
| A22 | Shutter clipped at cuts | no blending of two shots | core/shot_window.blood | yes: motion.js `motionBlur` | - | high |
| A23 | Directional blur between exposures | bridges the gaps when a step is over 1.5 px | stage/effects/directional_blur.blood:7,48 | no | yes | high* |
| A24 | Curved motion blur of rotating objects | 9 poses with slerp in one exposure | scene/scene3d.blood:541 | partly: real by averaging | yes | low |
| A25 | 2D camera rig | pan, push in, reset over the canvas | stage/camera/rig2d.blood:7 | yes: motion.js `camera` | - | high |
| A26 | Macro lens over a flat picture | the finished 2D frame becomes a tilted sheet, with perspective and real depth of field; text stays sharp at the focus point | stage/camera/lens.blood:21, stage/camera/lens_shot.blood:16 | partly: motion.js `stage` tilts, no defocus | yes | high* |
| A27 | Cover guarantee | zoom raised until all four corners are inside the picture | stage/camera/lens.blood:202 | no | yes | high* |
| A28 | Focus pull on the flat picture | the plane is laid back 8 degrees and the blur racks | stage/camera/lens_shot.blood:109 | no | yes | high* |
| A29 | HUD outside the lens | titles stay upright and sharp over a tilted, blurred picture | stage/camera/lens.blood:1 | partly: draw order, by hand | yes | medium* |
| A30 | Flat picture to room match | starts full-frame and becomes a screen inside a 3D room | camera.md:46 | no | yes | high* |
| A31 | Cards as photographed displays | layered glowing cards with an own bokeh, axial colour and reflection | stage/layer/lens_cards.blood:9 | partly: noir/motion cards without bokeh | cheaper: A26 per card | medium |
| A32 | Parallax planes | 0.35 / 1 / 1.35 depths for background, hero, foreground | core/rhythm.blood:111 | yes: story.js multiplane | - | high |
| A33 | Camera checks | speed, jerk, inside a solid | camera.md, host/qa | yes: film.js `proof` | - | high |
| A34 | Survey of a real place for camera match | measured points give the camera | scene/camera/survey.blood:10 | no | yes | low |
| A35 | AE-style 3D layers, camera and corner pin | homography, back-to-front sorting | core/space, stage/effects/project.blood:43,50 | partly: `stage` in motion.js; no corner pin of an image | yes | medium* |

## B. Light

| # | Feature | What it does | Where in C:\bs\src | Have | Browser | Value |
|---|---|---|---|---|---|---|
| B1 | Any number of lights with importance choice | light tree from 16 lights on | gpu/light_tree.h, gpu/light_tree_sample.h | no: film.js has exactly lamp, glow, moon | cheaper: 8-12 lights, pick one by estimated contribution | high* |
| B2 | Rectangular area light (softbox) | soft shadows and a rectangular reflection | scene/scene3d_lights.blood:6,64,89 | no (three RectAreaLight has no shadows) | yes | high* |
| B3 | Bounce card | white card that fills a side | scene/scene3d_lights.blood:14 | partly: any white solid works, one bounce | yes | medium |
| B4 | Diffuser with cos2 edge | softbox bright in the centre, soft edge in reflections | scene/scene3d_lights.blood:170 | no | yes | high* |
| B5 | Silk / scrim | translucent cloth lit from behind | scene/scene3d_lights.blood:23,310,322 | no | cheaper: B4 as a self-lit panel | medium |
| B6 | Studio light, one or two sided | card that only lights to the front | scene/scene3d_lights.blood:156,163 | no | yes | medium* |
| B7 | Spot with inner and outer cone | theatre and car light | scene/scene3d_lights.blood:181,231 | partly: three only | yes | high* |
| B8 | Barn doors | straight cut of the beam | scene/scene3d_lights.blood:181 | no | yes | medium* |
| B9 | Gobo / projection | window, blinds, leaves or a picture projected by the lamp | scene/scene3d_lights.blood:181,252 | no | yes (procedural or texture) | high* |
| B10 | Light set by the result at the target | irradiance at the aim point | scene/scene3d_lights.blood:205 | no | yes | medium* |
| B11 | Point light with radius and softening | no burn-out next to the lamp | scene/scene3d_lights.blood:225 | partly: lamp sphere of fixed radius .05 | yes | medium* |
| B12 | IES profiles | measured shape of real lamps | scene/ies.blood:19 | no | yes (1D texture by angle) | low |
| B13 | Sun with angular size | soft distant shadow by disc size | scene/scene3d_lights.blood:299 | yes: `moon`, disc fixed .03 | - | high |
| B14 | Colour temperature in kelvin | warm/cool lamps by number, 1800-12000 | scene/photography.blood:38 | no | yes | high* |
| B15 | Place a light from its reflection | say where the highlight must be; it computes the panel | scene/scene3d_lights.blood:367, geometry/mesh/transform3d.blood:57 | no | yes | high* |
| B16 | Product highlight panel | long strip that draws the edge of a bottle or phone | scene/scene3d_lights.blood:367 | no | yes (B2 + B15) | high* |
| B17 | Light without glare / ignoring objects | specular off, shadow groups, invisible to camera | scene/scene3d_lights.blood:115,129 | no | yes (flags per light) | medium* |
| B18 | Light groups as separate layers | relight after rendering | scene/scene3d_lights.blood:143 | no | yes: one target per light, mix in the grade | medium* |
| B19 | HDR environment light | a photo or generated panorama lights the set, with sampling by brightness | scene/environment3d.blood:9 | no in film.js; three HDRLoader + RoomEnvironment in object.md | yes | high* |
| B20 | HDR sun split | extracts the sun from the panorama as a real light | scene/daylight.blood:8 | no | yes | medium* |
| B21 | Physical sky | Rayleigh, Mie and ozone; golden hour, noon, blue hour, overcast presets | shading/texture/sky_hdr.blood:32 | partly: story.js painted sky, film.js flat `sky` hook | yes: 512x256 float texture on start | high* |
| B22 | Clouds in the sky map | cumulus cover and high cirrus | shading/texture/sky_hdr_clouds.blood, sky_hdr.blood:35 | partly: map.js/story.js clouds | yes | medium* |
| B23 | Light shafts from every light | single scattering with phase function, shadows in the air | scene/scene3d.blood:109, mac/shaders/pathtrace_air.metal.inc | partly: film.js only the lamp, isotropic, homogeneous | yes | high* |
| B24 | Dual-lobe phase | glow toward the light and a little back | scene/scene3d.blood:109 | no | yes | medium* |
| B25 | Bounded smoke box with soft edges | haze only inside the room | scene/scene3d.blood:67 | partly: `air()` hook by hand | yes | medium* |
| B26 | Distance + height fog | exact formula, no noise, layers over valleys | scene/scene3d.blood:77, mac/shaders/pathtrace_air_medium.metal.inc:324 | partly: uniform exp fog | yes | high* |
| B27 | Fog banks that drift and loop | fBm variation with a two-phase loop | mac/shaders/pathtrace_air_medium.metal.inc:296 | no | yes | medium* |
| B28 | Fog that takes the sky and sun colour | sky blend, sun glow in fog | scene/scene3d.blood:77 | no | yes | medium* |
| B29 | Local mist and plume | small smoke or steam objects | scene/scene3d_lights.blood:259,291 | partly: `air()` | yes | medium |
| B30 | Burst | flash with fireball light | scene/scene3d_lights.blood:285 | no | cheaper: A light with envelope + emissive ball | low |
| B31 | Contact shadows helper | dark at the contact of flat cards | scene/scene3d_lights.blood:274 | yes: path tracing gives it; motion.js shadows | - | medium |
| B32 | Many bounces | up to 8, with roulette | scene/scene3d.blood (Trace3D.bounces) | partly: one bounce | cheaper: 3 bounces for glass and mirrors, 2 for the rest | high* |
| B33 | Irradiance probe grid | indirect light stored in a lattice, no noise | scene/scene3d.blood:139 | no | cheaper: B32 + denoise | low |
| B34 | Photon caustics | light focused by glass and water | mac/shaders/pathtrace_photon.metal.inc | no | cheaper: animated caustic gobo (B9) | medium* |
| B35 | Transparent shadows | coloured, soft shadow through glass | materials.md | no | yes | medium* |
| B36 | Star, corona, planet surface | sun with corona, eclipse, asteroid ground | scene/scene3d_surfaces.blood:104,143 | no | yes | low |
| B37 | Dust and smudges on glass | residue visible against the light | scene/scene3d_surfaces.blood:9,20 | no | yes | medium |
| B38 | Lightning light | flash of the storm lights the set | shading/stamps/shader_storm.blood:53 | no | yes: envelope on a light | medium* |

## C. Materials

| # | Feature | What it does | Where in C:\bs\src | Have | Browser | Value |
|---|---|---|---|---|---|---|
| C1 | Real metal | tinted reflection, base colour as F0 | shading/materials/material3d.blood:25 | no in film.js (Skin has colour, shine, rough); three yes | yes | high* |
| C2 | Visible-normal GGX sampling | less noise on polished surfaces | mac/shaders/pathtrace_ggx.metal.inc:22 | no: film.js only evaluates the lobe on lights | yes | high* |
| C3 | Mirror and glossy reflections of the set | objects reflected in other objects | mac/shaders/pathtrace_ggx.metal.inc | no in film.js | yes (needs C2 + B32) | high* |
| C4 | Energy compensation | rough metal does not go dark | mac/shaders/pathtrace_ggx.metal.inc:37 | no | cheaper: fitted curve | low |
| C5 | Clear coat with own roughness, ior, colour | lacquer, car paint, piano | materials.md | no in film.js; three yes (mannequin.js uses it) | yes | high* |
| C6 | Coat darkening | colour under varnish gets deeper | materials.md | no | yes | medium* |
| C7 | Anisotropy | brushed metal, vinyl, satin, hair-like glints | mac/shaders/pathtrace_ggx.metal.inc:16 | no in film.js; three yes | yes | high* |
| C8 | Clear glass, solid and thin | refraction, Fresnel, mirrored inside | mac/shaders/pathtrace_msl_transport_glass.metal.inc | no in film.js; three transmission (no true interior) | yes | high* |
| C9 | Coloured glass / liquid by thickness | Beer-Lambert | materials.md | no in film.js; three attenuation | yes | high* |
| C10 | Frosted glass | rough transmission | materials.md | no in film.js; three yes | yes | high* |
| C11 | Dispersion | rainbow at the edge of crystal | materials.md | no in film.js; three `dispersion` | yes: one band per path | medium* |
| C12 | Split glass | reflection and refraction both traced on the first hit; clean windows | scene/scene3d.blood (Trace3D.split_glass) | no | yes | medium* |
| C13 | Nested dielectrics | liquid touching glass, bubbles in water | materials.md | no | cheaper: two-level stack | medium |
| C14 | Thin film | soap bubble, oil, iridescent coat | mac/shaders/pathtrace_surface_lobes.metal.inc:88 | no in film.js; three iridescence | yes | medium* |
| C15 | Subsurface scattering | skin, wax, milk, leaves, marble | mac/shaders/pathtrace_subsurface.metal.inc | partly: `thin` (wrap + through light) is a good cheap version | cheaper: `thin` with colour by thickness; short random walk only in stills | medium* |
| C16 | Light through leaves and paper | diffuse transmission | materials.md | yes: `thin` | - | medium |
| C17 | Fuzz / sheen | velvet, felt, peach skin, dust | mac/shaders/pathtrace_fuzz.metal.inc | no in film.js; three sheen | yes | high* |
| C18 | Two-yarn cloth | crossing highlights of warp and weft | shading/materials/material_masks.blood:121 | no | yes | medium* |
| C19 | Sheer cloth | gaps between threads, see-through against light | shading/materials/material_masks.blood:135 | no | yes | medium |
| C20 | Procedural weaves in the shader | plain, twill, satin, kilim, knit; relief, tint, wear by thread and filter by distance | mac/shaders/pathtrace_procedural.metal.inc:~75 | partly: cloth bump in blocks.js | yes | high* |
| C21 | Paper, enamel, pigment, glaze, bark, tarnish, agate finishes | procedural colour + bump + roughness | shading/materials/material3d.blood:15, mac/shaders/pathtrace_procedural.metal.inc | partly: `grain` only | yes | high* |
| C22 | Distance filter of detail | texture fades when a pixel is larger than the detail; no shimmer | mac/shaders/pathtrace_procedural.metal.inc | no | yes | high* |
| C23 | Specular anti-aliasing | lost bump becomes roughness | materials.md | no | yes | medium* |
| C24 | Weathering in layers | mottling, base grime, rain streaks, dust or snow on top, dirty crevices | shading/materials/weathering.blood:19 | no | yes | high* |
| C25 | Edge wear | worn edges, dark cavities | shading/materials/weathering.blood:84,154 | no | yes: in distance fields it is one curvature sample | high* |
| C26 | Wet ground and puddles | dark film, puddle by noise, ripples, water reflection | mac/shaders/pathtrace_procedural.metal.inc:408 | partly: cutaway.js pool; film.js water by hand | yes | high* |
| C27 | Cracks | branching fissures in stone or ground | mac/shaders/pathtrace_procedural.metal.inc:460, geometry/sdf/sdf3d_ops.blood:169 | no | yes | medium* |
| C28 | Image maps on 3D: colour, normal, roughness, height | photo textures | scene/scene3d.blood:12, mac/shaders/pathtrace_texture_maps.metal.inc | no in film.js; three yes | yes: texture array | high* |
| C29 | Triplanar projection | texture without unwrapping | shading/materials/material_masks.blood:76 | no | yes; the natural way for distance fields | high* |
| C30 | Text or drawing baked on an object | logo, label, screen on a 3D object | materials.md | no in film.js; three CanvasTexture | yes | high* |
| C31 | Masks per parameter | 23 masks | shading/materials/material_masks.blood:85 | no | cheaper: written by hand in `skin()` | low |
| C32 | 20 calibrated recipes | brass, steel, enamel, piano lacquer, linen, tweed, velvet, leather, oak, walnut, plaster, terrazzo, marble, glass, snow, rubber | shading/materials/adapter.blood:43 | no | yes, as our own table | high* |
| C33 | Swatch sheet | renders all materials in one picture to choose | shading/materials/swatch3d.blood:8, pbr_swatch3d.blood:44 | no | yes | medium |
| C34 | Albedo limits | warns if a colour is too black or white to be real | rendering.md | no | yes | medium* |
| C35 | Volumes: smoke, cloud, milk | heterogeneous medium, multiple scattering | shading/materials/tex3d.blood:41, medium.blood:18 | partly: `air()` emission/absorption | cheaper: G9 cloud with cached light | medium |
| C36 | Hair colour by pigment | melanin and dyes | shading/materials/hair_pigment.blood:6 | no | cheaper: strands as in puppet; colour table | low |
| C37 | Leaf maps | veins, edge, translucency | shading/materials/foliage_maps.blood:10 | no | yes | low |
| C38 | Vertex paint | colour, roughness, metal per vertex | shading/materials/paint3d.blood:8 | partly: three vertex colours | yes | low |
| C39 | Rough diffuse | clay, plaster, moon: flat edge | materials.md | no | yes | low |

## D. Textures made by code (2D)

| # | Feature | What it does | Where in C:\bs\src | Have | Browser | Value |
|---|---|---|---|---|---|---|
| D1 | Fields as images with operators | add, mix, threshold, remap | shading/texture/tex2d.blood:399 | partly: canvas compositing | yes (Float32Array or a pass) | medium |
| D2 | Tileable fBm | seamless | shading/texture/tex2d_gen.blood:158 | partly: `ridge` 256 tile, crumple paperMap | yes | high* |
| D3 | Curl warp | marbling, ink, smoke strands | shading/texture/tex2d_gen.blood:203 | no | yes | high* |
| D4 | Worley tile (F1, F2-F1) | cells, cracks, scales | shading/texture/tex2d_worley.blood:79 | no | yes | high* |
| D5 | Glitter flakes | sparkling paint, snow, sequins | shading/texture/tex2d_worley.blood:126 | no | yes | medium* |
| D6 | Mineral tiles | cast concrete, broken concrete, sand, basalt, limestone, plaster | shading/texture/tex2d_mineral.blood:18 | no | yes | medium* |
| D7 | Weave tiles | satin, plain, twill, basket, with slub, heather, occlusion | shading/texture/tex2d_weave.blood:48,398 | no | yes | medium* |
| D8 | Velvet nap | brushed directions and crushed patches | shading/texture/tex2d_velvet.blood:223 | no | yes | low |
| D9 | Hem and stitching | seams and thread | shading/texture/tex2d_gen.blood:264,300 | no | yes | low |
| D10 | Height to normal / slope | relief from any picture | shading/texture/tex2d_filter.blood:508,533 | partly: crumple.js, paper.js by hand | yes | high* |
| D11 | Blur, resize, unsharp, line kernel | basic filters | shading/texture/tex2d_filter.blood:133,308,331,471 | partly: canvas `filter: blur` | yes | medium |
| D12 | Bilateral | smooth without losing edges | shading/texture/tex2d_bilateral.blood:38 | no | yes | medium |
| D13 | Pyramid inpainting | fills the hole left by a cut-out figure | shading/texture/tex2d_inpaint.blood:118 | no | yes | high* |
| D14 | Drawing lines, arcs, discs in floats | light tubes in HDR | shading/texture/tex2d_color.blood:336,376,442 | partly: canvas in 8 bits | yes | low |
| D15 | RGBE writing | HDR on disk | shading/texture/tex2d_color.blood:154 | no | yes | low |

## E. Grade and film look

| # | Feature | What it does | Where in C:\bs\src | Have | Browser | Value |
|---|---|---|---|---|---|---|
| E1 | AgX | strong lights go to white softly without turning yellow or neon | shading/grade/cinema_math.blood:204, mac/shaders/hdr_film.metal.inc:5 | no in film.js (ACES); three has AgX, unused | yes | high* |
| E2 | Exact Blender AgX | same as E1, better match, hue kept 60% | shading/grade/cinema_math.blood:264 | no | yes | low |
| E3 | Exposure in stops, contrast around grey 18% | understandable controls | shading/grade/cinema.blood:72 | no (gain by hand) | yes | high* |
| E4 | Film stock presets | 5219 500T, 5247 1980s, 2383 warm, 2383 cool, Super 16, clean digital | shading/grade/cinema_stocks.blood:16-187 | no: one look | yes | high* |
| E5 | Bloom with knee by brightest channel | saturated red glows as white does | mac/shaders/cinema.metal.inc, bloom.metal.inc | partly: film.js mixes 15% of everything, no threshold; common.js threshold in 8 bits | yes | high* |
| E6 | Firefly guard in bloom | one hot pixel does not make a halo | mac/shaders/cinema.metal.inc (extract) | no | yes | medium* |
| E7 | Halation | red-orange ring around lamps on film | mac/shaders/cinema.metal.inc | no (noir `halo` is a painted glow) | yes | high* |
| E8 | Halation in three depths | 1.5, 9, 26 px | shading/grade/cinema.blood (layered_halation) | no | yes | medium* |
| E9 | Anamorphic streak | long horizontal line of light | shading/grade/cinema.blood (anamorphic_stretch, diffraction) | no | yes | high* |
| E10 | Star spikes by blade count | n or 2n rays, blade angle | mac/shaders/cinema_print.metal.inc (print_rays) | no | yes | medium* |
| E11 | Lens ghosts and veil | coloured reflections opposite the lamp, driven by the real position of the light | mac/shaders/hdr_film.metal.inc (coated_lens) | no | yes | medium* |
| E12 | Chromatic aberration with r2 | zero at the centre | mac/shaders/cinema.metal.inc | partly: noir `lens` linear split | yes | medium* |
| E13 | Eight-wavelength aberration | no triple image | mac/shaders/cinema_print.metal.inc (print_prism) | no | yes | low |
| E14 | Vignette cos4 | optical falloff | mac/shaders/cinema.metal.inc | yes: film.js, common.js (other curve) | - | medium |
| E15 | Dye grain, size in px, colour share, by density | clusters, no grain in white, less in black | mac/shaders/cinema.metal.inc (cn_grain_rgb) | partly: single-pixel or fixed tiles, equal in all tones | yes | high* |
| E16 | Grain that loops | frame modulo loop | shading/grade/cinema.blood:343 | no | yes | medium* |
| E17 | Dense colour | saturated colours get darker, as with dye | mac/shaders/hdr_film.metal.inc (cn_subtractive_dye) | no | yes | high* |
| E18 | Split toning and lifted blacks | warm highlights, teal or olive shadows | mac/shaders/hdr_film.metal.inc (cn_print_chemistry) | partly: noir gradient tint | yes | high* |
| E19 | 65 mm print look | deeper red, cool toe, ivory whites | mac/shaders/hdr_film.metal.inc (release_print) | no | yes | medium |
| E20 | Lens softness, more in corners | takes away the computer edge | mac/shaders/hdr_film.metal.inc (cn_mtf_soften) | no | yes | high* |
| E21 | Diffusion filter | small spread on the negative | mac/shaders/hdr_film.metal.inc (negative_spread) | no | yes | medium* |
| E22 | Barrel distortion with overscan | -0.004 to -0.012 | mac/shaders/cinema.metal.inc | no | yes | medium* |
| E23 | Gate weave and exposure flicker | film moves 0.2 px and breathes 0.4% | mac/shaders/cinema.metal.inc | no | yes | medium* |
| E24 | Sensor shoulder | soft saturation before the view curve | mac/shaders/hdr_film.metal.inc (sensor_exposure) | no | yes | low |
| E25 | Energy-conserving camera glare | takes from the sharp light what it scatters | mac/shaders/bloom_optics.metal.inc | partly: film.js bloom by `mix` conserves | yes | low |
| E26 | Ambient pool | a black background turns into a lit stage | mac/shaders/cinema.metal.inc, shading/grade/cinema_math.blood:490 | partly: motion.js/noir backgrounds by hand | yes | high* |
| E27 | Printed paper tooth | fixed ink wear and paper | mac/shaders/cinema.metal.inc (cn_tooth) | yes: dossier, crumple, paper | - | medium |
| E28 | Interpolate two looks | grade that changes with the story | shading/grade/cinema.blood:360 | no | yes | medium* |
| E29 | Triangular dither, tied between channels for greys | no bands in 8 bits | mac/shaders/cinema.metal.inc (end) | partly: film.js grain does it; canvas styles do not | yes | high* |
| E30 | Titles outside the lens and film | text does not get grain, blur or tone curve | mac/shaders/cinema.metal.inc | partly: canvas over film.js | yes | high* |
| E31 | Lift / gamma / gain, levels | classic wheels | core/color/correction.blood:31,55 | no | yes | medium* |
| E32 | Curves | master and per channel | core/color/curve.blood:18 | no | yes | medium* |
| E33 | .cube LUT | load a look | core/color/cube.blood:8 | no in the kit (Flip applies LUTs to the clip) | yes: 3D texture | medium* |
| E34 | White balance in kelvin and tint | | core/color/primaries.blood:178 | no | yes | medium |
| E35 | Perceptual colour ramps | mixes that do not go grey or change brightness | core/color/correction.blood:130,176 | partly: motion.js `blend` | yes: OKLab | high* |
| E36 | Secondary by hue | change only one colour | mac/shaders/fx_hsl_secondary.metal.inc | no | yes | medium* |
| E37 | Inverse of the grade | which scene colour gives the exact brand colour on screen | shading/grade/cinema_math.blood:560 | no | yes | high* |
| E38 | Render-pass reveal | a wave shows wireframe, clay, normals, albedo and the beauty picture returns | shading/grade/pass_reveal3d.blood:13 | partly: cutaway.js lines to solid | yes | high* |
| E39 | 16-bit and HDR output, layers | EXR, AOVs, negatives | grade.md, rendering.md | no: JPEG .96, 8 bits | cheaper: PNG or WebCodecs; float readback is slow | medium |
| E40 | Anti-banding encode | H.264 CRF 14 with aq-mode 3 | rendering.md | outside the kit (Flip exports) | no: belongs to Flip's encoder | medium |

## F. Rendering quality and speed

| # | Feature | What it does | Where in C:\bs\src | Have | Browser | Value |
|---|---|---|---|---|---|---|
| F1 | A-trous denoiser with guides | clean picture with a few samples | mac/shaders/pathtrace_resolve.metal.inc | no | yes: 4-5 passes, MRT for guides | high* |
| F2 | Colour split from light | denoises the light, never the texture | mac/shaders/pathtrace_resolve.metal.inc (atrous) | no | yes | high* |
| F3 | Variance guide | stops at real edges, blurs noise | mac/shaders/pathtrace_resolve.metal.inc (radiance_stop) | no | yes | high* |
| F4 | Temporal reuse with reprojection | uses the previous frames where the same point is seen | mac/shaders/pathtrace_svgf.metal.inc, scene/scene3d.blood:154 | no | cheaper: camera + moving-part matrices, 4-8 frames | high* |
| F5 | Merge of finished frames t-2..t+2 | offline second pass | mac/shaders/pathtrace_merge.metal.inc | no | yes: we are offline too | medium* |
| F6 | Adaptive samples | more where there is noise | mac/shaders/pathtrace_adapt_step.metal.inc, scene/scene3d.blood | no: fixed exposures | cheaper: by 128 px strip or tile | high* |
| F7 | Firefly limit relative to the pixel | soft knee on isolated outliers | mac/shaders/pathtrace_msl_transport_volume.metal.inc:139 | partly: fixed clamps 1.5 / 30 / 40 | yes | medium* |
| F8 | Path roughening after a rough bounce | removes the caustic sparks | mac/shaders/pathtrace_ggx.metal.inc:67 | no | yes | medium* |
| F9 | Low-discrepancy samples + blue-noise mask | finer noise with the same count | mac/shaders/pathtrace_sampling.metal.inc | partly: Kronecker + white hash per pixel | yes: 64x64 mask texture | high* |
| F10 | Reservoir reuse between neighbours | many lights | mac/shaders/pathtrace_restir.metal.inc | no | no: too heavy without compute; B1 is enough | low |
| F11 | Pacing by time budget | probe strip, then pieces of 250 ms | rendering.md | yes: 128 px strips (fixed) | cheaper: strip size from measured time | medium* |
| F12 | Detail supersampling | 2x trace only at edges | scene/scene3d.blood (edge_spp) | no | yes, with F6 | low |
| F13 | Comparison and measurement | SSIM, delta E, exposure, clipping, flicker | rendering.md, host/qa | no: check.js does not judge light | yes | high* |
| F14 | Re-render only a part | tile or object changed | rendering.md | no | yes: scissor | low |
| F15 | Render farm | several machines | rendering.md | no | no: outside the scope | low |

## G. Shader effects that go over a picture

| # | Feature | What it does | Where in C:\bs\src | Have | Browser | Value |
|---|---|---|---|---|---|---|
| G1 | Own fragment shader as a stamp | rectangle with a function, with order and alpha | shading/stamps/shader.blood:82,161 | no in 2D styles | yes: one shared WebGL2 canvas copied with drawImage | high* |
| G2 | Ink in water | drop, clouds, up to 6 pulses, loop | shading/stamps/ink_water.blood:49, mac/shaders/shader_ink_local.metal.inc | partly: ink.js (ink on paper) | yes | high* |
| G3 | Distortion wave | glass ring that crosses the picture: refraction, colour split, blur, glints | shading/stamps/shader_wave.blood:31 | no | yes | high* |
| G4 | Shockwave | ring, colour split, sparks | shading/stamps/shader_gfx.blood:59 | partly: motion.js `burst` | yes | medium* |
| G5 | Orb | liquid to metal ball, squash | shading/stamps/shader_gfx.blood:15 | no | yes | medium |
| G6 | Comet trail | tapered glowing wake | shading/stamps/shader_gfx.blood:34 | partly: embers, trace | yes | medium* |
| G7 | Optical beam | white core, coloured sheath, haze, impact flare | shading/stamps/shader.blood:173, mac/shaders/shader_stamps_local.metal.inc | no | yes | high* |
| G8 | Anamorphic flare | placed by hand, ghosts | shading/stamps/shader_gfx.blood:78 | no | yes | high* |
| G9 | Volumetric cumulus | cloud you can fly through, relightable | shading/stamps/shader_cumulus.blood:13 | partly: map.js/story.js flat clouds | cheaper: 96^3 texture written slice by slice, 96 steps, half size | medium* |
| G10 | Rain needles | three depths, slant, light on lightning | shading/stamps/shader_storm.blood:31 | partly: story.js weather | yes | medium |
| G11 | Lightning | forked bolt, white core, afterimage, back light | shading/stamps/shader_storm.blood:53 | no | yes | medium* |
| G12 | Codec glitch | macroblocks, datamosh, tearing, colour drift, switch-off | shading/stamps/shader_glitch.blood:27 | no | yes | high* |
| G13 | Glass, sculpted and brushed panels | light by thickness, bevel and refraction | shading/stamps/surface.blood:25, mac/shaders/fx_surface.metal.inc | partly: motion.js card | yes | high* |
| G14 | Superellipse corner | continuous curve like Apple's | mac/shaders/shader_stamps_local.metal.inc (sdSurface) | no | yes | high* |
| G15 | Caustic bar, hatch, drop | brand shapes of their site | shading/stamps/shader.blood | partly: ink, diagram | yes | low |
| G16 | Feedback field | each frame reads the previous one: trails, growth | shading/stamps/field.blood:30,50 | no | yes; must be recomputed from the cut to jump | medium* |
| G17 | Shared exposure of light | adds without ever passing white | mac/shaders/shader_stamps_local.metal.inc (ob_expose) | no | yes | high* |
| G18 | Artistic glow | threshold, tint, octaves; also outside the shape | stage/effects/glow.blood:8 | partly: common.js bloom | yes | medium |
| G19 | Light wrap | the light of the background enters the edge of the cut-out | mac/shaders/fx_light_wrap.metal.inc | no (noir has a rim of fixed colour) | yes | high* |
| G20 | Turbulent displace with ramp | heat, flag, water; stronger at one side | stage/effects/turbulent_displace.blood:55 | partly: paper `boil`, ink edges | yes | high* |
| G21 | Fractal noise as in After Effects | 17 kinds, evolution, exact loop | core/noise/fractal_noise.blood:14, stage/effects/fractal_noise.blood:8 | partly: one fbm | yes: 6 kinds are enough | high* |
| G22 | Gaussian, shadow, invert, mask, matte cleanup, keys | layer effects | stage/effects/*.blood | partly: canvas filters; keys belong to Flip | yes | medium |
| G23 | Layer frame | drawn border with reveal | stage/effects/frame.blood:7 | yes: motion.js outline | - | low |
| G24 | Printed finishes on a sheet | foil, varnish, light angle | stage/effects/surface_grid.blood:13 | partly: dossier, paper | yes | medium |

## H. Shapes and geometry

| # | Feature | What it does | Where in C:\bs\src | Have | Browser | Value |
|---|---|---|---|---|---|---|
| H1 | Distance primitives | sphere, box, capsule, torus, cylinder, plane | geometry/sdf/sdf3d.blood:23 | partly: egg, slab, limb, ring; no cylinder, cone, plane, prism | yes | high* |
| H2 | Smooth union, cut and intersection | quadratic and cubic | geometry/sdf/sdf3d_ops.blood:104 | partly: melt, carve (quadratic); no intersection or cubic | yes | medium* |
| H3 | Shell / onion / round | cups, hollow boxes | geometry/sdf/sdf3d_ops.blood:117 | no | yes | high* |
| H4 | Repetition | fences, windows, crowds at no cost | geometry/sdf/sdf3d_ops.blood:129 | no | yes | high* |
| H5 | Crack carving along a path | with depth, lean and jag | geometry/sdf/sdf3d_ops.blood:169 | no | yes | medium* |
| H6 | Cleavage flakes | crystals, salt, broken rock | geometry/sdf/sdf3d_ops.blood:280 | no | yes | medium* |
| H7 | Project a point on a surface | place things on terrain | geometry/sdf/sdf3d_ops.blood:310 | yes: film.js `ground()` | - | medium |
| H8 | Mesh from distance field | marching cubes, surface nets, sparse grid | geometry/sdf/sdf3d_mc.blood:23, sdf_grid.blood | no | yes in JS; bridges film.js to three | medium* |
| H9 | Mesh inside the ray-marcher | logo, text or GLB in film.js | geometry/svg/geometry.blood:359 | no | cheaper: bake to a 3D distance texture 64-128^3; for flat logos, a 2D distance field extruded | high* |
| H10 | Lathe, fluted, scalloped | bottles, columns, cups | geometry/mesh/mesh3d_primitives.blood:82,211 | three LatheGeometry; film.js no | yes | medium* |
| H11 | Extrude with holes and bevel | 3D letters and logos | geometry/mesh/mesh3d_extrude.blood:572 | yes: three Extrude/Text (object.md, cubes.js letters) | - | high |
| H12 | Bevel, weld, creased normals, solidify | hard surfaces that catch light | geometry/mesh/mesh3d_bevel.blood:128, mesh3d_hardsurface.blood:151 | partly: RoundedBox; toCreasedNormals in three | yes | medium |
| H13 | Studio sweep (cyclorama) | infinite background without a horizon | geometry/mesh/mesh3d_primitives.blood:26 | no | yes: one distance function | high* |
| H14 | Tube, strut, cable, sweep | wires and pipes | geometry/mesh/mesh3d_build.blood, sweep3d.blood:30 | partly: three TubeGeometry; film.js `limb` | yes | medium |
| H15 | Spline by arc length | even speed on a path, frames without twist | geometry/mesh/spline3d.blood:25 | partly: three CatmullRomCurve3; motion.js arc 2D | yes | medium* |
| H16 | Ribbon and curl | unrolling ribbon, medal, flag | geometry/mesh/ribbon3d.blood:192,352 | no | yes: three mesh | medium* |
| H17 | Loft, subdivision, creases | smooth bodies | geometry/mesh/mesh3d_ops.blood:210, quad_mesh.blood:12 | no | yes (JS) | low |
| H18 | Decimation | lighter meshes | geometry/mesh/decimate.blood:630 | no (three SimplifyModifier not checked) | yes | low |
| H19 | Displacement by height | relief | geometry/mesh/displace3d.blood:118 | partly: map.js | yes | medium |
| H20 | Drops stretched by speed | splashes and sprays | geometry/mesh/sphere_cloud3d.blood:120 | partly: cutaway/cubes pour | yes: `limb` along the velocity | medium* |
| H21 | Pin and imprint on a surface | sticker, footprint, stamp | geometry/mesh/surface_pin.blood:124,310 | partly: DecalGeometry | yes | medium |
| H22 | Mechanical parts | nuts, arcs, perforated plates | geometry/mesh/mesh3d_parts.blood:93 | no | yes | low |
| H23 | GLB, OBJ, STL, 3MF | import and export | geometry/io | partly: GLTFLoader import | yes | medium |
| H24 | SVG to mesh or outline | logos | geometry/svg/geometry.blood:111,316,359 | yes: SVGLoader, motion.js outline | - | high |
| H25 | Named parts, scatter, seats, explode | assemblies and exploded view | scene/assembly/rig.blood:10, rig_expose.blood:92 | partly: cutaway.js | yes | medium* |
| H26 | Hair, plants, fracture | (area of the simulation survey) | src/sim | see the other inventory | - | - |

## I. Noise, easing, rhythm, time

| # | Feature | What it does | Where in C:\bs\src | Have | Browser | Value |
|---|---|---|---|---|---|---|
| I1 | Gradient noise (Perlin, simplex) with derivative | no square blocks as value noise; free normals | core/noise/perlin.blood:327, noise_simplex.blood:234 | partly: value noise; three has SimplexNoise/ImprovedNoise, unused, no derivative | yes | high* |
| I2 | Cellular noise | F1, F2-F1 | core/noise/cellular.blood:135 | no | yes | high* |
| I3 | fBm, turbulence, ridged | with gain and lacunarity | core/noise/fractal.blood:9 | partly: fbm 2D in common.js | yes | high* |
| I4 | Domain warp | marble, clouds, smoke | core/noise/fractal.blood:194 | partly: by hand | yes | high* |
| I5 | Curl noise | swirls that never collapse to a point; dust, embers, hair | core/noise/fractal.blood:207 | no | yes | high* |
| I6 | Periodic noise | exact loop in space or time | core/noise/periodic.blood:57 | no | yes | high* |
| I7 | Wiggle as in After Effects | with exact velocity | core/noise/wiggle.blood:10 | no | yes | medium* |
| I8 | Wind and force fields that compose | gravity, wind, vortex, radial, curl | core/vec_field.blood:52,201 | no | yes | medium* |
| I9 | Colour field by ramp | temperature or height colours | core/vec_field.blood:71 | partly: motion.js `blend` | yes | medium |
| I10 | Named eases | snap, whip, glide, crisp, exit | core/ease.blood:46 | yes: motion.js (out, in, move are the same or near); no circ or controlled back | yes | medium* |
| I11 | Ease with its slope | blur and stretch by true speed | core/ease.blood:253 | partly: finite differences | yes | low |
| I12 | Spring family by duration and bounce | 11 named springs | core/dsl.blood:19 | partly: `spring`, `hang`, `pop`, no named set | yes | medium* |
| I13 | Anticipate and snap | winds back 15%, then shoots | core/rhythm.blood:84 | partly: motion.js recoil after, not before | yes | high* |
| I14 | Beat grid | bpm, phase, pulse, start on beat n | core/rhythm.blood:10 | yes: motion.js `beats` | - | high |
| I15 | AE keyframes, expressions, spatial paths, roving | full key model | core/anim/keyframes.blood, expressions.blood, spatial.blood:247 | partly: `keys`; no loop in/out, roving | yes | low |
| I16 | Sequenced timeline with labels | after, with, gaps | core/dsl.blood:270, core/track.blood:33 | yes: common.js `timeline` | - | high |
| I17 | Retime | slow motion, reverse, loop, clamp, composed, with the shutter right | core/time_map.blood:30 | no | yes: one function of t | high* |
| I18 | Recorded performance | bakes a simulation and lets you jump to any time | core/take.blood:130 | no | yes | medium* |
| I19 | Loose text that settles | letter spacing opens while moving | core/glide_clock.blood | partly: motion.js styles | yes | low |
| I20 | Shared element between scenes | a card becomes the next scene | core/reel.blood:11,270 | partly: motion.js `chain`, morph | yes | high |
| I21 | Flash and window envelopes | exponential flash, smooth window | core/time_envelopes.blood:6 | yes: ramp, smooth | - | medium |
| I22 | Quantised time | 12 or 8 pictures a second look | core/anim/expressions.blood | yes: crumple stepped | - | medium |

---

# How to do it (rows we lack, high and medium)

Notation: sat = clamp 0..1; ss(a,b,x) = smoothstep; lengths in px are for a 1080-high picture and scale with height. All light arithmetic is linear.

**A1.** `fov = 2 atan(sensor / 2f)`; pupil radius `= f / 2N` in scene units (f in the same unit as the set: if 1 unit = 1 m, 50 mm = 0.05). Defaults: sensor height 24 mm; lenses 24, 35, 50, 85 mm; N 1.4-8. Focus distance is measured on the axis: dot(focus - eye, forward), not the straight distance.
**A2.** Interpolate `1/d` with the ease, then invert. Circle of confusion is linear in 1/d, so the pull looks even.
**A3, A8, A9.** Roll: rotate right and up by the angle before making the ray. Shift: add a constant to the film coordinates (in picture widths/heights, -1..1) without turning the camera. Reframe: scale + offset of the film coordinates; the eye does not move, so perspective is the same.
**A4, A6.** Polygon: pick one of n triangles with the first random number, a uniform point in it (sqrt trick), rotate by blade angle. Anamorphic: divide the horizontal pupil coordinate by 1-2 (2 = oval 2:1).
**A7.** Focus plane in camera space: `z = focus + x tan(tilt_y) + y tan(tilt_x)`. Intersect the pinhole ray with that plane instead of z = focus; tilt up to 1.4 rad.
**A10-A12.** Project: x = dot(p-eye,right)/(z tan(fov/2) aspect). To pin at (u,v): keep the wanted direction, compute the film offset between the present projection and the target, and turn it into lens shift (no perspective change) or a new aim by one or two Newton steps. To fit a box: project 8 corners and take the largest |x|,|y| ratio; move back or widen by that plus an 8% margin.
**A13.** Height above the subject `h = ha (hb/ha)^u`; lateral travel fraction `= (h - ha)/(hb - ha)` instead of u. Detail stays in place and the push feels constant.
**A14.** Total D, ramp r <= D/2: in the first ramp position = 0.5 (x - r/pi sin(pi x / r)); in the middle x - r/2; mirror at the end; divide by D - r.
**A15.** s = normalised time; x = 3.672 (1-m^3) s / (m (1-s^3)) with m = moment of 50%; value = 1 - e^-x (1 + x + x^2/2 + x^3/6). Lands exactly at the end.
**A16.** One wave W(t,phase) = .53 sin(.271a) + .274 sin(.536a) + .118 sin(1.071a) + .054 sin(2.132a) + .024 sin(4.657a), a = 2 pi t, different phase per term. Truck = W(t); lift = W(.793t); dolly = W(.671t); pan = .49 W(1.181t) - .51 W(t - .112) (the operator corrects late); tilt = .56 W(1.373t) - .44 lift; roll = .73 W(.927t) + .27 lag. Start with 1-2 cm and 0.2-0.4 degrees.
**A17.** Wave = sin(w t) e^(-k t), k = ln2 / half-life; defaults 3.25 Hz, half-life .108 s. Divide by its first maximum (at atan(w/k)/w) so the peak is the requested value. Zero before the hit; several hits add.
**A18.** Drift .004-.005 degrees from smooth noise at about .6, 3 and 11 Hz with weights .8/.3/.12. Bursts: random events at 17 per second, delayed distance/343 s, shape 2.17 x (2-x) e^-x with x = t/(15-33 ms), size u^5 (many small, few large), .03/.055/.012 degrees pan/tilt/roll.
**A19.** One struct of six numbers; add all sources; apply once in the camera's own axes, evaluated at each exposure time.
**A20, A21, A23.** Before drawing, measure the largest displacement in px between shutter open and close (camera + animated boxes). Under .5 px: 1 exposure; then 2, 4, 8, 16 so each step is <= 1.5 px. If 16 is not enough, blur each exposure along its own velocity with length = step x 1.15 (max 160 px), so strobing disappears. Weights: trapezoid or hann, sum 1, shutter 180 degrees.
**A26, A28.** For each output pixel, cast a ray from a pinhole at focal length 1.9 (1.6 dramatic, 2.4 tele; unit = picture height) to the plane rotated by pitch, yaw, roll about the focus point. The hit gives the source uv and depth difference dz. Blur radius = bokeh_px x sat((|dz| - .065) x 2.8), bokeh 24-34 px. Gather 64 golden-angle taps on a disc in linear light, from mip levels. Focus pull: pitch -8 degrees, blur racks with the quintic ease.
**A27.** Un-project the four corners; if one falls outside 0..1, raise zoom (bisection or closed form) and add 0.2%.
**A29.** Draw captions on a second canvas and composite after the lens pass.
**A30.** Compute the camera that sees the screen quad exactly as the full frame (distance = quad height / (2 tan(fov/2))), then move from it with A13. The magnification must be interpolated in log.
**A35.** Homography 3x3 from 4 point pairs (8 linear equations) and an inverse-mapped fragment shader.

**B1, B2, B4, B6.** Lights as a uniform array: centre, half axes u and v, radiance, type. Per hit, weight_i = luminance x area x max(cos,0)/d2 (cheap), choose one by the running sum, divide by its probability. Point on the panel = c + a u + b v; contribution = L cosSurface cosPanel area / d2, minimum d2 clamped. Diffuser: multiply L by cos2(pi a/2) cos2(pi b/2), mean .25. Two-sided = |cosPanel|. For glossy surfaces also trace the reflected ray against the rectangles and mix with the power heuristic, else small highlights are noisy. Total power to radiance: L = flux/(pi area).
**B7-B10.** Spot: factor ss(cos outer, cos inner, cos angle), defaults 12 / 18 degrees half-angle. Doors: in the lamp's frame at 1 unit, multiply by an edge smoothstep on |x| and |y| with feather min(.012, .1 door). Gobo: take (x,y)/z over tan(outer) as uv of a picture or function (blinds = smoothstep of a sine, leaves = thresholded warped noise); the panel size gives the softness of the projection by itself. Radiance for a wanted irradiance E at distance d: E d2 / area.
**B11.** I / (softening2 + d2) and a sphere of adjustable radius.
**B14.** Planckian locus (Kim cubic fits for x(T), y(x)), centred so 6500 K gives white, XYZ to Rec.709, negatives to 0, divide by the maximum. Precompute in JS: 2700 tungsten, 3200 studio, 4300 dawn, 5600 day, 8000 shade.
**B15, B16.** At the point where the highlight is wanted: R = 2(N.V)N - V; put the panel at p + R x distance, facing p. Size on the surface grows with panel size/distance. Strip for bottles: 1 x 6 ratio, slightly out of the frame.
**B17, B18.** Two bits per light (no specular, ignore object group). Light groups: write each light to its own target (WebGL2 guarantees at least 4 colour attachments) and give the mix to the grade.
**B19, B20.** Equirect float texture; build a CDF of luminance x sin(theta) in JS (rows + columns) and store in textures; sample by it, divide by the density. If the brightest spot is over about 30% of the total, cut a disc around it, replace it with a directional light of the same energy and size.
**B21.** Single scattering with Earth 6360 km and air to 6460 km; Rayleigh (5.802, 13.558, 33.1)e-6 per m, scale 8 km; Mie 3.996e-6, scale 1.2 km, extinction x 1.11; ozone (.650, 1.881, .085)e-6 centred at 25 km with half-width 15 km. Transmittance LUT 128 x 64, then 16-24 steps per direction, phase Rayleigh 3/(16 pi)(1+mu2) and HG for Mie, plus a small constant multiple-scatter term. Presets (elevation, turbidity, dust, ozone, exposure): noon 68, 2.0, .85, 1.35, 1; golden 6.5, 3.4, 1.35, 1.2, 1.15; blue -4, 2.2, .7, 2.2, 2.5; overcast 40, 6.5, 2.2, .9, .95 with cloud cover .88.
**B22.** Intersect the direction with a plane at 1400-1800 m, fBm of 4 octaves, density = ss(1-cover, 1-cover+.3, n); light by one shifted sample toward the sun (self shadow). Cirrus: strongly stretched noise at higher altitude.
**B23-B25.** March 16-32 jittered points (or 4 per exposure) from eye to hit; for each light place the points by equal angle around the closest approach (what film.js already does for the lamp), cast a shadow ray, add sigma x phase x radiance x transmittance. Phase HG: (1-g2)/(4 pi (1+g2-2g mu)^1.5), g .6-.8 forward mixed 20-30% with g -.2. Clip the ray to the spot cone first. Box: density x product of smoothstep edges, feather 50%. Run at half size and upsample with a depth weight. Cap each step (firefly).
**B26, B28.** Optical depth for density d e^(-k(y-y0)): d x len x e^(-k(y_a-y0)) x (1-e^(-du))/du with du = k x (rise along the segment); for small du use 1 - du/2. Opacity = min(cap, 1-e^-tau). Colour = haze mixed with the sky at the horizon in the same direction, plus HG(g .5) x sun colour.
**B27.** Multiply density by fBm of three octaves (weights .56/.29/.15, frequencies 1/2.13/4.37), y stretched 2.8, base .02 per m, drift (.085,-.008,.032). Loop: two copies half a period apart, triangular weights normalised by their root of squares so contrast does not pulse.
**B32.** Loop of up to 3-4 segments: direct light at each hit, next direction by the material; diffuse stops at 2. In the browser unroll as a loop with early break, and keep the strip method against the 2 s GPU limit.
**B34.** Caustic look: two warped sine products raised to a power, or 1/|Jacobian| of a refracted grid; project it as a gobo of the light on the floor and move it slowly.
**B35.** Shadow ray through glass: multiply by (1-F)^2 x e^(-sigma thickness) and go on instead of stopping.
**B38.** Envelope of 2-4 random pulses in .35 s, each decaying in 40-80 ms, colour 8000-10000 K; same envelope for G11.

**C1-C3.** F = F0 + (1-F0)(1-v.h)^5; dielectric F0 = ((n-1)/(n+1))^2, .04 for 1.5; metal F0 = colour and no diffuse. Sample visible normals: stretch v by alpha, sample a disc, re-project, unstretch; weight becomes F x G1(l). Choose diffuse/specular with probability from F luminance. alpha = rough^2. Metal values: gold (1, .77, .34), copper (.95, .64, .54), aluminium (.91,.92,.92), brass sRGB 212,174,102.
**C5, C6.** Coat first: F(1.5) of a GGX with roughness .02-.2; the base gets (1-F). Under the coat multiply base by (1-k)/(1-k x base x coat2), k about .60 for 1.5: this makes lacquer deep.
**C7.** aspect = sqrt(1 - .92 |a|); alpha_x = alpha/aspect, alpha_y = alpha x aspect. Needs a tangent: in distance fields give the brushing axis in object space and remove its normal component. Brushed steel (205,208,212), rough .20, a -.65; satin rough .42, a .65.
**C8-C10, C12.** At a hit: F by exact Fresnel; choose reflect or refract; inside, march -distance; colour x e^(-sigma x path), with sigma = -ln(colour)/reference depth. Rough glass: refract about a sampled normal. Thin window: no bend, R = 2F/(1+F). Split: on the first glass hit trace both branches with their weights, no roulette. Needs a clean interior: offset by 2-3 hit tolerances, 4-6 segments.
**C11.** Per path choose one band R, G or B and keep only it x 3. n(l) = n + B (1/l2 - 1/ld2), B = (n-1)/(V(1/.4861^2 - 1/.6563^2)) in micrometres; V 30-60 (20 exaggerated).
**C14.** Phase = 4 pi n d cos(t)/lambda for 620, 540, 455 nm; reflectance of two interfaces with that phase; 200-600 nm; vary thickness with noise and gravity.
**C15.** Keep `thin`, add colour: through light = exp(-thickness/radius) with radius per channel (skin about 1 / .35 / .15 relative), thickness from two distance samples inside along -N and the light direction.
**C17.** Inverted Gaussian or Charlie sheen: D = (2+1/r) sin^(1/r)/(2 pi), visibility 1/(4(l+v-lv)); base x (1 - .16-.5 weight). Their table is Apache-2.0 (Zeltner et al.): with the closed form we do not need it.
**C18, C20, D7.** Integer cell (ix,iy) of the uv; warp on top if: plain (ix+iy) even; twill (ix+iy) mod 4 < 2; satin (ix+2iy) mod 5 < 4. In the cell, thread profile cos(pi x) and slope sin(pi x) with amplitude .12-.36, twist ripple .03-.14 on the diagonal, crevice dark 8-24%, tint per thread hash 3-12%. Two highlights: aniso along warp or weft. When the cell covers over .2-.65 px of a pixel fade to the mean colour and add the lost slope to roughness (.04-.18 in rough2). Satin red: albedo (.155,.0037,.0205), weft tint (.75,.40,.50), weft rough .62. Knit: loops as cos of a cosine-bent coordinate.
**C21.** Each is 2-3 noises that move colour, bump and roughness together: paper = coarse formation in roughness + fibres at 46x and flecks at 112x; glaze = clay 6x, pebble 110x; pigment = .68 n(3.8p) + .32 n(9.2p); agate = sine of a folded coordinate with thin lines cos^12; bark = noise stretched 31 : 5.5 along the limb with clefts where |n-.48| < .02-.15; tarnish = stain grown around pits, dull and dark where oxidised.
**C22, C23.** Pixel footprint = distance x 2 tan(fov/2)/height (x frequency). Multiply each octave by 1 - ss(.25,.9, footprint). Add the removed slope variance: alpha2 += 2 var.
**C24.** World position. Mottle: three octaves (1, 3.17, 11.3; weights .55/.30/.15) on colour and roughness. Grime: 1 - ss(0,1,(y-base)/height + .55 noise), colour (.05,.045,.035), roughness to .86. Streaks: only on walls ss(.15,.65,1-|ny|), noise stretched 6.5:.38, ss(.46,.78). Top deposit: ss(.27,.63, ny + .42 noise), dust (.32,.29,.24), rough .88. Crevice: short occlusion ray .15 m, tint (.06,.045,.035).
**C25.** In a distance field: c = map(p + n e) + map(p - n e) - 2 map(p) or ambient-like samples: convex where map(p - n e) is greater than -e. Wear = sat((c - .12) x 2.5) broken with noise; edge tint .9, roughness -.3, bare metal; cavity tint .15, roughness +.3.
**C26.** Mask from noise compared with the water level, feather .021, only where ny > .85-.98. Wet film: colour x .4, roughness .39. Water: coat with F0 for 1.333, own flat normal with ripple .006 and swell .011, substrate keeps its bump. Rain: add rings from hashed drops, sin(k r - w t) e^(-r).
**C27, H5.** 2D: |n - .5| < .001-.010 under a mask gives thin branching lines. Carved: distance to polyline minus width x (1 - depth/max) as a V cut, subtracted; width differs per point, jag with noise.
**C28-C30, D10.** Texture array (all 1024^2) with mipmaps and `textureGrad`/`textureLod` from the footprint. Triplanar weights = |n|^4 normalised. Object space must move with the part: pass the inverse pose already used by `map`. Text: draw a canvas 2D, upload, and mix colour/roughness inside the object's face. Normal from height: normalise(-dh/dx, -dh/dy, 1/strength).
**C32, C34.** Table name to {colour, metal, rough, coat, aniso, sheen, bump}. Keep non-metal albedo between .02 and .85 (snow .85, white paint .8, charcoal .04) and warn outside.

**D2, I6.** Hash lattice coordinates modulo the period, period doubles per octave with lacunarity 2. Time loop: 4D noise on a circle, or B27's crossfade.
**D3, I5.** 2D: v = (d psi/dy, -d psi/dx) of a noise; shift the lookup by v x .02-.08. 3D: curl of three independent noises. Particles: closed-form flow is not available, so integrate from the start with a fixed step and cache (I18).
**D4, I2, H6.** 3x3 (3x3x3) cells with one jittered point; keep the two smallest distances. Edges = F2 - F1. Flakes: each cell carries a random plane: height = .5 h + tilt dot(rel, n).
**D5.** Cell with a random normal (tilt up to 15-25 degrees); shines when the half vector is within a narrow cone; density and size fade by footprint.
**D6.** Real sizes help: cast concrete 1.2 m (pores, formwork lines), broken 0.6, sand .24, basalt .7, limestone .9, plaster 1.8 (trowel arcs). Layers: base fBm + Worley chips/pores + ageing .35.
**D13.** Push-pull: reduce colour x known mask to 1 px dividing by the weight, then go up filling only unknown pixels; soften inside the hole. For parallax behind figures.

**E1, E3.** Multiply by 2^EV; inset matrix (columns .8425 .0423 .0424 / .0784 .8785 .0784 / .0792 .0792 .8791); x = sat((log2(max(c,1e-7)) + 12.474)/16.5); contrast: (x - 10/16.5) k + 10/16.5; sixth-degree sigmoid 15.5x6 - 40.14x5 + 31.96x4 - 6.868x3 + .4298x2 + .1191x - .00232; outset (inverse) matrix; clamp; pow 2.2 for linear or use directly as display value. Published by T. Sobotka; three's `AgXToneMapping` may be used for the three styles.
**E4.** A preset is a row of numbers. bloom threshold/amount, halation threshold/amount, aberration px, vignette, grain amount/size/colour, softness centre/corner, k1, toe lift/warmth, density, print warmth, weave px, flicker, contrast. 5219: 2.2/.018, 2.4/.032, .20, .12, .020/1.8/.28, .45/.35, -.005, .018/+.16, .20, +.10, .20, .004, 1.07. 5247: 2.0/.028, 2.1/.055, .38, .16, .028/2.2/.36, .72/.60, -.009, .028/+.48, .24, +.18, .30, .006, 1.04. 2383 warm: 2.3/.020, 2.5/.036, .16, .15, .017/1.6/.24, .35/.25, -.004, .015/-.36, .30, +.26, .16, .003, 1.13. 2383 cool: 2.5/.014, 2.8/.022, .14, .12, .016/1.6/.20, .35/.22, -.004, .016/-.48, .22, -.26, .16, .003, 1.11. Super 16: 1.9/.032, 2.0/.065, .48, .20, .038/2.8/.40, .85/.75, -.012, .025/+.26, .26, +.08, .45, .008, 1.05. Name ours without the Kodak brand.
**E5, E6.** m = max(r,g,b); excess with quadratic knee; keep colour ratio. Threshold every pixel before reducing, average weighted by 1/(1+m) in the first step, then 13-tap or tent pyramid. Our mix-everything bloom stays as the "clean" option.
**E7, E8.** From a separate threshold take h = .55r+.35g+.10b, blur wider than the bloom, add x (1, .26, .08) (film: 1, .095, .035). Three depths: sigma 1.5, 9 and 26 px, each redder.
**E9, E10, G8.** Streak: blur only in x with 1,3,9,27.. strides (each pass is a 5-tap exponential; red slightly longer than blue), from half-size highlights over threshold 4. Star: same along n directions; even blades give n rays, odd give 2n.
**E11.** Centroid c and spread of the highlights (reduce x,y,r2 weighted to 1 px). Discs at -.78c, -.86c, -1.51c, -.27c, +.39c, -2.01c with radii 34, 51, 92, 16, 7, 28 px, blue-green to amber, soft edge + bright rim, energy flux/(flux+1.3). No light, no ghosts.
**E12, E22.** Offset = direction x r2 x px (r=1 at the corner): red out, blue in. Distortion: uv = .5 + (uv-.5)(1 - k r2)/(1 - k) for k < 0, so no border shows.
**E15, E16.** Two octaves of lattice noise rotated -22 and +37 degrees, second at .52 frequency and .55 weight, divided by root of the interpolation variance so grain does not beat; size 1.6-2.8 px; colour = mix of one common and three separate fields. Weight: ss(0,.14,L) x (.2 + .8(1-ss(.45,1,L))) x (1-L^4), in display values. Seed = frame mod loop.
**E17.** density = max(1 - a x chroma2 x .72 x highlight keep, .35); chroma = (max-min)/max; keep = 1/(1+.25 max(max-1.5,0)); before the tone curve.
**E18.** After the curve. Highlights ss(.02,.38,Y): gain (1+.14w, 1+.03w, 1-.17w). Toe e^(-16Y): add lift (in linear) and tint (1+.28t, 1+.14t, 1-.42t) for warm, (1+.36t, 1-.1t, 1-.34t) for t < 0 (teal).
**E20, E21.** 9-tap Gaussian, sigma = s + corner x r2 (.35 + .25 to .85 + .75 px). Diffusion: mix 2-10% of four taps at .5 px.
**E23.** Per frame triangular random x/y x .16-.45 px and exposure x(1 +- .003-.008), 24 fps, 3D plate only, never titles.
**E26.** a = colour x e^(-r2/R2), R .7-1.3 heights; out = c + a(1 - sat(c)). Cool (20,24,32) at (.5,.38), warm paper (30,27,23).
**E28.** Interpolate all numbers; switches at the middle.
**E29.** Two uniform numbers subtracted, +-1 code, same for the three channels when the colour is grey; none at exact 0 and 255. For canvas styles: a last WebGL pass from a 16F target, or gradients drawn in WebGL.
**E30.** Two canvases: plate (graded) and titles; composite at the end.
**E31-E33.** c = ((c x gain + lift(1-c x gain))^(1/gamma)); curves by monotone Hermite baked to a 256-1024 px texture; .cube to a 3D texture with tetrahedral interpolation (sort the three fractions, 4 samples).
**E35.** Interpolate in OKLab (published matrices) for gradients and ramps; hue rotation at equal L.
**E36.** Hue window centre/width/feather x saturation range x stops range; rotate or desaturate, restore linear luminance; preview mask.
**E37.** Numeric inverse: Newton or bisection on the three channels of the full point-wise chain (without bloom, grain) in JS; report if out of reach. Use for logo colours in 3D.
**E38.** film.js already has hit, normal, colour, roughness, depth: put them in extra targets. d = distance of the hit to the origin (sphere) or to a plane; pass shown where radius - band < d < radius; rim .72 e^(-5t2) + .28 e^(-t2), t = (d - radius)/.08 m, HDR colour (4,.35,.2) so it blooms. Wireframe exists only for three meshes (barycentric attribute); in film.js use grid lines on object coordinates. Clay = light with a constant albedo.

**F1-F3.** Per pixel save: light without albedo (diffuse), specular, normal + depth, albedo, object id, and second moment for variance. Passes with step 1,2,4,8,16 of a 5x5 B-spline (3/8, 1/4, 1/16) weight = spatial x exp2(-|dn|2/.095^2) x exp2(-dz/(.004 step z)) x (same id) x exp2(-|dLight|/(.0012 + .055 mean + 2.35 sqrt(var a + var b))). Filter variance too with squared weights. Multiply albedo back. Specular: narrower by roughness, no filter for mirrors. Do not split at blurred edges (depth of field or motion): there filter the final radiance with a small, variance-weighted kernel. 8-12 exposures should then look like many more (measure it).
**F4, F5.** Previous pixel = project the hit moved by the object's previous pose with the previous camera; accept if id equal, normal within about 25 degrees, depth within 1-2%; mix with weight 1/(n+1), n up to 8-12, after clamping history to mean +- 1.85 sigma of the 3x3 neighbours. Reset at a cut and warm up with extra frames, so any frame can be made alone. As we render offline we can also merge t-2..t+2.
**F6.** After the first 8 exposures read back luminance error per tile (reduce to 1 px per tile), continue only on tiles over 2-3% relative error, with a minimum for dark areas. Skip empty sky.
**F7.** Keep the brightest and second-brightest sample per pixel; if brightest > 18 x (or knee from) the rest, compress it. Better than a fixed clamp, which darkens lamps.
**F8.** After a diffuse bounce minimum alpha for the next lobe = f/(f+1) x previous alpha.
**F9.** Per-pixel offset from a tiling 64x64 (or 128) blue-noise texture instead of the white hash, plus the golden additive sequence per exposure and dimension; change the offset per frame by the golden ratio only when F4 is on.
**F11.** Time the first strip with `gl.finish`/fence and choose rows so each draw is under about 250 ms.
**F13.** For check.js: share of pixels at 0 and 255, median and 5/95 percentiles of L, contrast of the subject against its ring, luminance jump between frames without a cut, banding (long runs of equal codes in gradients).

**G1, G17.** One shared WebGL2 canvas with premultiplied alpha; a stamp = {rect, time, params, function text}; draw, then `drawImage` in place. Light adds as 1 - (1 - dst) e^(-E) in linear, so it never clips hard.
**G2.** Texture of tiling noise. Slow flow warps coordinates, three octaves (.66/.26/.08) with x .3, y .16 stretch make tall plumes; density ss(.45,.75). Each pulse lives 2.5 s: ring radius .015 + .66(1-(1-k)^2), width .09 + .18k, strength (1-k)^1.35; pushes outward and a quarter sideways. Swell 1 - e^(-1.15 sum). Loop: drift on a circle.
**G3, G4.** d = distance to centre - radius, bell e^(-(d/.13)^2) + trailing 14% ring. Shift = direction x sin(clamp(d/w)) x bell x 22 px; R, G, B with 1.42 / 1 / .58 of it; blur 14 px x bell with 7x5 taps; pastel rim light .24, small glints. Needs the frame as texture. Shockwave: same with a 2 px ring + sparks on hashed rays.
**G6, G7.** Distance to segment; brightness .08 + .92 u^1.4 toward the head; white core Gaussian, sheath e^(-d/(1.6-3.2 core)) x 7.5, mid e^(-d/5) x .8, haze e^(-d/30) x .13; head glint = thin vertical needle + halo.
**G9.** Density: 5-6 merged ellipsoids + warp .36 + 4 ridged octaves; second 3D texture with light depth by 18 growing steps (.065 km x 1.235). View march front to back, eroding only near the edge; phase = .21 HG(.72) + .03 HG(.925) + .07 HG(-.24); fake multiple light .43 e^(-.3 tau) + .17 e^(-.075 tau). Bake once per lighting change.
**G11.** Main line: piecewise noise in height with envelope growing from the origin; 3 forks starting at .14-.6 of height with slopes 125-220 pt alternating sides; core white until age .45, then coloured; glow 1/d; back light e^(-d/.65). It reaches the ground in 7% of its life.
**G12.** Blocks 16 px: per block hash decides quantise (luma steps), shift (datamosh vector held several frames), copy; slices 4-60 px high shifted sideways; Cb/Cr averaged in 4x4; R/B drift; comb; switch-off: collapse to a line then a dot. Hash with floor(t x 12), so it holds.
**G13, G14.** Corner: superellipse, power 2.6 with radius x 1.2, gives distance d. Panel: bevel normal from d in the first 6-14 px, top-left key + rim, background blurred and shifted by the normal, 1 px inner light line, shadow = logistic of d.
**G16.** Two targets ping-pong, fixed step, always start from the scene's cut and simulate forward; save a state every second to jump.
**G19.** Blur (1-alpha) x background and (1-alpha) with 8-24 px; w = sat(2(alpha - blurred alpha)); colour + strength .3-.6 x w x (blurred light - own); only lighten.
**G20.** uv += strength(x or y) x (n1, n2), 2 independent fBm, premultiplied sample, clamp or transparent edge. Heat: 3-8 px, upward drift.
**G21.** Kinds as transforms of octaves: basic, turbulent |n|, sharp 1-|n|, max, swirly (warp), strings (narrow band). Sub-scale 56%, influence 70%, evolution as a third dimension wrapped for loops, contrast around .5.

**H1-H4.** Cylinder: 2D box distance of (length(xz)-r, |y|-h). Cone, prism, plane likewise. Cubic smooth minimum: h = max(k-|a-b|,0)/k; min - h3 k/6. Onion: |d| - t. Round: d - r. Repeat: p - s x clamp(round(p/s), limits), and also check the neighbouring cell if the content differs, else the marcher overshoots.
**H8, H9.** Mesh to field: for each voxel, nearest triangle distance (grid search) and sign by ray parity in JS, 64-96^3, R16F 3D texture with linear filter, step x .8 and exact box distance outside. Flat logo or text: canvas to 2D distance field (exact two-pass parabola transform), extruded: max(d2, |z|-h) with round bevel. It is the cheap, sharp way to put a logo in film.js. The reverse (H8): surface nets on the CPU, for three.
**H10.** Lathe in film.js: 2D profile in (length(xz), y) as distance to polyline or arcs; flutes: r + a cos(n angle).
**H13.** Floor and wall joined by a quarter circle: 2D distance in (y,z), radius 1-2 m, one material, lit by B2.
**H15.** Table of cumulative length (200 points), invert by binary search; parallel-transport frame.
**H16.** Unrolled part flat, rest wound on r(theta) = r0 + t theta / 2 pi; contact point moves with progress.
**H20.** Capsule from p to p - v x exposure, radius scaled to keep volume.
**H25.** Parts with rest pose and exploded vector; staggered progress along the assembly order; label anchors with A11.

**I1, I3, I4.** Gradient noise with quintic fade; return value + derivative in a vec4, so the normal costs one call. fBm: sum of derivatives x frequency x gain. Ridged: (1-|n|)^2. Warp: p + a (n1,n2,n3). Rotate each octave (.8,.6 matrix) to hide the axes. Keep `cloud` for old scenes: changing it would change their picture.
**I7.** Per octave: random phase, quintic interpolation of signed knots at `freq`, freq x2, amplitude x multiplier; seed per component.
**I8.** Functions (p,t) to vector: add, scale by mask; vortex = axis x r / (1 + r2/R2); wind = base + curl gusts.
**I10, I12.** Circ-out sqrt(1-(1-u)2); back with 1.25 (5.7% beyond, not 10%). Springs as (duration, bounce): w = 2 pi/duration, zeta = 1 - bounce: snappy .34/0, smooth .48/0, camera .56/0, tactile .36/.14, settle .30/.20, jelly .28/.62 (small things only), quick .24/.08, weighted .44/.04.
**I13.** First 22% smoothstep to -.15, then (1+.15) x expo-out - .15.
**I17.** All drawing is a function of t, so retime is t' = f(t): ramp = integral of speed curve; for blur evaluate f at shutter open and close, not a constant.
**I18.** Simulate at fixed dt from 0, store Float32Array per frame, interpolate between two; hash of the parameters as key.

## Remaining medium rows (shorter)

**A31.** One A26 pass per card, back to front, each with its own dz; screen light = .0046 + x(.85 + 2.25x^2) so whites glow and blacks are not zero.
**B3, B5.** Bounce card: a white slab (albedo .8-.9) beside the subject; needs two diffuse bounces to matter. Silk: a B4 panel whose radiance is 4 x flux/(pi x area) at the centre; do not trace through the cloth.
**B29.** In `air()`: density = amount x e^(-(distance to an ellipsoid)^2) x thresholded warped fBm rising with time; same scattering as B23. Plume: axis with radius growing linearly and density falling with 1/r^2.
**B37.** Glass pane with a second texture (dust specks from cells + smears from stretched noise) as weak diffuse: colour mix 2-8%, visible only when the lamp grazes it.
**C13.** Keep the current medium as an integer with a two-slot stack; eta = n(from)/n(to); overlap liquid into the glass by a hair so there is no air gap.
**C19.** Cover per thread family: cos-dependent opening (1-cw/cos)(1-cf/cos) as probability of passing straight; the rest shades as C18.
**C33.** A fixed scene: sphere + rounded slab + folded piece per recipe, under one softbox and a dark card, in a grid with names.
**C35.** Woodcock (delta) tracking with a known maximum density: step -ln(u)/max, accept with density/max; cap 4 scatterings; milk albedo .99, forward .66 / back .30 / lobe weight .20. For clouds use G9.
**D1, D11, D12.** A small `field` helper: Float32Array + w,h with map, mix, remap, blur (separable, wrap), resize by area, unsharp a + k(a - blur). Bilateral: spatial Gaussian x e^(-(difference)^2/2s^2), s .05-.15.
**E19.** Saturation 1.04 + .10(1-Y); contrast factor .86 + .18 ss(.024,.405,Y); reds x (1.05,.78,.86); toe e^(-13Y) toward (.83,.965,1.12); whites to paper (1,.976,.903) from Y .47 up.
**E34.** Bradford (or simple Rec.709 gain) from B14's colour at the wanted kelvin to 6500; tint = green gain +-5%.
**E39, E40.** 8-bit PNG instead of JPEG where gradients matter, with E29's dither. Float layers: readPixels of 16F targets, one frame at a time. The encoder setting is on Flip's side.
**G5.** Sphere normal from the disc, squash along an angle keeping area (sx sy = 1), mix liquid (Fresnel rim, one soft light) to metal (striped fake studio by normal.y).
**G10.** Three depths of columns with hashed phase, length and speed; needle bright at the head, tail u^1.85, sheared by the wind tangent .08-.28; heads x white during B38.
**G18.** E5's pyramid with a tint and decay per octave, screened in colour and alpha so it exists outside the ink; threshold .55, knee .2, radius 48 px, gain 2.
**G22, G24.** Mostly `ctx.filter`, `globalCompositeOperation` and masks. Foil: rainbow or metal ramp indexed by (normal + light angle + position), masked by the printed area; varnish = bright strip that moves with the light angle.
**H12.** RoundedBox or Extrude bevel of .5-2% of the size; normals split over 30-40 degrees. In film.js `slab` with radius does the job.
**H14.** Polyline of `limb`, or distance to a quadratic Bezier; hanging cable = parabola with sag.
**H19.** map(p) - height x noise(p) along the normal with step x .6-.8; for three, vertex displacement + D10 normals.
**H21.** DecalGeometry in three; in film.js project p into the pin's frame and mix the skin inside a 2D shape, plus a carve of 1-3 mm for an imprint.
**H23.** Import exists (GLTFLoader). Export: vendor three's GLTFExporter or write OBJ/STL from H8, only if printing is wanted.
**I9.** Ramp of stops in OKLab indexed by any scalar (height, heat, age).
**I20.** Same object with one id in both scenes: rectangle, radius, colour and content blended with one ease; scene B starts from A's exact last pose.

---

# Sources not opened (known gaps)

Read through their reference page and public function list only (method known, code not checked):
- `src/scene`: environment3d, daylight, ies, scene3d_surfaces, scene3d_cam_abi, scene3d_abi*, budget, assembly/*, camera/viewfinder, camera/survey; scene3d.blood from line 340, scene3d_lights.blood outside 165-260, photography.blood after 60.
- `src/shading`: materials/adapter (the 20 recipes' exact numbers), dielectric, foliage_maps, hair_pigment, material3d (field list from the reference), medium, paint3d, pbr_swatch3d, swatch3d, tex3d; texture/tex2d, tex2d_bilateral, _color, _filter, _inpaint, _worley, mineral kernels, weave kernel body, velvet body, sky_hdr after 230, sky_hdr_clouds; stamps/field, ink_water.blood, shader.blood body, shader_registry, shader_table, surface; the end of the bodies of shader_glitch and shader_wave; grade/cinema_agx_ocio, cinema_math after 330.
- `src/geometry`: only signatures of mesh/*, io/*, svg/*; in sdf only sdf3d_ops 160-430 was read. sdf3d_mc_table not relevant.
- `src/core`: anim/*, color/*, math/*, space/*, bounds, codec, events, field, glide_clock, luma, reel, shot_window, solver, take, time_map, track, periodic, perlin, cellular, simplex bodies: signatures only. rhythm, dsl (springs), ease, wiggle, fractal (part), fractal_noise (first 120 lines) were read.
- `src/gpu`: all headers (cinema_abi, color_transfer_abi, light_tree*, pathtrace_*_abi) not opened.
- `src/mac/shaders`: read cinema, hdr_film, cinema_print, bloom_optics, bloom (part), resolve (part), air (first part), procedural (part), ggx, fx_light_wrap, fx_film_grain, fx_hsl_secondary, lens_cards (part), shutter_blur, stamps (first third), ink (first half), reveal (first half), svgf (first 60 lines), air_medium (296-370). Not opened: the kernel, transport*, light*, medium*, subsurface, photon, restir, ser, merge, adapt*, probes, corona, spheres, studio_panel, texture_maps, fiber, groom, cloth_microcyl, leaf_blade, hdr_exposure, lens_cache, linear_*, fx_surface, fx_frame, fx_grade, fx_lut, fx_mask, fx_matte_cleanup, fx_project, fx_chroma_key, fx_luma_key, fx_gaussian_blur, canvas_*; and aether, pyro, fire, cryo, exhaust, impact, liquid, sparse, regolith (simulation area).
- `src/linux`, `src/win`: only file names (they are ports of the same passes to CPU/WebGPU).
- `src/stage` beyond camera and effects (comp, layer, transitions, particles, puppet, sketch, svg, text): public list only; they belong to the 2D graphics area.
- Nothing was run: no speed or quality figure here was measured. Numbers under "How to do it" are Bloodshot's constants or standard published formulas (AgX, Rayleigh/Mie/ozone, GGX, OKLab, HG, Charlie sheen) and starting points that are ours (A12 margin, A19 amounts, B1 and B20 thresholds, B32 and C8 segment counts, B38, C11 and C14 ranges, D3, D5, F4 angles and depth, F6, G12 rate, G19, G20 px, H8 sizes) are to be tuned by eye.
