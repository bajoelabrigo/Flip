"""38264631 E29 (Energía: destellos en estrella cian, catálogo arriba a la izquierda -- after the tile's whips (E28)
and arc (E31): a small white-cyan four-point star flashes at (148, 51) with a cyan wisp trailing left; it grows
inside a thin white ring while a small star lights at (50, 73); a big star drops to (118, 102) inside a white
ring, smaller stars and a lone ring at (211, 49) blink round it; it swells into two big fat stars in rings at
(115, 100) and (223, 112) joined by a cyan wisp, a little ring at (261, 127); the stars thin to needle crosses,
the rings break into arcs and the last cross at (117, 100) goes out), drawing by drawing: a 59-frame loop
(passes from 918 and 977) of 20 drawings on ones (loop offsets 0-19), read by eye off 1.4x grids of frames
918-937 (the first pass) and written by hand; empty from offset 20 until the next pass.
Lists (back to front): DRAWINGS = the cyan star bodies and wisps; DRAWINGS_core = the white star cores, needle
crosses and rings. Cyan halo = GLOW. Star bodies are concave four-point stars (superellipses from the centre and
radii read by eye: _astar).
--box 0,10,300,170. Sim px.

Not captured: the soft cyan halo (left to GLOW), the gaps in the rings (drawn as whole rings or single arcs),
the arc tail of E31 that still shows at the bottom right in offsets 0-3 (left to E31)."""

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


def _arc(cx, cy, r, a0, a1, hw):
    """a ring piece: a stroke along the circle from angle a0 to a1 (degrees)"""
    n = max(4, int(abs(a1 - a0) / 12) + 2)
    pts = [(cx + r * math.cos(math.radians(a0 + (a1 - a0) * k / (n - 1))),
            cy + r * math.sin(math.radians(a0 + (a1 - a0) * k / (n - 1)))) for k in range(n)]
    return S(pts, [hw] * n)


def _circ(cx, cy, r, hw):
    return _arc(cx, cy, r, 0, 360, hw)


def _astar(cx, cy, r, p, ry=None):
    """a concave four-point star: x = r cos^p, y = ry sin^p (p 2 = diamond, 3 = astroid, more = thinner)"""
    ry = r if ry is None else ry
    pts = []
    for k in range(32):
        t = 2 * math.pi * k / 32
        c, s = math.cos(t), math.sin(t)
        pts.append((cx + r * math.copysign(abs(c) ** p, c), cy + ry * math.copysign(abs(s) ** p, s)))
    return P(pts)


def _needles(cx, cy, rx, ry, hw=0.7):
    """the thin white cross through a star"""
    return [S([(cx - rx, cy), (cx, cy), (cx + rx, cy)], [0.1, hw, 0.1]),
            S([(cx, cy - ry), (cx, cy), (cx, cy + ry)], [0.1, hw, 0.1])]


def _st(cx, cy, r, p, nx, ny=None, core=0.85, disc=0.0):
    """a star: (cyan body, white core + needles)"""
    ny = nx if ny is None else ny
    cy_ = [_astar(cx, cy, r, p)]
    wh = [_astar(cx, cy, r * core, p + 0.4)] + _needles(cx, cy, nx, ny)
    if disc:
        wh.append(D(cx, cy, disc, disc))
    return cy_, wh


def _d(*stars, cyan=(), white=()):
    c, w = list(cyan), list(white)
    for sc, sw in stars:
        c += sc
        w += sw
    return {"cyan": c, "core": w}


_LOOP = [
    # 0  918  a small star flashes
    (0, _d(_st(148, 51, 11, 2.2, 14))),
    # 1  919  a cyan wisp trails left
    (1, _d(_st(148.6, 51, 12, 2.2, 15),
           cyan=[P([(104, 62), (110, 56), (120, 53), (130, 52), (135, 55), (125, 60), (115, 63), (108, 64)])],
           white=[S([(106, 61), (115, 57), (125, 55)], [0.4, 0.9, 0.3])])),
    # 2  920  the star grows in a ring, a small star at the left
    (2, _d(_st(148, 51, 20, 2.4, 28, disc=4), _st(50, 73.6, 6, 2.2, 8),
           cyan=[P([(100, 63), (110, 57), (125, 52), (135, 51), (130, 56), (118, 60), (108, 64)])],
           white=[_circ(148, 51, 21, 0.5), S([(103, 62), (115, 56), (128, 53)], [0.4, 1, 0.3])])),
    # 3  921
    (3, _d(_st(148.6, 50.7, 20, 2.4, 28, disc=4), _st(50.7, 73.6, 6, 2.2, 8),
           cyan=[P([(75, 73), (85, 70), (100, 64), (115, 58), (125, 54), (122, 60), (108, 66), (92, 71), (82, 74)])],
           white=[_circ(148.6, 50.7, 21, 0.5), S([(78, 72), (95, 67), (112, 60), (124, 55)], [0.3, 0.9, 0.9, 0.3])])),
    # 4  922  a big star drops lower in a ring
    (4, _d(_st(118, 102, 20, 2.3, 25, disc=4), _st(148, 50, 9, 2.4, 16, 22), _st(50, 73.6, 8, 2.2, 10),
           cyan=[P([(57, 72), (65, 67), (80, 62), (95, 58), (100, 59), (90, 65), (75, 72), (65, 76)]), D(75, 84, 4, 3)],
           white=[_circ(118, 102, 22, 0.9), _arc(148, 50, 22, 100, 330, 0.4), _circ(50, 73.6, 9, 0.6),
                  S([(85, 70), (95, 62), (100, 58)], [0.3, 0.8, 0.3]), D(75, 84, 3, 2)])),
    # 5  923
    (5, _d(_st(118.6, 102, 20, 2.3, 25, disc=4), _st(147, 50, 9, 2.4, 16, 22), _st(50.7, 73.6, 8, 2.2, 10),
           cyan=[P([(60, 76), (70, 76), (78, 80), (80, 85), (72, 86), (63, 82)])],
           white=[_circ(118.6, 102, 22, 0.9), _arc(147, 50, 22, 100, 330, 0.4), _circ(50.7, 73.6, 9, 0.6),
                  D(75, 84, 3, 2)])),
    # 6  924  it swells; a lone ring and small stars round it
    (6, _d(_st(116.4, 100.7, 34, 2.4, 44, disc=6), _st(146, 50.7, 7, 2.4, 14, 12), _st(223, 113.6, 8, 2.4, 11, disc=3),
           _st(50, 74, 7, 2.2, 10),
           cyan=[P([(68, 80), (78, 78), (90, 80), (96, 84), (88, 86), (76, 85)])],
           white=[_circ(116.4, 100.7, 34, 0.8), _arc(146, 50.7, 22, 150, 280, 0.4), _circ(210.7, 49.3, 13, 0.7),
                  _circ(50, 74, 12, 0.4)])),
    # 7  925
    (7, _d(_st(117, 100.7, 34, 2.4, 44, disc=6), _st(147, 50.7, 7, 2.4, 14, 12), _st(222, 113.6, 8, 2.4, 11, disc=3),
           _st(50.7, 72, 7, 2.2, 10),
           white=[_circ(117, 100.7, 34, 0.8), _arc(147, 50.7, 22, 150, 280, 0.4), _circ(215, 49, 13, 0.7),
                  _arc(50.7, 72, 12, 180, 360, 0.4)])),
    # 8  926  two big fat stars in rings
    (8, _d(_st(114, 100, 38, 2.4, 50, disc=7), _st(225, 113.6, 38, 2.4, 45, disc=7), _st(146, 50.7, 5, 2.4, 10),
           _st(50, 72, 5, 2.2, 7),
           cyan=[P([(150, 92), (162, 96), (175, 102), (176, 110), (165, 108), (152, 102)])],
           white=[_circ(114, 100, 39, 0.8), _circ(225, 113.6, 43, 0.8), _circ(210.7, 47, 21, 0.6)])),
    # 9  927
    (9, _d(_st(117, 100.7, 38, 2.4, 50, disc=7), _st(222, 114, 38, 2.4, 45, disc=7), _st(147, 50.7, 4, 2.4, 8),
           _st(50.7, 72, 4, 2.2, 6),
           cyan=[P([(154, 94), (165, 97), (180, 103), (183, 110), (170, 110), (158, 104)])],
           white=[_circ(117, 100.7, 42, 0.8), _circ(222, 114, 43, 0.8), _circ(211.4, 47, 21, 0.6)])),
    # 10  928  the rings break, a little ring at the right
    (10, _d(_st(114, 102.8, 38, 2.6, 48, disc=7), _st(225, 109, 38, 2.6, 46, disc=7), _st(146, 50, 3, 2.4, 6),
            _st(50, 70, 3, 2.2, 4),
            cyan=[P([(153, 93), (165, 96), (178, 100), (186, 108), (182, 116), (168, 114), (158, 106)])],
            white=[_arc(114, 102.8, 46, 20, 320, 0.7), _arc(225, 109, 45, -60, 250, 0.7), _circ(260.7, 127, 6, 0.5),
                   _arc(214, 56, 22, 180, 360, 0.5)])),
    # 11  929
    (11, _d(_st(117, 102.8, 36, 2.8, 47, disc=6), _st(226, 109, 36, 2.8, 47, disc=6), _st(147, 50, 3, 2.4, 5),
            _st(50.7, 73.6, 3, 2.2, 4),
            cyan=[P([(190, 103), (200, 106), (205, 112), (196, 112)])],
            white=[_arc(117, 102.8, 43, 30, 300, 0.6), _arc(226, 109, 45, -70, 240, 0.6), _circ(261.4, 127, 6, 0.5),
                   _arc(214, 56, 22, 200, 360, 0.5)])),
    # 12  930  the stars thin out
    (12, _d(_st(116.4, 100.7, 30, 3.2, 45, 45, core=0.85, disc=7), _st(218, 113.6, 34, 3.2, 50, disc=7),
            white=[_arc(116.4, 100.7, 43, -80, 200, 0.6), _arc(218, 113.6, 43, 180, 400, 0.6),
                   _circ(260.7, 128, 10, 0.6), _arc(215, 55, 25, -60, 20, 0.6), D(146, 50.7, 1, 1),
                   D(50, 74, 1, 1)])),
    # 13  931
    (13, _d(_st(117, 100.7, 30, 3.2, 45, 45, disc=7), _st(221, 113.6, 34, 3.2, 50, disc=7),
            white=[_arc(117, 100.7, 43, -100, 210, 0.6), _arc(221, 113.6, 48, 170, 420, 0.6),
                   _circ(261, 128, 10, 0.6), _arc(215, 55, 25, -60, 20, 0.6), D(147, 50.7, 0.8, 0.8),
                   D(50.7, 74, 0.8, 0.8)])),
    # 14  932  needle crosses, faint arcs
    (14, _d(_st(116.4, 98.6, 16, 3.5, 41, 40, disc=5), _st(218, 111, 18, 3.5, 52, 52, disc=5),
            white=[_arc(116.4, 98.6, 43, 100, 200, 0.4), _arc(218, 111, 48, 200, 330, 0.4),
                   _arc(218, 111, 48, 0, 60, 0.4)])),
    # 15  933
    (15, _d(_st(117, 98.6, 16, 3.5, 41, 40, disc=5), _st(222, 111, 18, 3.5, 52, 52, disc=5),
            white=[_arc(117, 98.6, 43, 100, 200, 0.4), _arc(222, 111, 48, 210, 330, 0.4),
                   _arc(222, 111, 48, 0, 50, 0.4)])),
    # 16  934
    (16, _d(_st(116.4, 98.6, 8, 3, 36, 32, disc=3), _st(221.4, 112.8, 7, 3, 47, 38, disc=3),
            white=[_arc(116.4, 98.6, 43, 200, 280, 0.3), _arc(221.4, 112.8, 48, 0, 40, 0.3)])),
    # 17  935
    (17, _d(_st(117, 98.6, 8, 3, 39, 32, disc=3), _st(222, 112.8, 8, 3, 48, 38, disc=3))),
    # 18  936  one small cross left
    (18, _d(_st(116.4, 100.7, 5, 2.6, 18, 13, disc=2))),
    # 19  937
    (19, _d(_st(117, 100.7, 5, 2.6, 18, 13, disc=2))),
]

_STARTS = [918, 977]
_SEQ = []
for _s in _STARTS:
    for _off, _d_ in _LOOP:
        _SEQ.append((_s + _off, _d_))
    _SEQ.append((_s + 20, {}))
FRAMES = [f for f, _ in _SEQ]
TIMES = [round(f / 30.0, 4) for f in FRAMES]


def _list(key):
    return [list(d.get(key, [])) for _, d in _SEQ]


DRAWINGS = _list("cyan")
DRAWINGS_core = _list("core")

COLOURS = {"DRAWINGS": "#3fd8f2", "DRAWINGS_core": "#ffffff"}
STYLE = "flat"
GLOW = ("#28c8f0", 12, 0.75)
