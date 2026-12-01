"""23555189 E13 (Transicion: mancha que destapa, white to the mountains), drawing by drawing. Sim px.
--box 0,0,640,360. 30 fps, on ones.
STATUS: done -- 23 drawings, frames 1156-1178 (38.533-39.267 s), the last one empty.
It matches E03's second half frame for frame (E03 188 = 1156, offset 968; 188-209 laid over 1156-1177 on the red
outline at 0.75x, all of them within ~2-4 px): the same dark tongue, S curl, arm and white drops, so E03's numbers
are reused, not redrawn. What differs: here the screen is plain white before, so E03's peach/beach holes (the top
peach waves and drips, the right peach, the beach knob at the bottom and the peach drops) are left white; only the
dark-shot hole (the mountains here) and the white pieces/drops are kept. E03's last ring of E02 (188) is dropped.
The last white drops vanish at 1178, three frames sooner than E03's (213).
List: DRAWINGS (#ffffff, flat). The mountains showing through are the hole.
Not captured: tiny pink/grey dashes over the white at 1156-1158 (the end of E12's swirl); specks under ~1 px.
The white dashed arcs and strands on the centre left from 1162 are E14's (the title liquid), not drawn here.
"""
import ref_23555189_e03 as _e03

OFF = 968   # E03 frame 188 = E13 frame 1156 (38.533 s)

FRAMES = []
DRAWINGS = []


# index of the dark-shot hole in each E03 drawing 188-198 (the rest of E03's holes are the peach/beach, white here)
DARK = {188: 4, 189: 4, 190: 4, 191: 5, 192: 5, 193: 5, 194: 5, 195: 4, 196: 4, 197: 6, 198: 4}


def _keep(f, d):
    if f in DARK:
        return [d[0], d[DARK[f]]] + [it for it in d[1:] if it[0] in ("p", "d")]
    # E03's beach knob hole at the bottom (x 440-495, y > 325) is white here
    return [it for it in d if not (it[0] == "hp" and min(q[1] for q in it[1]) > 320)]

for _f, _d in zip(_e03.FRAMES, _e03.DRAWINGS):
    if 188 <= _f <= 209:
        FRAMES.append(_f + OFF)
        DRAWINGS.append(_keep(_f, _d))
FRAMES.append(1178)   # the last drops are gone two frames sooner than in E03
DRAWINGS.append([])

TIMES = [round(f / 30.0, 4) for f in FRAMES]
COLOURS = {"DRAWINGS": "#ffffff"}
STYLE = "flat"
