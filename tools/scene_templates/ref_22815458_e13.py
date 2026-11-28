"""22815458 E13 (Explosión: rayos de luz -- a small fan of white spikes with a cyan rim pops up from a point on the
ground, one tall spike shoots up, the fan opens wide into a sunburst of thin straight rays that reach the edges of the
frame and vanish), drawing by drawing: 7 drawings at 24 drawings/s (35.2333 s on; frame 1058 is a hold), read by eye
off the grid and written by hand. White body (S spikes from the hub, D hub); the cyan list is the same, fattened, with
a cyan band; cyan glow. --box 180,20,470,245. Sim px.

The dome that rises from the same point at 35.5333 is E14. White repeat of this sunburst at 54.0."""


def S(pts, hws):
    return ("s", pts, hws)


def D(cx, cy, rx, ry, ang=0.0):
    return ("d", cx, cy, rx, ry, ang)


def R(base, tip, hw, mid=None):
    """A spike from the hub: widest a little above the base, a fine point at the tip."""
    bx, by = base
    tx, ty = tip
    if mid is None:
        mid = (bx + (tx - bx) * 0.35, by + (ty - by) * 0.35)
    return S([base, mid, tip], [hw * 0.7, hw, 0.5])


FR = [1057, 1059, 1060, 1061, 1062, 1064, 1065]
TIMES = [round(f / 30.0, 4) for f in FR]

DRAWINGS_white = [
    # 0  a little fan of spikes on the ground
    [D(325, 232, 6, 2.2),
     R((326, 232), (304, 230), 1.6), R((324, 231), (312, 222), 1.2), R((327, 231), (333, 220), 1.3),
     R((328, 232), (357, 222), 1.5), R((325, 231), (323, 225), 1.0), R((330, 232), (338, 226), 1.0)],
    # 1  the fan grows; a tall spike in the middle
    [D(326, 231, 9, 3),
     R((326, 232), (325, 189), 2.4), R((328, 230), (330, 198), 1.8), R((322, 230), (307, 219), 1.6),
     R((323, 231), (312, 222), 1.4), R((324, 232), (297, 228), 1.8), R((330, 231), (368, 219), 2.0),
     R((331, 230), (348, 221), 1.6), R((330, 232), (350, 230), 1.4)],
    # 2  one long spike shoots up, a second beside it; long flat rays along the ground
    [D(327, 230, 11, 4),
     S([(321, 232), (322, 200), (322, 145), (320, 100), (320, 48)], [3.5, 5.5, 5.5, 4.0, 0.5]),
     S([(331, 226), (336, 180), (342, 130), (346, 93)], [2.5, 3.0, 2.2, 0.5]),
     R((332, 226), (342, 184), 2.0), R((320, 228), (303, 214), 1.6), R((322, 228), (310, 210), 1.4),
     R((320, 232), (286, 228), 2.0), R((335, 230), (383, 210), 2.6), R((336, 228), (348, 215), 1.6),
     R((338, 230), (358, 224), 1.5)],
    # 3  the tall spike leans left and shortens; the fan spreads
    [D(325, 230, 13, 4),
     S([(322, 232), (320, 200), (316, 160), (312, 125), (308, 91)], [4.0, 5.5, 4.5, 3.0, 0.5]),
     R((330, 228), (355, 168), 2.6), R((334, 228), (365, 197), 2.4), R((318, 228), (289, 197), 3.0),
     S([(312, 232), (290, 226), (262, 221)], [2.6, 3.0, 0.6]),
     S([(340, 229), (370, 220), (405, 210)], [2.6, 3.0, 0.6]),
     R((336, 231), (371, 232), 2.0)],
    # 4  the spikes thin out into long rays fanning wide
    [D(328, 231, 12, 3),
     S([(326, 232), (314, 195), (305, 150), (295, 118)], [3.5, 4.5, 2.4, 0.5]),
     S([(322, 231), (300, 200), (275, 175), (254, 151)], [1.8, 1.6, 1.0, 0.5]),
     R((336, 230), (362, 155), 1.8), R((340, 229), (389, 166), 2.5),
     S([(318, 233), (290, 225), (260, 216), (233, 210)], [2.4, 2.8, 2.0, 0.6]),
     S([(345, 231), (380, 223), (410, 215), (437, 208)], [2.4, 2.8, 2.2, 0.6]),
     R((342, 232), (400, 231), 1.6)],
    # 5  a sunburst of thin straight rays
    [D(322, 232, 6, 2),
     S([(315, 233), (300, 228), (270, 222), (215, 217)], [1.5, 2.5, 2.0, 0.6]),
     S([(318, 230), (275, 192), (230, 152)], [1.6, 1.2, 0.5]),
     S([(320, 229), (295, 165), (266, 96)], [1.6, 1.2, 0.5]),
     S([(322, 228), (315, 158), (312, 117)], [1.8, 1.2, 0.5]),
     S([(326, 228), (355, 178), (383, 131)], [1.8, 1.4, 0.5]),
     S([(330, 230), (380, 190), (427, 153)], [1.6, 1.2, 0.5]),
     S([(338, 233), (390, 226), (440, 218), (466, 214)], [1.8, 2.2, 1.0, 0.4])],
    # 6  the rays reach the edges of the frame, thinnest at the end
    [D(322, 233, 5, 1.8),
     S([(310, 236), (260, 230), (200, 223), (180, 221)], [1.8, 2.2, 1.4, 0.6]),
     S([(318, 230), (260, 193), (204, 158), (186, 147)], [1.8, 1.8, 1.2, 0.6]),
     S([(320, 230), (285, 160), (243, 80)], [1.8, 1.4, 0.5]),
     S([(324, 228), (325, 170), (327, 114)], [1.5, 1.0, 0.5]),
     S([(328, 229), (365, 170), (402, 116)], [1.8, 1.4, 0.5]),
     S([(333, 231), (390, 195), (442, 166), (472, 150)], [1.8, 2.0, 1.4, 0.5]),
     S([(340, 236), (390, 230), (442, 223), (472, 219)], [1.8, 2.2, 1.6, 0.6])],
]


def _cyan(items):
    """The cyan list: the same spikes, fatter (the cyan rim round the white)."""
    out = []
    for it in items:
        if it[0] == "s":
            out.append(("s", it[1], [w * 1.6 + 1.5 for w in it[2]]))
        elif it[0] == "d":
            out.append(("d", it[1], it[2], it[3] + 2.0, it[4] + 2.0, it[5]))
    return out


DRAWINGS = [_cyan(d) for d in DRAWINGS_white]

COLOURS = {"DRAWINGS": "#22d6e2", "DRAWINGS_white": "#ffffff"}
STYLE = "flat"
GLOW = ("#14c4d8", 16, 0.7)
