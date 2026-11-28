"""24055788 E18 (Electricidad: estallido de rayos -- the glowing icon bursts: a white-hot frame round it and a star
of long needle rays shoots out from its centre, the centre goes dark, and the needles fly outward, shorten and thin
to specks), drawing by drawing: 9 drawings (25.2 s on, every frame a drawing), read by eye off the grid and written
by hand as tapered needles. White core list in front of a cyan body list (the core widened); cyan halo = GLOW.
--box 0,0,640,360. The Instagram icon (centre (320,182)) is not drawn; it is gone from 25.2333 on. Sim px."""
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


def N(a, b, hw):
    """a needle ray: pointed at both ends, widest a third of the way from the outer end"""
    (x0, y0), (x1, y1) = a, b
    m = (round(x0 + (x1 - x0) * 0.35, 1), round(y0 + (y1 - y0) * 0.35, 1))
    return S([a, m, b], [0.6, hw, 0.6])


def SQ(x0, y0, x1, y1, r):
    pts = []
    for cx, cy, a0 in ((x1 - r, y0 + r, -90), (x1 - r, y1 - r, 0), (x0 + r, y1 - r, 90), (x0 + r, y0 + r, 180)):
        for s in range(4):
            a = math.radians(a0 + s * 30)
            pts.append((round(cx + r * math.cos(a), 1), round(cy + r * math.sin(a), 1)))
    return pts + [pts[0]]


_FRAME = SQ(256, 112, 384, 244, 30)

TIMES = [25.2, 25.2333, 25.2667, 25.3, 25.3333, 25.3667, 25.4, 25.4333, 25.4667]

# per drawing: needles (outer point, inner point, half-width) and extra white shapes
DRAWINGS_core = [
    # 0 a white-hot frame round the icon, a star of long needles from its centre
    [S(_FRAME, [9] * len(_FRAME)), HD(318, 181, 20, 20),
     N((315, 10), (318, 112), 5), N((336, 0), (337, 112), 4), N((437, 6), (375, 119), 4), N((500, 100), (375, 175), 4),
     N((462, 187), (375, 194), 3.5), N((450, 275), (375, 225), 4), N((400, 287), (356, 244), 3.5),
     N((331, 362), (327, 250), 5), N((219, 350), (300, 262), 3.5), N((150, 262), (281, 219), 3.5),
     N((187, 200), (294, 187), 3.5), N((200, 94), (300, 162), 4), N((256, 81), (306, 150), 4),
     N((412, 75), (369, 150), 3), N((269, 312), (300, 262), 3)],
    # 1 the centre goes dark, the needles move out
    [N((315, 0), (320, 119), 5), N((430, 12), (355, 125), 4.5), N((480, 100), (368, 162), 4.5),
     N((455, 194), (374, 194), 3.5), N((442, 262), (355, 219), 4.5), N((410, 290), (362, 232), 3.5),
     N((324, 350), (318, 250), 5), N((230, 312), (299, 244), 4), N((155, 262), (286, 206), 4),
     N((186, 200), (292, 194), 3.5), N((205, 94), (292, 169), 4.5), N((255, 75), (305, 150), 4),
     N((340, 15), (333, 110), 3), N((268, 300), (300, 255), 3)],
    # 2 the needles fly further, shorter
    [N((322, 0), (322, 75), 4), N((441, 12), (360, 119), 4), N((472, 106), (385, 144), 3.5),
     N((472, 194), (391, 194), 3), N((447, 269), (385, 231), 3.5), N((410, 300), (366, 244), 3.5),
     N((335, 356), (329, 287), 4), N((210, 356), (272, 287), 3.5), N((141, 269), (260, 225), 3.5),
     N((191, 169), (266, 175), 3), N((185, 75), (272, 144), 4), N((247, 69), (291, 137), 3.5),
     N((345, 40), (338, 100), 2.5)],
    # 3 thin needles round a dark centre
    [N((175, 50), (256, 125), 3), N((244, 56), (269, 106), 2.5), N((281, 75), (294, 106), 2), N((375, 94), (356, 125), 2.5),
     N((450, 62), (425, 87), 2), N((519, 94), (450, 125), 3), N((487, 162), (444, 175), 2.5),
     N((469, 194), (419, 194), 2.5), N((212, 175), (256, 175), 2.5), N((162, 212), (206, 206), 2.5),
     N((125, 275), (200, 237), 3), N((244, 269), (269, 244), 2), N((400, 300), (375, 262), 2.5),
     N((481, 350), (412, 300), 3), N((319, 360), (312, 330), 2), N((187, 350), (225, 312), 2.5)],
    # 4 the needles thin and part
    [N((167, 56), (217, 106), 2.5), N((249, 69), (255, 87), 1.5), N((380, 100), (361, 125), 2), N((530, 75), (480, 100), 2.5),
     N((492, 150), (467, 156), 1.5), N((467, 194), (436, 194), 2), N((186, 175), (217, 175), 2),
     N((155, 212), (192, 206), 2), N((124, 281), (180, 250), 2.5), N((367, 269), (380, 300), 2),
     N((480, 306), (442, 269), 2.5), N((180, 312), (217, 275), 2), N((462, 25), (456, 37), 1.2)],
    # 5 thin strokes far out
    [N((166, 50), (179, 69), 1.5), N((379, 75), (360, 94), 1.5), N((541, 75), (504, 94), 2), N((479, 194), (454, 194), 1.5),
     N((179, 175), (191, 175), 1.2), N((154, 219), (172, 212), 1.5), N((110, 281), (154, 256), 2),
     N((485, 312), (454, 287), 2), N((185, 312), (204, 294), 1.5), N((460, 31), (455, 40), 1)],
    # 6 short bits
    [N((172, 50), (188, 75), 1.2), N((547, 75), (530, 83), 1.2), N((105, 275), (147, 258), 1.5),
     N((488, 192), (463, 192), 1.2), N((290, 290), (295, 300), 1), N((420, 300), (430, 310), 1)],
    # 7 specks
    [N((158, 42), (164, 50), 1), N((550, 75), (533, 83), 1), N((100, 267), (125, 258), 1.2), N((175, 300), (180, 310), 1)],
    # 8 the last specks
    [N((95, 280), (110, 272), 0.9), N((540, 80), (530, 85), 0.8)],
]


def _rim(items, by=3.0):
    out = []
    for it in items:
        if it[0] == "s":
            out.append(("s", it[1], [w + by for w in it[2]]))
        elif it[0] == "d":
            out.append(("d", it[1], it[2], it[3] + by, it[4] + by, it[5]))
        elif it[0] == "hd":
            out.append(it)
    return out


DRAWINGS = [_rim(d) for d in DRAWINGS_core]

COLOURS = {"DRAWINGS": "#1fe3ef", "DRAWINGS_core": "#f4ffff"}
STYLE = "flat"
GLOW = ("#14d4ff", 12, 0.6)
