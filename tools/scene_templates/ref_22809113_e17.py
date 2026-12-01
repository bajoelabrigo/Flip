"""22809113 E17 (Electricidad: chispitas sueltas -- thin white arcs: a short crackle in the centre (39.33), a tall wavy
bolt (39.37-39.40), a scribble (39.43), a wide swirl (39.50), an S (39.53), a knot (39.57), a chain of arcs along a
line from x 150 to 480 (39.60), hooks at both ends (39.67-39.70), scattered flicks (39.73-39.77), gone (39.80)),
drawing by drawing: 13 drawings (39.3333 s on, every new drawing of the original; 39.4667 and 39.6333 are holds in
the original). White core list in front of a pale rim list (the core widened by 0.6 px); soft white halo = GLOW.
--box 0,0,640,360 (overview) and the E16 boxes. No footage, logo or text in this stretch. Sim px.

STATUS: drawn (by reference to E16), overlay-checked (red outline) on every drawing.
Frames: 39.3333-39.7667 (12 drawings with something), 39.80 empty.
What happens: this is E16 shown again in white, 0.8333 s later and on the same cadence (one drawing per new frame,
same holds), but only its bright arcs: the cyan threads of E16 are not there. Each frame was read off the grid
first; the white arcs sit on E16's bright arcs (DRAWINGS_core of ref_22809113_e16) drawing for drawing -- the
overlay of those numbers on all 12 E17 frames follows every white arc -- so they are reused by reference, not
retyped (a repeat in another colour is its own module; the shapes come from E16).
How drawn: E16's bright-arc strokes (white core), with a thin pale rim instead of E16's cyan one.
What is checked: each of the 12 drawings' outline against its own E17 frame (ref_overlay, 240,60,400,280 x1.6 and
120,90,520,310 x1.25).
Not captured: the faint grey bloom (GLOW); E16's thread specks at 39.00 have no white counterpart, so 39.80 is
empty.
Note: the LIST row says «tiny white/cyan arcs» -- the arcs read white; no cyan shows in 39.2-39.95."""

import ref_22809113_e16 as _e16

TIMES = [39.3333, 39.3667, 39.4, 39.4333, 39.5, 39.5333, 39.5667, 39.6, 39.6667, 39.7, 39.7333, 39.7667, 39.8]

# E16's bright arcs, drawing for drawing (its last entry, 39.03, is dropped: 39.80 here is already the empty one)
DRAWINGS_core = [list(d) for d in _e16.DRAWINGS_core[:13]]
DRAWINGS_core[12] = []


def _rim(items, by=0.6):
    out = []
    for it in items:
        if it[0] == "s":
            out.append(("s", it[1], [w + by for w in it[2]]))
        elif it[0] == "d":
            out.append(("d", it[1], it[2], it[3] + by, it[4] + by, it[5]))
        else:
            out.append(it)
    return out


DRAWINGS = [_rim(d) for d in DRAWINGS_core]

COLOURS = {"DRAWINGS": "#d8e4ea", "DRAWINGS_core": "#ffffff"}
STYLE = "flat"
GLOW = ("#e6f2f6", 6, 0.35)
