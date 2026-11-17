"""24055788 E05 (Electricidad: rayo horizontal -- the end of the sweep: a white spindle bolt lies across the left
of the ENERGY title, thins to a short streak behind the letters and fades, while a chip of the sheet drifts in the
lower left and a sliver clings to the left edge), drawing by drawing: 6 drawings at 24 drawings/s inside 30 fps
(3.7 s on), read by eye off the grid and written by hand. White core list in front of a cyan body list (the core
widened); strong cyan halo = GLOW. --box 0,140,320,360. The ENERGY PACK title and the catalogue icons (the ring at
237,305) are not drawn. Sim px."""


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


TIMES = [3.7, 3.7667, 3.8, 3.8667, 3.9333, 3.9667]

DRAWINGS_core = [
    # 0 a long spindle bolt, a chip below, a sliver on the left edge
    [S([(122, 178), (150, 175), (190, 172), (230, 172), (265, 175), (300, 177)], [1, 4.5, 8, 7, 4, 1]),
     P([(145, 302), (160, 298), (158, 318), (150, 340), (143, 347), (132, 330), (128, 318)]),
     P([(-5, 290), (5, 292), (15, 310), (17, 322), (8, 322), (-5, 318)])],
    # 1 the bolt shortens to the right
    [S([(162, 178), (190, 174), (230, 170), (270, 171), (305, 174)], [1, 5, 7.5, 6, 2]),
     P([(135, 295), (150, 292), (149, 308), (143, 325), (137, 333), (125, 320), (121, 308)]),
     P([(-5, 283), (3, 285), (8, 295), (6, 305), (-5, 307)])],
    # 2 a thin streak behind the letters
    [S([(232, 163), (260, 166), (290, 172), (305, 175)], [0.8, 3, 2.5, 0.8]),
     P([(126, 295), (137, 294), (138, 308), (133, 321), (124, 318), (120, 305)]),
     P([(-5, 277), (4, 280), (7, 290), (3, 297), (-5, 297)])],
    # 3
    [S([(255, 165), (275, 169), (293, 174)], [0.6, 2, 0.6]),
     P([(119, 298), (130, 296), (134, 302), (131, 310), (122, 311), (119, 305)]),
     D(0, 282, 3, 5)],
    # 4 a sliver, a flake, a speck top right
    [S([(272, 163), (282, 166), (291, 169)], [0.5, 1.5, 0.5]), D(124, 296, 7, 3, -30), D(603, 2, 4, 3)],
    # 5 last
    [S([(276, 161), (284, 163), (291, 165)], [0.4, 1.2, 0.4]), D(122, 294, 5, 2, -30), D(604, 4, 4, 4)],
]


def _rim(items, by=2.0):
    out = []
    for it in items:
        if it[0] == "s":
            out.append(("s", it[1], [w + by for w in it[2]]))
        elif it[0] == "d":
            out.append(("d", it[1], it[2], it[3] + by, it[4] + by, it[5]))
        elif it[0] == "p":
            out.append(it)
            ring = list(it[1]) + [it[1][0]]
            out.append(("s", ring, [by] * len(ring)))
    return out


DRAWINGS = [_rim(d) for d in DRAWINGS_core]

COLOURS = {"DRAWINGS": "#1fe3ef", "DRAWINGS_core": "#f4ffff"}
STYLE = "flat"
GLOW = ("#14d4ff", 16, 0.6)
