"""39634167 E09 (Título: trazo que cruza y se afina, pared roja), drawing by drawing, read by eye off the grid and
written by hand. Sim px. --box 20,120,500,260. 30 fps, on twos: 14 entries (FRAMES 730-756 every 2; gone at 756).
STATUS: done -- read at 1.1-2.1x grid crops, each drawing checked with the red outline on its frame (g.py OUT=1);
accepted at about +-6 px (730-740 read at 1.1-1.45x, the least precise).
Against the LIST: the first frame is 730 (729 has nothing); the mark starts at the upper LEFT (x ~32-150, y 145-186),
not at the right, and the liquid lasts to 755.
What happens: 730 a short brush blob at the upper left with thin strands trailing left; 732 it stretches right and
down into a fat stroke (x ~45-238); 734 a long wavy stroke across the word line (x ~58-320) with its head up at the
right; 736 it slides right and rears into a band from the lower left (176,225) to a head at (407,186), top ~134;
738-740 further right (x ~186-459), thinner at the left; 742 a lump up at x ~310-370 and a long tapering tail to
x ~478; 744-746 a thinner band from x ~350 down and right to x ~480; 748 a thin strand from the top of the E down under
it and up to a tip at (490,172); 750 it breaks in three pieces; 752 a short piece at the right and bits; 754 the last
drops; gone at 756.
Lists: DRAWINGS (#a8ece0, the pale aqua body).
Text (TITLES, IN FRONT of the liquid: the white letters lie over the stroke from 736 on): «SUBSCRIBE», white, Amatic
SC 700, one line x ~210-410, cap top ~148, baseline ~207 (cap ~58 sim px, size_px 85), centre (310,177.5), with a dark
#201814 shadow 2.5 px down-right drawn first. t_in 24.4333 (733, the S first; the letters come in left to right
behind the moving stroke over 733-746 -- one word in here), held to the cut at 26.50.
Not captured: the left-to-right reveal of the letters, the darker aqua patches, the small footage notches in the
band at 736-742, the finest specks.
TITLE AUDIT (2026-12-03): the source promo's own English sample text («SUBSCRIBE») is not copied: the titles say
«SUSCRÍBETE» (Spanish sample text the user edits) at the same place; sizes and letter positions refitted to the old
line widths (measured with PIL on the same font). Everything above about the text describes the reference."""


def S(pts, hws):
    return ("s", pts, hws)


def D(cx, cy, rx, ry, ang=0.0):
    return ("d", cx, cy, rx, ry, ang)


def HS(pts, hws):
    return ("hs", pts, hws)


def HD(cx, cy, rx, ry, ang=0.0):
    return ("hd", cx, cy, rx, ry, ang)


def P(pts):
    return ("p", pts)


def HP(pts):
    return ("hp", pts)


FRAMES = [730, 732, 734, 736, 738, 740, 742, 744, 746, 748, 750, 752, 754, 756]
TIMES = [round(f / 30.0, 4) for f in FRAMES]

_D = {
    # (730, held to 731) a short blob of brush at the upper left with thin strands trailing left
    730: [P([(86, 168), (88, 160), (91, 153), (100, 149), (109, 147), (127, 145), (141, 153), (150, 168), (145, 182),
             (127, 186), (105, 186), (91, 180)]),
          S([(88, 166), (70, 167), (55, 168), (40, 170), (32, 172)], [4, 3, 2, 1.5, 1]),
          S([(84, 174), (66, 176), (50, 178)], [2, 1.5, 1])],
    # (732, held to 733) it stretches right and down into a fat stroke
    732: [P([(97, 170), (100, 160), (111, 148), (125, 143), (138, 141), (152, 148), (165, 155), (193, 164), (220, 173),
             (232, 182), (238, 191), (238, 202), (234, 209), (218, 213), (202, 214), (179, 216), (170, 205), (150, 198),
             (129, 191), (106, 182)]),
          S([(97, 168), (75, 166), (56, 164), (45, 165)], [3, 2.5, 1.5, 1]), D(36, 170, 2, 1.5), D(55, 178, 1.5, 1.5)],
    # (734, held to 735) a long wavy stroke across the word line, its head up at the right
    734: [P([(97, 171), (106, 163), (120, 155), (138, 148), (165, 157), (202, 166), (238, 166), (265, 162), (293, 157),
             (320, 153), (311, 166), (275, 184), (247, 203), (220, 221), (193, 224), (175, 212), (156, 198), (129, 184),
             (106, 180)]),
          S([(97, 170), (75, 172), (58, 174)], [3, 2, 1]), D(127, 147, 2, 1.5)],
    # (736, held to 737) the stroke slides right and rears: a band rising from the lower left to a head at the upper right
    736: [P([(117, 175), (128, 172), (141, 168), (162, 165), (182, 170), (203, 172), (231, 172), (259, 165), (279, 155),
             (300, 151), (321, 137), (348, 134), (369, 141), (390, 158), (403, 175), (407, 186), (390, 186), (369, 175),
             (348, 168), (328, 172), (307, 182), (286, 196), (266, 213), (245, 223), (217, 227), (197, 223), (183, 217),
             (176, 203), (162, 189), (141, 182), (128, 179)])],
    # (738, held to 739) further right: a long band, its head lying down at the right, strands trailing at the left
    738: [P([(186, 214), (190, 204), (197, 199), (218, 194), (238, 188), (266, 171), (293, 150), (314, 140), (341, 136),
             (376, 146), (403, 164), (431, 185), (448, 195), (441, 206), (417, 206), (397, 195), (376, 185), (355, 175),
             (334, 171), (314, 178), (293, 192), (272, 210), (252, 220), (231, 224), (203, 221)]),
          S([(188, 205), (170, 195), (150, 186), (135, 182)], [3, 2.5, 2, 1]), D(193, 201, 2, 2)],
    # (740, held to 741) further right still, thinner at the left
    740: [P([(190, 221), (210, 211), (238, 200), (272, 183), (300, 163), (321, 142), (348, 135), (376, 142), (410, 159),
             (445, 180), (459, 190), (445, 194), (410, 187), (376, 174), (355, 165), (334, 169), (314, 186), (286, 206),
             (259, 220), (231, 223), (203, 223)]),
          D(221, 228, 2, 1.5), D(169, 172, 1.5, 1.5)],
    # (742, held to 743) the stroke has slid right: a lump up at x ~310-370, a long tapering tail to the right
    742: [P([(259, 211), (269, 192), (288, 178), (307, 159), (311, 145), (316, 140), (335, 145), (354, 154), (373, 169),
             (392, 183), (416, 192), (440, 197), (464, 190), (478, 185), (478, 200), (454, 209), (430, 211), (407, 204),
             (388, 192), (373, 180), (354, 173), (335, 178), (316, 188), (297, 195), (278, 202)]),
          S([(259, 205), (250, 203)], [2, 1])],
    # (744, held to 745) thinner: a band from the top at x ~350 down and right, strands trailing at the left
    744: [P([(302, 158), (321, 153), (350, 146), (369, 158), (383, 177), (397, 191), (421, 196), (440, 196), (459, 191),
             (478, 186), (478, 198), (459, 205), (430, 212), (407, 207), (392, 203), (378, 191), (364, 177), (350, 167),
             (335, 165), (316, 162)]),
          S([(305, 159), (290, 168), (275, 176), (259, 182)], [2.5, 2, 1.5, 1])],
    # (746, held to 747) a thin band tapering away to the right
    746: [P([(350, 149), (364, 156), (378, 175), (392, 189), (416, 194), (440, 192), (469, 187), (478, 192), (478, 197),
             (454, 204), (430, 207), (407, 204), (392, 199), (378, 187), (366, 171), (357, 159)]),
          S([(330, 168), (318, 172), (311, 175)], [1.5, 1.5, 1]), D(435, 187, 1.5, 1.5)],
    # (748, held to 749) a thin strand from the top of the E down under it and up to a tip at the right
    748: [S([(352, 152), (365, 158), (380, 166), (395, 174), (405, 182), (415, 192), (425, 200), (440, 205), (455, 203),
             (468, 196), (478, 188), (486, 178), (490, 172)],
            [1, 2, 3, 3.5, 3.5, 3.5, 3.5, 4, 4.5, 4, 3, 2, 1]),
          D(312, 170, 1.5, 1.5)],
    # (750, held to 751) it breaks in three pieces
    750: [S([(357, 158), (372, 165), (385, 172), (395, 181)], [1, 2, 2, 1]),
          S([(410, 195), (420, 205), (432, 210), (445, 208)], [1, 2, 2, 1]),
          S([(455, 197), (465, 190), (475, 182), (486, 174), (490, 168)], [1.5, 3, 3.5, 3, 1.5]), D(438, 197, 1.5, 1.5)],
    # (752, held to 753) a short piece at the right and bits
    752: [S([(462, 193), (472, 186), (482, 178), (490, 170)], [1, 2.5, 3, 1.5]), S([(415, 203), (425, 200)], [1, 1]),
          D(438, 209, 1.5, 1.5), D(369, 159, 1.5, 1.5), D(388, 171, 1.5, 1.5)],
    # (754, held to 755) the last drops
    754: [D(490, 174, 2, 3), D(479, 186, 3, 2), D(467, 193, 2, 1.5), D(424, 205, 1.5, 1.5)],
    # (756) gone
}
DRAWINGS = [_D.get(f, []) for f in FRAMES]
COLOURS = {"DRAWINGS": "#a8ece0"}
STYLE = "flat"


# One line in front of the liquid. Shadow first. Amatic SC 700, size_px = cap height x 1.46.
TITLES = [
    {"text": "SUSCRÍBETE", "cx": 312.5, "cy": 180, "size_px": 78.6, "colour": "#201814", "t_in": 24.4333, "t_out": 26.50,
     "font": "Amatic SC", "weight": 700, "front": True},
    {"text": "SUSCRÍBETE", "cx": 310, "cy": 177.5, "size_px": 78.6, "colour": "#ffffff", "t_in": 24.4333, "t_out": 26.50,
     "font": "Amatic SC", "weight": 700, "front": True},
]

# Weight (second pass 2026-12-02): the reference letters' strokes are ~0.10 em thick (stems measured on 3.5-4x crops of
# E01 and E04), Amatic SC 700's are 0.052 em, so it read too thin: every TITLE (letters and shadow) gets an outside
# stroke in its own colour of 0.026 x the old size (sim px) and the size drops to 0.93x, which keeps the cap height.
for _t in TITLES:
    _s0 = _t["size_px"]
    _t["size_px"] = round(_s0 * 0.93, 2)
    _t["stroke"] = (round(_s0 * 0.0773, 2), _t["colour"])
