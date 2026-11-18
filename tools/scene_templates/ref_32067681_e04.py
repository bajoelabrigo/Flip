"""32067681 E04 (Explosión: segunda estrella de cómic -- at the left, over the dancer in red, a white spark opens
into a spiky comic star (yellow body, orange band, white rim, white rays), grows past the frame's top-left corner,
opens a hole, becomes a ring of white crescents with orange inside and thins out), drawing by drawing: 8 drawings
every 1/30 s (9.3333 s on, on twos at 60 fps), read by eye off a 1x grid and written by hand (tips read one by one,
valleys by BURST, rings as strokes). Three lists back to front: DRAWINGS = white rim, DRAWINGS_orange = orange band,
DRAWINGS_yellow = yellow body. Same make as E03. --box 0,0,300,200. Sim px.

Text: none.

Not captured: the white-orange speed streak at the bottom right just before (9.27-9.3 s), the uneven width of the
band, specks under ~1 px."""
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


TIMES = [round(9.3333 + k / 30.0, 4) for k in range(8)]

_STARS = {
    0: ((82, 90), [(82, 40), (112, 50), (137, 95), (122, 130), (92, 140), (32, 140), (22, 75), (52, 65)], 0.5),
    1: ((88, 90), [(78, 10), (133, 45), (163, 75), (178, 130), (138, 150), (108, 195), (48, 160), (8, 100),
                   (23, 40)], 0.62),
    2: ((80, 86), [(100, 1), (160, 16), (215, 60), (200, 105), (180, 156), (130, 196), (60, 176), (-20, 126),
                   (0, 26)], 0.7),
    3: ((115, 110), [(126, 1), (216, 36), (296, 86), (256, 166), (166, 196), (26, 126), (26, 21)], 0.72),
    4: ((150, 105), [(152, 1), (292, 16), (282, 156), (192, 196), (12, 126), (32, 6)], 0.75),
}
_HOLES = {3: (88, 122, 45, 42, 0.0), 4: (100, 125, 55, 58, 0.0)}
_LINES = {
    0: [S([(42, 150), (18, 180)], [2, 0.8]), S([(140, 62), (160, 52)], [1.5, 0.8]), S([(140, 120), (160, 128)], [1.5, 0.8])],
    1: [S([(190, 105), (215, 110)], [1.8, 0.8]), S([(180, 160), (205, 175)], [1.8, 0.8])],
    2: [S([(230, 125), (262, 132)], [2, 0.8]), S([(215, 175), (240, 190)], [2, 0.8])],
    3: [S([(250, 120), (285, 125)], [2, 0.8])],
    4: [],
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
    # 5  a ring of crescents
    [S([(30, 15), (10, 60), (3, 110), (15, 160), (40, 192)], [1.0, 6, 8, 6, 1.0]),
     S([(170, 10), (215, 45), (232, 100), (220, 160), (190, 195)], [1.0, 7, 9, 7, 1.0]),
     S([(55, 45), (45, 80), (50, 120)], [1.0, 5, 1.0]),
     S([(60, 192), (100, 198), (140, 194)], [1.0, 4, 1.0]),
     S([(235, 90), (265, 92)], [1.5, 0.8])],
    # 6  thinner
    [S([(45, 15), (20, 60), (12, 110), (20, 160), (40, 192)], [1.0, 4, 5, 4, 1.0]),
     S([(150, 15), (175, 50), (185, 100), (175, 150)], [1.0, 4, 5, 1.0]),
     S([(60, 185), (110, 195), (160, 185)], [1.0, 4, 1.0]),
     S([(85, 45), (60, 60), (52, 90)], [1.0, 4, 1.0])],
    # 7  last
    [S([(135, 35), (175, 70), (185, 110), (165, 150)], [1.0, 4, 4, 1.0]),
     S([(25, 62), (8, 105), (20, 150)], [1.0, 3, 1.0]),
     S([(36, 175), (80, 190), (116, 190)], [1.0, 3, 1.0])],
]

DRAWINGS_orange = [_star(i, 0.88, 5) for i in range(5)] + [
    [S([(178, 22), (210, 52), (225, 100), (214, 152), (190, 185)], [1.0, 3.5, 4.5, 3.5, 1.0]),
     S([(20, 50), (12, 105), (22, 155)], [1.0, 3, 1.0])],
    [S([(156, 30), (172, 60), (180, 100)], [1.0, 2.5, 1.0])],
    [],
]

DRAWINGS_yellow = [_star(i, 0.76, 10) for i in range(5)] + [[], [], []]

COLOURS = {"DRAWINGS": "#ffffff", "DRAWINGS_orange": "#f07a12", "DRAWINGS_yellow": "#fff200"}
STYLE = "flat"
GLOW = None
