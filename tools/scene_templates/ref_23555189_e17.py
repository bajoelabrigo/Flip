"""23555189 E17 (Transicion: mancha blanca desde la derecha). Sim px. --box 0,0,640,360. 30 fps, on ones.
STATUS: done -- frames 1462-1494 (48.7333-49.80 s), the last one empty. NOT redrawn: built from E03's hand-read numbers, like E10.
The repeat is NOT a plain mirror of E03 all through: the WHITE is E03's blob flipped left to right (ref_mirror.flip),
but the next shot (the rooftop) cuts in from the bottom LEFT as E03's blob unflipped (the same tongue -> hook -> wavy strand
-> flood), 9 frames after the white. So, as in E10 (_blob, _layer from ref_23555189_e10.py): the white shows
its flipped blob (E03 frame 180 + s, with E03's old-footage holes flipped) minus the next shot's blob (unflipped).
Offsets: white = E03 + 1282 frames (blob s = frame - 1462); next shot = E03 + 1291 (s = frame - 1471).
Starts: white 1462 by eye (1461 clean yellow wall, 1462 the band at the bottom-right corner); the rooftop 1471 (1471 its
band at the bottom left, 1472 the hook, 1474 the wide band; 1470 tried: one frame early). Checked with the red
outline on E17's own frames: 1463-1472 (start), 1473-1478 (0.7x), 1479-1492 (end, 0.6x): within ~2-5 px; the
yellow wall holes and the rooftop follow it.
Adjusted: E03's ring at (480,152) (E02's exit) dropped. Footage (old and new shot) is always a hole.
Not captured: E10's approximation (the late white pieces come from E03's hole pattern, within ~5 px); specks.
"""
import ref_mirror as _M
from ref_23555189_e10 import _blob, _neg, PAGE


def _no_ring(d):
    """E03's thin ring at (480,152) on 187-188 is E02's exit (the title popping); it is not in this repeat."""
    return [it for it in d if not (it[0] == "s" and tuple(it[1][0]) in ((494, 152), (146, 152)))]


def P(pts):
    return ("p", pts)


def _flipb(b):
    if b[0] == "none":
        return b
    if b[0] == "tongue":
        return ("tongue", _M.flip([b[1]])[0])
    return ("page", _M.flip([b[1]])[0], _M.flip([b[2]])[0])


def _layer(a, b):
    """What the white shows: its blob a minus the next shot's blob b (the next shot is a hole)."""
    if a[0] == "none":
        return []
    out = list(a[1]) if a[0] == "tongue" else [P(PAGE)] + a[1] + a[2]
    if b[0] == "none":
        return out
    if b[0] == "tongue":
        return out + [_neg(it) for it in b[1]]
    res = [_neg(it) for it in b[1]] + [_neg(it) for it in b[2]] + (a[1] + a[2] if a[0] == "page" else [])
    return res if b[1] else []


OFF_W, OFF_N = 1462, 1471   # white blob (E03 flipped) starts / next shot's blob (E03 unflipped) starts
FRAMES = list(range(OFF_W, OFF_N + 30))
DRAWINGS = [_no_ring(_layer(_flipb(_blob(f - OFF_W)), _blob(f - OFF_N))) for f in FRAMES]
while FRAMES and not DRAWINGS[-1] and not DRAWINGS[-2]:
    FRAMES.pop(); DRAWINGS.pop()
TIMES = [round(f / 30.0, 4) for f in FRAMES]
ORDER = ["DRAWINGS"]
COLOURS = {"DRAWINGS": "#ffffff"}
STYLE = "flat"
