"""22809113 E22 (Electricidad: arco que gira -- E21 again, half a second later, as a thin plain-white line with no
glow: a short white arc appears at the top left of an unseen circle round the frame centre (44.67), runs down its
left side (44.70-44.83), swings round the bottom as a wide crescent (44.87-44.93) and up the right side
(45.00-45.03), where it breaks into fragments (45.07-45.10) that fade to specks (45.13-45.23)), drawing by drawing:
14 drawings + 1 empty (44.6667 s on, 24 drawings a second inside 30 fps: 44.8000, 44.9667, 45.1333 and 45.2333 hold
the drawing before them). --box 200,70,440,290. The «Mister FLASH» logo at the top left and the backdrop lettering
are not drawn. Sim px.

STATUS: drawn (E21's drawings, same shapes, own times and colour), overlay-checked (red outline) on every drawing.
Frames: 44.6667-45.2000 (14 drawings), 45.2667 empty.
What happens: see above.
How drawn: the drawings are E21's, taken by reference (ref_22809113_e21.DRAWINGS_core, the white core of the line):
an overlay of every E21 drawing on its E22 frame (scratch el-22809113/e18/ov21on22) shows the same arc, twin strands,
fragments and specks in the same places on the same cadence, so they are not redrawn. Only the colour differs: one
white list, E21's core widened by 0.15 px (the white line is about 1 px wide), no rim, no glow.
What is checked: each E21 drawing's outline against its own E22 frame (ref_overlay, scale 2), and the line width
on a close crop (44.87).
Not captured: the faint grey edge of the line is antialiasing only; hair-thin side strands under ~1 px."""
import ref_22809113_e21 as _E21

TIMES = [44.6667, 44.7, 44.7333, 44.7667, 44.8333, 44.8667, 44.9, 44.9333, 45.0, 45.0333, 45.0667, 45.1, 45.1667,
         45.2, 45.2667]


def _white(items, by=0.15):
    out = []
    for it in items:
        if it[0] == "s":
            out.append(("s", it[1], [w + by for w in it[2]]))
        elif it[0] == "d":
            out.append(("d", it[1], it[2], it[3] + by, it[4] + by, it[5]))
        else:
            out.append(it)
    return out


DRAWINGS = [_white(d) for d in _E21.DRAWINGS_core]

COLOURS = {"DRAWINGS": "#ffffff"}
STYLE = "flat"
GLOW = None
