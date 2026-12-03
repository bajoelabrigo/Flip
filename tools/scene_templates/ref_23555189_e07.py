"""23555189 E07 (Titulo liquido: IN AND OUT ANIMATION over the blue wall -- the footage is not drawn), drawing by
drawing, read by eye off the grid and written by hand. Sim px. --box 140,60,500,260. 30 fps.
STATUS: DONE -- 52 drawings, frames 627-770 (20.90-25.67 s): 627-634 on ones, 636-644 on twos, 645-698 on twos,
one empty drawing for the clean hold 702-733, the exit on fours (734-770).
What happens after 644: the comma turns into a white arch over the O of ANIMATION (646), smears left into a bean and a
swoosh (648-652), pulls up into a drop hanging over AND (654-660), swings over into the big ring curl over the O of OUT
that comes down into a bowl over T-I-O-N of ANIMATION (662-668), falls into a cloud round the O (670-672), streams
left into a swoosh and a smile-shaped crescent (674-680), a white ) and an arch over AND, a splash curl over OUT
(682-688), a last blob and thin swirl lines over AND that fade (692-698). Exit (734-768): the letters (TITLES) go out
right to left; what stays is drawn as liquid: stroke pieces, thin rings, drops and specks floating up.
Pink pieces round the letters as they land are DRAWINGS_pink (pink blobs behind the white).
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
Not captured: the letters breaking apart WHILE their TITLE is still on (a TITLE is whole until its out frame); the
exit is held on fours (pieces change every 2 frames in the reference); specks under ~1 px; the inner spiral lines of
the ring curl are one thin stroke. The red comma at 768-770 belongs to the next element.
TITLE AUDIT (2026-12-03): the source promo's own English sample text («IN AND OUT / ANIMATION») is not copied: the
titles say «ENTRA Y SALE / ANIMACIÓN» (Spanish sample text the user edits) at the same place; sizes and letter
positions refitted to the old line widths (measured with PIL on the same font). Everything above about the text
describes the reference. Line 1 size 46.2 (was 53: the Spanish line is wider), line 2 52.5; each new letter takes the
timing of the nearest old letter, so the drops and broken pieces drawn where letters of the old words were stay near
the new letters at the same spots."""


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
# 638 the arc rises (237-362, 177-236), thick at its right end; the left crescent; the pink ring
_add(638, [S([(172, 178), (160, 192), (157, 207), (162, 220)], [2, 5, 6, 2]),
           S([(238, 235), (254, 218), (272, 202), (292, 190), (315, 183), (336, 187), (350, 199), (358, 213), (361, 223)],
             [2, 5, 8, 9, 10, 11, 11, 9, 6])], [D(222, 188, 8, 10), HD(222, 188, 3, 4)])
# 640 the arc travels right (258-372, 183-229) and thickens at its right end; pieces at the left; the pink ring grows
_add(640, [S([(175, 186), (166, 200), (165, 214)], [2, 5, 2]),
           S([(260, 224), (274, 211), (293, 200), (315, 194), (338, 196), (354, 206), (363, 219), (367, 230)],
             [3, 7, 10, 12, 13, 13, 11, 8]),
           S([(255, 196), (268, 188), (282, 182)], [1, 3, 1])], [D(220, 191, 9, 12), HD(222, 191, 4, 5)])
# 642 the arc (258-392, 181-247) bends down at the right into the comma blob forming over the O (387-434, 218-252)
_add(642, [S([(170, 186), (165, 200), (166, 214)], [1.5, 4, 1.5]),
           S([(258, 222), (272, 205), (292, 190), (315, 183), (338, 190), (356, 205), (368, 222), (378, 237), (392, 246)],
             [2, 5, 8, 10, 11, 12, 12, 11, 10]),
           P([(390, 249), (396, 240), (410, 235), (420, 228), (426, 218), (432, 222), (435, 235), (428, 246), (415, 251),
              (398, 252)])], [D(220, 190, 10, 13), HD(222, 190, 4, 5)])
# 644 the arc's head has become a big white comma blob over the O of ANIMATION (383-440, 176-250); streaks behind it
_add(644, [S([(245, 192), (268, 190), (290, 186), (304, 184)], [1, 3, 3, 1]),
           S([(333, 193), (350, 205), (365, 225)], [1, 4, 2]),
           P([(420, 179), (430, 176), (438, 182), (440, 200), (438, 220), (432, 238), (425, 248), (410, 250), (392, 249),
              (383, 244), (395, 240), (410, 236), (418, 225), (418, 205), (415, 190)])],
     [D(218, 192, 10, 13), HD(222, 192, 4, 5)])

# 646 the comma becomes a thick white arch over the O of ANIMATION (373-440, 158-207) with drips at its right foot;
#     splash bits at (345-368, 203-232); at the N of ANIMATION a white blob with pink at both sides (the pink N lands)
_add(646, [P([(373, 184), (374, 168), (385, 160), (400, 157), (415, 159), (428, 166), (437, 175), (440, 188), (438, 200),
              (433, 207), (429, 199), (426, 188), (419, 178), (407, 172), (395, 172), (385, 177), (380, 186)]),
           D(428, 215, 3, 5), D(420, 220, 2, 4), S([(345, 203), (355, 208), (362, 215)], [1, 2, 1]),
           S([(360, 212), (368, 225)], [2, 1]), D(345, 232, 2, 3), S([(275, 205), (286, 199)], [1, 1]),
           D(222, 186, 10, 14)],
     [D(207, 190, 6, 16), D(240, 188, 5, 13)])
# 648 the arch smears left into a long bean (330-432, 157-199) thick at its left; drips; bits under it
_add(648, [P([(330, 193), (335, 180), (345, 172), (360, 166), (375, 160), (395, 157), (412, 158), (425, 163), (432, 172),
              (431, 186), (425, 180), (418, 173), (405, 169), (390, 171), (378, 178), (370, 188), (360, 196), (345, 199)]),
           S([(428, 186), (433, 200)], [2, 1]), S([(365, 206), (362, 222), (358, 238)], [1, 2, 1]),
           D(222, 190, 10, 13)],
     [D(206, 192, 6, 16), D(240, 190, 6, 14)])

# 650 the bean swings left into a swoosh: a thick head at (283-305, 144-170) sweeping down and right into a tail along
#     y ~190 (to 380); a thin streak above; drops; pink round the N of ANIMATION
_add(650, [P([(283, 148), (292, 144), (300, 148), (305, 160), (315, 172), (330, 179), (350, 182), (368, 183), (380, 186),
              (376, 192), (355, 195), (330, 195), (310, 190), (296, 180), (287, 166)]),
           S([(335, 180), (350, 174), (368, 168), (383, 166)], [1, 2, 2, 1]), D(398, 170, 4, 2), D(427, 196, 1.5, 3),
           D(370, 228, 1, 2), D(220, 190, 9, 14)],
     [D(199, 193, 8, 16), D(245, 190, 8, 19), D(393, 200, 3, 3)])
# 652 the head stands up into a big ( at the left (282-306, 113-178), the tail runs right along y ~180 (to 392)
_add(652, [P([(290, 115), (300, 113), (305, 122), (302, 140), (305, 155), (315, 165), (335, 172), (360, 176), (385, 178),
              (392, 182), (380, 187), (355, 188), (330, 186), (310, 182), (295, 172), (285, 155), (282, 135)]),
           S([(345, 170), (365, 163), (385, 160), (398, 163)], [1, 2, 2, 1]), D(423, 195, 1.5, 2.5)],
     [D(193, 192, 10, 17), D(248, 191, 8, 19), D(213, 152, 6, 3), D(393, 198, 3, 3)])

# 654 the ( pulls up into a drop hanging over AND (280-322, 93-168), its tail down to the left; streak bits to the right
_add(654, [P([(300, 94), (313, 93), (321, 100), (320, 112), (312, 125), (303, 140), (295, 155), (289, 168), (283, 165),
              (280, 150), (281, 130), (285, 112), (292, 99)]),
           S([(318, 177), (330, 182), (345, 183)], [1, 2, 1]), S([(350, 172), (365, 168), (385, 165)], [1, 2, 1]),
           D(390, 177, 2, 2), S([(300, 170), (303, 176)], [1.5, 1])],
     [D(188, 190, 8, 19), D(252, 190, 10, 19), D(210, 152, 9, 4), D(393, 198, 6, 8)])
# 656 the drop leans right (281-340, 85-157): a wide head, the tail down to the left; streak bits
_add(656, [P([(300, 92), (315, 86), (330, 85), (339, 90), (337, 100), (325, 108), (312, 118), (303, 132), (297, 148),
              (290, 157), (283, 150), (281, 130), (285, 108), (290, 98)]),
           S([(322, 180), (340, 183), (358, 181)], [1, 2, 1]), S([(350, 177), (368, 172), (383, 170)], [1, 2, 1]),
           D(345, 190, 4, 2)],
     [D(187, 184, 9, 15), D(265, 184, 5, 14), D(203, 152, 15, 4), D(398, 185, 5, 10)])

# 658 the drop rises over AND (282-340, 79-133); streak bits along y ~178; pink pieces round A-N-I and the O
_add(658, [P([(295, 85), (310, 80), (330, 79), (340, 85), (337, 95), (325, 100), (312, 106), (302, 115), (295, 125),
              (288, 133), (282, 128), (283, 110), (288, 95)]),
           S([(318, 178), (330, 183), (345, 180), (358, 178)], [1, 2, 2, 1]), D(365, 182, 3, 2),
           S([(340, 172), (352, 170)], [1, 1])],
     [D(180, 190, 9, 19), D(190, 156, 10, 6), D(208, 147, 11, 9), D(253, 154, 7, 7), D(266, 190, 7, 17),
      D(393, 198, 12, 10)])
# 660 the drop flattens into a wide comma to the right (281-357, 84-135)
_add(660, [P([(283, 131), (287, 115), (295, 100), (307, 90), (322, 84), (340, 84), (353, 87), (357, 95), (347, 101),
              (332, 106), (318, 112), (305, 120), (295, 130), (288, 135)]),
           S([(315, 178), (325, 185), (340, 188)], [1, 2, 1]), D(353, 186, 3, 2), S([(330, 178), (345, 176)], [1, 1])],
     [D(180, 193, 9, 18), D(198, 145, 21, 12), D(256, 148, 13, 10), D(268, 190, 8, 15), D(393, 195, 15, 13)])

# 662 the comma swings over into a thick arch over AND/OUT (287-391, 83-130); pink round the letters coming in
_add(662, [P([(287, 120), (292, 105), (302, 94), (318, 86), (338, 83), (358, 85), (375, 91), (387, 100), (391, 112),
              (390, 126), (385, 130), (376, 120), (366, 110), (350, 102), (330, 100), (312, 103), (300, 112), (292, 122)]),
           S([(392, 182), (385, 193), (390, 205)], [2, 4, 2])],
     [D(176, 195, 5, 13), D(188, 148, 12, 9), D(258, 148, 10, 11), D(267, 190, 6, 16), D(395, 195, 18, 15)])
# 664 the arch grows and its right side comes down (293-397, 85-175): the start of the big ring curl over the O of OUT
_add(664, [P([(293, 108), (300, 98), (313, 91), (340, 85), (367, 88), (387, 101), (397, 125), (396, 145), (393, 160),
              (383, 172), (374, 165), (373, 145), (373, 125), (363, 107), (340, 99), (317, 101), (300, 111)]),
           S([(392, 182), (386, 193), (392, 204)], [2, 4, 2])],
     [D(176, 194, 5, 14), D(200, 140, 22, 11), D(260, 145, 12, 16), D(279, 188, 7, 16), D(393, 192, 20, 16)])

# 666 the big ring curl: the arch over OUT runs down its right side into a bowl over the T and I of ANIMATION
#     (297-397, 83-213), a thin inner curl line inside it
_add(666, [P([(297, 98), (310, 90), (330, 84), (355, 83), (375, 90), (388, 103), (396, 125), (394, 145), (393, 160),
              (390, 190), (380, 213), (362, 212), (350, 193), (353, 167), (370, 160), (380, 133), (373, 113), (353, 100),
              (327, 97), (307, 103)]),
           S([(320, 103), (340, 101), (358, 109), (368, 125), (366, 145), (360, 155)], [1, 1.5, 2, 2, 1.5, 1])],
     [D(200, 137, 23, 12), D(265, 142, 17, 17), D(284, 189, 6, 18), D(405, 189, 15, 18)])
# 668 the curl thins at the top (300-395, 88-118), its right side comes down into the bowl (346-395, 165-218)
_add(668, [P([(300, 92), (312, 88), (325, 92), (340, 97), (362, 99), (380, 106), (390, 118), (395, 135), (395, 155),
              (393, 175), (392, 195), (388, 212), (375, 218), (355, 216), (347, 205), (346, 185), (350, 170), (360, 165),
              (372, 168), (378, 160), (380, 140), (377, 125), (368, 115), (350, 110), (333, 108), (318, 103), (305, 100)]),
           S([(347, 120), (362, 127), (372, 140), (372, 150)], [1, 1.5, 1.5, 1])],
     [D(198, 136, 22, 11), D(265, 143, 15, 18), D(285, 193, 5, 18), D(398, 191, 21, 20)])

# 670 the curl falls into a white blob wrapping the O and the N of ANIMATION (358-447, 168-235), the O showing through;
#     thin streaks above it
_add(670, [P([(360, 183), (368, 175), (380, 170), (395, 168), (410, 172), (420, 180), (430, 183), (440, 190), (447, 203),
              (447, 218), (440, 230), (428, 235), (415, 233), (405, 228), (395, 223), (385, 225), (372, 224), (362, 215),
              (358, 200)]), HD(405, 196, 9, 12),
           S([(368, 140), (375, 155), (372, 170)], [1, 1.5, 1]), S([(385, 135), (390, 150)], [1, 1]),
           D(318, 86, 3, 2), D(330, 88, 2, 1.5)],
     [D(181, 128, 9, 5), D(285, 141, 5, 12), D(288, 190, 5, 17), D(413, 180, 5, 7)])
# 672 the blob swells into a round cloud over O and N (350-447, 155-231); the O and a dark arc right of it show through
_add(672, [P([(350, 185), (360, 166), (380, 155), (413, 159), (440, 171), (447, 191), (440, 218), (420, 228), (393, 231),
              (367, 225), (353, 211)]), HD(397, 195, 13, 15), HS([(420, 195), (428, 207), (425, 222)], [2, 3, 2])],
     [D(286, 145, 6, 10)])

# 674 the cloud streams left into a thick swoosh along line 2 (320-447, 156-207), a white ring arc under the O, drips
_add(674, [P([(320, 185), (325, 176), (333, 172), (360, 163), (387, 156), (413, 157), (433, 163), (447, 177), (445, 192),
              (440, 205), (432, 200), (425, 190), (415, 180), (400, 177), (385, 180), (372, 192), (360, 200), (340, 203),
              (325, 197)]),
           S([(372, 205), (385, 222), (405, 228), (425, 220), (437, 205)], [2, 3, 3, 3, 2]), S([(440, 205), (442, 220)], [2, 1])],
     [D(178, 128, 6, 5), D(287, 142, 9, 15), D(300, 195, 3, 12), D(435, 188, 5, 9)])
# 676 the swoosh slides left (297-420, 155-195) and the ring wraps the O (375-447, 160-218); pink drops above it
_add(676, [P([(297, 167), (305, 161), (313, 159), (347, 155), (373, 155), (400, 158), (420, 161), (426, 168), (415, 172),
              (400, 175), (390, 180), (380, 185), (353, 191), (327, 195), (303, 186)]),
           S([(375, 195), (380, 210), (395, 218), (415, 217), (430, 208), (440, 195), (437, 180), (428, 168)],
             [2, 2.5, 3, 3, 3, 2.5, 2, 1.5])],
     [D(287, 142, 9, 16), D(300, 195, 3, 10), D(333, 154, 3, 6), D(356, 154, 3, 6), D(398, 157, 9, 3), D(432, 196, 4, 7)])

# 678 the swoosh bends into a thick crescent (a smile) under AND OUT (288-392, 138-195); specks under the O
_add(678, [P([(288, 140), (295, 160), (305, 178), (320, 190), (340, 195), (360, 192), (375, 182), (385, 168), (392, 150),
              (388, 145), (380, 155), (368, 165), (350, 172), (335, 173), (320, 165), (308, 152), (298, 138)]),
           D(372, 212, 2, 2), D(385, 215, 2, 1.5), D(398, 213, 2, 2), D(408, 222, 1.5, 1.5),
           S([(355, 205), (362, 215)], [1.5, 1])],
     [D(283, 133, 7, 7), D(303, 195, 4, 15), D(328, 142, 5, 15), D(356, 141, 4, 12), D(396, 152, 7, 5),
      D(436, 190, 7, 20)])
# 680 the crescent shrinks to the left (290-380, 148-197) as the A and T of ANIMATION fill; pink pieces round OUT
_add(680, [P([(290, 150), (296, 168), (308, 185), (325, 195), (345, 197), (362, 190), (375, 178), (380, 165), (372, 163),
              (360, 172), (345, 177), (328, 174), (315, 165), (305, 150)]),
           D(385, 220, 2, 2), D(400, 225, 2, 2), D(420, 215, 2, 2)],
     [D(326, 141, 7, 10), D(360, 145, 7, 7), D(395, 143, 8, 5), D(306, 198, 4, 13), D(442, 195, 5, 16)])

# 682 what is left of the crescent stands up as a white ) over the N of AND (283-307, 107-180); pink pieces as OUT fills
_add(682, [S([(295, 108), (300, 125), (300, 145), (296, 165), (290, 180)], [3, 6, 8, 7, 4]),
           D(372, 212, 1.5, 1.5), D(398, 220, 2, 1.5)],
     [D(345, 184, 5, 16), D(427, 157, 6, 16), D(444, 195, 5, 17)])
# 684 the ) throws an arch over AND OUT (273-382, 86-125)
_add(684, [S([(278, 122), (290, 103), (310, 90), (335, 86), (358, 90), (375, 98), (382, 108)], [5, 7, 8, 8, 8, 6, 3]),
           S([(297, 112), (302, 130), (302, 150), (298, 170), (292, 183)], [3, 6, 7, 6, 3])],
     [D(345, 184, 5, 14), D(428, 155, 5, 12)])
# 686 the arch gathers into a splash curl over the O of OUT (338-388, 70-124)
_add(686, [P([(338, 105), (345, 92), (355, 80), (365, 72), (375, 70), (383, 78), (380, 88), (372, 95), (378, 103),
              (386, 110), (388, 122), (378, 124), (365, 120), (352, 118), (342, 115)])], [D(428, 152, 5, 8)])
# 688 a small curl left over the O and U of OUT (367-393, 74-120)
_add(688, [S([(372, 78), (380, 85), (385, 98), (383, 112), (378, 120)], [2, 4, 5, 4, 2]), D(390, 103, 3, 4)],
     [D(428, 152, 4, 6)])

# 690 the curl has sunk into the letters; two pink drops over the T of OUT
_add(690, [], [D(425, 104, 3, 3), D(436, 104, 2, 2)])
# 692 a white blob rises over the N and D of AND (287-308, 104-175); pink drops
_add(692, [P([(290, 110), (298, 104), (306, 108), (308, 120), (303, 132), (306, 145), (303, 160), (298, 175), (292, 170),
              (290, 155), (287, 140), (289, 125)])], [D(425, 90, 3, 3), D(438, 112, 2, 3)])
# 694 the blob curls into a thin white swirl over AND (283-320, 90-150)
_add(694, [S([(318, 100), (308, 92), (296, 96), (290, 108), (296, 120), (310, 122), (318, 132), (312, 145), (298, 150),
              (285, 145)], [2, 3, 4, 4, 3, 3, 3, 3, 2, 1])], [D(422, 88, 2, 2), D(440, 115, 2, 3)])
# 696 the swirl opens into thin cloud lines (295-350, 90-130)
_add(696, [S([(300, 125), (298, 110), (310, 98), (325, 93), (342, 95), (350, 105), (345, 115), (335, 112)],
             [1, 2, 2.5, 2.5, 2, 2, 1.5, 1]), S([(315, 115), (330, 108), (338, 120)], [1, 1.5, 1])],
     [D(422, 87, 1.5, 1.5), D(435, 110, 2, 2)])
# 698 the lines fade (310-365, 85-115)
_add(698, [S([(312, 110), (320, 98), (335, 92), (350, 95), (362, 103)], [1, 1.5, 1.5, 1.5, 1]),
           S([(330, 108), (345, 103), (355, 110)], [1, 1, 0.8])], [D(435, 103, 1.5, 1.5)])
# 702-729 clean hold: only the letters
_add(702, [])

# 734 the exit starts from the right: the I of ANIMATION is gone, nothing liquid yet
_add(734, [])
# 738 the T and U of OUT have broken: the T's bar left as a stroke piece, a speck; a dot where the I of ANIMATION was
_add(738, [S([(420, 127), (440, 126)], [4, 4]), D(372, 199, 3, 3), D(403, 140, 2, 2)])
# 742 a small white ring piece where the U of OUT was (400-422, 141-159), specks
_add(742, [D(411, 150, 10, 9), HD(411, 150, 5, 4), D(410, 175, 2, 2), D(398, 173, 3, 3)])
# 746 the ring drifts up-right (419-441, 126-148), a speck, a curved stroke piece over the last N
_add(746, [D(430, 137, 11, 11), HD(430, 137, 7, 7), D(392, 155, 3, 3),
           S([(422, 190), (432, 182), (442, 185)], [2, 2.5, 1.5])])

# 750 a thin ring rises at the top right (424-450, 113-141); streak pieces where A and N of ANIMATION broke; specks
_add(750, [D(437, 127, 13, 14), HD(437, 127, 11, 12), S([(437, 200), (447, 190), (455, 195)], [1.5, 2, 1]),
           S([(170, 200), (185, 197)], [2, 2]), S([(195, 195), (215, 198)], [1.5, 2]), D(397, 152, 4, 5)])
# 754 a round drop where the first N of ANIMATION was (238-256, 195-215), a broken I piece, a stroke chain at the right
_add(754, [D(247, 205, 9, 10), S([(262, 160), (266, 172), (270, 185)], [2.5, 3, 2]),
           S([(395, 150), (390, 165), (397, 178)], [2, 3, 2]), D(407, 135, 3, 4)])
# 758 everything is pieces: a stroke piece from AND (279-328, 129-141), two thin rings, a curved piece, specks
_add(758, [S([(282, 135), (295, 131), (310, 132), (326, 136)], [3, 6, 6, 2]), D(385, 147, 7, 7), HD(385, 147, 5, 5),
           S([(238, 152), (243, 165)], [1.5, 1]), D(275, 165, 2, 3), S([(355, 180), (365, 173), (378, 172)], [2, 2.5, 1.5]),
           D(227, 205, 8, 9), HD(227, 205, 6, 7), D(280, 208, 3, 3), D(345, 185, 2, 2), D(404, 137, 4, 4)])
# 762 a half-filled ring floats up (317-337, 115-135); drops and specks
_add(762, [D(327, 125, 10, 10), HD(328, 126, 7, 7), D(297, 135, 3, 3), D(320, 162, 3, 6, 0.4),
           S([(390, 132), (393, 147)], [2, 1.5]), D(245, 152, 2, 2), D(277, 200, 5, 5), HD(277, 200, 3.5, 3.5)])
# 766 a thin ring (325-349, 107-127), drops and a streak
_add(766, [D(280, 122, 4, 4), D(337, 117, 12, 10), HD(337, 117, 10, 8), D(320, 152, 3, 3),
           S([(330, 168), (340, 177)], [2, 1]), D(245, 152, 1.5, 1.5)])
# 768 the last faint ring and a speck (the red comma at 768-770 belongs to the next element)
_add(768, [D(272, 122, 3, 3), D(342, 117, 13, 10), HD(342, 117, 12, 9)])
# 770 gone
_add(770, [])

TIMES = [round(f / 30.0, 4) for f in FRAMES]
ORDER = ["DRAWINGS_pink", "DRAWINGS"]
COLOURS = {"DRAWINGS_pink": "#e8a2c8", "DRAWINGS": "#ffffff"}
STYLE = "flat"

# One TITLE per letter and colour phase: (letter, cx, cy, size, frame in (pink), frame white, frame out). Lilita One 53
# (cap ~37-38 sim px; the reference is a bold rounded hand-marker caps face). Letter centres read off frame 710 at
# 1.6x; the pink->white and out frames off 2-frame sheets (648-704, 728-768), +-2-3 frames.
_LETTERS = [
    ("E", 180.4, 144, 46.2, 662, 667, 748), ("N", 206.7, 144, 46.2, 662, 668, 744),
    ("T", 233.5, 144, 46.2, 663, 676, 739), ("R", 258.9, 144, 46.2, 663, 676, 739),
    ("A", 287.8, 144, 46.2, 678, 686, 754), ("Y", 325.9, 144, 46.2, 680, 688, 757),
    ("S", 360.8, 144, 46.2, 680, 690, 746), ("A", 388.1, 144, 46.2, 682, 692, 738),
    ("L", 413.5, 144, 46.2, 682, 692, 738), ("E", 435.0, 144, 46.2, 686, 696, 736),
    ("A", 183.1, 193, 52.5, 654, 660, 752), ("N", 217.5, 193, 52.5, 646, 652, 742),
    ("I", 245.8, 193, 52.5, 651, 658, 741), ("M", 281.0, 193, 52.5, 664, 668, 744),
    ("A", 322.2, 193, 52.5, 686, 692, 755), ("C", 354.2, 193, 52.5, 677, 681, 757),
    ("I", 380.2, 193, 52.5, 675, 679, 733), ("Ó", 409.9, 193, 52.5, 659, 674, 739),
    ("N", 445.3, 193, 52.5, 672, 676, 744),
]
TITLES = []
for _c, _x, _y, _s, _a, _w, _b in _LETTERS:
    for _t0, _t1, _col in ((_a, _w, "#e8a2c8"), (_w, _b, "#ffffff")):
        TITLES.append({"text": _c, "cx": _x, "cy": _y, "size_px": _s, "colour": _col, "t_in": round(_t0 / 30.0, 3),
                       "t_out": round(_t1 / 30.0, 3), "font": "Lilita One", "weight": 400, "front": True})
