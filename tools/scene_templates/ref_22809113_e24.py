"""22809113 E24 (Electricidad: rayo blanco ramificado -- the same bolt as E23 shown again in plain white with no
cyan: the N-shaped bolt (46.57), the long jagged bolt, the V, the S that grows, the split into two bolts with branches,
the big hook and long branch to the right, the crescent / jagged bolt / U hook, and the dashes that fade (47.33)),
drawing by drawing: 25 drawings (46.5667 s on, every frame of the original). Not redrawn: every drawing is one of
E23's (ref_22809113_e23), taken by reference after the overlay showed the same shapes at the same places; only the
holds differ (E24 holds 46.6333, 46.80, 46.9667, 47.10-47.1333 and 47.30). White core list in front of a pale grey
edge list (E23's core widened by 1.5 px, which is the full width of the white bolt here); no glow. --box 180,80,500,300
at 1.7 (wide drawings 140,60,540,300 at 1.35). The dark background, its watermark and the logo are not drawn. Sim px.

STATUS: reused from E23 by reference, overlay-checked (red outline) on every drawing against the E24 frames.
Frames: 46.5667 (E23 #0), 46.60 (#2, held 46.6333), 46.6667 (#3), 46.70 (#4), 46.7333 (#5), 46.7667 (#7, held
46.80), 46.8333 (#8), 46.8667 (#9), 46.90 (#10), 46.9333 (#12, held 46.9667), 47.00 (#13), 47.0333 (#14), 47.0667
(#15, held 47.10, 47.1333), 47.1667 (#18), 47.20 (#19), 47.2333 (#20), 47.2667 (#22, held 47.30), 47.3333 (#23),
47.3667 gone.
How drawn: see E23 (tapered strokes for the bolts, thin strokes for the branches and wisps).
What is checked: the outline of each reused drawing over its own E24 frame (ref_overlay).
Not captured: the soft grey antialiased edge (a flat pale-grey edge list instead); everything E23 leaves out.
"""
import ref_22809113_e23 as _e23

# E24 drawing -> E23 drawing (None = nothing on screen yet / gone)
_MAP = [0, 2, 2, 3, 4, 5, 7, 7, 8, 9, 10, 12, 12, 13, 14, 15, 15, 15, 18, 19, 20, 22, 22, 23, 24]

TIMES = [round(46.5667 + f / 30.0, 4) for f in range(len(_MAP))]

DRAWINGS_core = [list(_e23.DRAWINGS_core[k]) for k in _MAP]
DRAWINGS = [list(_e23.DRAWINGS[k]) for k in _MAP]

COLOURS = {"DRAWINGS": "#d6dcdc", "DRAWINGS_core": "#ffffff"}
STYLE = "flat"
