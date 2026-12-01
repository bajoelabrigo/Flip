"""23555189 E15 (Transicion: mancha blanca, mountains to the yellow wall). Sim px. --box 0,0,640,360. 30 fps, on ones.
STATUS: done -- 35 drawings, frames 1332-1366 (44.40-45.5333 s), the last one empty. NOT redrawn: E03's own
hand-read drawings (ref_23555189_e03.py) shifted by +1152 frames (E03 180 -> E15 1332). First frame 1332 by eye on a
10-frame sheet (1331 clean mountains, 1332 the white band at the bottom-left corner, 1333 the hook, 1334 the strand).
Checked with the red outline of our drawing on E15's own frames: 1332-1339 (start, 0.4x), 1339-1340 (1.6x), 1341,
1344, 1347 (middle), 1350-1359 (end, 0.65x): the outline follows the white within ~2-5 px everywhere (1339's right
edge ~8 px right of the reference's).
Adjusted: E03's thin white ring at (480,152) on 187-188 (E02's exit) is not in E15 -- removed.
List: DRAWINGS (#ffffff, flat); the mountains and the yellow wall are holes.
"""
import ref_23555189_e03 as _E03


def _no_ring(d):
    """E03's thin ring at (480,152) on 187-188 is E02's exit (the title popping); it is not in this repeat."""
    return [it for it in d if not (it[0] == "s" and tuple(it[1][0]) in ((494, 152), (146, 152)))]

OFFSET = 1332 - 180   # E15 frame = E03 frame + OFFSET
FRAMES = [f + OFFSET for f in _E03.FRAMES]
TIMES = [round(f / 30.0, 4) for f in FRAMES]
DRAWINGS = [_no_ring(d) for d in _E03.DRAWINGS]
ORDER = ["DRAWINGS"]
COLOURS = dict(_E03.COLOURS)
STYLE = _E03.STYLE
