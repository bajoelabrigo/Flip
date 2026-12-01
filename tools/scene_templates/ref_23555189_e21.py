"""23555189 E21 (Transicion: mancha blanca y celeste, the amplifier to plain sky blue), drawing by drawing. Sim px.
--box 0,0,640,360. 30 fps, on ones.
STATUS: done -- 32 drawings, frames 1730-1761 (57.67-58.70 s); the last ones are the plain sky-blue page that E22
starts on. Starts at 1730 (1729 is clean amplifier footage, 1730 has the white tongue at the bottom-left corner).
What happens: it is E03's blob (the same white tongue -> wavy strand -> full flood with dark footage drops) used as
two layers, as E10: white from the bottom left at 1730, and at 1738 the SKY-BLUE layer, which is the same blob
FLIPPED left to right (from the bottom-right corner: its strand curls up to the top left at 1741, then it floods,
the white left as wavy bays and a trail of drops on a diagonal, 1747-1756). The blue stays: from 1758 the screen is
plain sky blue (the next shot is E22's sky-blue background).
How it is drawn: NOT redrawn -- our own hand-read E03 numbers through E10's _blob (blob s frames after a layer
starts = E03 frame 180+s, E03's footage holes as this blob's holes, E03's next-shot tongue dropped); the blue layer
is those numbers flipped (ref_mirror._flip_item, x -> 640-x). White shows its blob minus the blue one. Checked by
overlay: the white tongue of 1733 lies on blob s=3 (E03 unflipped); the blue strand of 1741 lies on the FLIPPED
blob s=3 (unflipped stages 0-5 do not fit); every 3rd frame 1732-1759 compared side by side in colour at 0.4x
(the white bays, the drops and the footage holes match within ~4 px).
Lists: DRAWINGS (white #ffffff), DRAWINGS_blue (sky blue #6fd0f6, in front); the amplifier showing through is a hole.
Not captured: per-layer differences from E03 under ~4 px; at 1759 the white curl in the middle is E22's (not here);
specks under ~1 px.
"""
import ref_23555189_e10 as _E10
from ref_mirror import _flip_item


def S(pts, hws):
    return ("s", pts, hws)


def D(cx, cy, rx, ry, ang=0.0):
    return ("d", cx, cy, rx, ry, ang)


def HS(pts, hws):
    return ("hs", pts, hws)


def HD(cx, cy, rx, ry, ang=0.0):
    return ("hd", cx, cy, rx, ry, ang)


def P(pts):
    return ("p", pts)


def HP(pts):
    return ("hp", pts)


PAGE = _E10.PAGE
_neg = _E10._neg


def _mirrored(b):
    """E03's blob flipped left to right (the sky-blue layer comes from the bottom-right corner)."""
    if b[0] == "none":
        return b
    return (b[0],) + tuple([_flip_item(it) for it in part] for part in b[1:])


def _full(a):
    return list(a[1]) if a[0] == "tongue" else [P(PAGE)] + a[1] + a[2]


def _minus(a, b):
    """Blob a minus blob b (b in front): as E10's _layer, with b already chosen (mirrored or not)."""
    if a[0] == "none":
        return []
    if b[0] == "none":
        return _full(a)
    if b[0] == "tongue":
        return _full(a) + [_neg(it) for it in b[1]]
    res = [_neg(it) for it in b[1]] + [_neg(it) for it in b[2]] + a[1] + a[2]
    return res if b[1] else []


OFF_W, OFF_B = 1730, 1738
FRAMES = list(range(1730, 1762))
DRAWINGS, DRAWINGS_blue = [], []
for _f in FRAMES:
    _w = _E10._blob(_f - OFF_W)
    _b = _mirrored(_E10._blob(_f - OFF_B))
    DRAWINGS.append(_minus(_w, _b))
    DRAWINGS_blue.append(_full(_b) if _b[0] != "none" else [])

TIMES = [round(f / 30.0, 4) for f in FRAMES]
ORDER = ["DRAWINGS", "DRAWINGS_blue"]
COLOURS = {"DRAWINGS": "#ffffff", "DRAWINGS_blue": "#6fd0f6"}
STYLE = "flat"
