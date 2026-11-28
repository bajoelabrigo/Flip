"""22815458 E23 (Explosión: onda de choque -- a flat white disc on the ground widens into an ellipse, a dark hollow
with a cyan rim opens in it, the ring thins at the front and back and breaks: two white crescents at the sides with
dashes along the top and bottom race outwards, shrink to slivers and specks and vanish), drawing by drawing: 11
drawings at 24 drawings/s (51.3333 s on; frames 1543 and 1548 are holds, 1553 holds 1552), read by eye off the grid
and written by hand. White body (D disc, S crescents and dashes, D specks) with HK dark hollows that have a cyan rim
and an HC cyan spot; the cyan list is the same, strokes and drops fattened, with a band inside every hollow (the
fattened crescents give their cyan edge); cyan glow. --box 60,120,580,240 (the first drawings fit in 160,120,480,240). Sim px.

No text. White repeat of this shockwave at 52.0-52.3."""
import math


def S(pts, hws):
    return ("s", pts, hws)


def D(cx, cy, rx, ry, ang=0.0):
    return ("d", cx, cy, rx, ry, ang)


def _oval(cx, cy, rx, ry):
    return [(cx + rx * math.cos(k * math.pi / 12), cy + ry * math.sin(k * math.pi / 12)) for k in range(24)]


def HK(cx, cy, rx, ry, rim):
    """A dark oval hollow whose edge shows a cyan band rim wide."""
    return ("hp", _oval(cx, cy, rx, ry), rim)


def HC(cx, cy, rx, ry):
    """An oval cyan spot: cut out of the white, solid in the cyan list."""
    return ("hp", _oval(cx, cy, rx, ry), "cy")


FR = [1540, 1541, 1542, 1544, 1545, 1546, 1547, 1549, 1550, 1551, 1552]
TIMES = [round(f / 30.0, 4) for f in FR]

DRAWINGS_white = [
    # 0  a flat white disc on the ground
    [D(322, 171.5, 27, 10, -3)],
    # 1  it widens; a cyan spot in the middle
    [D(326, 175, 54, 16, -3), HC(320, 171, 10, 2.5)],
    # 2  a wide ellipse with a dark hollow
    [D(323, 179, 101, 31, -2), HK(318.5, 172.5, 48.5, 17.5, 5)],
    # 3  a thick ring, thin at the back
    [D(321, 179, 127, 39, -1), HK(318, 172, 89, 31, 6)],
    # 4  it breaks: two crescents at the sides, dashes front and back
    [S([(245, 148), (225, 152), (205, 160), (190, 170), (186, 180), (190, 192), (205, 203), (225, 212), (250, 218),
        (275, 220), (297, 220)], [0.5, 2.0, 4.0, 7.0, 9.0, 9.5, 7.0, 5.0, 3.0, 1.5, 0.5]),
     S([(360, 139.5), (390, 141), (415, 147), (438, 157), (450, 168), (452, 180), (447, 192), (432, 203), (410, 210),
        (385, 214), (372, 214)], [0.5, 2.5, 5.0, 8.0, 10.0, 11.0, 10.0, 8.0, 5.0, 2.0, 0.5]),
     S([(260, 146.5), (266, 145.5), (272, 145)], [0.5, 1.5, 0.5]), D(308, 141, 4, 1, -3), D(349.5, 140, 2.5, 0.8),
     S([(307, 219.5), (316, 219), (325, 218.5)], [0.5, 1.5, 0.5]), S([(340, 218.5), (351, 218), (362, 217.5)], [0.5, 1.5, 0.5])],
    # 5  the crescents race outwards
    [S([(203, 155), (190, 160), (176, 170), (170, 183), (175, 196), (190, 205), (210, 211), (233, 214)],
       [0.5, 4.0, 9.0, 13.0, 12.0, 8.0, 4.0, 0.5]),
     S([(373, 139), (400, 142), (425, 150), (445, 160), (460, 172), (463, 183), (458, 195), (440, 205), (415, 210),
        (398, 213), (387, 213)], [0.5, 3.0, 6.0, 9.0, 11.0, 11.0, 10.0, 8.0, 5.0, 2.0, 0.5]),
     S([(220, 151), (228, 149), (237, 148)], [0.8, 1.8, 0.6]), D(265.5, 143, 3, 1.2, -10), D(308, 139, 1, 0.6),
     S([(250, 218), (262, 219), (273, 220)], [0.6, 1.8, 0.6]), D(311, 218, 2, 1), D(318, 218, 1.5, 1),
     S([(341, 217), (348, 217.5), (354, 217)], [0.5, 1.2, 0.5]), D(358, 216, 2, 1.5, -30)],
    # 6  thinner crescents, dashes left behind
    [S([(188.7, 157.3), (178, 165), (170, 177), (170, 190), (178, 202), (193, 209), (208, 212), (220, 214)],
       [0.5, 6.0, 9.0, 9.0, 7.0, 4.0, 1.5, 0.5]),
     S([(436.7, 140.7), (455, 146), (470, 158), (478, 172), (476, 185), (468, 195), (457, 203), (447, 207)],
       [0.5, 5.0, 9.0, 10.0, 9.0, 7.0, 3.0, 0.5]),
     D(223, 149, 1.5, 0.8), D(265, 142.7, 1, 0.6), D(308, 139, 0.6, 0.5), D(382, 137, 2, 1),
     S([(410, 140.7), (415, 140.5), (420, 141)], [0.5, 1.0, 0.5]), D(255, 219, 2, 1), D(266, 219.5, 2, 1),
     D(312, 219, 1, 0.6), D(320, 219, 1, 0.6), D(345.3, 218, 1, 0.6), D(358, 217.3, 1, 0.6), D(395, 213, 2.5, 1.5, -20),
     S([(423, 204), (430, 202.5), (437, 201)], [0.5, 1.5, 0.5])],
    # 7  small crescents at the far sides
    [S([(170, 163), (161, 170), (156, 180), (158, 190), (166, 200)], [0.5, 4.0, 6.0, 4.0, 0.5]),
     S([(459, 147), (470, 152), (480, 162), (483, 172), (478, 182), (468, 188)], [0.5, 4.0, 6.0, 6.0, 4.0, 0.5]),
     D(225, 148, 1.5, 1), D(267, 143, 0.8, 0.6), D(383, 137, 1.5, 1), D(422, 140, 1.5, 0.8), D(210, 213, 1.5, 1),
     D(255, 221, 1.5, 1), D(267, 221, 1.5, 1), D(313, 220, 0.6, 0.5), D(345, 219, 0.6, 0.5), D(358.7, 218, 0.6, 0.5),
     D(395, 215, 1.5, 1.2), D(430, 204, 1.5, 1), D(435, 203, 1.5, 1.2)],
    # 8  slivers
    [S([(157, 172), (152.5, 178), (152, 185), (156, 193)], [0.5, 3.0, 3.0, 0.5]), S([(161, 168), (163, 166), (166, 164.5)], [0.5, 1.2, 0.5]),
     S([(474, 152), (483, 158), (487, 168), (484, 178), (479, 181)], [0.5, 3.0, 3.5, 2.0, 0.5]),
     S([(471, 187), (474.5, 185), (478, 183)], [0.5, 1.5, 0.5]),
     D(225, 147, 1, 0.7), D(382, 137, 0.8, 0.6), D(422, 139, 1, 0.6), D(209, 213, 0.8, 0.6), D(255, 221, 0.8, 0.6),
     D(267, 221, 0.8, 0.6), D(395, 215, 0.8, 0.6), D(430, 205, 0.8, 0.6), D(435, 203, 0.8, 0.6)],
    # 9  thin slivers
    [S([(154, 176), (150.5, 181), (153, 187)], [0.5, 1.5, 0.5]), D(163, 165, 1, 0.6),
     S([(482, 155), (487, 160), (488, 166), (485, 170)], [0.5, 1.8, 1.5, 0.5]), D(475, 186, 1.5, 0.8, -20)],
    # 10  the last specks
    [D(150, 181, 0.5, 1.5), D(488, 161, 0.8, 2, -30), D(475, 185, 0.6, 0.5)],
]


def _edge(outline, hw):
    pts = list(outline) + [outline[0]]
    return S(pts, [hw] * len(pts))


def _cyan(items):
    """The cyan list: the same (cyan spots solid), strokes and drops fatter, a band inside every hollow."""
    out, rims = [], []
    for it in items:
        if it[0] == "hp" and it[2] == "cy":
            out.append(("p", it[1]))
        elif it[0] == "hp":
            out.append(("hp", it[1]))
            rims.append(_edge(it[1], it[2]))
        elif it[0] == "s":
            out.append(("s", it[1], [w * 1.5 + 1.2 for w in it[2]]))
        elif it[0] == "d":
            grow = 4.0 if it[3] > 15 else 1.5
            out.append(("d", it[1], it[2], it[3] + grow, it[4] + grow, it[5]))
    return out + rims


DRAWINGS = [_cyan(d) for d in DRAWINGS_white]

COLOURS = {"DRAWINGS": "#22d6e2", "DRAWINGS_white": "#ffffff"}
STYLE = "flat"
GLOW = ("#14c4d8", 14, 0.7)
