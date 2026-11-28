"""38264631 E16 (Acción: gota blanca que late -- E15's white block settles into a solid white egg at (272-370,
128-240) with a dark crescent notch on its left that leaves a thin lobe: first with a straight cut along the
lower right (21.07 s), then rounded (21.20, under E15's cyan sweep), held still; at 22.43-22.53 it beats --
it swells and stretches down and changes its lean in four drawings -- and holds again until E17's spring takes
over at 23.30 s), drawing by drawing: 6 drawings + an empty end (21.0667 s on, with long holds), read by eye off
2x grids and written by hand. One list, white. --box 260,120,380,250. Sim px.

Not captured: the soft dark shadow round the egg (a dark halo, not part of the shape)."""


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


FRAMES = [632, 636, 673, 674, 675, 676, 699]
TIMES = [round(f / 30.0, 4) for f in FRAMES]

DRAWINGS = [
    # 0  egg with a straight cut along the lower right (from E15's block)
    [P([(352, 130), (358, 135), (362, 150), (365, 170), (365, 187), (345, 200), (325, 212), (307, 227), (297, 226),
        (285, 217), (277, 205), (275, 190), (277, 175), (282, 162), (288, 156), (291, 167), (293, 180), (295, 191),
        (298, 177), (304, 165), (312, 152), (325, 141), (340, 133), (350, 130)])],
    # 1  rounded egg (held to 22.43)
    [P([(355, 131), (360, 136), (364, 150), (365, 170), (364, 190), (359, 207), (350, 220), (339, 227), (326, 230),
        (311, 229), (297, 226), (287, 218), (280, 207), (278, 195), (277, 180), (283, 167), (290, 160), (292, 170),
        (293, 180), (296, 190), (298, 177), (306, 162), (316, 150), (331, 140), (346, 132)])],
    # 2  beat: wider
    [P([(356, 130), (362, 140), (365, 165), (365, 190), (360, 209), (350, 223), (332, 230), (303, 230), (284, 221),
        (276, 207), (275, 190), (278, 172), (282, 160), (286, 170), (289, 182), (292, 191), (294, 177), (302, 162),
        (314, 147), (329, 137), (344, 131)])],
    # 3  stretched down, leaning left
    [P([(346, 128), (359, 138), (363, 163), (363, 198), (359, 222), (350, 233), (335, 238), (315, 238), (296, 231),
        (282, 217), (274, 198), (272, 173), (277, 155), (282, 152), (285, 163), (288, 178), (291, 193), (294, 178),
        (300, 160), (310, 145), (322, 135), (337, 129)])],
    # 4
    [P([(352, 128), (359, 138), (362, 163), (362, 198), (358, 222), (348, 233), (333, 238), (313, 238), (294, 231),
        (281, 217), (274, 198), (273, 173), (278, 155), (283, 153), (285, 163), (288, 178), (290, 193), (293, 178),
        (299, 160), (309, 145), (323, 134), (338, 129)])],
    # 5  settled, taller (held to 23.30)
    [P([(359, 129), (364, 140), (367, 163), (367, 198), (363, 222), (354, 233), (336, 238), (313, 238), (294, 231),
        (282, 217), (274, 198), (273, 173), (277, 157), (281, 153), (284, 163), (286, 178), (289, 190), (292, 175),
        (298, 160), (311, 144), (326, 134), (343, 129)])],
    # 6  gone (E17's spring takes over)
    [],
]

COLOURS = {"DRAWINGS": "#ffffff"}
STYLE = "flat"
