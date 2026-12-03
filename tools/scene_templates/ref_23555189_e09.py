"""23555189 E09 (Titulo liquido: TRANSITIONS INCLUDED over the pink wall -- the footage is not drawn), drawing by
drawing, read by eye off the grid and written by hand. Sim px. --box 60,40,560,240. 30 fps.
STATUS: done -- 30 drawings, frames 802-912 (26.73-30.40 s): the entrance on threes (802-853; the arc is thin and
moves in steps), one empty drawing for the clean hold 853-867, the exit on fours (868-908), empty at 912.
What happens: 802 a thin white arc at the left of the T; 805-823 the arc runs ahead of the last letter along the
bottom and over the top of the letters as they appear left to right (a hollow bubble over the A-N 814-817);
823 it rises into a tall "(" after TRANSI; 826-835 an arc over the O-N, a hollow bubble that floats up at
(325,129)->(320,110) (829-835), a short arc down past the S; 838 a tall ")" at the right end (487-512, 118-207),
841-844 it swings up to the top right; 847-850 it breaks into short dashes over the top right (the orange band) and
is gone at 853. Hold 853-867. Exit: 868 a white drop at the left of the T; 872-880 a white splash with fingers to the
left slides right along the bottom of the letters, eating them; hollow bubble rings stay behind (880-896) and grow,
a white streak under the S-I (888); 892-904 the rings drift right and break into arcs; 908 one speck; 912 gone.
List: DRAWINGS (#ffffff, flat).
Text: TITLES, letter by letter: TRANSITIONS INCLUDED in one line, Luckiest Guy 39 (cap 29 sim px; the reference is
a bold rounded rough-brush caps face, cap ~29-30, top y ~159), cy 177, white, in front of the liquid. Letter centres
read off frame 858 at 2.4x and set on the font advances (TRANSITIONS 108-328 with -1.5 px tracking, INCLUDED
352-520: both fit the reference line widths). In 805-843 left to right (INCLUDED's DED shows a frame before L-U),
out 873-895 left to right as the splash and the rings pass (+-2 frames).
Read at 1.1-1.6x; red outline checked at 1.1x.
Not captured: the letters are cut by the arc and the splash WHILE they come in and go out (a TITLE is whole from its
in frame to its out frame); the arc's faint double lines; the rings' broken edges (drawn as whole thin rings);
specks under ~1 px.

TITLE AUDIT (2026-12-02): the source promo's own marketing text («TRANSITIONS INCLUDED») is not copied: the titles say
«TÍTULO DE EJEMPLO» (neutral sample text the user edits) at the same place; sizes and letter positions refitted to the
old line widths (measured with PIL on the same font). Everything above about the text describes the reference."""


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


def R(cx, cy, rx, ry, t):
    """a hollow bubble ring: rim t px thick"""
    return [D(cx, cy, rx, ry), HD(cx, cy, rx - t, ry - t)]


FRAMES = []
DRAWINGS = []


def _add(f, d):
    FRAMES.append(f)
    DRAWINGS.append(d)


# 802 a thin arc at the left of the T
_add(802, [S([(109, 157), (118, 164), (125, 174), (128, 189)], [1, 2, 2, 1])])
# 805 the arc along the bottom of the T-R
_add(805, [S([(118, 180), (128, 186), (138, 190), (148, 190)], [1, 2, 2, 1])])
# 808 it rises after the R
_add(808, [S([(135, 190), (150, 185), (162, 175), (170, 165), (175, 157)], [1, 2, 2, 2, 1])])
# 811 an arc over the A
_add(811, [S([(158, 168), (165, 157), (178, 151), (192, 152)], [1, 2, 2.5, 1])])
# 814 an arc over the N, a hollow bubble above
_add(814, [S([(170, 162), (185, 156), (200, 155), (212, 160)], [1, 2, 2, 1])] + R(177, 126, 9, 6, 2))
# 817 a ")" after the S, the bubble
_add(817, [S([(214, 165), (222, 172), (227, 183), (226, 195)], [1, 2, 2, 1])] + R(180, 120, 9, 8, 1.5))
# 820 a short arc under the I
_add(820, [S([(221, 193), (232, 200), (245, 203), (250, 202)], [1, 2, 1.5, 1])])
# 823 a tall "(" after TRANSI and a drop
_add(823, [S([(242, 204), (255, 200), (268, 190), (280, 172), (288, 155), (292, 146)], [1, 2, 2.5, 2.5, 2, 1]),
           D(242, 180, 2, 3)])
# 826 an arc over the O
_add(826, [S([(285, 150), (295, 145), (308, 142), (321, 141)], [1, 2, 2, 1]), D(300, 167, 1.5, 1.5)])
# 829 a long arc over the O-N-S down the right, a hollow bubble above
_add(829, [S([(285, 152), (300, 146), (320, 144), (340, 147), (355, 155), (365, 165)], [1, 2, 2.5, 2.5, 2, 1])]
     + R(325, 129, 11, 9, 3))
# 832 the bubble floats up, the arc runs down past the S
_add(832, R(325, 117, 12, 11, 3) + [S([(340, 145), (355, 160), (365, 180), (372, 200)], [1, 2, 2, 1])])
# 835 the bubble thin, a short tail of the arc
_add(835, R(320, 110, 10, 12, 1) + [S([(358, 190), (366, 198), (372, 208)], [1, 2, 1])])
# 838 a tall ")" at the right end
_add(838, [S([(487, 120), (500, 135), (508, 155), (507, 180), (500, 200), (495, 207)], [1, 3, 4, 4, 3, 1])])
# 841 it swings up to the top right
_add(841, [S([(455, 85), (470, 100), (485, 115), (500, 130), (512, 145)], [1, 3, 4, 3, 1])])
# 844 a curl at the top right
_add(844, [S([(470, 85), (485, 92), (498, 105), (505, 120), (507, 133)], [1, 2, 3, 2, 1])])
# 847 broken into dashes over the top right
_add(847, [S([(380, 78), (400, 75), (420, 74), (441, 76)], [1, 2, 2, 1]), S([(412, 63), (426, 61)], [2, 1]),
           S([(466, 86), (480, 90)], [1.5, 1]), S([(488, 100), (493, 109)], [2, 1]), S([(512, 152), (513, 163)], [1.5, 1]),
           D(498, 191, 1.5, 3)])
# 850 the last dashes
_add(850, [S([(398, 60), (412, 59)], [2, 1]), S([(458, 83), (466, 85)], [1.5, 1]), S([(484, 94), (487, 102)], [1.5, 1]),
           D(509, 145, 1, 3)])
# 853 the clean hold
_add(853, [])
# 868 a white drop at the left of the T
_add(868, [D(92, 179, 9, 9)])
# 872 a white splash with fingers to the left at the bottom of the T-R
_add(872, [P([(115, 185), (130, 183), (150, 185), (160, 190), (168, 200), (167, 212), (155, 217), (135, 216),
              (120, 212), (115, 205), (125, 200), (117, 195)])])
# 876 the splash slides right under the A-N
_add(876, [P([(155, 198), (175, 196), (200, 197), (215, 200), (223, 207), (220, 215), (205, 219), (180, 218),
              (160, 216), (155, 212), (170, 209), (158, 205)])])
# 880 the splash under the T-I-O, three rings behind it
_add(880, [P([(265, 185), (280, 180), (300, 183), (315, 190), (323, 200), (318, 210), (300, 212), (280, 208),
              (270, 204), (285, 200), (268, 195)])] + R(142, 207, 10, 9, 2) + R(165, 210, 7, 6, 2)
     + R(207, 197, 10, 10, 2))
# 884 the rings grow, small rings and a drop under the O-N-S
_add(884, R(150, 190, 12, 12, 2) + R(170, 203, 7, 7, 2) + R(213, 177, 16, 15, 2.5) + R(300, 192, 5, 5, 1.5)
     + R(346, 204, 12, 10, 2.5) + [D(305, 202, 3, 3)])
# 888 a white streak under the I-N, rings along the line
_add(888, [P([(315, 212), (330, 208), (350, 207), (368, 208), (378, 214), (372, 222), (350, 225), (330, 222),
              (318, 219)])] + R(165, 180, 15, 13, 2) + R(178, 200, 10, 9, 2) + R(215, 170, 16, 14, 2)
     + R(280, 182, 13, 11, 2.5) + R(345, 190, 15, 14, 2.5) + R(322, 197, 8, 8, 2) + R(412, 220, 6, 5, 2))
# 892 the rings drift right (the left ones fading)
_add(892, R(278, 161, 20, 17, 2) + R(320, 170, 12, 12, 2) + R(325, 195, 8, 6, 2) + R(403, 193, 20, 17, 3)
     + R(160, 165, 15, 10, 1))
# 896 two big rings at the right, drops, a faint ring in the middle
_add(896, R(410, 182, 22, 18, 2.5) + R(472, 170, 22, 17, 2.5)
     + [D(512, 145, 5, 5), D(522, 150, 3, 3), D(405, 190, 7, 6)] + R(320, 155, 25, 25, 1.5))
# 900 broken rings at the right, specks
_add(900, R(420, 159, 24, 17, 2.5) + R(440, 188, 13, 11, 2)
     + [S([(322, 125), (340, 123)], [1.5, 1]), S([(476, 140), (490, 137)], [1.5, 1])])
# 904 ring fragments
_add(904, [S([(405, 145), (415, 138), (428, 140)], [1, 2, 1]), S([(420, 165), (432, 170), (440, 175)], [1, 2, 1]),
           S([(437, 185), (440, 195)], [1.5, 1]), D(410, 160, 2, 2)])
# 908 a last speck
_add(908, [D(422, 142, 1.5, 1.5)])
# 912 gone
_add(912, [])

TIMES = [round(f / 30.0, 4) for f in FRAMES]
COLOURS = {"DRAWINGS": "#ffffff"}
STYLE = "flat"

# One TITLE per letter: (letter, cx, frame in, frame out). Luckiest Guy 39, cy 177.
_LETTERS = [
    ("T", 156.6, 805, 873), ("Í", 173.1, 807, 874), ("T", 189.7, 809, 875), ("U", 212.7, 815, 877),
    ("L", 233.9, 819, 881), ("O", 255.4, 822, 882), ("D", 287.3, 826, 885), ("E", 308.3, 830, 887),
    ("E", 334.9, 831, 888), ("J", 354.4, 831, 888), ("E", 373.9, 832, 889), ("M", 399.0, 843, 893),
    ("P", 426.3, 842, 894), ("L", 446.9, 840, 895), ("O", 468.4, 840, 895),
]
TITLES = []
for _c, _x, _a, _b in _LETTERS:
    TITLES.append({"text": _c, "cx": _x, "cy": 177, "size_px": 39, "colour": "#ffffff", "t_in": round(_a / 30.0, 3),
                   "t_out": round(_b / 30.0, 3), "font": "Luckiest Guy", "weight": 400, "front": True})
