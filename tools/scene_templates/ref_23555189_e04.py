"""23555189 E04 (Transicion: mancha blanca desde la derecha). Sim px. --box 0,0,640,360. 30 fps, on ones.
STATUS: done -- frames 408-447 (13.60-14.90 s), the last one empty. NOT redrawn: built from E03's hand-read numbers, like E10.
The repeat is NOT a plain mirror of E03 all through: the WHITE is E03's blob flipped left to right (ref_mirror.flip),
but the next shot (the pink desk) cuts in from the bottom LEFT as E03's blob unflipped (the same tongue -> hook -> wavy strand
-> flood), 16 frames after the white. So, as in E10 (_blob, _layer from ref_23555189_e10.py): the white shows
its flipped blob (E03 frame 180 + s, with E03's old-footage holes flipped) minus the next shot's blob (unflipped).
Offsets: white = E03 + 228 frames (blob s = frame - 408); next shot = E03 + 244 (s = frame - 424).
Starts: white 408 by eye (407 clean catalogue, 408 the band at the bottom-right corner, 409 the hook); the desk 424 (424 its
band at the bottom-left corner, 425 the hook, 427 the wide band). Checked with the red outline on E04's own frames:
408-416 (start), 418-428 (the flood and the desk's tongue), 430-445 (end, 0.47x-0.6x): within ~2-6 px; the white
leaving off the right (434-440) follows the reference's pale white region.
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


OFF_W, OFF_N = 408, 424   # white blob (E03 flipped) starts / next shot's blob (E03 unflipped) starts
FRAMES = list(range(OFF_W, OFF_N + 30))
DRAWINGS = [_no_ring(_layer(_flipb(_blob(f - OFF_W)), _blob(f - OFF_N))) for f in FRAMES]
while FRAMES and not DRAWINGS[-1] and not DRAWINGS[-2]:
    FRAMES.pop(); DRAWINGS.pop()
TIMES = [round(f / 30.0, 4) for f in FRAMES]
ORDER = ["DRAWINGS"]
COLOURS = {"DRAWINGS": "#ffffff"}
STYLE = "flat"
