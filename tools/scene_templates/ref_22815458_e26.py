"""22815458 E26 (Explosión: bola cortada -- a big white ball flashes in, a thin cyan slash appears across it, the
slash opens into a dark slit with a cyan rim that widens until the ball is only a ring of white crescents, the
crescents thin to hairlines round the ring and the last bits on the upper right fade), drawing by drawing: 22
drawings at 24 drawings/s (57.4667 s on; frames 1728, 1733, 1738, 1743 and 1748 are holds), read by eye off the grid
and written by hand. White body (D ball, then S crescents and ring arcs) with the slash as a cyan patch (HCE) and then
a dark elliptical slit with a cyan rim (HKE: cut from the white, a narrower slit cut from the cyan), dark lines cut
from both (HS) and cyan streaks inside (HCS); the cyan list is the same, strokes and drops fattened; cyan glow.
--box 220,80,420,280. Sim px.

No text. White repeat of this ball at 58.7-59.3."""
import math


def S(pts, hws):
    return ("s", pts, hws)


def D(cx, cy, rx, ry, ang=0.0):
    return ("d", cx, cy, rx, ry, ang)


def HS(pts, hws):
    """A dark line cut out of both lists."""
    return ("hs", pts, hws)


def HCS(pts, hws):
    """A cyan streak inside the white: cut out of the white, solid in the cyan list."""
    return ("hs", pts, hws, "cy")


def HCE(cx, cy, rx, ry, ang):
    """A cyan elliptical patch inside the white."""
    return ("hd", cx, cy, rx, ry, ang, "cy")


def HKE(cx, cy, rx, ry, ang, rim):
    """A dark elliptical slit whose edge shows a cyan band `rim` wide."""
    return ("hd", cx, cy, rx, ry, ang, rim)


def A(cx, cy, r, a0, a1, hw, n=12):
    """A crescent along the ring (degrees, 0 = right, 90 = down), thickest in the middle, tapered ends."""
    pts = [(cx + r * math.cos(math.radians(a0 + (a1 - a0) * k / (n - 1))),
            cy + r * math.sin(math.radians(a0 + (a1 - a0) * k / (n - 1)))) for k in range(n)]
    hws = [max(0.3, hw * math.sin(math.pi * (0.08 + 0.84 * k / (n - 1))) ** 0.6) for k in range(n)]
    return S(pts, hws)


FR = [1724, 1725, 1726, 1727, 1729, 1730, 1731, 1732, 1734, 1735, 1736, 1737, 1739, 1740, 1741, 1742, 1744, 1745,
      1746, 1747, 1749, 1750]
TIMES = [round(f / 30.0, 4) for f in FR]

BALL = (322.5, 178, 91, 92)
RING = (322, 178, 90)

DRAWINGS_white = [
    # 0  a big white ball flashes in
    [D(*BALL)],
    # 1  a cyan dot in it
    [D(*BALL), HCE(305, 167.5, 2.5, 1.5, 20)],
    # 2  a thin cyan slash
    [D(*BALL), HCS([(281, 150), (305, 166), (334.5, 186.5)], [2.5, 5.0, 3.0])],
    # 3  the slash grows
    [D(*BALL), HCS([(272, 136.5), (290, 150), (312, 166), (335, 183), (352, 197)], [2.0, 4.5, 6.0, 5.5, 2.5])],
    # 4  it opens into a dark slit
    [D(*BALL), HKE(318, 171, 63, 11, 37, 4), HCE(311, 249, 2, 1, 0)],
    # 5  the slit widens, cyan streaks at the bottom
    [D(*BALL), HKE(320.5, 171.5, 72, 15, 35.5, 4),
     HCS([(281, 234), (305, 248), (340, 255)], [0.5, 2.5, 0.5]), HCS([(283, 256), (315, 261), (348, 261)], [0.5, 1.2, 0.5])],
    # 6
    [D(*BALL), HKE(323, 176, 80, 25, 36, 4),
     HCS([(266.5, 223), (300, 238), (335, 246), (353, 247)], [0.5, 4.0, 3.5, 0.5]),
     HCS([(273, 250), (320, 258), (380, 261)], [0.5, 1.5, 0.5]), HCE(350, 115, 2, 1, 30)],
    # 7
    [D(*BALL), HKE(328, 172, 86, 30, 32, 4),
     HCS([(264, 216.5), (300, 235), (335, 245), (357, 247)], [0.5, 5.0, 4.0, 0.5]),
     HCS([(277, 254.5), (330, 258), (390.5, 258.5)], [0.5, 1.5, 0.5]),
     HCS([(334, 108), (365, 124), (390.5, 146.5)], [0.5, 2.0, 0.5])],
    # 8
    [D(*BALL), HKE(325, 176, 90, 36, 30, 4),
     HCS([(341, 113), (372, 138), (394.5, 173)], [0.5, 3.0, 0.5]),
     HCS([(251, 196.5), (270, 222), (294.5, 240)], [0.5, 3.0, 0.5]),
     HCS([(274.5, 246.5), (330, 254), (381, 254.5)], [0.5, 3.0, 0.5])],
    # 9  the slit reaches the edge: white crescents top right and bottom left
    [D(*BALL), HKE(325, 168, 102, 50, 32, 4),
     HCS([(306.5, 97), (360, 135), (400, 190.5)], [0.5, 3.5, 0.5]),
     HCS([(236.5, 170.5), (250, 200), (266.5, 224)], [0.5, 2.5, 0.5]),
     HCS([(246.5, 210.5), (320, 238), (386.5, 250.5)], [0.5, 3.0, 0.5]),
     HS([(240, 200), (270, 238), (320, 258), (370, 260)], [0.3, 1.2, 1.2, 0.3])],
    # 10
    [D(*BALL), HKE(324, 170, 106, 56, 33, 4),
     HCS([(318, 98), (365, 130), (398, 175)], [0.5, 3.0, 0.5]),
     HCS([(236, 190), (262, 236), (310, 258), (360, 262)], [0.5, 2.5, 2.0, 0.5]),
     HS([(232, 175), (250, 225), (300, 255), (360, 268)], [0.3, 1.2, 1.2, 0.3])],
    # 11  only a ring of white crescents is left
    [D(*BALL), HKE(324, 172, 108, 64, 33, 3),
     HCS([(320, 96), (366, 120), (400, 165)], [0.5, 2.5, 0.5]),
     HS([(232, 185), (255, 235), (305, 262), (360, 268)], [0.3, 1.0, 1.0, 0.3])],
    # 12  the crescents and a hairline ring
    [A(*RING, 0, 360, 0.7, 24), A(*RING, 232, 358, 3.5),
     S([(326.5, 106.5), (360, 118), (386.5, 143), (400, 170), (403, 186.5)], [0.5, 3.0, 3.0, 2.5, 0.5]),
     S([(242, 138), (234, 160), (234, 185), (246.5, 213)], [0.5, 4.0, 4.0, 0.5]),
     S([(236.5, 150), (250, 180), (270, 205), (300, 223)], [0.5, 2.5, 2.0, 0.5]),
     S([(340, 240), (370, 236), (392, 224), (403, 210)], [0.5, 2.5, 2.0, 0.5])],
    # 13
    [A(*RING, 0, 360, 0.6, 24), A(*RING, 240, 358, 3.0),
     S([(344, 110), (372, 126), (390.5, 146.5), (407, 180)], [0.5, 3.0, 2.5, 0.5]),
     S([(240.5, 146.5), (237, 160), (237.5, 173.5)], [0.5, 2.5, 0.5]),
     D(277, 203, 3, 1.5, 40), S([(364, 238), (377.5, 234.5)], [1.5, 0.5]), D(250.5, 160, 1, 2),
     S([(305, 113), (340, 130), (370, 155), (393, 188)], [0.4, 1.2, 1.2, 0.4])],
    # 14
    [A(*RING, 120, 245, 0.6), A(*RING, 245, 355, 3.0), A(*RING, 135, 195, 2.5, 8),
     D(274.5, 201.5, 1.5, 1), D(371, 236.5, 1.5, 1), S([(348, 133), (353, 140)], [1.0, 0.4]), D(249, 156.5, 0.6, 1.2)],
    # 15
    [A(*RING, 150, 262, 0.6), A(*RING, 262, 355, 3.5), A(*RING, 135, 180, 1.5, 8),
     D(246.5, 150, 0.5, 1), D(376.5, 156.5, 0.5, 1), D(336.5, 118.5, 1.5, 0.8, 30)],
    # 16
    [A(*RING, 130, 270, 0.6), A(*RING, 270, 360, 2.5), A(*RING, 125, 150, 1.2, 6)],
    # 17
    [A(*RING, 200, 290, 0.5), A(*RING, 290, 358, 2.0), A(*RING, 125, 155, 1.0, 6)],
    # 18
    [A(*RING, 275, 350, 2.5), S([(236.5, 140), (246, 125), (256.5, 113)], [0.4, 0.8, 0.4]), D(240, 220, 0.5, 1)],
    # 19
    [A(*RING, 290, 340, 2.5, 8), S([(237.5, 143), (245, 131), (254, 120)], [0.3, 0.6, 0.3])],
    # 20
    [S([(374.5, 110), (390, 123), (401, 143)], [0.4, 1.8, 0.4]), S([(241, 133), (251, 121)], [0.5, 0.3])],
    # 21  the last bits on the upper right
    [S([(378.5, 110.5), (385, 118.5)], [1.0, 0.4]), S([(394.5, 130.5), (400, 140.5)], [1.0, 0.4]), D(243, 132, 0.4, 0.4)],
]


def _cyan(items):
    """The cyan list: the same ball, crescents fatter, cyan patches and streaks solid, slits cut narrower so their
    rim stays cyan, dark lines cut out."""
    out = []
    for it in items:
        if it[0] == "hd" and it[6] == "cy":
            continue
        if it[0] == "hd":
            out.append(("hd", it[1], it[2], max(it[3] - it[6], 0.5), max(it[4] - it[6], 0.5), it[5]))
        elif it[0] == "hs" and len(it) > 3:
            continue
        elif it[0] == "hs":
            out.append(it)
        elif it[0] == "s":
            out.append(("s", it[1], [w * 1.4 + 1.0 for w in it[2]]))
        elif it[0] == "d":
            out.append(("d", it[1], it[2], it[3] + 1.5, it[4] + 1.5, it[5]))
    return out


DRAWINGS = [_cyan(d) for d in DRAWINGS_white]

COLOURS = {"DRAWINGS": "#22d6e2", "DRAWINGS_white": "#ffffff"}
STYLE = "flat"
GLOW = ("#14c4d8", 14, 0.7)
