# Coverage of inv-flujo.md (1-52, 89-220)

`name` = in scene-kit/kit/type.js or draw.js; check `kind` = what check_scene says. already = we had it. app = Flip or its MCP does it. PARTLY = a piece is missing, told there. OUT = left out, with the reason. 53-88 are in cubre-imagen.md; 82 is here.

| Rows | Where |
|---|---|
| 1 | type `drawLetters` with any number of poses, `join` |
| 2 | type `rank` (`by`, `from`: start, end, center, edges, random) |
| 3, 4 | type `range`, `ranges`, `animator` |
| 5, 41 | type `onPath`; `way` (place and direction at a distance) |
| 6 | type `climb` (feathered, in and out). The line does not start out of focus |
| 7, 8 | type `land` (`.hit`), `impulse`, `kick`, `flash` |
| 9 | type `through` |
| 10 | type `scatter` |
| 11, 12, 13 | type `typewriter`, `rhythm`; its caret |
| 14 | type `decode` |
| 15, 16 | type `tighten`, `spread`, `glint`; `wash` |
| 17 | already: `enter.rise`, `swap`; also `climb` |
| 18 | OUT: low; `swap` changes the word |
| 19 | `.settled` of every entrance, `.lands`; `readTime` |
| 20, 21 | type `wheels` (`.lands`); `counter` with digits of the same width |
| 22 | type `onFrame`, `counter`; check `number_blurred` |
| 23, 24 | type `halation`, `mirror` (no ripple) |
| 25, 26, 27 | type `hang`; `ink` |
| 28 | PARTLY: `ink` gives the real box; no strike line at the height of the x (low) |
| 29 | type `prose` |
| 30 | type `missing`; check `letters_missing` |
| 31, 32 | type `subtitle` (ink, line, box, plate), `phrases` |
| 33, 34 | app; already: `setType` |
| 35 | draw `combine` |
| 36, 37, 38 | draw `grow`, `rounded`, `tips` |
| 39, 40 | draw `cut` (`offset`, `each`), after `rounded` |
| 42 | draw `bounds`, type `way`; no area (low) |
| 43, 47, 52 | already: motion.js `morph`, `pointer`; common.js `finish` |
| 44 | draw `svg`, `path`, `place`, `lay` |
| 45, 46 | draw `comet`, `comets` |
| 48, 49 | draw `arrow`, `strike` |
| 50 | type `crisp` |
| 51 | draw `callout` |
| 82 | check: `bleed: true` in `subjects` |
| 89, 90 | draw `barChart`; `lineChart` (`price`); also `donut` |
| 91, 92 | draw `terminal`; `editor`, `rowAt` |
| 93 | draw `chips` |
| 94 | OUT: another company's system; draw `frame` has plain windows, browser, phone and tablet |
| 95, 96 | draw `menu`, `buttonAt`, `dialog`; `cursor` |
| 97, 98, 99, 100 | draw `redact`; `stamp`, `stampHit`; `comment`; `grid`, `reorder` |
| 101, 102 | sound.js `song(asset('song.mp3'))` gives bands, beats and wave; draw `spectrum`, `bandsAt`, `waveform` |
| 103 | OUT: low; `night` and `day` of the editor and the windows |
| 104, 105, 106, 107 | type `glide` (`.rest`); `impulse`; already `recoil`; type `flash` |
| 108, 109, 112 | draw `shutter`: exposures by movement, softer ends, one for a still frame |
| 110 | draw `shutter`, motion.js `motionBlur` and common.js `cinemaCamera` take `cuts` |
| 111 | OUT: low; `shutter` measures it |
| 113, 114, 115 | check `pops_in`, `pops_out`, `fade_cut_short` |
| 116, 117 | check `jump`, `teleport` |
| 118 | PARTLY: only the sudden stop, advice `dead_stop`; a sudden start is normal in a blow |
| 119, 120, 126 | check `jiggles`, `oscillates`, `trembles` |
| 121 | check `not_a_number`, with the function and the line |
| 122, 123, 124, 127 | OUT: canvas has no names, clips nor text locked to pixels |
| 125 | advice `size_in_steps` |
| 128, 129 | advice `strobes`; check `number_blurred` |
| 130 | `cuts`, `joins`, `holds`, `steps`, `events` of the scene; check `hold_moves` |
| 131 | check `text_cut`, `subject_cut` |
| 132, 143 | already: `text_at_edge`, `text_hidden` |
| 133, 139 | check `texts_overlap`; `goes_through` for `solid` subjects |
| 134 | advice `texts_tight`, only between texts |
| 135 | check `low_contrast`, advice `contrast` (4.5, 3 when big) |
| 136, 140, 141, 142 | OUT: canvas has no boxes nor badges to compare with; `text_small` was there |
| 137 | check `letters_missing`; the rest are limits of their engine |
| 138, 144, 145, 146 | OUT: low, or of their engine |
| 147 | check `goes_through` for `bodies`: boxes and balls, not the exact mesh |
| 148, 149 | OUT: needs the mesh; film.js `proof` looks at the actor |
| 150, 151 | sim and water, see cubre-sim.md; not in check_scene |
| 152, 153 | check `flashes`, `red_flashes` |
| 154, 159 | check `flicker`; advice `flashes_near` |
| 155, 156 | `empty_start`, `empty_end`, `empty_picture`; check `dark_picture`; advice `burnt`, `banding` |
| 157 | already: `nothing_moves` |
| 158, 214 | check `loop_seam` (`loop: true`), `join_seen`; `shutter({loop})` |
| 160 | advice `fine_detail_boils` |
| 161 | OUT: belongs to the tests of the app, not to a scene |
| 162, 163 | OUT: an effect of the app, not of a scene; a scene is drawn again without the flash |
| 164 | OUT: not needed |
| 165 | preview_scene lays a transparent scene over dark and light squares |
| 166, 167, 168 | app: `analyze_loudness`, `normalize_volume`; clicks and cut ends in the review. No DC nor stereo |
| 169, 170 | OUT: not done; low or medium |
| 171, 172 | OUT: not measured on the finished video; `events` place each sound on its instant |
| 173, 175 | app: buried voice in the review; `review_timeline` |
| 174 | OUT: low |
| 176, 177, 178, 179 | PARTLY: preview_scene `beside` puts the reference next to the moments and `crop` looks close; no numbers of difference |
| 180 | lens.js `fit`, `pinTo` |
| 181 | OUT: low |
| 182, 183, 184, 186 | PARTLY: `track` hands the scene the path of a clip that follows something (the app's own tracking): place, size and turn; no perspective pin nor solved camera |
| 185, 187 | OUT: large, of the app |
| 188, 189, 190, 212, 213 | app |
| 191, 193 | check_scene `inspect` gives every text and named thing at a moment; `flip.mark` names |
| 192, 198 | `watch` of check_scene, `subjects`; preview_scene picks its own moments. No report for each subject |
| 194, 195 | OUT: `data` and `edit_scene`; controls with limits need the app |
| 196, 197 | app: preview_scene `crop`, `around`, `step` |
| 199 | OUT: preview_scene looks at the scene, not at the finished file |
| 200 | preview_scene `slice` |
| 201, 202 | app: render_scene `draft`, `from`, `seconds` |
| 203 | OUT: not done; a stopped render starts again |
| 204 | check `has_memory` |
| 205 | check: every frame when it can, otherwise a dry pass for texts and numbers; up to 64 problems |
| 206, 207 | OUT: low or medium; `inspect` tells the box of each text |
| 208, 209 | OUT: the window of the app, later |
| 210 | OUT: scene_guide gives a style or a topic, without a search |
| 211 | type `.settled`, `glide().rest`, `readTime`; lens.js `exposures`, `boundsOn` |
| 215, 216, 217, 218, 219, 220 | OUT: low, or for a studio with many machines |
