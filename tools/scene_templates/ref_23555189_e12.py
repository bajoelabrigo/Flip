"""23555189 E12 (Transicion: remolino blanco, papers to white). Sim px. --box 0,0,640,360. 30 fps.
STATUS: done -- 18 drawings, frames 1129-1157 (37.6333-38.5667 s), the last one empty. Start by eye: 1128 clean
papers, 1129 the comma (= E06 593), 1130 holds, 1131 the fingers (= E06 595): E06 + 536 frames.
Reused 1129-1149 (E06 593-613): E06's hand-read drawings, but the swirl sits lower right and a little bigger: moved
by (+12, +10) and scaled 1.04 about E06's comma (325,181) (found on red-outline checks at 1.1-1.4x of 1129-1137:
unmoved it was 10-13 px up-left; scaled 1.15 about (270,125) it was still ~8 px short on the right and bottom; now
within ~2-4 px).
Adjusted by hand (E12 does not reveal the next shot, it ends WHITE): 1143-1149 E06's blue-wall centre hole is
replaced by the pink hook of the papers that shows there (hand-read at 1.5x on 1143, 1147, 1151; 1145 and 1149 the
mean); 1151-1156 the page is all white but the shrinking hook and one or two pink dashes (hand-read at 1.5x); 1157
empty -- from there the white page and the mountains cutting in are E13 (ref_23555189_e13.py, other module).
Checked: 1129-1137 at 1.1x, 1141-1157 at 0.47x with the red outline (the hook follows within ~3 px).
Not captured: the grey shading of the white arms over the light-grey desk (body, drawn white); a few thin pink
dashes at the bottom on 1149-1151; the outer arms over the pale desk are E06's (low contrast, not re-read).
List: DRAWINGS (#ffffff, flat); the papers are holes.
"""
import ref_23555189_e06 as _E06

OFFSET = 536          # frame = E06 frame + OFFSET
CX, CY, K, DX, DY = 325.0, 181.0, 1.04, 12.0, 10.0   # E12's swirl = E06's scaled by K about (CX, CY), moved by (DX, DY)


def P(pts):
    return ("p", pts)


def _sc(it):
    k = it[0]
    f = lambda x, y: (round(CX + DX + K * (x - CX), 1), round(CY + DY + K * (y - CY), 1))
    if k in ("s", "hs"):
        return (k, [f(x, y) for x, y in it[1]], [round(h * K, 2) for h in it[2]]) + tuple(it[3:])
    if k in ("p", "hp"):
        if it[1] and min(x for x, _ in it[1]) <= -14 and max(x for x, _ in it[1]) >= 654:
            return it   # the whole page stays the whole page
        return (k, [f(x, y) for x, y in it[1]]) + tuple(it[2:])
    if k in ("d", "hd"):
        return (k,) + f(it[1], it[2]) + (round(it[3] * K, 2), round(it[4] * K, 2)) + tuple(it[5:])
    return it


def HP(pts):
    return ("hp", pts)


def HS(pts, hws):
    return ("hs", pts, hws)


PAGE = [(-14, -14), (654, -14), (654, 374), (-14, 374)]

FRAMES, DRAWINGS = [], []
for _f, _d in zip(_E06.FRAMES, _E06.DRAWINGS):
    if _f + OFFSET <= 1149:   # E06 593-613; from 614 E06 opens onto the blue wall, E12 does not
        FRAMES.append(_f + OFFSET)
        DRAWINGS.append([_sc(it) for it in _d])

# The centre: E06's blue wall crescent/window (607-613) is here only a pink hook of the papers (a hole) that thins
# and shrinks while everything else turns white. Hand-read at 1.5x (1143, 1147, 1151; 1145 and 1149 are the mean of
# their neighbours, same point order: knob top, knob left, knob bottom, band underside, outer edge up to the tip,
# inner edge back down, the notch).
_H1143 = [(310, 173), (290, 203), (307, 237), (340, 243), (380, 233), (413, 203), (437, 160), (447, 120), (450, 80),
          (448, 45), (440, 38), (432, 60), (433, 100), (423, 147), (400, 180), (367, 197), (333, 205), (330, 200),
          (320, 176)]
_H1147 = [(320, 183), (303, 203), (313, 233), (340, 241), (387, 227), (420, 193), (440, 140), (450, 87), (453, 60),
          (450, 45), (444, 40), (443, 60), (437, 113), (420, 160), (387, 190), (353, 200), (330, 205), (327, 193),
          (330, 187)]
_H1151 = [(327, 197), (317, 210), (330, 235), (360, 239), (400, 220), (423, 193), (437, 147), (440, 123), (442, 105),
          (443, 95), (441, 100), (438, 115), (433, 140), (413, 183), (380, 200), (347, 205), (330, 203), (328, 200),
          (330, 199)]


def _mean(a, b):
    return [((x0 + x1) / 2, (y0 + y1) / 2) for (x0, y0), (x1, y1) in zip(a, b)]


_HOOK = {1143: _H1143, 1145: _mean(_H1143, _H1147), 1147: _H1147, 1149: _mean(_H1147, _H1151)}


def _is_centre(it):
    if it[0] != "hp":
        return False
    xs = [x for x, _ in it[1]]
    ys = [y for _, y in it[1]]
    return min(xs) > 150 and max(xs) < 470 and min(ys) > 50 and max(ys) < 270 and max(xs) - min(xs) > 150


for _i, _f in enumerate(FRAMES):
    if _f in _HOOK:
        DRAWINGS[_i] = [it for it in DRAWINGS[_i] if not _is_centre(it)] + [HP(_HOOK[_f])]

# 1151-1156: all white but the hook (hand-read at 1.5x) and a dash or two; 1157 empty: from there the white page with
# the mountains cutting in is E13 (ref_23555189_e13.py)
for _f, _d in (
        (1151, [P(PAGE), HP(_H1151)]),
        (1153, [P(PAGE), HP([(327, 203), (321, 213), (330, 227), (360, 230), (393, 213), (403, 200), (387, 203),
                             (353, 208), (330, 205)]),
                HS([(437, 152), (426, 175), (416, 192)], [0.8, 2.5, 0.8])]),
        (1154, [P(PAGE), HP([(330, 205), (326, 214), (333, 220), (360, 225), (387, 213), (420, 187), (387, 203),
                             (353, 210), (333, 208)]),
                HS([(434, 150), (428, 162), (422, 174)], [0.6, 2.0, 0.6]),
                HS([(447, 93), (447, 102), (446, 110)], [0.5, 1.5, 0.5])]),
        (1155, [P(PAGE), HP([(330, 205), (333, 214), (347, 223), (380, 221), (407, 200), (420, 185), (387, 197),
                             (353, 208), (333, 207)]),
                HS([(437, 150), (432, 162), (427, 173)], [0.5, 1.8, 0.5])]),
        (1156, [P(PAGE), HP([(335, 208), (350, 218), (380, 217), (410, 197), (390, 203), (355, 211), (338, 210)])]),
        (1157, [])):
    FRAMES.append(_f)
    DRAWINGS.append(_d)
TIMES = [round(f / 30.0, 4) for f in FRAMES]
ORDER = ["DRAWINGS"]
COLOURS = dict(_E06.COLOURS)
STYLE = _E06.STYLE
