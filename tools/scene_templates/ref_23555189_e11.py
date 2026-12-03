"""23555189 E11 (Titulo liquido: Easy to change the lenght of animation over the pink papers -- the footage is not
drawn; the typo «lenght» is the video's), drawing by drawing, read by eye off the grid and written by hand. Sim px.
--box 220,80,470,310. 30 fps.
STATUS: done -- 45 drawings, frames 953-1124 (31.77-37.47 s): the entrance on threes (953-1041, 953-957 on ones/twos;
the strokes move in steps), one empty drawing for the clean hold 1041-1089, the exit on twos/threes (1090-1121),
empty at 1124. The element starts at 953 (31.77 s), a little before the LIST's 31.93, while E10's last violet
scraps are still on screen.
What happens: 953-963 a white blob at the top left stretches into a long streak with a slit that runs right along
line 1, splashing rays at its tail; 966-969 it curls down into a C at the right with bubble rings; 972-981 it sweeps
back left along line 2 as a comet/tadpole and turns into a J-hook at the left; 984-990 it flips up along line 1,
bursts into bubble rings at the left and runs right again; 990-999 a swoosh runs down the right end of "to" and
"change" and becomes a comet along line 3; 1002-1008 it slides left, rises up the left side and curls under the C,
a bubble blob drops onto line 4; 1011-1020 thin swirls and a big bubble ring under the lines; 1023-1038 a thin
curve down the right end of lines 3-4 and round under "animation", two last rings; hold. Exit: 1090-1103 sky-blue
drops pop at the right of "change" and slide down-left, blue blobs over "nge" and "the"; 1106-1109 the letters break
into white blobs and rings round the blue; 1112-1121 thick white rings, a C, drops and bubbles thin out; 1124 gone.
Lists: DRAWINGS (white #ffffff) and DRAWINGS_blue (sky blue #5cb6ea, in front). Rings are R() (thin closed strokes).
Text: TITLES, word by word, Chewy (a bold bouncy rounded hand face like the reference's), white, in front of the
liquid: «Easy to» 64 px cy 120, «change» 60 px cy 182, «the lenght» 40 px cy 226, «of animation» 35 px cy 268 (sizes
set so each line's ink width matches the reference read off frame 1060 at 2.4x: line 1 245.5-427.5 vs 245-428,
line 2 252.5-422.5 vs 252-423, line 3 250.5-419.5 vs 249-422, line 4 246.5-417.5 vs 246-418; cy centres the
reference's letters). In 987-1011 as the strokes pass, out 1110-1120 as the blobs and rings eat them.
Read at 1.25-2.2x; red outline checked at 1-2.2x (957-1017, 1100-1112).
Not captured: the letters are revealed in fragments for ~30 frames (972-1035) and break into pieces at the exit
(a TITLE is whole from its in frame to its out frame; the static fragments are text, not drawn as liquid); the
reference's uneven letter baselines; faint double lines inside the strokes (only the main slit is cut); the
entrance between the drawn frames (on threes, the reference is on ones); specks under ~1 px.
TITLE AUDIT (2026-12-03): the source promo's own English sample text («Easy to / change / the lenght / of animation»)
is not copied: the titles say «Es fácil / cambiar / la duración / de la animación» (Spanish sample text the user
edits) at the same place; sizes and letter positions refitted to the old line widths (measured with PIL on the same
font). Everything above about the text describes the reference. Each new word takes the timing of the nearest old
word."""
import math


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
    """A hollow bubble ring: a thin closed stroke of radius r (read off the grid)."""
    pts = [(round(cx + r * math.cos(k * math.pi / 8), 1), round(cy + r * math.sin(k * math.pi / 8), 1)) for k in range(17)]
    return S(pts, [hw] * 17)


FRAMES = []
DRAWINGS = []
DRAWINGS_blue = []


def _add(f, d, blue=()):
    FRAMES.append(f)
    DRAWINGS.append(d)
    DRAWINGS_blue.append(list(blue))


# 953 a small white blob at the left of the top line
_add(953, [D(238, 122, 5, 6)])
# 954 it stretches up to the right
_add(954, [S([(237, 124), (243, 118), (251, 112)], [5, 4.5, 2.5])])
# 955 a short streak (240-267, 104-113) with a little splash of rays under its tail
_add(955, [S([(240, 113), (250, 108), (260, 105), (266, 104)], [1.5, 4, 4.5, 3.5]), D(242, 113, 3, 3),
           S([(236, 110), (242, 114)], [1, 1.5]), S([(232, 121), (240, 117)], [1, 1.5]), S([(244, 118), (242, 126)], [1.5, 1]),
           S([(249, 121), (255, 124)], [1.5, 1])])
# 957 the streak grows to (288,103); rays splash out under its tail
_add(957, [S([(241, 115), (255, 109), (270, 105), (285, 103)], [2, 5, 5.5, 4.5]),
           S([(219, 120), (228, 117)], [0.8, 1.2]), S([(232, 112), (237, 116)], [1, 1.5]), S([(238, 127), (241, 121)], [0.8, 1.5]),
           S([(248, 120), (253, 125)], [1.2, 0.8]), S([(255, 119), (262, 121)], [1.2, 0.8]), D(236, 118, 2, 2)])
# 960 a long thin crescent (262-350, 93-113) with a slit along it; drops and rays left behind at the left
_add(960, [S([(262, 110), (280, 104), (300, 100), (320, 98), (340, 97), (350, 99)], [2, 5, 6, 6, 5, 3.5]),
           HS([(282, 106), (300, 103), (320, 101)], [0.6, 1, 0.6]),
           D(253, 119, 2.5, 2), D(239, 113, 1.5, 1.5), S([(220, 113), (226, 112)], [0.6, 1]), S([(237, 124), (240, 129)], [1, 0.6]),
           S([(250, 128), (255, 131)], [1, 0.6])])
# 963 the crescent travels right and dips (334-424, 96-134) with a slit; drops behind it
_add(963, [S([(334, 97), (350, 99), (370, 104), (390, 112), (408, 122), (420, 130), (424, 134)], [2.5, 5, 5.5, 5.5, 5, 4, 2.5]),
           HS([(342, 101), (365, 106), (385, 113), (400, 120)], [0.6, 1, 1, 0.6]),
           D(309, 101, 3, 3), D(279, 105, 2.5, 1.5), D(256, 110, 1, 1), D(240, 120, 1, 1)])
# 966 it curls round at the right into a C (395-443, 113-178) with an inner thin line; a ring at (443,145)
_add(966, [S([(394, 114), (410, 117), (422, 124), (431, 137), (433, 150), (428, 162), (418, 172), (405, 178)],
             [1.5, 3, 3.5, 4.5, 5.5, 6, 5.5, 3]),
           HS([(402, 119), (415, 124), (424, 134), (428, 147)], [0.6, 1, 1, 0.6]),
           R(443, 145, 5, 1.2), D(317, 99, 2, 1.5), D(357, 102, 3, 2), D(386, 112, 3, 2.5)])
# 969 the C swings down and left (387-432, 118-185); a double ring at its right; drops above
_add(969, [S([(405, 122), (417, 130), (427, 142), (430, 155), (424, 167), (412, 176), (398, 181), (388, 181)],
             [1.5, 3, 4, 5, 6, 6, 5, 3]),
           HS([(414, 131), (424, 144), (426, 157)], [0.6, 1, 0.6]),
           R(445, 150, 6, 1.5), R(433, 148, 4, 1.2), D(393, 116, 1.5, 1.5), D(402, 120, 2, 2), D(407, 124, 2, 2),
           D(370, 106, 1.5, 1.5)])
# 972 the stroke sweeps back left along line 2 as a thick comet (332-430, 152-184) with a thin inner line; bubble
#     rings at the right (435-456, 136-160); a thin streak stays at the top left
_add(972, [S([(333, 161), (345, 166), (360, 173), (375, 178), (392, 178), (408, 174), (420, 167), (428, 158), (430, 152)],
             [5, 6, 6, 5, 3.5, 2.5, 2, 1.5, 1]),
           R(449, 145, 8, 1.2), R(436, 147, 4, 1.2), R(444, 157, 4, 1), D(455, 157, 3, 3)])
# 975 the comet is a fat tadpole (284-357, 156-182) with a hooked inner line; dashes trail behind it to the right
_add(975, [S([(286, 177), (300, 172), (315, 167), (330, 161), (345, 160), (356, 164)], [7, 7.5, 7, 5, 3, 1.5]),
           HS([(312, 167), (330, 162), (348, 163)], [0.8, 1.2, 0.8]),
           D(429, 172, 2, 2.5), R(436, 144, 6, 1), R(465, 161, 5, 1)])
# 978 the tadpole moves left (265-330, 156-186) with a wave in its tail; dashes left on line 2; a faint ring
_add(978, [S([(266, 181), (280, 182), (295, 180), (308, 175), (318, 168), (326, 160), (330, 157)], [5, 6, 6, 5, 4, 2.5, 1]),
           S([(306, 176), (317, 168), (330, 162)], [1, 1.5, 0.8]),
           R(468, 159, 5, 1)])
# 981 the tadpole turns down into a J-hook at the left (246-300, 150-184) with a thin inner arc
_add(981, [S([(248, 152), (252, 164), (260, 174), (272, 180), (286, 182), (298, 180)], [3, 5, 5.5, 4, 2.5, 1]),
           S([(272, 172), (285, 170), (300, 171)], [0.8, 1.2, 0.8]), D(312, 159, 1.5, 1), D(315, 170, 1, 1)])
# 984 the hook flips up into a streak along line 1 (245-311, 127-142) with a ball at its left end and two thin tails
_add(984, [S([(245, 139), (260, 136), (275, 133), (290, 130), (303, 128), (311, 128)], [5, 4.5, 4.5, 4, 3, 1.5]),
           HS([(258, 137), (275, 135), (293, 133)], [0.6, 0.9, 0.6]),
           S([(245, 141), (244, 152), (246, 165)], [1.2, 1, 0.6]), S([(250, 142), (253, 155), (257, 168)], [1, 1, 0.6])])
# 987 the ball bursts into bubble rings (237-260, 132-148); the streak runs on along line 1 (326-389, 124-136)
_add(987, [R(245, 139, 6, 2), D(258, 137, 2, 2), D(255, 145, 2, 2),
           S([(326, 133), (340, 132), (355, 130), (370, 129), (382, 129), (389, 130)], [1.5, 2.5, 4, 4.5, 4, 2.5]),
           HS([(350, 131), (365, 130), (378, 130)], [0.6, 0.9, 0.6]),
           D(271, 140, 2.5, 1.5), D(289, 139, 2.5, 1.5), D(306, 138, 1.5, 1), D(317, 135, 2.5, 1)])
# 990 rings at the left; at the right the streak turns down into a swoosh past the o of "to" (403-436, 124-180)
_add(990, [R(242, 137, 8, 1.5), R(255, 141, 4, 1.2), R(244, 123, 3, 1),
           S([(403, 124), (415, 130), (425, 140), (432, 152), (435, 165), (434, 178)], [1.5, 3, 4, 4.5, 4, 2]),
           S([(411, 137), (420, 145), (427, 155), (430, 162)], [0.6, 0.9, 0.9, 0.6])])
# 993 the swoosh runs down the right end of "change" (410-440, 133-210); the rings at the left grow
_add(993, [R(239, 120, 3, 1), R(240, 138, 10, 1.5), R(251, 143, 5, 1.2), R(251, 129, 2.5, 1),
           S([(410, 133), (422, 143), (430, 155), (436, 170), (438, 185), (436, 200), (432, 208)], [1.5, 2.5, 3.5, 4.5, 5, 4.5, 2.5]),
           S([(420, 152), (428, 166), (432, 182), (432, 196)], [0.6, 0.9, 0.9, 0.6])])
# 996 the swoosh is a tall C at the right (398-442, 138-215); thin rings at the left
_add(996, [R(239, 116, 4, 1.2), R(234, 148, 7, 1), R(250, 150, 6, 1.2), R(251, 128, 3, 1),
           S([(398, 142), (410, 140), (420, 146), (428, 158), (434, 172), (438, 188), (437, 203), (432, 213)],
             [2, 3, 4, 4.5, 5, 5, 4, 2])])
# 999 the C runs down into a comet along line 3 (344-444, 188-260) with a thin line beside its tail; a ring at the
#     right end of "change"
_add(999, [S([(348, 254), (365, 255), (385, 253), (405, 248), (420, 240), (432, 228), (438, 212), (440, 195)],
             [5, 5.5, 5, 4, 3, 2, 1.5, 1]),
           S([(444, 198), (444, 215), (440, 232), (432, 248)], [0.6, 0.9, 0.9, 0.6]), R(432, 176, 6, 1.2)])
# 1002 the comet slides left under "the" (258-356, 236-260); rings at the right of "change"
_add(1002, [S([(262, 240), (275, 247), (290, 252), (310, 255), (330, 256), (355, 257)], [4, 5.5, 5.5, 4.5, 3, 1]),
            R(436, 170, 8, 1.2), R(444, 180, 3, 1)])
# 1005 it rises up the left side (236-305, 198-256); a bubble blob with a hole drops onto line 4 (328,268); drops
#      on the right of line 3
_add(1005, [S([(237, 200), (238, 215), (243, 230), (252, 242), (265, 250), (285, 254), (305, 255)], [3, 5, 6, 5.5, 4, 2, 0.8]),
            D(328, 268, 8, 8), HD(328, 268, 2, 2), D(344, 257, 2.5, 2.5),
            S([(380, 247), (392, 243)], [1, 1.2]), D(408, 241, 3, 4), D(416, 236, 2, 2), R(433, 172, 8, 1)])
# 1008 the swoosh curls into an arc under the C of "change" (236-270, 186-252); the blob grows bumps (314-360, 250-290);
#      strokes on the right of line 3
_add(1008, [S([(270, 187), (258, 189), (247, 194), (240, 202), (237, 212), (238, 224)], [1, 2.5, 3.5, 4, 3.5, 1.5]),
            S([(262, 200), (254, 206), (250, 216), (251, 226)], [1, 2, 1.5, 0.8]),
            S([(245, 228), (255, 240), (270, 248), (290, 252)], [0.6, 1, 1, 0.6]),
            D(330, 272, 8, 8), HD(330, 272, 3, 3), D(322, 257, 4, 4), D(340, 258, 4, 4), D(356, 262, 3, 2),
            S([(380, 256), (395, 252), (405, 246)], [1, 1.5, 1]), S([(411, 245), (416, 234), (418, 224)], [1.5, 1.5, 1])])
# 1011 thin swirls round the C of "change"; a big bubble ring under line 4 (322,278) with blobs over line 4
_add(1011, [S([(240, 205), (250, 195), (262, 188), (275, 186), (290, 190)], [0.8, 1.2, 1.5, 1.2, 0.6]),
            S([(255, 200), (270, 195), (290, 198), (305, 205)], [0.6, 1, 1, 0.6]),
            R(322, 278, 17, 1.5), D(296, 260, 5, 5), D(320, 258, 6, 6), D(345, 262, 6, 5), D(363, 260, 3, 3), D(378, 258, 2, 2)])
# 1014 the ring holds (318,276); a thin swirl over the left of line 3
_add(1014, [S([(285, 215), (292, 200), (303, 190), (315, 188)], [0.6, 1, 1, 0.6]), R(318, 276, 18, 1.5)])
# 1017 the ring sinks and grows (318,285); a small ring at (276,264); thin swirls under "change" and right of line 3
_add(1017, [R(318, 285, 20, 1.2), R(277, 264, 8, 1.5), S([(300, 210), (310, 196), (325, 186), (340, 182)], [0.6, 1, 1, 0.6]),
            S([(408, 244), (425, 236), (444, 234)], [0.6, 1, 0.6])])
# 1020 a ring at the left of line 4 (270,264); thin swirls along line 3 and at the right of "change"
_add(1020, [R(270, 264, 12, 1.2), S([(310, 214), (330, 210), (355, 208), (380, 212), (395, 218)], [0.6, 1, 1, 1, 0.6]),
            S([(388, 210), (405, 198), (425, 195)], [0.6, 1, 0.6])])
# 1023 a thin curve at the right end of "lenght" (395-420, 196-244)
_add(1023, [S([(395, 200), (410, 205), (420, 220), (418, 240)], [0.6, 1, 1, 0.6])])
# 1026 it thickens into a C at the right of "ht" (414-438, 212-260); a drop under line 4
_add(1026, [S([(420, 214), (432, 220), (437, 232), (434, 246), (426, 256)], [1, 2, 3, 2.5, 1]), D(400, 264, 2, 1.5)])
# 1029 a ring at (430,222) and a thin curve down the right of line 4 with a drop at its foot (412-436, 244-292)
_add(1029, [R(430, 222, 6, 1.2), S([(426, 244), (432, 258), (430, 272), (422, 284)], [0.6, 1.2, 1.2, 0.6]), D(420, 284, 3, 5)])
# 1032 the curve runs round under "animation" (375-438, 236-296); the ring holds
_add(1032, [R(431, 220, 7, 1.2), S([(434, 236), (438, 252), (436, 268), (428, 282), (415, 292), (395, 296), (375, 296)],
                                   [0.6, 1, 1.2, 1.5, 1.5, 1, 0.6])])
# 1035 the curve is a faint thread (370-441, 232-292); two rings at the right of "ht"
_add(1035, [R(422, 214, 6, 1), R(437, 212, 5, 1),
            S([(440, 232), (441, 250), (436, 268), (425, 282), (410, 290), (390, 292), (372, 290)], [0.5, 0.8, 1, 1, 1, 0.8, 0.5])])
# 1038 only two faint rings are left
_add(1038, [R(422, 217, 6, 1), R(448, 232, 6, 1)])
# 1041 clean: the title holds
_add(1041, [])
# 1090 the exit: a sky-blue drop pops at the right of the g of "change"
_add(1090, [], [D(398, 167, 3, 4)])
# 1092 it grows
_add(1092, [], [D(396, 170, 4, 7, -20)])
# 1094 the blue drop slides down-left over "ng"; another by "the"
_add(1094, [], [D(386, 168, 7, 4, -20), D(281, 232, 6, 4)])
# 1097 both stretch as they travel (349-376, 168-186) and (290-313, 209-227)
_add(1097, [], [D(362, 177, 13, 4, -25), D(301, 218, 10, 4, -35)])
# 1100 one slanted blue oval over the middle (317-348, 181-212)
_add(1100, [], [D(331, 197, 9, 15, 35), D(305, 216, 2.5, 2.5)])
# 1103 blue blobs pop over "nge" (342-384, 143-185) and by "the" (276-303, 211-251)
_add(1103, [], [D(348, 156, 5, 9), D(375, 155, 9, 10), D(355, 180, 5, 5), D(287, 240, 11, 10), D(296, 215, 7, 4),
                D(314, 231, 3, 3)])
# 1106 the letters of "change" break into white blobs and rings; blue blobs at the top right and the bottom left
_add(1106, [R(360, 166, 9, 2.5), D(398, 183, 6, 5), D(410, 195, 10, 6), D(332, 198, 6, 5), D(318, 196, 3, 3),
            R(300, 229, 12, 2)],
           [D(396, 142, 13, 15), D(346, 147, 6, 8), D(272, 204, 5, 3), D(264, 249, 13, 13), D(387, 193, 4, 3)])
# 1109 white rings round the blue blobs, white blobs where "change" was; the blue starts to go
_add(1109, [R(278, 245, 16, 2.5), R(422, 136, 16, 2), D(374, 143, 6, 8), D(352, 172, 7, 5), D(363, 190, 6, 5),
            D(380, 197, 7, 6)],
           [D(422, 136, 14, 15), D(353, 149, 7, 5), D(260, 187, 6, 9), D(309, 244, 6, 6), D(336, 199, 6, 5),
            D(407, 202, 7, 9)])
# 1112 no blue left: thick white rings, a C where the c of "change" was, drops and bubbles over the middle
_add(1112, [R(411, 140, 13, 4), R(359, 151, 6, 3),
            S([(270, 162), (258, 168), (253, 180), (256, 193), (266, 200)], [3, 4, 4, 4, 3]), D(280, 157, 5, 7),
            D(321, 192, 3, 3), D(340, 201, 3, 3), D(378, 186, 3, 3), R(394, 179, 3, 1.5), R(282, 208, 4, 1.5),
            D(271, 217, 3, 2), D(402, 202, 5, 10, -35), D(301, 246, 7, 7), R(250, 255, 14, 2.5)])
# 1115 the rings thin and drift; small rings and drops left over the middle
_add(1115, [R(421, 133, 15, 2), R(345, 143, 6, 2), D(247, 180, 4, 9, 25), R(262, 213, 5, 1.5), R(278, 200, 4, 1.5),
            R(386, 194, 5, 2), R(398, 179, 5, 2), D(414, 213, 5, 10, -35), R(318, 251, 6, 2.5),
            S([(242, 244), (252, 252), (256, 264), (250, 276), (242, 281)], [1, 2, 2.5, 2, 1])])
# 1118 two faint rings and specks
_add(1118, [R(325, 143, 7, 1), R(338, 253, 7, 1), D(418, 200, 1.5, 1.5)])
# 1121 a last drop at the right
_add(1121, [D(386, 248, 5, 3)])
# 1124 gone
_add(1124, [])

TIMES = [round(f / 30.0, 4) for f in FRAMES]
ORDER = ["DRAWINGS", "DRAWINGS_blue"]
COLOURS = {"DRAWINGS": "#ffffff", "DRAWINGS_blue": "#5cb6ea"}
STYLE = "flat"

# One TITLE per word: (word, cx, cy, size, frame in, frame out). Chewy, white, in front of the liquid.
_WORDS = [
    ("Es", 272.4, 120, 64, 987, 1117), ("fácil", 369.6, 120, 64, 990, 1110), ("cambiar", 337.5, 182, 53.1, 996, 1110),
    ("la", 266.3, 226, 37.6, 1005, 1111), ("duración", 353.9, 226, 37.6, 1008, 1120),
    ("de", 259.6, 268, 28.5, 1011, 1111), ("la animación", 349.1, 268, 28.5, 1011, 1120),
]
TITLES = []
for _w, _x, _y, _s, _a, _b in _WORDS:
    TITLES.append({"text": _w, "cx": _x, "cy": _y, "size_px": _s, "colour": "#ffffff", "t_in": round(_a / 30.0, 3),
                   "t_out": round(_b / 30.0, 3), "font": "Chewy", "weight": 400, "front": True})
