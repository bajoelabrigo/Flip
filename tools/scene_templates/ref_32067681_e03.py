"""32067681 E03 (Explosión: estrella de cómic que deja un aro -- a small white spark over the dancer's head bursts
into a spiky comic star: yellow body, orange band and white rim, with white speed lines; it grows past the frame
top, opens a hole in the middle, turns into a ring of white and yellow crescents that thins out and goes), drawing
by drawing: 9 drawings every 1/30 s (8.9 s on, on twos at 60 fps), read by eye off a 1.5x grid and written by hand:
the tips of each star read one by one (the valleys between them put at a fraction of the tip distance by BURST),
rings as strokes. Three lists back to front: DRAWINGS = white rim, DRAWINGS_orange = orange band, DRAWINGS_yellow =
yellow body (the band and body are the rim drawn smaller round the same centre). --box 330,0,530,150. Sim px.

Text: none.

Not captured: the thin dark outline inside the ring (drawing 5), the exact uneven width of the orange band, specks
under ~1 px."""
import math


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


def BURST(cx, cy, tips, k=0.55, scale=1.0):
    """a spiky star: the tips read by eye, a valley between each two at k of their mean distance"""
    pts = []
    tips = sorted(tips, key=lambda p: math.atan2(p[1] - cy, p[0] - cx))
    n = len(tips)
    for i in range(n):
        x0, y0 = tips[i]
        x1, y1 = tips[(i + 1) % n]
        a0 = math.atan2(y0 - cy, x0 - cx)
        a1 = math.atan2(y1 - cy, x1 - cx)
        if a1 < a0:
            a1 += 2 * math.pi
        r0 = math.hypot(x0 - cx, y0 - cy)
        r1 = math.hypot(x1 - cx, y1 - cy)
        am, rm = (a0 + a1) / 2, k * (r0 + r1) / 2
        pts.append((cx + (x0 - cx) * scale, cy + (y0 - cy) * scale))
        pts.append((cx + math.cos(am) * rm * scale, cy + math.sin(am) * rm * scale))
    return P(pts)


TIMES = [round(8.9 + k / 30.0, 4) for k in range(9)]

# (centre, tips, valley fraction) of each star drawing
_STARS = {
    0: ((404, 58), [(397, 27), (423, 33), (437, 60), (423, 77), (403, 87), (383, 80), (373, 63), (385, 40)], 0.45),
    1: ((412, 62), [(391, 27), (414, 10), (437, 30), (454, 63), (441, 80), (421, 97), (394, 93), (371, 70),
                    (374, 50), (362, 92)], 0.68),
    2: ((405, 73), [(351, 27), (395, 7), (438, 20), (458, 67), (431, 93), (405, 127), (365, 123), (338, 93),
                    (351, 37)], 0.68),
    3: ((410, 67), [(343, 47), (370, 21), (417, 4), (470, 14), (497, 54), (463, 87), (450, 127), (403, 134),
                    (363, 114), (340, 77), (380, 148)], 0.68),
    4: ((412, 70), [(381, 7), (414, 2), (481, 2), (514, 67), (461, 101), (441, 141), (381, 134), (334, 77),
                    (347, 41)], 0.68),
}
_HOLES = {3: (410, 85, 40, 27, -0.15), 4: (414, 75, 40, 32, -0.2)}
_LINES = {
    0: [S([(432, 30), (446, 22)], [1.0, 0.8]), S([(372, 85), (360, 93)], [1.0, 0.8])],
    1: [S([(455, 42), (470, 38)], [1.2, 0.8]), S([(462, 85), (480, 95)], [1.2, 0.8]), S([(360, 30), (348, 22)], [1.0, 0.8])],
    2: [S([(470, 45), (492, 35)], [1.4, 0.8]), S([(470, 105), (492, 120)], [1.4, 0.8]), S([(338, 130), (330, 140)], [1.2, 0.8])],
    3: [S([(495, 100), (515, 115)], [1.5, 0.8]), S([(500, 25), (520, 15)], [1.5, 0.8]), S([(470, 140), (480, 150)], [1.2, 0.8])],
    4: [S([(495, 115), (515, 130)], [1.5, 0.8]), S([(495, 30), (520, 20)], [1.5, 0.8]), S([(470, 145), (478, 150)], [1.2, 0.8])],
}


def _star(i, scale, hole_grow):
    if i not in _STARS:
        return []
    (cx, cy), tips, k = _STARS[i]
    out = [BURST(cx, cy, tips, k, scale)]
    if i in _HOLES:
        hx, hy, rx, ry, a = _HOLES[i]
        out.append(HD(hx, hy, rx + hole_grow, ry + hole_grow, a))
    return out


DRAWINGS = [_star(i, 1.0, 0) + _LINES.get(i, []) for i in range(5)] + [
    # 5  a ring: white outside
    [D(421, 67, 57, 53), HD(421, 67, 45, 42), S([(512, 55), (530, 52)], [1.5, 0.8]), S([(490, 125), (505, 135)], [1.2, 0.8])],
    # 6  the ring breaks into crescents
    [S([(370, 40), (390, 25), (410, 17), (450, 20)], [1.0, 4, 5, 1.0]),
     S([(463, 33), (480, 48), (487, 67), (478, 88), (457, 100)], [1.0, 6, 8, 6, 1.0]),
     S([(430, 110), (405, 115), (383, 113)], [1.0, 4, 1.0]),
     S([(363, 55), (358, 75), (362, 95), (370, 105)], [1.0, 5, 5, 1.0]),
     S([(397, 55), (412, 44), (437, 42)], [1.0, 4, 1.0]),
     S([(386, 85), (393, 80)], [1.0, 2]),
     S([(495, 60), (512, 58)], [1.2, 0.8])],
    # 7  thin white crescents
    [S([(381, 25), (405, 14), (434, 16)], [1.0, 3, 1.0]),
     S([(470, 55), (487, 75), (490, 95), (478, 108)], [1.0, 3.5, 3, 1.0]),
     S([(362, 60), (355, 80), (357, 98), (368, 108)], [1.0, 3, 3, 1.0]),
     S([(421, 112), (441, 116)], [1.0, 1.5]),
     S([(374, 50), (382, 42), (394, 40)], [1.0, 2.5, 1.0]),
     S([(407, 45), (420, 40), (434, 42)], [1.0, 2.5, 1.0]),
     S([(514, 50), (527, 53)], [1.2, 0.8])],
    # 8  last hairlines
    [S([(394, 17), (415, 8), (441, 12)], [1.0, 2.5, 1.0]),
     S([(493, 57), (498, 75), (490, 93)], [1.0, 2.5, 1.0]),
     S([(352, 80), (358, 100), (371, 117)], [1.0, 2.5, 1.0]),
     S([(371, 43), (380, 38), (394, 37)], [1.0, 2, 1.0]),
     S([(415, 42), (426, 40), (438, 42)], [1.0, 2, 1.0]),
     S([(458, 100), (468, 93), (475, 87)], [1.0, 2, 1.0])],
]

DRAWINGS_orange = [_star(i, 0.86, 5) for i in range(5)] + [
    [D(421, 67, 53, 49), HD(421, 67, 48, 45)],
    [S([(465, 38), (479, 52), (484, 67), (476, 85), (460, 96)], [1.0, 4.5, 6, 4.5, 1.0]),
     S([(365, 62), (361, 78), (365, 95)], [1.0, 3, 1.0])],
    [S([(358, 72), (357, 90), (363, 102)], [1.0, 1.5, 1.0])],
    [],
]

DRAWINGS_yellow = [[D(404, 58, 7, 6)]] + [_star(i, 0.74, 10) for i in range(1, 5)] + [
    [],
    [S([(468, 44), (478, 56), (481, 68), (474, 82), (463, 91)], [1.0, 2.5, 3.5, 2.5, 1.0])],
    [],
    [],
]

COLOURS = {"DRAWINGS": "#ffffff", "DRAWINGS_orange": "#f07a12", "DRAWINGS_yellow": "#fff200"}
STYLE = "flat"
GLOW = None
