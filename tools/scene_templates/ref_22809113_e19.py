"""22809113 E19 (Energía: estrella blanca y ovillo -- E18 again, one second later, in plain white with black marks and
no glow: a tiny white star flickers in at the centre (41.07), opens into a star of thick rays (41.10-41.20) that grow
long and thin (41.23), collapses to a white dot (41.27-41.30) that swells into an oval (41.33), a white ball with four
black marks (41.37) and a big white ball with four black marks and white curls (41.40); it bursts into a white
tangle of looping arcs with an X in the middle (41.43-41.47) that breaks into loose squiggles (41.50-41.63), shrinks
to short dashes (41.67-41.73) and fades to specks (41.77-41.80)), drawing by drawing: 19 drawings + 1 empty (41.0667 s
on, 24 drawings a second inside 30 fps, the held frames falling on other drawings than in E18). --box 220,90,420,280.
The backdrop (watermark lettering) is not drawn. Sim px.

STATUS: drawn (E18's drawings, same shapes, own times and colours), overlay-checked (red outline) on every drawing.
Frames: 41.0667-41.8000 (19 drawings, held frames 41.1333, 41.3000, 41.4667, 41.6333), 41.8333 empty.
What happens: see above.
How drawn: the drawings are E18's, taken by reference (ref_22809113_e18.DRAWINGS_core): an overlay of every E18
drawing on its E19 frame (scratch el-22809113/e18/ov18on19) shows the same star rays, dot, oval, ball marks and
crackle strokes in the same places, so they are not redrawn. Only the colours differ: one white list, the core
widened by 0.6 px (the white strokes here sit between E18's white core and its cyan rim in width); the marks of
both balls are black (holes, all four, no rim edge), no glow.
What is checked: each E18 drawing's outline against its own E19 frame (ref_overlay, scale 2.5).
Not captured: the faint grey edge of the white lines is antialiasing only; the hair-thin specks under ~1 px."""
import ref_22809113_e18 as _E18

TIMES = [41.0667, 41.1, 41.1667, 41.2, 41.2333, 41.2667, 41.3333, 41.3667, 41.4, 41.4333, 41.5, 41.5333, 41.5667,
         41.6, 41.6667, 41.7, 41.7333, 41.7667, 41.8, 41.8333]


def _white(items, by=0.6):
    """E18's white core, widened a little; holes kept the size of the core's (black marks, no cyan edge)"""
    out = []
    for it in items:
        if it[0] == "s":
            out.append(("s", it[1], [w + by for w in it[2]]))
        elif it[0] == "d":
            out.append(("d", it[1], it[2], it[3] + by, it[4] + by, it[5]))
        else:
            out.append(it)
    return out


DRAWINGS = [_white(d) for d in _E18.DRAWINGS_core]

COLOURS = {"DRAWINGS": "#ffffff"}
STYLE = "flat"
GLOW = None
