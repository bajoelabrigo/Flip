"""23555189 E07 (Titulo liquido: IN AND OUT ANIMATION over the blue wall -- the footage is not drawn), drawing by
drawing, read by eye off the grid and written by hand. Sim px. --box 140,90,500,250. 30 fps.
STATUS: NOT done -- 11 drawings, frames 627-644 (20.90-21.47 s): 627-634 on ones, then 636, 640, 644 only (on
fours: 637-643 hold, redraw 638 and 642). RESUME FROM FRAME 645 (the letters fill in pink then white over 646-704 with
white swooshes, a hanging blob over AND ~655, the big ring curl over the O of OUT and the ON of ANIMATION 668-686;
set ~698; hold to 730; exit 730-768: the letters break from the right into white flecks, stroke pieces and drops).
The TITLES below are complete (all 17 letters, pink and white phases, out times).
Read at 1.2-2x (627-634 at 1.6-2x, red-outline checked at 1.6x; 636-644 at 1.4x, checked at 1.2x).
What happens: 627 the hook left by E06's swirl (it is the same white) closes into a thick open ring (the LIST's ring
swoosh, ~(222,177), r ~50); 629-630 a full ring; 631-632 it opens into a spiral and throws a thick tail to the right;
633-634 the ring breaks, the tail sweeps right along line 2; 636-640 it rises into a thick arc that travels right;
644 its head becomes a big white comma blob over the O of ANIMATION. A small pink ring grows at the N of ANIMATION
from 636 (DRAWINGS_pink) before the pink N shows (646).
Lists: DRAWINGS (#ffffff, flat), DRAWINGS_pink (#e8a2c8, behind the white; the pink liquid before the letters).
Text: TITLES, letter by letter: IN AND OUT / ANIMATION, Lilita One 53 (cap ~37 sim px, reference cap ~38-39: a bold
rounded hand-marker caps face), cy 144 / 193; each letter pink (#e8a2c8) from its t_in, white from its whitening frame,
gone at its t_out (in 21.53-22.87 s, white 21.73-23.2, out 24.43-25.23). Line widths fit the reference (172-451 and
169-454 sim px; Lilita's D is ~5 px wider than the reference's).
Not captured yet: everything from 645 on as liquid; the pink letter pieces are the pink TITLE phase (not liquid).
"""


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


FRAMES = []
DRAWINGS = []


DRAWINGS_pink = []


def _add(f, d, pink=None):
    FRAMES.append(f)
    DRAWINGS.append(d)
    DRAWINGS_pink.append(pink or [])


# 627 the hook left by E06's swirl closes into a thick open ring (C) round (222,175), its tip at the bottom (220,231)
_add(627, [P([(178, 152), (180, 136), (190, 124), (205, 118), (225, 117), (245, 121), (258, 130), (267, 145),
              (270, 165), (268, 185), (262, 203), (250, 217), (235, 227), (220, 231), (232, 221), (246, 208),
              (255, 192), (258, 174), (256, 157), (248, 146), (235, 139), (222, 138), (208, 143), (198, 152),
              (190, 158), (182, 158)])])
# 628 the C reaches further left and down (170-270, 117-231)
_add(628, [P([(170, 150), (174, 135), (188, 123), (205, 118), (225, 117), (245, 121), (258, 130), (267, 145),
              (270, 165), (268, 185), (262, 203), (250, 217), (235, 227), (220, 232), (232, 221), (246, 208),
              (255, 192), (258, 174), (256, 157), (248, 146), (235, 140), (222, 140), (208, 144), (196, 152),
              (186, 162), (178, 166), (172, 160)])])
# 629 a full thick ring (160-267, 121-240), thicker at the bottom left
_add(629, [D(209, 180, 61, 58), D(185, 222, 24, 17), HD(216, 185, 39, 38)])
# 630 the ring (168-268, 126-231) with a hole (182-257, 142-217)
_add(630, [D(218, 178, 50, 52), HD(219, 180, 37, 37)])
# 631 the ring opens into a spiral (an outer arc, a thin inner arc) and throws a thick tail to the right (to 294,197)
_add(631, [S([(265, 137), (240, 128), (215, 127), (190, 131), (172, 145), (167, 170), (170, 195), (181, 215),
              (198, 228)], [3, 6, 8, 9, 9, 9, 9, 8, 8]),
           S([(240, 147), (215, 147), (195, 153), (186, 170), (187, 192), (198, 210), (212, 218)], [1.5, 3, 4, 4, 4, 3, 2]),
           S([(198, 228), (215, 227), (240, 216), (262, 205), (280, 197)], [9, 17, 19, 16, 12]), D(282, 197, 12, 11),
           D(268, 136, 4, 4)])
# 632 the tail thickens
_add(632, [S([(265, 137), (240, 128), (215, 127), (190, 131), (172, 145), (167, 170), (170, 195), (181, 215),
              (198, 228)], [3, 6, 8, 9, 9, 9, 9, 8, 8]),
           S([(240, 147), (215, 147), (195, 153), (186, 170), (187, 192), (198, 210), (212, 218)], [1.5, 3, 4, 4, 4, 3, 2]),
           S([(198, 229), (218, 228), (243, 218), (265, 207), (281, 199)], [10, 18, 19, 16, 13]), D(284, 200, 13, 12)])
# 633 the ring breaks: a top arc, a thick left arc, a thin inner arc; the tail sweeps right to (318,184)
_add(633, [S([(265, 140), (240, 135), (215, 136), (200, 142)], [2, 4, 5, 3]),
           S([(185, 150), (170, 165), (163, 185), (167, 205), (178, 222)], [3, 8, 10, 10, 9]),
           S([(240, 155), (215, 155), (197, 165), (192, 185), (200, 205)], [1, 3, 3.5, 3, 1.5]),
           S([(178, 220), (200, 222), (230, 209), (260, 202), (290, 193), (312, 184)], [9, 14, 18, 17, 13, 8]),
           D(315, 183, 7, 7)])
# 634 the left arc thins, the tail reaches (320,176)
_add(634, [S([(180, 155), (168, 170), (163, 190), (168, 208)], [2, 7, 8, 6]),
           S([(262, 150), (245, 145), (228, 145)], [1, 3, 2]),
           S([(180, 228), (205, 230), (235, 215), (265, 208), (295, 192), (318, 177)], [7, 13, 18, 16, 12, 7]),
           D(320, 176, 6, 6)])

# 636 the ring has broken: a crescent at the left, a thin streak on top; the tail rises into a thick arc sweeping
#     right (250-355, 176-215); a small pink ring at (222,187) where the N of ANIMATION will come
_add(636, [S([(178, 150), (165, 165), (158, 185), (162, 205), (175, 220)], [2, 6, 8, 7, 3]),
           S([(180, 172), (172, 185), (170, 200)], [1, 3, 1]), S([(190, 133), (210, 132), (232, 131)], [1, 3, 1]),
           S([(252, 214), (264, 203), (285, 191), (310, 186), (332, 189), (346, 198), (353, 208)], [4, 9, 11, 11, 10, 8, 6]),
           S([(240, 232), (255, 222), (268, 212)], [2, 5, 3])], [D(222, 187, 7, 6), HD(222, 187, 3, 3)])
# 640 the arc travels right (258-372, 183-229) and thickens at its right end; pieces at the left; the pink ring grows
_add(640, [S([(175, 186), (166, 200), (165, 214)], [2, 5, 2]),
           S([(260, 224), (274, 211), (293, 200), (315, 194), (338, 196), (354, 206), (363, 219), (367, 230)],
             [3, 7, 10, 12, 13, 13, 11, 8]),
           S([(255, 196), (268, 188), (282, 182)], [1, 3, 1])], [D(220, 191, 9, 12), HD(222, 191, 4, 5)])
# 644 the arc's head has become a big white comma blob over the O of ANIMATION (383-440, 176-250); streaks behind it
_add(644, [S([(245, 192), (268, 190), (290, 186), (304, 184)], [1, 3, 3, 1]),
           S([(333, 193), (350, 205), (365, 225)], [1, 4, 2]),
           P([(420, 179), (430, 176), (438, 182), (440, 200), (438, 220), (432, 238), (425, 248), (410, 250), (392, 249),
              (383, 244), (395, 240), (410, 236), (418, 225), (418, 205), (415, 190)])],
     [D(218, 192, 10, 13), HD(222, 192, 4, 5)])

TIMES = [round(f / 30.0, 4) for f in FRAMES]
ORDER = ["DRAWINGS_pink", "DRAWINGS"]
COLOURS = {"DRAWINGS_pink": "#e8a2c8", "DRAWINGS": "#ffffff"}
STYLE = "flat"

# One TITLE per letter and colour phase: (letter, cx, cy, frame in (pink), frame white, frame out). Lilita One 53
# (cap ~37-38 sim px; the reference is a bold rounded hand-marker caps face). Letter centres read off frame 710 at
# 1.6x; the pink->white and out frames off 2-frame sheets (648-704, 728-768), +-2-3 frames.
_LETTERS = [
    ("I", 180, 144, 662, 667, 748), ("N", 208, 144, 662, 668, 744), ("A", 253, 144, 663, 676, 739),
    ("N", 288, 144, 678, 686, 754), ("D", 321, 144, 680, 688, 757), ("O", 366, 144, 680, 690, 746),
    ("U", 404, 144, 682, 692, 738), ("T", 437, 144, 686, 696, 736),
    ("A", 187, 193, 654, 660, 752), ("N", 222, 193, 646, 652, 742), ("I", 249, 193, 651, 658, 741),
    ("M", 283, 193, 664, 668, 744), ("A", 323, 193, 686, 692, 755), ("T", 355, 193, 677, 681, 757),
    ("I", 380, 193, 675, 679, 733), ("O", 405, 193, 659, 674, 739), ("N", 438, 193, 672, 676, 744),
]
TITLES = []
for _c, _x, _y, _a, _w, _b in _LETTERS:
    for _t0, _t1, _col in ((_a, _w, "#e8a2c8"), (_w, _b, "#ffffff")):
        TITLES.append({"text": _c, "cx": _x, "cy": _y, "size_px": 53, "colour": _col, "t_in": round(_t0 / 30.0, 3),
                       "t_out": round(_t1 / 30.0, 3), "font": "Lilita One", "weight": 400, "front": True})
