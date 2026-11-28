"""38264631 E31 (Energía: arco cian, catálogo arriba a la izquierda -- between the tile's whips (E28) and star
flashes (E29): a cyan crescent with a white core rises from (102, 113) to (198, 59); it swings over into a high arc
from (39, 78) to (170, 58) with a thin streak below its right end; it drops into a big U from (46, 71) down to
(140, 121) and out to (260, 110), with a thin streak above the left end; the U goes out leaving a thin line at the
bottom (184-255, 113-120) and a speck of the left streak, which shrink while E29's first stars flash), drawing by
drawing: a 59-frame loop (passes from 912 and 971) of 5 drawings on twos (loop offsets 0, 2, 4, 6, 8; offset 6 is
E29's offset 0), read by eye off 2.5x grids of frames 912-921 (the first pass) and written by hand; empty from
offset 10.
Lists (back to front): DRAWINGS = the cyan body; DRAWINGS_core = the white core. Cyan halo = GLOW.
--box 20,40,260,150. Sim px.

Not captured: the soft cyan halo (left to GLOW). The white curled strokes at (205-250, 110-150) in frames 910-915
are not part of this arc (not drawn here)."""


def S(pts, hws):
    return ("s", pts, hws)


def D(cx, cy, rx, ry, ang=0.0):
    return ("d", cx, cy, rx, ry, ang)


def HS(pts, hws):
    return ("hs", pts, hws)


def HD(cx, cy, rx, ry, ang=0.0):
    return ("hd", cx, cy, rx, ry, ang)


def P(outline):
    return ("p", outline)


def HP(outline):
    return ("hp", outline)


_LOOP = [
    # 0  912-913  the crescent rises
    (0, {"cyan": [S([(102, 113.5), (110, 104), (120, 94.5), (130, 86), (140, 79), (150, 73), (160, 68), (170, 64),
                     (180, 61), (190, 59.5), (198, 59)], [0.5, 2, 3, 3.5, 3.5, 3.5, 3, 2.8, 2.2, 1.5, 0.5])],
         "core": [S([(104, 111.5), (110, 104.5), (120, 95), (130, 86.5), (140, 79.5), (150, 73.5), (160, 68.5),
                     (170, 64.5), (180, 61.5), (190, 59.8), (196, 59.2)], [0.3, 1, 1.6, 1.9, 1.9, 1.9, 1.6, 1.5,
                                                                         1.1, 0.7, 0.2])]}),
    # 1  914-915  a high arc over the top, a thin streak under its right end
    (2, {"cyan": [S([(39, 78), (50, 68), (60, 60.5), (70, 55), (80, 50.5), (90, 47.5), (100, 46), (110, 45.5), (120, 46),
                     (130, 47.5), (140, 50), (150, 52.5), (160, 55), (170, 58)],
                    [0.5, 2, 3, 3.5, 3.8, 4, 4.2, 4.2, 4, 3.6, 3, 2.3, 1.4, 0.4]),
                  S([(138, 79), (150, 73), (162, 67.5), (175, 62.5), (187, 59)], [0.3, 1.2, 1.5, 1.2, 0.3])],
         "core": [S([(41, 76.5), (50, 68.5), (60, 61.2), (70, 56), (80, 51.5), (90, 48.5), (100, 47), (110, 46.6),
                     (120, 47), (130, 48.5), (140, 51), (150, 53.3), (160, 55.6), (168, 57.8)],
                    [0.3, 1, 1.7, 2.2, 2.6, 2.9, 3, 3, 2.8, 2.4, 1.9, 1.3, 0.7, 0.2]),
                  S([(139, 78.5), (150, 73), (162, 67.5), (175, 62.5), (186, 59.2)], [0.2, 0.7, 0.9, 0.7, 0.2])]}),
    # 2  916-917  the big U, a thin streak above its left end, a small one at the top right
    (4, {"cyan": [S([(46, 71), (60, 90), (80, 106), (100, 114), (120, 119), (140, 121), (160, 122), (180, 121),
                     (200, 119), (220, 116), (240, 113), (260, 110.5)],
                    [0.5, 2, 3, 3.5, 4, 4.3, 4.3, 4, 3.5, 2.8, 1.8, 0.4]),
                  S([(55, 68), (65, 61), (75, 56), (88, 51.5), (100, 48.8)], [0.4, 1.5, 1.8, 1.2, 0.2]),
                  S([(168, 63), (176, 60), (184, 58)], [0.3, 1, 0.2])],
         "core": [S([(48, 73.5), (60, 90.5), (80, 106.5), (100, 114.5), (120, 119.5), (140, 121.5), (160, 122.3),
                     (180, 121.3), (200, 119.3), (220, 116.2), (240, 113.1), (257, 110.8)],
                    [0.3, 1, 1.7, 2.1, 2.4, 2.6, 2.6, 2.4, 2.1, 1.6, 1, 0.2]),
                  S([(56, 67.5), (65, 61.2), (75, 56.2), (88, 51.6), (99, 49)], [0.2, 0.8, 1, 0.6, 0.1]),
                  S([(169, 62.6), (176, 60), (183, 58.2)], [0.2, 0.5, 0.1])]}),
    # 3  918-919  the U is gone: a thin line at the bottom and a speck of the left streak (E29 offsets 0-1)
    (6, {"cyan": [S([(184, 120.5), (200, 119.5), (220, 118), (240, 115.5), (255, 113)], [0.3, 1, 1.5, 1.5, 0.4]),
                  S([(58, 67), (64, 62.5), (70, 59)], [0.3, 0.9, 0.2])],
         "core": [S([(185, 120.4), (200, 119.5), (220, 118), (240, 115.5), (254, 113.1)], [0.2, 0.5, 0.8, 0.8, 0.2]),
                  S([(59, 66.4), (64, 62.6), (69, 59.4)], [0.1, 0.4, 0.1])]}),
    # 4  920-921  only a short piece of the line is left (E29 offsets 2-3)
    (8, {"cyan": [S([(236, 116), (243, 115.2), (251, 114.4)], [0.3, 0.9, 0.3])],
         "core": [S([(237, 115.9), (243, 115.2), (250, 114.5)], [0.1, 0.4, 0.1])]}),
]

_STARTS = [912, 971]
_SEQ = []
for _s in _STARTS:
    for _off, _d in _LOOP:
        _SEQ.append((_s + _off, _d))
    _SEQ.append((_s + 10, {}))
FRAMES = [f for f, _ in _SEQ]
TIMES = [round(f / 30.0, 4) for f in FRAMES]


def _list(key):
    return [list(d.get(key, [])) for _, d in _SEQ]


DRAWINGS = _list("cyan")
DRAWINGS_core = _list("core")

COLOURS = {"DRAWINGS": "#3fd8f2", "DRAWINGS_core": "#ffffff"}
STYLE = "flat"
GLOW = ("#28c8f0", 10, 0.75)
