"""22809113 E26 (Energía: cruz blanca -- the same four-armed crackle cross as E25 shown again in plain white with
no cyan: the four short diagonal threads (48.57), the X, the + with hooked ends, the small squiggles, the X again, the
jagged +, the tangle with lens-shaped loops, the pinwheel with the star at its heart, the loose pieces, dashes and
specks (49.47), gone at 49.50), drawing by drawing: 29 drawings (48.5667 s on, every frame of the original). Not
redrawn: every drawing is one of E25's (ref_22809113_e25), taken by reference after the overlay showed the same
shapes at the same places; it plays E25's 21 drawings in the same order, with its own holds (the first drawing
shows three frames, E25's #1 and #4 holds are skipped). White core list in front of a pale grey edge list (E25's
core widened by 1 px, the full width of the white threads here); no glow. --box 210,70,430,300 at 2.2. The dark
background, its watermark and the logo are not drawn. Sim px.

STATUS: reused from E25 by reference, overlay-checked (red outline) on every drawing against the E26 frames.
Frames (E25 drawing in brackets): 48.5667 (#0, held 48.60, 48.6333), 48.6667 (#2), 48.70 (#3), 48.7333 (#5), 48.7667
(#6, held 48.80), 48.8333 (#7), 48.8667 (#8), 48.90 (#10), 48.9333 (#11, held 48.9667), 49.00 (#12), 49.0333 (#13),
49.0667 (#15), 49.10 (#16, held 49.1333), 49.1667 (#17), 49.20 (#18), 49.2333 (#20), 49.2667 (#21, held 49.30),
49.3333 (#22), 49.3667 (#23), 49.40 (#25), 49.4333 (#26, held 49.4667), 49.50 gone.
How drawn: see E25 (thin strokes along each thread, specks as small discs).
What is checked: the outline of each reused drawing over its own E26 frame (ref_overlay).
Not captured: the soft grey antialiased edge (a flat pale-grey edge list instead); everything E25 leaves out.
"""
import ref_22809113_e25 as _e25

# E26 drawing -> E25 drawing
_MAP = [0, 0, 0, 2, 3, 5, 6, 6, 7, 8, 10, 11, 11, 12, 13, 15, 16, 16, 17, 18, 20, 21, 21, 22, 23, 25, 26, 26, 27]

TIMES = [round(48.5667 + f / 30.0, 4) for f in range(len(_MAP))]

DRAWINGS_core = [list(_e25.DRAWINGS_core[k]) for k in _MAP]
DRAWINGS = [list(_e25.DRAWINGS[k]) for k in _MAP]

COLOURS = {"DRAWINGS": "#d6dcdc", "DRAWINGS_core": "#ffffff"}
STYLE = "flat"
