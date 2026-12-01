"""23555189 E19 (Transicion: remolino blanco, rooftop to the amplifier). Sim px. --box 0,0,640,360. 30 fps.
STATUS: done (reuse) -- 27 drawings, frames 1593-1633 (53.10-54.4333 s), the last one empty. NOT redrawn: E06's own
hand-read drawings (ref_23555189_e06.py) at +1000 frames, same place (DX = DY = 0). First frame 1593 by eye on a
sheet (1592 clean rooftop, 1593 the comma at (317-330, 163-193) = E06 593's, 1593-1594 hold, 1595 the fingers).
Checked with the red outline on E19's own frames: 1593-1599 at 1.4x (start: within ~2 px), 1603-1631 at 0.47x.
Differs (not adjusted, needs a hand pass if wanted): from ~1607 the gaps between the arms are not E06's -- over the
dark rooftop the arms read clearly as separate curved bands with footage between them, where E06 (read over the pale
notebook, low contrast) has broader white areas; the outer outline and the timing (the amplifier window opens from
the centre at 1616-1622, dashes at the edges 1625-1631, gone 1633) follow. The white text bar at 1625+ is E20's title.
List: DRAWINGS (#ffffff, flat); footage is a hole.
"""
import ref_23555189_e06 as _E06

OFFSET = 1000          # frame = E06 frame + OFFSET
DX, DY = 0, 0           # where the swirl sits relative to E06 (sim px)


def _mv(it, dx, dy):
    k = it[0]
    if k in ("s", "hs", "p", "hp"):
        return (k, [(x + dx, y + dy) for x, y in it[1]]) + tuple(it[2:])
    if k in ("d", "hd"):
        return (k, it[1] + dx, it[2] + dy) + tuple(it[3:])
    return it


FRAMES = [f + OFFSET for f in _E06.FRAMES]
DRAWINGS = [[_mv(it, DX, DY) for it in d] for d in _E06.DRAWINGS]
TIMES = [round(f / 30.0, 4) for f in FRAMES]
ORDER = ["DRAWINGS"]
COLOURS = dict(_E06.COLOURS)
STYLE = _E06.STYLE
