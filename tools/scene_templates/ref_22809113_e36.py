"""22809113 E36 (Electricidad: crackle blanco -- E20 again, 0.8333 s later, in plain white with no glow: a few white
specks appear left of centre (42.87), become a short bent spark (42.93) that forks into a small crackle (43.00),
breaks into short dashes running right (43.03) and a long thin zigzag across the middle (43.07), which bursts into a
small crackle cluster right of centre (43.10-43.20) that thins to dashes (43.23-43.27) and specks (43.33-43.37)),
drawing by drawing: 12 drawings + 1 empty (42.8667 s on, 24 drawings a second inside 30 fps: the frames 42.9000,
42.9667, 43.1333 and 43.3000 hold the drawing before them -- the same cadence as E20). --box 110,140,500,230.
The backdrop (watermark lettering) and the «Mister FLASH» logo are not drawn. Sim px.

STATUS: drawn (E20's drawings, same shapes, own times and colour), overlay-checked (red outline) on every drawing.
Frames: 42.8667-43.3667 (12 drawings), 43.4000 empty (ref_frames lists 42.9333 on; the specks of the first drawing
at 42.8667/42.9000 are too small for it and were found on close grid crops; 42.8333 is empty).
What happens: see above.
How drawn: the drawings are E20's, taken by reference (ref_22809113_e20.DRAWINGS_core, the white core of the
spark): an overlay of every E20 drawing on its frame shifted by +0.8333 s (scratch el-22809113/e36/ov0833) shows the
same specks, spark, fork, dashes, zigzag and crackle cluster in the same places on the same cadence, so they are not
redrawn (a +0.9 s shift does not match). Only the colour differs: one white list, E20's core widened by 0.3 px
(the white strokes are a little wider than E20's core, much thinner than its cyan rim), no rim, no glow.
What is checked: each E20 drawing's outline against its own E36 frame (ref_overlay, scale 1.4 over the whole box and
scale 3 on the spark and the cluster), and the last specks (43.3333, 43.3667) and the empty 43.4000 on close crops.
Not captured: the faint grey edge of the white lines is antialiasing only; specks under ~1 px; two tiny extra specks
near 503,175 at 43.3333."""
import ref_22809113_e20 as _E20

TIMES = [42.8667, 42.9333, 43.0, 43.0333, 43.0667, 43.1, 43.1667, 43.2, 43.2333, 43.2667, 43.3333, 43.3667, 43.4]


def _white(items, by=0.3):
    out = []
    for it in items:
        if it[0] == "s":
            out.append(("s", it[1], [w + by for w in it[2]]))
        elif it[0] == "d":
            out.append(("d", it[1], it[2], it[3] + by, it[4] + by, it[5]))
        else:
            out.append(it)
    return out


DRAWINGS = [_white(d) for d in _E20.DRAWINGS_core]

COLOURS = {"DRAWINGS": "#ffffff"}
STYLE = "flat"
GLOW = None
