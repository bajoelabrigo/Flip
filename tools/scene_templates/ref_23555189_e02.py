"""23555189 E02 (Titulo liquido: LIQUID TITLES COLLECTIONS over the beach -- the footage is not drawn), drawing by
drawing, read by eye off the grid and written by hand. Sim px. --box 140,80,500,260. 30 fps, ON TWOS here (frames
30/31, 32/33 ... are the same drawing; the LIST says ones), so a drawing on every even frame.
STATUS: done -- 59 drawings: the entrance 30-80 (26 drawings, every even frame), ONE empty hold drawing 82-125, the
exit 126-186 (31 drawings, every even frame), empty from 188 (E03's white has covered the screen). Read at 1.6-2.5x
grid crops; red-outline checks on 30-36, 46-58, 62-80, 136-180 (two passes on the busy frames); accepted at about
+-4-6 px.
What happens: 30-40 white drops, comma swooshes and hollow bubble rings at the top left of the text (the first
swooshes at 30-32 still carry E01's blue streak -- left out, drawn white); 42-48 a broken ring of stroke pieces round
a white disc with a dark dot at the L/Q of LIQUID; 50-58 the disc opens into rings that pale and widen as LIQUID and
COLLEC show; 60-64 a comma swoosh drops between LIQUID and TITLES; 68-78 a disc / blob / tall ring on the O of
COLLECTIONS, a bar sweeping up the right; 80 the last pale ring where the S of TITLES comes in. Hold 82-125 clean.
Exit 126-186: a hook lands on the L, drops left of it, a disc with a dark dot and rings eat the letters left to
right while a bar slides under COLLEC (134-150); a thick ring with ring-dots works along (154-160), a comma swoosh
lands on TITLES (162-170) and slides down as a bar, a big disc with a dark dot sits under the S's (172-176), the last
hollow rings drift up-right (178-186) under E03's flood.
The LIST: the exit starts at 4.20 (frame 126), not 4.53; the hold is 2.73-4.17; the last rings are at ~(390-470,
157-214) sim at 6.13-6.20.
List: DRAWINGS (#ffffff, flat).
Text (TITLES, letter by letter): LIQUID TITLES / COLLECTIONS, white, Chewy (the reference is a rough dry-brush caps
face), size 41 (cap ~32-33 sim px), line 1 cy 156.5, line 2 cy 204.5; t_in 1.93-2.67 left to right, t_out 4.73-5.93.
Not captured: the letters are cut along the liquid's edge while it passes (approximated with each letter's
t_in/t_out); the letter fragments that show before a letter's t_in and after its t_out are not drawn (the liquid
round them is); the rings' fading (drawn with thinner rims); specks under ~1 px.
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


def R(cx, cy, r, t):
    """A hollow bubble ring: a white disc with its middle cut out (rim thickness t)."""
    return [D(cx, cy, r, r), HD(cx, cy, r - t, r - t)]


FRAMES = []
DRAWINGS = []


def _add(f, d):
    FRAMES.append(f)
    DRAWINGS.append(d)


# 30  first drops: a white disc with drops at the top left, two white comma swooshes, thin streaks at the right
_add(30, [D(191, 144, 10, 10), HD(192, 145, 1.5, 1.5), D(186, 156, 2.5, 2.5), D(195, 161, 4, 4), D(161, 169, 3, 3),
          D(172.5, 197.5, 5, 5),
          S([(205, 222), (212, 228), (222, 231), (235, 231), (246, 229), (251, 225)], [3, 5, 6.5, 6, 4.5, 2]),
          S([(322, 182), (330, 188), (342, 191), (355, 189), (365, 185), (373, 179)], [3, 5, 5.5, 4.5, 3, 1]),
          S([(431, 116), (426, 128)], [1, 1.5]), S([(417, 142), (404, 161)], [2.5, 1.5]),
          S([(455.5, 210), (459, 208)], [1, 0.8])])
# 32  the disc opens into a ring with two small rings; the left swoosh turns upright
_add(32, R(192, 141, 12.5, 7.5) + R(182.5, 153, 4, 2) + R(196, 156, 5, 2.5) +
     [D(162, 172.5, 2, 2), D(176, 203, 3, 3), D(215.5, 226, 4, 4),
      S([(286, 180), (284, 192), (279, 205), (271, 215), (265, 220)], [2, 5, 5.5, 4.5, 2.5]),
      S([(333, 189), (342, 191.5), (355, 190), (367, 185), (376, 179), (381, 174)], [2.5, 4, 4.5, 3.5, 2, 1]),
      S([(417, 144), (415, 150)], [2.5, 1.5])])
# 34  hollow rings at the top left, a thick comma blob at (240-282, 145-166), small dashes at the right
_add(34, R(191, 136, 14, 2.5) + R(198, 155, 4, 1.6) +
     [D(169, 135, 6, 4.5), D(179, 149, 3, 3), D(162, 176, 1.5, 1.5), D(179, 205, 1.5, 1.5), D(222.5, 229, 3, 3),
      S([(242, 145), (252, 149), (263, 154), (273, 159), (281, 164)], [4.5, 5.5, 6, 6.5, 5]),
      D(268.5, 216, 5, 3.5, -20), S([(340, 188), (354, 187)], [1.5, 2.5]),
      S([(361, 185), (368, 184), (377, 180), (386, 172)], [2, 3, 3, 1]), S([(419.5, 139.5), (421, 144)], [1.5, 1.5])])
# 36  a thick upright blob hangs under the ring
_add(36, R(191, 140.5, 14, 2) + R(198, 156, 4, 2) +
     [D(169, 135.5, 6, 4.5), D(179, 151, 3, 3),
      S([(213, 155), (208, 163), (201, 172), (195, 181), (191, 190)], [6, 7, 7, 6, 4]),
      D(274, 161, 4, 5), S([(351, 186), (361, 186)], [1.5, 1.5]), S([(387, 168), (382, 173), (376, 178)], [1.5, 3, 2]),
      S([(423, 135), (421, 140)], [1.5, 1.5]), D(274, 214, 3, 2.5), D(227, 229, 1.5, 1.5)])

# 38  the rings grow thin and pale, the blob slides down-left into an upright bar, dashes drift
_add(38, R(162.5, 128, 6, 2) + R(191, 130, 15.5, 1.5) + R(176, 147, 4, 1.5) + R(198, 152.5, 8, 2) +
     [D(209, 160, 5, 3.5), S([(191, 180), (194, 192), (200, 205), (206, 215), (212, 224)], [3.5, 6, 7, 7, 5]),
      D(269, 156, 2.5, 3.5), D(277, 210, 2.5, 2.5), D(264, 217.5, 1, 1), S([(354, 187), (363, 185)], [2, 2]),
      S([(393, 165), (385, 173)], [2.5, 2]), S([(424, 134), (422, 138)], [1.5, 1])])
# 40  the rings fade, the bar slides further down-right, a thin comma at (263-283, 193-216)
_add(40, R(157.5, 123, 7, 2) + R(190, 125, 16, 1) + R(170, 144, 5, 1) + R(198, 150.5, 9, 2) +
     [D(205, 163, 3.5, 3.5), D(191, 186, 4, 4), S([(197, 206), (204, 215), (213, 225), (223, 234), (233, 240)], [4, 7, 8, 7, 4]),
      S([(283, 193), (279, 203), (272, 210), (263, 216)], [1, 2.5, 2.5, 1]), D(265.5, 156, 1.5, 1.5),
      D(365, 185, 3.5, 2.5), S([(397, 161), (392, 167)], [2, 2]), D(424, 134, 1.5, 1.5)])

# 42  the old rings gone; a broken ring of stroke pieces round (255,180) at the L of LIQUID, the bar low at the left
_add(42, [S([(243, 150), (252, 149), (262, 151), (268, 154)], [2, 3, 2.5, 1.5]), S([(271, 159), (277, 164), (282, 168)], [2, 3, 2]),
          S([(282, 190), (282, 200), (277, 209), (268, 215), (260, 219)], [1.5, 3, 3.5, 3, 1.5]),
          D(250, 203, 2.5, 2.5), D(202.5, 165.5, 2, 2), D(194, 192.5, 3, 3), D(200, 213, 3.5, 3.5),
          S([(207, 221), (216, 229), (228, 237), (240, 243), (251, 247)], [4.5, 7, 7.5, 6, 3.5]),
          S([(397, 160), (395, 163)], [1.5, 1]), D(367, 183, 2.5, 1.5)])
# 44  the broken ring round a white disc at (250,191), the bar slides out at the bottom
_add(44, [S([(240, 150), (248, 148), (256, 149), (262, 152), (266, 156)], [2, 3.5, 3.5, 3, 2]), D(227.5, 152, 3, 4),
          S([(272, 162), (279, 165), (285, 168)], [3, 3.5, 2.5]),
          S([(281, 190), (282, 200), (278, 208), (270, 214), (260, 217)], [1.5, 3.5, 4, 3, 1.5]), D(250, 191, 9, 9),
          D(205, 159, 3.5, 3.5), D(193, 194, 2, 2), D(202.5, 215, 2.5, 2.5), D(210, 224, 3, 4), D(254, 213, 1.5, 1.5),
          S([(226, 236), (238, 240), (252, 244), (266, 246), (278, 247)], [3, 5.5, 6.5, 6, 4]), D(396, 159, 1, 1)])

# 46  a white disc with a dark dot at (249,179) in a broken ring of stroke pieces (they show the first bits of LIQ),
#     the bar flattens at the bottom
_add(46, [D(206, 160, 4, 6), S([(212, 163), (220, 167)], [2, 2]), D(228, 151, 4, 6),
          S([(242, 150), (250, 146), (260, 146), (267, 150), (271, 157)], [3, 4.5, 4.5, 4, 3]),
          S([(275, 161), (281, 164), (287, 166)], [3, 3.5, 2.5]), D(249.5, 179.5, 16, 16), HD(249.5, 180, 2.5, 2.5),
          S([(283, 190), (285, 200), (282, 209), (274, 215), (264, 217), (256, 216)], [2, 4, 5, 5, 4, 2.5]),
          D(235, 192.5, 2, 2), D(239, 199, 3, 3), D(202.5, 217.5, 1.5, 1.5), D(214, 228, 2, 2),
          S([(226, 240), (240, 243), (255, 244), (270, 244), (284, 243), (290, 242)], [3, 6, 7, 7, 6, 3])])
# 48  the same, a little bigger; the bar slides right along the bottom
_add(48, [D(205, 160, 4, 8.5), S([(209, 160), (218, 164)], [2, 2]), D(228.5, 147, 5, 6),
          S([(240, 147), (248, 143), (258, 142), (266, 145), (271, 152), (272, 158)], [3, 4.5, 5, 4.5, 4, 3]),
          S([(273, 157), (281, 160), (288, 163)], [3, 4, 3]), D(249.5, 180, 17, 17), HD(249.5, 180, 2.5, 2.5),
          D(235, 192.5, 2, 2), D(240, 199, 3, 3),
          S([(284, 190), (286, 200), (283, 209), (276, 215)], [2.5, 4.5, 5, 3.5]),
          S([(254, 214), (262, 217), (272, 217)], [3, 5, 3.5]), S([(203, 203), (207, 210), (211, 215)], [2, 4, 3]),
          D(215, 229, 1.5, 1.5), D(232.5, 240.5, 2, 2),
          S([(267, 245), (280, 243), (295, 243), (310, 243), (322, 242), (326, 240)], [5, 7, 7.5, 7, 6, 3])])

# 50  LIQ and COL show in pieces (text, not drawn); the disc opens into a thick ring at (247,169), the bar swings up
#     at the bottom right
_add(50, R(247.5, 169, 18, 9) + R(222.5, 176, 3, 1.5) + R(257, 200, 4.5, 2) +
     [D(234, 194, 3, 3), D(252.5, 245, 3, 3), D(235, 240, 1, 1),
      S([(319, 244), (330, 238), (342, 231), (355, 224), (366, 219)], [4, 6, 6.5, 6, 4.5])])
# 52  the ring holds, the bar stands upright at (380-397, 160-205)
_add(52, R(247.5, 169, 18.5, 9) + R(232, 183, 4, 2) + R(258, 195, 5, 2) +
     [S([(395, 161), (397, 172), (394, 184), (388, 195), (380, 204)], [3, 5, 5.5, 5, 4]), D(337, 236, 4, 3),
      S([(225, 215), (232, 216)], [1.5, 1.5])])

# 54  the ring thins and widens over LIQ, two more rings over COL, the bar at the right stands up to (382-396, 130-175)
_add(54, R(247.5, 157.5, 19, 4) + R(225.5, 182.5, 9, 1.5) + R(260, 192, 14, 3) +
     [S([(384, 130), (388, 140), (392, 152), (395, 163), (396, 173)], [3.5, 5, 5.5, 5, 4.5]), D(388, 196, 5, 4),
      D(344, 236, 3, 3), D(329, 198, 1.5, 1.5)])
# 56  thin pale rings (a big one over LIQU), the bar breaks into drops and short pieces at the right
_add(56, R(194, 145, 13, 3) + R(254, 166, 28, 1) + R(220.5, 180, 9.5, 1.5) + R(263, 189, 16, 2) +
     [D(396, 166, 5, 5), D(392.5, 189, 3, 4), D(327.5, 189, 5, 5),
      S([(330, 222), (338, 220), (345, 214)], [1, 2, 1]), S([(355, 208), (360, 213), (366, 217)], [2.5, 3.5, 2.5]),
      D(347.5, 233, 2, 2), D(326, 203, 1, 1)])

# 58  LIQUI and COLL and the first bits of TIO show (text); pale rings, a ring-dot at (326,181), drops at the right
_add(58, R(191, 145, 13, 2) + R(220.5, 180.5, 10, 1.5) + R(260, 182.5, 16, 1.5) + R(270, 140, 14, 1) +
     [D(326, 123, 7, 4), D(325.5, 180.5, 8, 8), HD(325.5, 180.5, 2, 2)] + R(335, 195, 3, 1.5) +
     [D(336, 204, 2, 2), D(385, 134, 4, 4), D(394, 157.5, 3, 3), D(354, 232, 1, 1)])
# 60  a comma swoosh comes down from the top at (304-352, 120-141); TITLES starts to show
_add(60, [S([(304, 141), (310, 134), (320, 127), (332, 123), (345, 121), (352, 120)], [1.5, 4, 5.5, 5, 3.5, 2])] +
     R(185, 134, 9.5, 1.5) + R(220.5, 178, 10, 1) + R(266, 184, 14, 1) +
     [D(325.5, 183, 8, 8), HD(325.5, 183, 2, 2), D(335, 198, 2, 2), D(350.5, 240.5, 1, 1)])

# 62  the comma swoosh hangs between LIQUID and TITLES (304-341, 112-158), a ring-dot under it
_add(62, [S([(341, 112), (338, 116), (330, 122), (320, 131), (312, 140), (306, 150), (304, 158)], [2, 4, 6, 6.5, 6, 4.5, 3])] +
     R(325.5, 178, 8, 4) + R(343, 180, 3, 1.5) + R(185, 131, 10, 1) +
     [D(336, 187.5, 2, 2), D(324, 197, 2, 2), D(375.5, 128, 2, 2), D(354, 119, 1.5, 1.5), D(397.5, 222, 3, 3),
      D(413, 196, 3, 4.5)])
# 64  the swoosh stands upright (305-322, 134-179) with a ring at its foot
_add(64, [S([(322, 134), (318, 145), (311, 157), (306, 168), (306, 178)], [3, 6, 7, 6, 3.5])] +
     R(329, 172.5, 12.5, 2) + R(344, 172.5, 4, 1.5) + R(342.5, 185, 3, 1.5) +
     [D(324, 191, 2.5, 2.5), D(333, 127, 2.5, 2.5), D(341, 116, 2, 2), D(397.5, 221, 2.5, 2.5)])

# 66  TITLE shows; a big pale ring at (327,170), small rings, a drop blob under LEC
_add(66, R(327.5, 170, 14, 1.5) + R(342.5, 185, 5, 1.5) + R(356, 164, 4.5, 2) +
     [S([(314, 137), (310, 142), (312, 148)], [2, 2.5, 2]), D(330, 217, 9, 8), D(325, 125, 3, 3), D(337.5, 118.5, 2, 2),
      D(395, 232.5, 2.5, 2.5), D(405, 227.5, 1.5, 1.5)])
# 68  a white disc with a dot sits on the O of COLLECTIONS, a bar slides in under it
_add(68, R(322.5, 173.5, 9, 1) + R(345, 183.5, 6, 1.5) +
     [D(397, 192, 13, 13), HD(397.5, 198, 2.5, 2.5), S([(405, 198), (414, 201), (421, 206)], [5, 4, 2.5]),
      D(392.5, 224, 6, 6), D(410, 218.5, 2, 2),
      S([(347, 236), (355, 242), (368, 246), (382, 247), (396, 245), (400, 243)], [3, 6, 7, 6.5, 5, 3]),
      D(322.5, 127.5, 2.5, 2.5), D(335, 118.5, 1.5, 1.5)])

# 70  the disc swells into a big blob over the O (377-423, 167-230) with a dark gap, the bar swings up at the right
_add(70, [P([(385, 170), (397.5, 167.5), (410, 172.5), (417.5, 182.5), (422.5, 192.5), (417.5, 202.5), (410, 207.5),
             (405, 220), (397.5, 229), (387.5, 229), (380, 220), (379, 207.5), (381, 195), (379, 182.5)]),
          HD(393, 188, 6, 5), HD(391, 220, 2, 2),
          S([(418, 243), (428, 243), (440, 238), (452, 230), (462, 222), (466, 217)], [4, 7, 7.5, 7, 5, 3]),
          D(362.5, 234, 2.5, 2.5)] + R(317.5, 180, 9, 1) + R(345, 182.5, 5, 1))
# 72  the blob stretches up (377-425, 158-218), the bar has left the right edge, a drop at (437,182)
_add(72, [P([(382.5, 161), (397.5, 158.5), (410, 166), (415, 176), (421, 188.5), (425, 201), (417.5, 211), (410, 216),
             (400, 218.5), (387.5, 216), (380, 206), (377.5, 193.5), (380, 178.5)]), HD(392, 190, 8, 6),
          D(437.5, 182, 4, 4), S([(478, 139), (479, 155), (478, 172)], [3, 4, 3]), D(430, 241, 4, 3),
          D(380, 239.5, 1.5, 1.5)] + R(317.5, 178.5, 8, 1))

# 74  the blob opens into a tall thin ring round the O (375-423, 155-222), a ring-dot at (437,177), the bar leaves
#     off the top
_add(74, [D(399, 189, 23, 33), HD(399, 189, 21, 31), D(437.5, 177.5, 6, 6), HD(437.5, 177.5, 1.5, 1.5),
          S([(456, 100), (458, 110), (460, 121)], [4, 5, 3.5]), D(477.5, 182.5, 2.5, 4), D(435, 240, 2.5, 2.5),
          D(377.5, 247.5, 2, 2), S([(432, 185), (430, 198), (424, 210), (418, 216)], [2, 4, 3.5, 2])])
# 76  the ring rounds (395,188, r 22), the ring-dot moves to (447,168), the last S of TITLES about to show
_add(76, R(395, 188.5, 22, 1.5) + [D(447.5, 168.5, 7, 7), HD(447.5, 168.5, 2.5, 2.5),
          S([(383, 216), (392, 219), (402, 217)], [1, 1.5, 1]),
          S([(434, 187), (432, 199), (426, 210), (420, 217)], [2, 3.5, 3, 1.5]), D(479, 178.5, 2, 2),
          D(442.5, 237.5, 2, 2)])

# 78  COLLECTIONS complete; a ring at (454,155) right of TITLE, a pale wide ring round TIO
_add(78, R(454, 155, 11, 2) + [D(401, 184, 31, 40), HD(401, 184, 30, 39), D(445, 235, 1.5, 1.5), D(480, 175, 1, 1)])
# 80  TITLES complete; the last pale ring at (465,153) where the S came in
_add(80, R(465, 153.5, 13.5, 1))
# 82  hold: the title clean, no liquid (to the exit at frame 136)
_add(82, [])

# 126 exit: a small hook lands on the top of the L of LIQUID
_add(126, [S([(176, 135), (182, 131.5), (188, 133), (191, 137)], [1.5, 3, 3, 2])])
# 128 the hook grows into an arc over the L (158-198, 132-146)
_add(128, [S([(159, 145), (163, 138), (172, 134), (184, 133), (193, 135), (198, 138)], [1.5, 3.5, 4.5, 4.5, 3.5, 2])])
# 130 the arc swings down to the left of the L
_add(130, [S([(152, 156), (155, 148), (160, 141), (168, 136), (177, 133), (186, 132)], [1, 2.5, 3.5, 4, 3.5, 2])])
# 132 it drops into an upright blob left of the L (140-154, 151-195), two drops
_add(132, [S([(150, 152), (146, 162), (143, 172), (144, 183), (147, 192)], [3, 5, 6, 5.5, 4]), D(167.5, 139, 3.5, 3.5),
           D(180, 157.5, 1.5, 1.5)])
# 134 a white disc pops at (179,151) on the L, the blob slides down-right as a bar left of COLLEC
_add(134, [D(179, 151, 6, 6), D(162.5, 140, 2, 2), D(142.5, 160, 1.5, 1.5), D(180, 165, 1, 1),
           S([(150, 193), (156, 202), (164, 211), (173, 219), (182, 224), (186, 226)], [3, 5, 6, 6, 5, 3])])
# 136 a disc with a dark dot at (177,143), a small ring under it, the bar curls into a smile under COL
_add(136, [D(177.5, 142.5, 10, 10), HD(179, 143.5, 2, 2)] + R(180, 159, 4, 1.5) +
     [D(171, 155, 1.5, 1.5), D(145, 170, 3, 3), D(157.5, 200, 4, 4),
      S([(195, 214), (198, 222), (206, 229), (218, 233), (232, 234), (246, 232)], [1.5, 4, 5.5, 5.5, 5, 3])])
# 138 the disc opens to a thick ring (177,143); the smile has gone with the C's lower half
_add(138, R(177.5, 143.5, 11, 7) + R(179, 157.5, 4.5, 1.5) +
     [D(170, 156, 1.5, 1.5), D(145, 173.5, 2.5, 2.5), D(161, 206, 3, 3)])

# 140 a thick ring with drops over the top-left of the L
_add(140, R(177.5, 137.5, 8, 3.5) + R(185, 155, 5, 1.8) +
     [D(162.5, 142.5, 3, 3), D(170, 150, 3, 3), D(164, 210, 1, 1), D(212.5, 236, 3.5, 3.5)])
# 142 the L is eaten by an upright blob (175-195, 158-201) under a bigger ring
_add(142, R(175, 128.5, 11, 3) + R(182.5, 155, 5, 1.8) +
     [D(152.5, 131, 4, 4), D(170, 148.5, 3, 3),
      S([(186, 160), (183, 170), (181, 180), (183, 190), (186, 198)], [4, 7, 8, 7, 4])])

# 144 pale rings drift up-left, a thick bar eats the C of COLLEC (174-203, 176-234)
_add(144, R(175, 125, 15, 1.5) + R(162.5, 145, 5, 1.5) + R(185, 151, 9, 2) + R(146, 122.5, 4, 1.5) +
     [D(192.5, 147.5, 3, 3),
      P([(176, 178), (183, 176), (187, 186), (186, 197), (192, 206), (200, 214), (203, 224), (201, 233), (195, 234),
         (190, 226), (182, 214), (176, 202), (174, 190)])])
# 146 the C is gone; the bar slides down-right (184-214, 213-240), a drop at (177,188), the rings fade
_add(146, R(157.5, 142.5, 7, 1) + R(185, 148.5, 11, 1.5) +
     [D(177.5, 188.5, 4, 4), S([(184, 213), (192, 222), (201, 230), (209, 236), (214, 240)], [3, 5.5, 6, 5, 3])])

# 148 IQU gone but for streaks along their feet; drops under COL, the bar low at (195-226, 228-248)
_add(148, R(185, 150, 10, 1) + R(187.5, 125, 15, 0.8) +
     [S([(200, 170), (212, 168), (225, 171)], [1.5, 2.5, 1.5]), S([(235, 170), (247, 166), (260, 170)], [1.5, 2.5, 1.5]),
      D(180, 195, 2.5, 2.5), D(185, 217.5, 3, 3),
      S([(195, 228), (203, 235), (212, 241), (221, 246), (226, 248)], [3, 6, 6.5, 6, 3])])
# 150 short streaks and drops left; the bar has gone off the bottom of the text area
_add(150, [S([(205, 171), (214, 169), (222, 171)], [1, 2, 1]), S([(238, 170), (248, 167), (258, 170)], [1, 2, 1]),
           D(180, 198.5, 2, 2), D(197.5, 229.5, 3, 3), D(190, 221, 1, 1)])

# 152 the O of COLLEC breaks up (text, its t_out), dashes and drops round it
_add(152, [D(201.5, 235, 2.5, 2.5), S([(215, 171), (222, 171)], [1.5, 1.5]), S([(235, 170), (242, 169)], [1.5, 1.5]),
           D(196, 193, 2, 2)])
# 154 a big white blob with two dark dots eats the L of COLLEC (228-260, 167-222), the last O piece left of it
_add(154, [P([(232, 172), (243, 167), (255, 171), (260, 181), (258, 193), (252, 200), (254, 210), (250, 219), (240, 222),
              (231, 218), (229, 208), (233, 200), (228, 191), (228, 180)]), HD(243, 186, 2, 2), HD(243, 208, 2.5, 2.5),
           S([(205, 190), (212, 198), (218, 205), (222, 212)], [2, 3.5, 3.5, 2]), D(221, 168, 1.5, 1.5)])

# 156 a thick ring eats IQU's last bits (241,170), a blob with a dot under it on the Ls, a long bar rises at the right
#     under LECTI
_add(156, R(241, 170, 22, 11) + [D(248, 202, 12, 10), HD(249.5, 204, 2, 2),
           S([(208, 178), (212, 190), (218, 200), (226, 206)], [3, 4, 4, 3]),
           S([(312, 246), (325, 242), (340, 236), (355, 228), (368, 222), (375, 219)], [2, 5, 6.5, 6.5, 5, 3])])
# 158 the ring widens (241,164 r 27), a ring-dot at its left, a ringed blob under it; the bar stands up over the T and L
#     of TITLES (385-407, 160-207)
_add(158, R(241.5, 164.5, 27, 10) + [D(199.5, 163, 8, 8), HD(199.5, 163, 2, 2)] + R(219, 190.5, 5, 2.5) +
     [D(252, 199, 10, 10), HD(252, 199, 3.3, 3.3), D(238, 192, 6, 5), D(338, 243, 4.5, 3.5),
      S([(407, 160), (404, 172), (398, 186), (391, 198), (385, 207)], [3, 6, 7, 6, 3])])

# 160 the thick ring (242,163) with a ring-dot at its left and a ringed blob under it; the bar has gone up the right
_add(160, R(242.5, 163, 26, 9.5) + [D(199.5, 163, 9, 9), HD(199.5, 163, 1.5, 1.5)] + R(219, 190.5, 4, 1.8) +
     R(252, 199, 11, 5) + [D(238, 188, 5, 4), S([(398, 121), (395, 132), (391, 143)], [3, 5, 3]), D(394, 199, 4, 4)])
# 162 the rings thin out (240,155 r 29 and 252,196 r 15); a comma swoosh lands on TITLES from the top (355-402, 109-140)
_add(162, R(240, 155, 29, 2.8) + R(252, 196, 15, 3) + R(213, 185, 10, 2.5) + R(191, 151.5, 10, 4.5) +
     [S([(217, 194), (226, 196), (236, 197)], [2, 3, 2]),
      S([(357, 110), (368, 111), (380, 115), (391, 122), (399, 131), (402, 140)], [4, 6, 6.5, 6, 5, 3]),
      D(402, 165, 5, 6), D(400, 191, 3, 3), D(352, 240, 2, 2)])
# 164 the swoosh flattens into a bar over TIT (323-377, 112-128), drops under it, pale rings at the left
_add(164, R(239, 150, 30, 1.5) + R(211, 183, 11, 1.5) + R(255, 192.5, 18, 1.5) + R(186, 150, 14, 2) +
     [S([(217, 194), (226, 196), (236, 197)], [2, 3, 2]),
      S([(323, 117), (335, 113), (348, 112), (360, 113), (370, 118), (376, 126)], [5, 7, 7, 6.5, 5, 3]),
      D(394, 130, 6, 5), D(402, 158, 3.5, 3.5), D(402, 186, 1.5, 1.5)])

# 166 the swoosh swings down-left (306-358, 110-142), a ring-dot with a tail under it (330,183), pale rings fading
_add(166, [S([(306, 142), (312, 131), (322, 121), (335, 114), (348, 110), (358, 110)], [4, 7, 8, 7.5, 6, 4]),
           D(367.5, 114, 3, 2), D(386, 124, 3, 3), D(330, 183, 10, 10), HD(328, 182, 2, 2),
           S([(334, 193), (332, 200), (327, 204)], [4, 3, 2]), D(399, 152.5, 2, 2), S([(217, 192), (225, 191)], [1.5, 2])] +
     R(249, 190, 22, 1) + R(208, 177.5, 10, 1))
# 168 the swoosh hangs down (298-338, 113-160), a thick ring at (330,183) with drops
_add(168, [S([(298, 160), (300, 148), (306, 136), (315, 125), (326, 117), (338, 113)], [3, 6.5, 7.5, 7.5, 6, 4]),
           D(349, 112.5, 4, 3), D(364, 113, 2, 2), D(383, 123, 2.5, 2.5)] + R(330, 183, 12, 7) +
     [D(324, 197, 4, 4), D(341, 194, 3, 3), S([(347, 153), (346, 162), (345, 170)], [1.5, 2.5, 1.5])])

# 170 the swoosh stands as an upright blob (298-318, 132-198) beside a ring at (329,175) with a ring-dot and drops
_add(170, [S([(309, 133), (303, 143), (299, 155), (299, 168), (303, 180), (311, 191), (318, 198)], [3, 6, 7.5, 8, 7, 5, 2])] +
     R(329, 175, 15, 3) + [D(354, 172, 6, 6), HD(354, 172, 2, 2)] + R(343, 189, 5, 1.5) +
     [D(323, 194, 5, 5), D(329, 117, 4, 4), D(405.5, 227, 3, 3)])
# 172 the blob slides down-right into a bar (306-340, 186-233); a white disc with a dot at (405,213) under the S
_add(172, R(329, 174.5, 15, 3.5) + [D(354, 174, 6, 6), HD(354, 174, 2, 2)] + R(343, 191, 5, 1.5) +
     [S([(306, 186), (308, 198), (315, 210), (325, 221), (334, 229), (340, 233)], [4, 6.5, 7, 7, 6, 3]),
      D(309.5, 138, 5, 5), D(326, 120.5, 3, 3), D(337, 115, 2, 2), D(323, 195, 5, 5),
      D(405.5, 213, 10, 10), HD(405.5, 213, 1.5, 1.5), D(410.5, 234, 1.5, 1.5)])

# 174 pale rings at (321-361, 165-193), a big white disc with a dark dot under the S (405,201 r 19), a bar at the bottom
_add(174, R(329.5, 169.5, 18, 2) + R(361, 165.5, 8, 5) + R(321, 193, 10, 2) + R(346, 186, 5, 1.5) +
     [D(318, 211, 5, 5), D(309, 144, 3, 3), D(324, 123, 1.5, 1.5),
      D(405.5, 201, 19, 19), HD(405.5, 201, 3.5, 3.5), D(399, 231, 6, 6), D(418, 223, 3.5, 3.5), D(423, 215, 1.5, 1.5),
      S([(350, 244), (360, 250), (375, 253), (390, 255), (405, 256)], [4, 6, 6, 6, 5])])
# 176 the same disc and drops; the bar swings up at the bottom right (428-478, 222-250)
_add(176, R(321, 171.5, 18, 1) + R(321, 191, 11, 1.5) + R(348, 185.5, 7, 1.5) + R(365.5, 160.5, 9, 2.5) +
     [D(321, 216, 4.5, 4.5), D(307, 148, 2, 2),
      D(405.5, 200.5, 19, 19), HD(405.5, 200.5, 3, 3), D(400, 231, 6, 6), D(418, 223, 3.5, 3.5), D(423, 215, 1.5, 1.5),
      S([(428, 250), (440, 247), (452, 242), (463, 235), (472, 228), (478, 222)], [3, 6, 7.5, 7.5, 6, 4]),
      D(368, 252, 4, 4)])

# 178 the S's are gone: a thick ring at (407,189) with two ring-dots under it, the bar stands up at the right edge
_add(178, R(406.5, 189, 24, 11.5) + [D(396.5, 223, 10, 10), HD(398, 224, 2.5, 2.5)] + R(423, 214, 6, 2.5) +
     [D(435.5, 196, 5.5, 5.5), S([(488, 137), (492, 150), (494, 165), (491, 180), (487, 198)], [4, 6, 6.5, 6, 3.5])] +
     R(370.5, 155.5, 10, 1.5) + [D(323, 219, 2.5, 2.5), D(374, 253, 4, 4), D(440, 247, 4, 4)])
# 180 the ring widens (407,183 r 28), its ring-dots open, a drop at the right, the bar leaves off the top
_add(180, R(406.5, 183, 28, 7) + R(396.5, 219, 14, 5.7) + [D(430, 209, 9, 9), HD(430, 209, 4, 4),
           D(448, 181, 11, 11), HD(448, 181, 2, 2), D(491, 184.5, 3, 4),
           S([(464, 102), (469, 110), (474, 118)], [3, 4, 3]), D(447, 245.5, 3, 3), D(325.5, 223, 1.5, 1.5)])

# 182 hollow rings drift up-right (406,175 r 30 and smaller), a thick ring at (462,169); E03's flood starts (not drawn)
_add(182, R(405.5, 175, 30, 3) + R(393, 214, 15, 3.5) + R(434, 204, 10, 3) + R(462, 169, 14, 7.5) + [D(493, 181, 2, 2)])
# 184 the rings thin (under E03's white at the left)
_add(184, R(384, 173, 30.5, 1.5) + R(392, 210.5, 17, 2) + R(437.5, 201, 11, 1.5) + R(469, 159, 15, 3) + [D(494, 176, 1.5, 1.5)])
# 186 the last rings, half under E03's flood
_add(186, R(468, 157.5, 15, 2.5) + R(437, 201, 11, 1.5) + R(390, 214, 17, 1.5))
# 188 gone (E03 covers the screen)
_add(188, [])

TIMES = [round(f / 30.0, 4) for f in FRAMES]
COLOURS = {"DRAWINGS": "#ffffff"}
STYLE = "flat"

# The title, letter by letter so the liquid's left-to-right reveal and eating can be followed with t_in/t_out (the
# reference cuts the letters along the liquid's edge; each letter appears when it is mostly revealed and goes when it
# is mostly eaten). Rough white hand-brush caps: Chewy is the closest face. Line 1 caps y ~140-173, line 2 ~188-221
# (cap height ~32-33 sim px). Letter centres read off 1.9-2.5x crops of the hold (frame 100).
TITLES = [
    {"text": "L", "cx": 201, "cy": 156.5, "size_px": 41, "colour": "#ffffff", "t_in": 1.9333, "t_out": 4.7333,
     "font": "Chewy", "weight": 400},
    {"text": "I", "cx": 219, "cy": 156.5, "size_px": 41, "colour": "#ffffff", "t_in": 1.9333, "t_out": 4.9,
     "font": "Chewy", "weight": 400},
    {"text": "Q", "cx": 243, "cy": 156.5, "size_px": 41, "colour": "#ffffff", "t_in": 1.9333, "t_out": 4.9,
     "font": "Chewy", "weight": 400},
    {"text": "U", "cx": 272, "cy": 156.5, "size_px": 41, "colour": "#ffffff", "t_in": 1.9333, "t_out": 4.9667,
     "font": "Chewy", "weight": 400},
    {"text": "I", "cx": 287, "cy": 156.5, "size_px": 41, "colour": "#ffffff", "t_in": 1.9333, "t_out": 5.1667,
     "font": "Chewy", "weight": 400},
    {"text": "D", "cx": 304, "cy": 156.5, "size_px": 41, "colour": "#ffffff", "t_in": 1.9333, "t_out": 5.3667,
     "font": "Chewy", "weight": 400},
    {"text": "T", "cx": 348, "cy": 156.5, "size_px": 41, "colour": "#ffffff", "t_in": 2.0667, "t_out": 5.4333,
     "font": "Chewy", "weight": 400},
    {"text": "I", "cx": 366, "cy": 156.5, "size_px": 41, "colour": "#ffffff", "t_in": 2.0667, "t_out": 5.4333,
     "font": "Chewy", "weight": 400},
    {"text": "T", "cx": 382, "cy": 156.5, "size_px": 41, "colour": "#ffffff", "t_in": 2.2, "t_out": 5.2667,
     "font": "Chewy", "weight": 400},
    {"text": "L", "cx": 402, "cy": 156.5, "size_px": 41, "colour": "#ffffff", "t_in": 2.2, "t_out": 5.3333,
     "font": "Chewy", "weight": 400},
    {"text": "E", "cx": 423, "cy": 156.5, "size_px": 41, "colour": "#ffffff", "t_in": 2.2, "t_out": 5.5667,
     "font": "Chewy", "weight": 400},
    {"text": "S", "cx": 451, "cy": 156.5, "size_px": 41, "colour": "#ffffff", "t_in": 2.6667, "t_out": 5.9333,
     "font": "Chewy", "weight": 400},
    {"text": "C", "cx": 206, "cy": 204.5, "size_px": 41, "colour": "#ffffff", "t_in": 2.0, "t_out": 4.8333,
     "font": "Chewy", "weight": 400},
    {"text": "O", "cx": 233, "cy": 204.5, "size_px": 41, "colour": "#ffffff", "t_in": 2.0, "t_out": 5.1,
     "font": "Chewy", "weight": 400},
    {"text": "L", "cx": 256, "cy": 204.5, "size_px": 41, "colour": "#ffffff", "t_in": 2.0, "t_out": 5.1667,
     "font": "Chewy", "weight": 400},
    {"text": "L", "cx": 276, "cy": 204.5, "size_px": 41, "colour": "#ffffff", "t_in": 2.0, "t_out": 5.2333,
     "font": "Chewy", "weight": 400},
    {"text": "E", "cx": 296, "cy": 204.5, "size_px": 41, "colour": "#ffffff", "t_in": 2.0, "t_out": 5.3667,
     "font": "Chewy", "weight": 400},
    {"text": "C", "cx": 319, "cy": 204.5, "size_px": 41, "colour": "#ffffff", "t_in": 2.0, "t_out": 5.3667,
     "font": "Chewy", "weight": 400},
    {"text": "T", "cx": 342, "cy": 204.5, "size_px": 41, "colour": "#ffffff", "t_in": 2.1333, "t_out": 5.3667,
     "font": "Chewy", "weight": 400},
    {"text": "I", "cx": 361, "cy": 204.5, "size_px": 41, "colour": "#ffffff", "t_in": 2.1333, "t_out": 5.4333,
     "font": "Chewy", "weight": 400},
    {"text": "O", "cx": 384, "cy": 204.5, "size_px": 41, "colour": "#ffffff", "t_in": 2.1333, "t_out": 5.5,
     "font": "Chewy", "weight": 400},
    {"text": "N", "cx": 415, "cy": 204.5, "size_px": 41, "colour": "#ffffff", "t_in": 2.6, "t_out": 5.6333,
     "font": "Chewy", "weight": 400},
    {"text": "S", "cx": 444, "cy": 204.5, "size_px": 41, "colour": "#ffffff", "t_in": 2.6, "t_out": 5.8667,
     "font": "Chewy", "weight": 400},
]
