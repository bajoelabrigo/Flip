"""23555189 E16 (Titulo liquido: Enjoy over the yellow wall with the girl and umbrella -- the footage is not drawn),
drawing by drawing, read by eye off the grid and written by hand. Sim px. --box 140,120,480,310. 30 fps.
STATUS: done -- 31 drawings, frames 1352-1463 (45.07-48.77 s), on threes. The element starts at 1352 (a little before
the LIST's 45.27) while E15's last white is still on screen: the first pass of dashes and drops is already under it.
What happens: 1352-1364 at the left a mint and a violet dash with drops, a white drop that stretches into a streak
low in the middle and rises up-right as a diagonal drop with the dashes beside it; 1367-1376 it bends into a ( and a
C (the o being written), a streak and a chain of drops over the o, the j written down to its hook, the E's stem and
foot; 1379-1388 the E written as strokes with mint and violet in its stem, a stroke slashing down-right, the n as an
r, the y as two slanted strokes, a white swoosh with mint and violet low at the right; 1391 set, clean hold.
1415-1418 a thin ( stroke drops at the far left; 1421-1433 = the pass of 1352-1364 again (identical, the same
drawings, checked on the overlay). Exit 1436-1460, the writing run backwards: the o loses its left side, the j its
stem, the E becomes a bare stem with the slash, the n a ( hook, the y a V with a slanted stroke beside it, the swoosh
and dashes come back low; specks; gone 1463.
Lists: DRAWINGS (white #ffffff), DRAWINGS_mint (mint #7fe3c0, in front), DRAWINGS_violet (violet #7a4fe0, in front;
the reference's dashes come in pairs, one mint and one blue-violet).
Text: TITLES letter by letter, Patrick Hand 132 px (a monoline comic hand like the reference's), white, in front,
cy 218: rendered ink width 258 vs the reference's 257 (186-443 at frame 1400), E ink height 87 vs 84. While a letter
is being written (or rubbed out) its strokes are drawn as liquid; the text letter shows from the drawing where it is
whole: j 1376, o 1379, E 1382, y 1388, n 1391; out o 1436, j 1439, E and n 1448, y 1454.
Read at 1.7-2.5x; red outline checked at 0.85-1x on every drawing of 1352-1457.
Not captured: the reference's letter spacing (n sits 15 px further right, o 10 px) -- the font's own advances; the
partial letters are approximate strokes (the E at 1379 has a hollow stem, drawn solid); E15's trailing drops at
1352-1355 are left to E15.
TITLE AUDIT (2026-12-03): the source promo's own English sample text («Enjoy») is not copied: the titles say «¡Goza!»
(Spanish sample text the user edits) at the same place; sizes and letter positions refitted to the old line widths
(measured with PIL on the same font). Everything above about the text describes the reference. Size 119.2 (was 132);
each new character takes the in/out frames of the nearest old letter. The liquid here writes and rubs out the old
letters E, n, j, o, y as strokes: those strokes are not redrawn, the new characters sit over the same stretch
(186-443) so the writing still ends where a character shows."""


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


def R(cx, cy, r, hw=0.8):
    """a hollow bubble ring: a thin closed stroke round (cx, cy)"""
    import math
    pts = [(cx + r * math.cos(a * math.pi / 8), cy + r * math.sin(a * math.pi / 8)) for a in range(17)]
    return S(pts, [hw] * 17)


FRAMES = []
DRAWINGS = []
DRAWINGS_mint = []
DRAWINGS_violet = []


def _add(f, d, mint=(), violet=()):
    FRAMES.append(f)
    DRAWINGS.append(list(d))
    DRAWINGS_mint.append(list(mint))
    DRAWINGS_violet.append(list(violet))


# 1352 (E15's white still on screen) a mint dash and a violet dash at the left with small drops, a white drop below
_add(1352, [D(147.5, 225, 3, 3), D(159, 234, 3, 3), D(147.5, 238.5, 2.5, 2.5), D(171.5, 259, 2, 2),
            D(196, 272, 22, 7, 38)],
     mint=[S([(151, 190), (153, 200), (155, 212), (156, 227)], [1, 3, 2.5, 0.8])],
     violet=[S([(142.5, 225), (148, 235), (152, 243), (156, 250)], [0.6, 1.5, 1.5, 0.6])])
# 1355 the white drop stretches right into a streak, a thin stroke and drops at the left
_add(1355, [S([(216, 284), (225, 284), (240, 287), (255, 290), (266, 292)], [3, 4, 4.5, 4, 2]),
            S([(154, 229), (155, 240), (157, 250)], [0.8, 1.5, 0.8]), D(165, 246, 4, 4)],
     mint=[S([(157, 230), (163, 243), (169, 255), (175, 265)], [0.8, 2, 2, 0.8])],
     violet=[S([(174, 262), (181, 267), (188, 272)], [0.8, 2, 0.6])])
# 1358 a diagonal white drop rises at the middle; the mint dash lies under it, the violet one beside it
_add(1358, [S([(305, 279), (318, 273), (330, 264), (340, 255), (347, 247)], [2, 5, 7, 6, 3]), D(356.5, 246, 3, 4),
            D(307.5, 283.5, 2.5, 2.5), S([(158.5, 251), (162, 258), (166, 264.5)], [0.8, 1.5, 0.8]),
            D(170, 254, 2.5, 2.5)],
     mint=[S([(230, 292), (245, 294), (265, 296)], [0.8, 3, 0.8])],
     violet=[S([(282, 272.5), (292, 268.5), (302, 264.5)], [0.6, 2, 0.6])])
# 1361 the drop goes up and right
_add(1361, [S([(318, 270), (326, 263), (336, 252), (344, 242), (351, 234), (354, 231)], [2.5, 5, 7, 6.5, 4, 2.5]),
            D(319, 275, 2.5, 2.5), D(312, 281, 1.5, 1.5), D(361, 250, 2, 2), D(290, 290, 1, 1)],
     mint=[S([(302, 289), (316, 284), (331, 278)], [0.8, 3, 0.8])],
     violet=[S([(306, 258), (314, 251), (323, 244)], [0.6, 2, 0.6])])
# 1364 it stands up, the mint dash along its right side
_add(1364, [S([(333, 265), (338, 257), (345, 247), (352, 237), (357, 226), (359, 216), (359, 212)],
              [2.5, 5, 8, 8, 6, 4, 2.5]), D(332, 266, 2, 2), D(325, 272, 1.5, 1.5)],
     mint=[S([(345, 261), (356, 248), (367, 234)], [0.8, 3.5, 0.8])],
     violet=[S([(323, 239), (329, 230), (335, 220)], [0.6, 2, 0.6])])
# 1367 it bends into a thick ( with a hook at the top -- the o being written; a crescent at the lower left
_add(1367, [P([(351, 196), (358, 191), (371, 190), (374, 196), (369, 198), (362, 200), (358, 210), (356, 224),
               (358, 236), (368, 242), (369, 248), (358, 247), (350, 242), (345, 236), (344, 220), (346, 206)]),
            S([(311, 262), (318, 259), (324, 254), (327, 250)], [1, 2.5, 2, 0.8]),
            D(338, 259, 1.5, 1.5), D(325, 271, 1, 1)],
     mint=[S([(350, 252), (360, 236), (369, 219)], [0.8, 3, 0.8])],
     violet=[S([(324, 238), (331, 225), (338, 212)], [0.6, 2, 0.6])])
# 1370 the o is a C; a streak and a chain of drops above it, the crescent is the hook of the j
_add(1370, [P([(374, 191), (358, 190), (348, 197), (343, 215), (344, 235), (352, 247), (374, 249), (374, 241),
               (362, 241), (355, 231), (354, 215), (358, 201), (366, 198), (376, 198)]),
            S([(318, 136), (330, 141), (340, 147), (346, 156), (350, 167)], [3, 4.5, 4.5, 3.5, 1.5]),
            D(346, 167, 3, 3), D(353, 166, 3, 3), D(362, 172, 3.5, 3.5), D(346, 179, 3, 3),
            S([(353, 181), (357, 191)], [1, 1]), D(364, 187, 3, 3),
            S([(306, 262), (315, 259), (323, 252), (328, 245), (330, 239)], [1, 3, 3, 2, 0.8]),
            D(339, 255, 1, 1)],
     mint=[S([(360, 223), (365, 208), (370, 192)], [0.8, 2.5, 0.8])],
     violet=[S([(334, 158), (337, 167), (339, 177)], [0.6, 1.5, 0.6])])
# 1373 the j is written down to its hook, the E's foot at the left, the top streak, drops round the o
_add(1373, [P([(374, 191), (358, 190), (348, 197), (343, 215), (344, 235), (352, 247), (378, 249), (382, 241),
               (362, 241), (355, 231), (354, 215), (358, 201), (366, 198), (382, 198)]),
            S([(331, 217), (330, 228), (327, 240), (322, 250), (315, 257), (306, 259), (302, 258)],
              [1, 2.5, 3.5, 4, 3.5, 2.5, 1]),
            S([(326.5, 174), (328.5, 180)], [1.5, 1.5]),
            S([(270, 140), (285, 137), (300, 136), (315, 138), (325, 143)], [1, 3, 4, 3.5, 1.5]),
            D(339, 169, 3, 3), D(366, 160, 3.5, 3.5), D(369, 181, 3, 3), S([(345, 162), (352, 177)], [1.5, 1]),
            P([(186, 258), (190, 251), (197, 249), (205, 253), (217, 258), (205, 260), (190, 261)])],
     mint=[S([(357.5, 157.5), (361, 170), (365, 182.5)], [0.8, 2.5, 0.8])],
     violet=[S([(300, 127), (310, 131), (320, 135)], [0.6, 1.5, 0.6])])
# 1376 the j is done (text from here); the E's stem and foot, the o still a C, drops above
_add(1376, [P([(343, 218), (345, 200), (352, 192), (362, 189), (375, 189), (386, 192), (388, 200), (382, 201),
               (374, 197), (363, 197), (356, 203), (354, 218), (356, 232), (364, 240), (376, 240), (385, 236),
               (386, 244), (375, 249), (360, 249), (349, 243), (344, 232)]),
            S([(230, 181), (237, 186), (241, 192), (240, 205), (239, 220), (241, 238)], [2, 3.5, 4, 4, 3.5, 2]),
            S([(246, 175), (246, 183), (243, 190)], [1.5, 2.5, 3]),
            P([(185, 257), (190, 251), (196, 250), (199, 253), (212, 256), (230, 259), (212, 261), (190, 262)]),
            S([(195, 241), (198, 246), (200, 251)], [0.8, 2, 2.5]), D(265, 193.5, 3.5, 2.5),
            S([(335, 151), (345, 163.5)], [1.5, 1]), D(335, 162.5, 2.5, 2.5), D(349, 157.5, 1.5, 1.5),
            D(371, 152.5, 2, 2), D(373.5, 177.5, 2.5, 2.5), D(395, 142.5, 1.5, 1.5), D(275, 142.5, 2, 2)],
     violet=[S([(225, 171), (236, 157), (247.5, 143.5)], [0.6, 2, 0.6])])
# 1379 the o is done (text); the E written as strokes with mint and violet inside its stem, a stroke slashes
# down-right from its middle, the n's stem and shoulder
_add(1379, [S([(210, 181), (225, 180), (240, 182), (247, 187)], [3, 4, 4, 3]),
            S([(205, 185), (203, 205), (203, 225), (205, 250)], [4, 4.5, 4.5, 4]),
            S([(207, 215), (220, 217), (235, 220)], [3, 3.5, 2.5]),
            S([(187, 258), (200, 257), (220, 255), (240, 253), (247, 251)], [3, 4, 4, 3.5, 2.5]),
            S([(245, 231), (255, 245), (265, 260), (273, 272), (280, 283)], [1, 2.5, 3.5, 3, 1.5]),
            D(190, 179, 2, 2),
            S([(267.5, 195), (267.5, 215), (267.5, 235), (267.5, 250)], [3.5, 4, 4, 3.5]),
            S([(268, 199), (275, 190), (283, 189), (287, 195)], [2.5, 3, 3, 2]),
            S([(335, 149), (339, 152.5)], [1, 1]), D(376, 176, 1.5, 1.5), D(374, 147.5, 1.5, 1.5),
            D(301, 247.5, 1.5, 1.5)],
     mint=[S([(229, 190), (232, 207), (234, 225)], [0.8, 2.5, 0.8])],
     violet=[S([(227.5, 230), (232, 239), (236, 247.5)], [0.6, 1.5, 0.6])])
# 1382 the E is done (text); the n still an r, a short stroke under the E's middle; a white swoosh, mint and violet
# dashes come in low at the right
_add(1382, [S([(265, 190), (266, 205), (266, 225), (266, 248)], [3.5, 4, 4, 3.5]),
            S([(268, 197), (276, 192), (284, 195), (287, 202)], [2.5, 3, 3, 2]),
            S([(245, 234.5), (250, 243), (256, 251)], [1, 2, 1]),
            S([(380, 298), (395, 292), (410, 285), (425, 277), (432, 274)], [2, 4, 5, 4, 2])],
     mint=[S([(277.5, 284.5), (292, 292), (307.5, 298.5)], [0.8, 3, 0.8])],
     violet=[S([(320, 284.5), (335, 286), (350, 287.5)], [0.6, 2, 0.6])])
# 1385 the y is written as two slanted strokes at the right; streaks and drops at the left of the n
_add(1385, [S([(264, 193), (265, 210), (266, 230), (266, 254)], [3.5, 4, 4, 3.5]),
            S([(269, 199), (277, 193), (285, 194), (290, 199)], [2.5, 3, 3, 2]),
            S([(257, 249), (265, 254), (272, 259)], [0.8, 1.5, 0.8]), D(242, 250, 3, 3), D(255, 270, 3, 3),
            S([(408, 255), (413, 248), (420, 240), (427, 233)], [2, 4, 4, 2]),
            S([(440, 266), (445, 255), (452, 243), (460, 228), (467, 213), (470, 207)], [2, 3.5, 4.5, 4, 3, 1.5]),
            D(445, 265, 2.5, 2.5), S([(402, 194), (403, 198)], [1, 1]), D(385, 301, 1.5, 1.5), D(327, 298, 1, 1)],
     mint=[S([(335, 302.5), (355, 305), (375, 306)], [0.8, 3, 0.8])],
     violet=[S([(382.5, 280), (396, 275), (410, 271)], [0.6, 2, 0.6])])
# 1388 the y is done (text); the n still an r; a mint dash flies off at the right
_add(1388, [S([(264, 193), (265, 210), (266, 230), (266, 254)], [3.5, 4, 4, 3.5]),
            S([(269, 199), (277, 193), (285, 194), (290, 199)], [2.5, 3, 3, 2]),
            S([(270, 258.5), (279, 261.5), (287.5, 264.5)], [0.8, 1.5, 0.8]), D(242, 183.5, 3, 3),
            D(255, 281, 2, 2), D(455, 166, 2, 2)],
     mint=[S([(467.5, 221), (461, 240), (455, 258.5)], [0.8, 3, 0.8])])
# 1391 the n is done: the word is set, clean hold to 1411
_add(1391, [])
# 1415 the same pass comes round again: a thin white stroke drops at the far left
_add(1415, [S([(158, 172), (157, 180), (154, 190), (152, 200), (151, 207)], [1.5, 3, 3.5, 3, 1.5])])
# 1418 it lengthens into a (, a violet tick above it
_add(1418, [S([(155, 181), (152, 192), (150, 205), (150, 218), (153, 230), (157, 237)], [1.5, 3.5, 4, 4, 3, 1.5])],
     violet=[S([(135, 172), (137, 176), (139, 179.5)], [0.6, 1.5, 0.6])])
# 1421-1433 the pass of 1352-1364 shown again identical (same shapes and places, checked on the overlay at 1424 and
# 1430): not redrawn, the same drawings
for _f, _i in ((1421, 0), (1424, 1), (1427, 2), (1430, 3), (1433, 4)):
    _add(_f, DRAWINGS[_i], DRAWINGS_mint[_i], DRAWINGS_violet[_i])
# exit, the writing run backwards: the strokes come back and the letters go with them
# 1436 the o loses its left side (text out): its right half ) and a thin sliver; violet and mint dashes over it
_add(1436, [P([(370, 190), (385, 195), (392, 215), (390, 237), (380, 247), (370, 247), (369, 242), (377, 240),
               (384, 230), (385, 215), (380, 200), (372, 197)]),
            S([(357, 190), (354, 200), (352.5, 215), (353, 230), (356, 243)], [1, 2.5, 3, 2.5, 1]),
            D(345, 242.5, 2, 2), D(337.5, 259, 1.5, 1.5), D(326, 271, 1, 1)],
     mint=[S([(352.5, 250), (361, 235), (369, 220)], [0.8, 3, 0.8])],
     violet=[S([(325, 227.5), (331, 220), (337.5, 212.5)], [0.6, 2, 0.6])])
# 1439 the j loses its stem (text out): its dot and hook left; a splash and drops above the o, a thinner )
_add(1439, [S([(379, 191), (387, 200), (391, 215), (391, 232), (386, 243), (378, 248)], [1.5, 3, 3.5, 3.5, 3, 1.5]),
            D(322.5, 179.5, 6.5, 6.5),
            S([(320, 212), (320, 225), (318, 240), (312, 252), (303, 256)], [2, 3.5, 4, 4, 3]),
            S([(318, 141), (330, 145), (342, 152), (347, 162), (345, 173)], [2, 3.5, 4, 3, 1.5]),
            D(361, 171, 3.5, 3.5), D(347.5, 178.5, 3, 3), S([(355, 188.5), (357.5, 203.5)], [1, 1])],
     mint=[S([(362.5, 221), (366, 206), (369, 191)], [0.8, 2.5, 0.8])],
     violet=[S([(332.5, 158.5), (335, 167), (337.5, 176)], [0.6, 1.5, 0.6])])
# 1442 the j's hook and the ) thin, drops and the mint dash above
_add(1442, [D(322, 179, 6.5, 6.5), S([(322, 199), (321, 215), (319, 230), (317, 242)], [2, 3.5, 3.5, 2]),
            D(305, 252, 4, 3), S([(270, 140), (285, 137), (300, 136), (315, 138), (325, 143)], [1, 3, 4, 3.5, 1.5]),
            S([(380, 193), (388, 200), (392, 212), (392, 228), (388, 240), (380, 246)], [1.5, 3, 3.5, 3.5, 3, 1.5]),
            D(340.5, 168, 3.5, 3.5), S([(346.5, 163.5), (352, 178)], [1.5, 1]), D(367, 159, 3.5, 3.5),
            D(370, 181, 3, 3), D(359, 207.5, 1, 1)],
     mint=[S([(358, 157.5), (361.5, 171), (365, 184)], [0.8, 2.5, 0.8])])
# 1445 a ( stroke in front of the n, stubs of the j, a thin ), the violet dash at the top
_add(1445, [S([(246, 173), (241, 185), (239, 200), (239, 215), (241, 228), (244, 235)], [1, 2.5, 3, 3, 2.5, 1]),
            S([(317, 175), (322, 184)], [1.5, 1.5]), S([(322, 203), (324, 219)], [1.5, 1]),
            S([(388, 195), (393, 205), (396, 218), (395, 230), (390, 239)], [1, 2.5, 3, 2.5, 1]),
            S([(340.5, 151.5), (346.5, 160.5)], [1.5, 1]), D(336, 163.5, 2, 2), D(373, 151.5, 1.5, 1.5),
            D(375, 177, 2, 2), D(277, 143, 1.5, 1.5), D(305, 250, 1.5, 1.5)],
     violet=[S([(226, 172), (236, 159), (246.5, 146)], [0.6, 2, 0.6])])
# 1448 the E is a bare stem (text out) with mint and violet beside it and a stroke slashing down-right; the n is
# its shoulder and right leg (text out); stubs of the j and o
_add(1448, [S([(191, 181), (200, 180), (209, 182)], [2.5, 3, 2]),
            S([(203, 182), (202, 200), (202, 220), (203, 243)], [3.5, 4, 4, 3]),
            S([(241, 226), (250, 240), (260, 255), (270, 272), (279, 288)], [1, 2.5, 3.5, 3.5, 2]),
            D(243.5, 238, 2, 2),
            S([(278, 197), (288, 192), (298, 194), (303, 205), (304, 220), (302, 235), (296, 244)],
              [2, 3, 3.5, 4, 4, 3.5, 2.5]),
            S([(316, 178), (319, 185)], [1, 1]), S([(320, 198), (322, 208)], [1, 1]),
            S([(392, 203), (395, 218), (396, 235)], [1, 2, 1]),
            S([(335, 149), (340.5, 155)], [1, 1]), D(376, 175, 1.5, 1.5), D(352, 147, 1, 1)],
     mint=[S([(229, 187), (231, 207), (232, 228)], [0.8, 2.5, 0.8])],
     violet=[S([(229, 227), (232.5, 238), (236, 249)], [0.6, 1.5, 0.6])])
# 1451 the E stem thins, the n's leg is a ( hook, drops where the E's foot was; the swoosh, mint and violet low
_add(1451, [S([(198, 178), (196, 190), (196, 205), (197, 225)], [3, 3, 2.5, 1]),
            S([(284, 195), (294, 194), (302, 200), (305, 212), (305, 228), (300, 240), (294, 245)],
              [2, 3.5, 4, 4.5, 4, 3, 1.5]),
            D(243.5, 246, 3, 3), D(262, 245, 3, 3), D(252, 258, 3, 3), S([(246.5, 235), (258, 249)], [1, 1]),
            S([(379, 295), (395, 291), (410, 287), (425, 281), (435, 276)], [2, 4, 5, 5, 3])],
     mint=[S([(279, 286), (295, 293), (311, 299)], [0.8, 3, 0.8])],
     violet=[S([(323, 285), (337, 287), (352, 288)], [0.6, 2, 0.6])])
# 1454 the y loses its tail (text out): a V; a slanted stroke at its right, drops at the left
_add(1454, [S([(291, 195), (299, 198), (304, 207), (306, 220), (304, 232), (299, 238)], [1.5, 3, 3.5, 3.5, 2.5, 1]),
            D(242, 253.5, 3.5, 3.5), D(273.5, 250, 3.5, 3.5), D(255, 270.5, 3, 3),
            S([(258, 248.5), (270, 257)], [1, 1]),
            S([(404, 194), (410, 208), (418, 222), (425, 236)], [3.5, 4, 4, 3]),
            S([(440, 194), (434, 212), (428, 228), (422, 242)], [3.5, 4, 4, 3]),
            S([(446, 251), (452, 240), (460, 225), (465, 210), (468, 198)], [1.5, 4, 5, 4, 2.5]), D(445, 250, 2, 2)],
     violet=[S([(382, 281), (396, 276), (411, 271)], [0.6, 2, 0.6])])
# 1457 last slivers of the n and the y, specks; the mint dash flies off at the right
_add(1457, [S([(296, 200), (301, 208), (303, 218), (300, 229)], [1.5, 3, 3, 1.5]),
            S([(410, 193), (414, 205), (417, 222)], [1.5, 3, 1.5]),
            D(239, 258, 1.5, 1.5), D(279, 253, 1.5, 1.5), S([(273, 258), (286.5, 266)], [1, 1]), D(255, 280, 2, 2),
            D(445, 156, 2, 2), D(458, 168, 2, 2)],
     mint=[S([(455, 257.5), (463, 240), (470, 222)], [0.8, 3, 0.8])])
# 1460 specks
_add(1460, [S([(298, 210), (298, 217)], [1.5, 1]), S([(280, 264), (285, 266)], [1, 1]), D(286, 253.5, 1, 1),
            D(239, 262, 1, 1)],
     mint=[D(467, 178, 2, 2)])
# 1463 gone
_add(1463, [])

TIMES = [round(f / 30.0, 4) for f in FRAMES]
ORDER = ["DRAWINGS", "DRAWINGS_mint", "DRAWINGS_violet"]
COLOURS = {"DRAWINGS": "#ffffff", "DRAWINGS_mint": "#7fe3c0", "DRAWINGS_violet": "#7a4fe0"}
STYLE = "flat"

# One TITLE per letter: (letter, cx, frame in, frame out). Patrick Hand 132 px, white, in front of the liquid; cx
# from the font advances with the word's ink starting at x 186 (width 257 = the reference's 186-443 at frame 1400).
_LETTERS = [
    ("¡", 198.6, 1382, 1448), ("G", 239.7, 1382, 1448), ("o", 292.2, 1391, 1448), ("z", 341.6, 1379, 1436),
    ("a", 390.5, 1388, 1454), ("!", 428.7, 1388, 1454),
]
TITLES = []
for _c, _x, _a, _b in _LETTERS:
    TITLES.append({"text": _c, "cx": _x, "cy": 218, "size_px": 119.2, "colour": "#ffffff", "t_in": round(_a / 30.0, 3),
                   "t_out": round(_b / 30.0, 3), "font": "Patrick Hand", "weight": 400, "front": True})
