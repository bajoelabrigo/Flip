"""21114231 e19 (Humo: golpes del martillo — three hammer hits on the nail in the barrel, each one throws a round white
puff of lumps off the nail head that swells for two drawings and breaks into drops: at 24.97 s the first, at 25.23 s the
second (bigger) and at 25.57 s the third (a single puff under the hammer's head), drawing by drawing at every second
frame of 30 fps (24.967 s on), read by eye off the grid and written by hand as outlines and drops. Sim px. The hammer
and the barrel are footage and are not drawn.)"""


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


FRAMES = [749, 751, 753, 757, 759, 761, 763, 765, 767, 769, 771]
TIMES = [round(f / 30, 4) for f in FRAMES]

DRAWINGS = [
    # 0  24.967  first hit: a lumpy puff on the nail and a round one beside it
    [P([(348, 177), (355, 167), (365, 164), (370, 175), (382, 180), (389, 190), (385, 200), (375, 209), (362, 207),
        (356, 197), (350, 187)]),
     P([(392, 172), (397, 165), (407, 164), (412, 170), (411, 180), (402, 187), (395, 182)])],
    # 1  25.033  it breaks into three round puffs and drops
    [P([(341, 205), (346, 200), (355, 199), (361, 205), (360, 215), (352, 220), (344, 217)]),
     P([(366, 220), (370, 212), (379, 211), (383, 217), (381, 227), (374, 229), (368, 226)]),
     P([(385, 210), (390, 202), (397, 201), (400, 209), (396, 216), (388, 218)]),
     D(391, 166, 7, 7), D(408, 159, 9, 6), D(415, 182, 8, 9), D(344, 191, 7, 6), D(408, 195, 3, 3)],
    # 2  25.100  specks
    [D(337, 182, 2, 2), D(347, 215, 2, 2), D(375, 222, 3, 3), D(400, 205, 2, 2), D(437, 192, 2, 2)],
    # 3  25.233  second hit, bigger: the hammer is just above it
    [P([(352, 185), (357, 172), (367, 165), (377, 167), (387, 175), (390, 185), (387, 196), (377, 205), (367, 204),
        (359, 197)]),
     P([(389, 176), (395, 168), (405, 165), (412, 172), (411, 182), (402, 188), (392, 186)])],
    # 4  25.300  four puffs
    [P([(342, 197), (346, 187), (355, 182), (362, 189), (365, 200), (359, 210), (349, 209)]),
     P([(367, 210), (372, 200), (385, 196), (395, 202), (396, 212), (390, 220), (377, 221), (369, 217)]),
     P([(402, 190), (407, 179), (417, 176), (422, 185), (419, 195), (410, 199), (404, 196)]),
     P([(397, 164), (405, 159), (415, 160), (419, 166), (412, 171), (402, 170)]),
     D(349, 164, 8, 6), D(346, 171, 4, 4)],
    # 5  25.367  drops
    [D(403, 162, 6, 5), D(345, 215, 5, 4), D(373, 227, 5, 5), D(395, 217, 8, 5), D(337, 197, 3, 3)],
    # 6  25.433
    [D(412, 165, 3, 3), D(396, 214, 3, 3)],
    # 7  25.500
    [D(420, 190, 4, 3)],
    # 8  25.567  third hit: one puff under the hammer head
    [P([(360, 197), (364, 187), (375, 182), (385, 185), (392, 192), (391, 202), (382, 209), (370, 210), (362, 206)])],
    # 9  25.633
    [P([(345, 200), (350, 183), (362, 178), (372, 188), (385, 185), (398, 188), (410, 192), (408, 205), (395, 212),
        (380, 215), (370, 225), (358, 222), (350, 215)])],
    # 10  25.700  drops
    [D(335, 210, 6, 12), D(360, 225, 7, 10), D(380, 230, 5, 9), D(395, 195, 8, 10), D(405, 190, 7, 7), D(350, 170, 3, 3)],
]

COLOURS = {"DRAWINGS": "#ffffff"}
STYLE = "flat"
