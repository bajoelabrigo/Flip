"""21612734 E17 (Transicion: franjas oscuras), drawing by drawing. STATUS: IN PROGRESS - 16 drawings done, frames
1173-1188 (39.1-39.6 s), one per video frame (30 fps). RESUME FROM FRAME 1189 (to ~1198).
What happens: near-black horizontal tongues shoot in from the left over the grey vignette page of the colour demo,
join into a dark sheet whose lighter bays (open to the right) pinch off into rows of drops (y ~72, 163, 233, 334)
that shrink and vanish; then the page is all dark (the next scene's vignette is lit on top of it).
1173-1188: the reference reuses the drawings of E16's white wipe in another colour. Every frame was checked with the
overlay against E16's white drawings (ref_21612734_e16.W, our own numbers) and they line up (same tongues, bays and
rows of drops), so they are not redrawn - only the timing differs: E17 has no holds (E16 holds 1026, 1031, 1036)
and skips E16's 1021 (almost the same as 1020).
From 1189 they part: the drops sit ~10-15 px further left than E16's, stay bigger and last longer (faint drops still
at 1196-1197), and the bays at the right edge differ - those drawings must be read by hand off the grid (drops as
HD/HP in a full-frame P, bays at the right edge as in E16 W[1037]-W[1039]).
Box for the check: 0,0,640,360 at scale 0.75-1 with the darks stretched ((v-15)*6); the drops are faint.
Colours: DRAWINGS = #0b0b0b as seen (the tongues are flat near-black; the holes show the grey page below).
No text. Not captured: the soft grey vignette of the page (background, not the wipe) and the colour demo (drip,
picker) still on screen in the first frames (1173-1180), which the tongues cover."""
import ref_21612734_e16 as _e16

# E16 white drawing shown at each E17 frame, 1173 on
_SRC = [1017, 1018, 1019, 1020, 1022, 1023, 1024, 1025, 1027, 1028, 1029, 1030, 1032, 1033, 1034, 1035]
FRAMES = [1173 + i for i in range(len(_SRC))]
TIMES = [round(f / 30.0, 4) for f in FRAMES]
DRAWINGS = [_e16.W[s] for s in _SRC]
COLOURS = {"DRAWINGS": "#0b0b0b"}
