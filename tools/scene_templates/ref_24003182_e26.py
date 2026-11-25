"""24003182 E26 (Transicion: remolino azul y blanco), drawing by drawing. STATUS: IN PROGRESS - the blue is complete
(E17's black, 42 drawings, frames 1635-1676); the white is drawn for #3-#8 (frames 1638-1643) only.
RESUME the white at #9 (frame 1644), reading each frame from its own grid crops (draft from the previous white).
What happens: over black (the end of the fire element), a blue (#3fa5dc) splat star lands at the centre at 1635 and
spins out into a clockwise swirl: it is E17's black swirl drawing for drawing on the same frame offsets (checked with
ref_overlay on #3, #8, #16 and #28: the blue+white bands sit inside E17's black outlines; E17's violet holes are the
black holes here), so DRAWINGS reuses ref_24003182_e17.DRAWINGS. Unlike E17, a white (#ffffff) star lands in the blue
centre already at 1638 (#3) and its arms grow along the inside of the blue arms; later the white covers almost all of
the frame and the blue is left as rings round the black holes and specks that fade to white (to be drawn from #9).
Lists (back to front): DRAWINGS = the blue (E17's numbers); DRAWINGS_white = the white (#0-#2 empty; #3-#8 one P
round the white star; #9-#41 not drawn yet, left []).
Read by eye off image grids (ref_overlay frame reader) and written by hand. Sim px. --box 0,0,640,360."""

import ref_24003182_e17 as _e17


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


# the blue: E17's black swirl, the same drawings on the same frames (checked with the overlay)
DRAWINGS = _e17.DRAWINGS

DRAWINGS_white = [
    # 0 (1635)
    [],
    # 1 (1636)
    [],
    # 2 (1637)
    [],
    # 3 (1638) white: a white star lands in the blue centre
    [P([(321, 145), (327, 145), (328, 157), (331, 165), (339, 163), (347, 163), (353, 166), (352, 171), (346, 174), (339, 180), (342, 188), (347, 198), (347, 206), (342, 207), (336, 203), (330, 200), (326, 206), (325, 214), (321, 218), (317, 214), (316, 204), (313, 200), (305, 202), (296, 203), (292, 200), (294, 196), (302, 191), (305, 186), (302, 181), (296, 175), (294, 169), (299, 164), (307, 166), (314, 171), (318, 165), (319, 153), (320, 147)])],
    # 4 (1639) white: the star's five arms grow inside the blue arms
    [P([(319, 133), (327, 130), (335, 135), (335, 143), (332, 156), (331, 164), (340, 164), (354, 158), (371, 152), (383, 151), (390, 156), (387, 166), (375, 170), (358, 175), (348, 179), (344, 187), (348, 198), (358, 210), (363, 216), (360, 222), (352, 220), (344, 212), (335, 202), (331, 204), (327, 216), (323, 231), (319, 237), (310, 237), (305, 233), (306, 222), (310, 210), (315, 200), (308, 197), (296, 204), (283, 212), (273, 214), (269, 208), (273, 202), (288, 195), (304, 189), (308, 181), (300, 175), (283, 168), (271, 166), (267, 158), (273, 150), (283, 151), (298, 158), (308, 162), (317, 160), (319, 147), (317, 137)])],
    # 5 (1640) white: the arms lengthen inside the blue
    [P([(330, 105), (340, 110), (342, 125), (340, 145), (335, 162), (355, 155), (380, 147), (405, 142), (417, 145), (419, 155), (410, 162), (385, 167), (360, 175), (347, 182), (345, 192), (355, 205), (370, 222), (379, 235), (375, 242), (362, 242), (355, 230), (342, 212), (335, 202), (327, 210), (322, 230), (312, 250), (302, 257), (292, 255), (292, 242), (302, 225), (312, 207), (315, 200), (300, 202), (275, 211), (252, 222), (242, 220), (241, 207), (250, 202), (275, 197), (300, 190), (302, 180), (285, 172), (262, 160), (247, 150), (245, 137), (255, 131), (270, 137), (290, 155), (307, 165), (315, 157), (319, 135), (320, 115), (325, 105)])],
    # 6 (1641) white: five long arms swing clockwise inside the blue
    [P([(341, 74), (350, 84), (350, 109), (344, 140), (339, 162), (361, 152), (392, 143), (424, 139), (449, 140), (458, 151), (449, 162), (417, 164), (380, 168), (352, 177), (344, 187), (352, 202), (371, 227), (383, 256), (389, 277), (383, 282), (371, 277), (364, 256), (355, 231), (339, 206), (330, 209), (324, 231), (308, 256), (289, 277), (274, 284), (266, 274), (274, 259), (296, 237), (314, 212), (317, 199), (302, 202), (267, 215), (233, 224), (214, 224), (210, 212), (221, 204), (261, 196), (299, 187), (308, 177), (280, 162), (252, 143), (233, 124), (225, 110), (233, 102), (246, 109), (267, 134), (296, 159), (314, 168), (321, 152), (322, 121), (327, 93), (333, 77)])],
    # 7 (1642) white: the arms lengthen and curl clockwise
    [P([(344, 63), (355, 72), (351, 101), (340, 139), (336, 164), (362, 153), (399, 142), (436, 139), (462, 142), (470, 153), (462, 164), (429, 167), (384, 172), (355, 183), (347, 198), (362, 220), (381, 246), (388, 272), (386, 290), (377, 292), (370, 276), (362, 242), (340, 209), (329, 209), (325, 235), (307, 264), (281, 287), (262, 290), (255, 279), (270, 261), (299, 235), (307, 209), (288, 209), (251, 220), (214, 227), (199, 220), (203, 205), (236, 201), (281, 198), (299, 190), (292, 177), (262, 161), (236, 135), (218, 113), (220, 98), (233, 98), (259, 124), (288, 153), (312, 164), (321, 153), (324, 116), (329, 83), (334, 66)])],
    # 8 (1643) white: the arms reach out further inside the blue
    [P([(347, 55), (362, 64), (359, 100), (345, 145), (341, 168), (373, 155), (418, 144), (464, 141), (475, 150), (468, 164), (427, 168), (382, 177), (355, 191), (350, 205), (368, 227), (386, 259), (391, 291), (382, 302), (371, 291), (365, 259), (350, 227), (336, 214), (323, 227), (305, 259), (277, 282), (255, 295), (247, 282), (264, 264), (295, 236), (314, 214), (300, 205), (255, 218), (200, 223), (191, 214), (195, 202), (236, 200), (282, 195), (305, 186), (295, 173), (259, 150), (227, 118), (214, 91), (227, 84), (245, 105), (282, 145), (314, 164), (323, 150), (323, 100), (332, 68), (338, 55)])],
    # 9 (1644) NOT DRAWN YET
    [],
    # 10 (1645) NOT DRAWN YET
    [],
    # 11 (1646) NOT DRAWN YET
    [],
    # 12 (1647) NOT DRAWN YET
    [],
    # 13 (1648) NOT DRAWN YET
    [],
    # 14 (1649) NOT DRAWN YET
    [],
    # 15 (1650) NOT DRAWN YET
    [],
    # 16 (1651) NOT DRAWN YET
    [],
    # 17 (1652) NOT DRAWN YET
    [],
    # 18 (1653) NOT DRAWN YET
    [],
    # 19 (1654) NOT DRAWN YET
    [],
    # 20 (1655) NOT DRAWN YET
    [],
    # 21 (1656) NOT DRAWN YET
    [],
    # 22 (1657) NOT DRAWN YET
    [],
    # 23 (1658) NOT DRAWN YET
    [],
    # 24 (1659) NOT DRAWN YET
    [],
    # 25 (1660) NOT DRAWN YET
    [],
    # 26 (1661) NOT DRAWN YET
    [],
    # 27 (1662) NOT DRAWN YET
    [],
    # 28 (1663) NOT DRAWN YET
    [],
    # 29 (1664) NOT DRAWN YET
    [],
    # 30 (1665) NOT DRAWN YET
    [],
    # 31 (1666) NOT DRAWN YET
    [],
    # 32 (1667) NOT DRAWN YET
    [],
    # 33 (1668) NOT DRAWN YET
    [],
    # 34 (1669) NOT DRAWN YET
    [],
    # 35 (1670) NOT DRAWN YET
    [],
    # 36 (1671) NOT DRAWN YET
    [],
    # 37 (1672) NOT DRAWN YET
    [],
    # 38 (1673) NOT DRAWN YET
    [],
    # 39 (1674) NOT DRAWN YET
    [],
    # 40 (1675) NOT DRAWN YET
    [],
    # 41 (1676) NOT DRAWN YET
    [],
]

FRAMES = list(range(1635, 1635 + len(DRAWINGS)))
TIMES = [round(f / 24.0, 4) for f in FRAMES]
COLOURS = {"DRAWINGS": "#3fa5dc", "DRAWINGS_white": "#ffffff"}
ORDER = ["DRAWINGS", "DRAWINGS_white"]
