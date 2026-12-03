"""23555189 E05 (Titulo liquido: HAND DRAWN TITLES over the pink desk -- the footage is not drawn), drawing by drawing,
read by eye off the grid and written by hand. Sim px. --box 130,40,490,220. 30 fps; the bars are drawn every 2-3
frames (the reference changes on most frames but slowly; in-between frames hold the previous drawing).
STATUS: done -- 49 drawings, frames 447-593 (14.90-19.77 s), 510 is the clean hold (to 523), 593 empty.
Read at 1.5-2.5x grid crops; red-outline checks on every drawing (447-499 at 1.5-1.6x, the rest at 0.8x).
What happens: 447-453 a round white splat at the top left of HAND stretches into a rounded brush bar; 457-476 the bar
slides right along line 1 leaving HAND behind it with a dripping strip under the letters; 481 a round blob at the right
end; 482-493 bars come back over DRAWN: an upper bar and a block down the left that widen into two stacked bars (the
pink desk round the letters is left open); 495-499 a lower bar slides right over TITLES; 502-508 it breaks into blobs,
a streak and a blob at the right end of TITLES; set at 510. Exit: 524-529 a drop at the right end of TITLES swells into
a short bar, 532-544 it slides left eating S E L T I T; 547-556 it rises at the bottom left over the D of DRAWN; 559-562
a bar sweeps right over DRAWN; 565-568 it breaks into pieces while a blob from the right eats the D of HAND; 572-579
streaky bars over AND / HAND; 583-592 the last blobs, streaks and specks.
List: DRAWINGS (#ffffff, flat).
Text (TITLES, letter by letter): HAND / DRAWN / TITLES, white, Alfa Slab One 400 (the reference is a bold soft-serif
caps face like Cooper Black), size 36 (cap ~28 sim px), cy 82.5 / 133 / 184; letter centres read off the held frame
520 and checked against it (the rendered widths fit, DRAWN's N 2-6 px wider). t_in 15.37-16.73, t_out 17.73-19.17.
Not captured: the pale (semi-transparent) trail the bars leave over the letters for a few frames; the white streaks at
the top left on 447-450 (x 120-180) are E04's last drops, not drawn here; where the bars run over the white notebook
(x > 452) their right ends are estimated; the letters are cut along the bars' edges while they pass (approximated with
each letter's t_in/t_out); specks under ~1 px.

TITLE AUDIT (2026-12-02): the source promo's own marketing text («HAND / DRAWN / TITLES») is not copied: the titles say
«ESTE / ES TU / TÍTULO» (neutral sample text the user edits) at the same place; sizes and letter positions refitted to
the old line widths (measured with PIL on the same font). Everything above about the text describes the reference."""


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


def _add(f, d):
    FRAMES.append(f)
    DRAWINGS.append(d)


# 447 a round white splat at the top left of HAND (170-206, 60-95)
_add(447, [P([(172, 64), (180, 60), (192, 60), (202, 63), (206, 72), (206, 84), (201, 92), (190, 95), (178, 94),
              (171, 88), (169, 76)])])
# 448 the splat moves right (186-226, 53-95) with a small lobe on top at the left
_add(448, [P([(186, 58), (192, 53), (198, 56), (210, 57), (222, 61), (226, 72), (226, 86), (220, 94), (205, 96),
              (192, 95), (185, 88), (184, 72)])])
# 449 it swells (176-228, 53-97)
_add(449, [P([(177, 58), (190, 55), (210, 56), (224, 60), (228, 72), (228, 88), (222, 96), (200, 98), (182, 96),
              (176, 88), (175, 70)])])
# 451 it stretches into a short bar (181-249, 55-99)
_add(451, [P([(183, 58), (200, 55), (235, 56), (245, 62), (249, 76), (247, 92), (238, 99), (200, 100), (186, 98),
              (181, 88), (180, 68)])])
# 453 a rounded brush bar (181-284, 52-102)
_add(453, [P([(186, 53), (220, 52), (270, 53), (281, 60), (285, 77), (282, 95), (272, 101), (220, 102), (190, 101),
              (181, 92), (180, 64)])])
# 457 the bar slides right (199-326), its lower left end stepped back to x 222; drops left behind
_add(457, [P([(199, 56), (230, 54), (300, 55), (318, 58), (326, 70), (326, 88), (320, 97), (300, 99), (230, 99),
              (222, 95), (222, 78), (214, 74), (200, 72), (197, 65)]), D(210, 79, 2, 2), D(198, 71, 1.5, 1.5)])
# 461 a blob left behind at (210-240, 55-70); the bar (254-397) has H showing at its tail
_add(461, [D(225, 62, 15, 7.5),
           P([(280, 57), (320, 55), (380, 56), (392, 62), (397, 77), (394, 94), (385, 100), (300, 100), (258, 99),
              (254, 90), (254, 72), (262, 68), (275, 65)])])
# 466 the blob shrinks; HA show behind the bar with a strip under them, the bar runs to x ~462 with drips
_add(466, [D(231, 62, 8, 7.5),
           P([(325, 52), (400, 51), (450, 52), (460, 57), (464, 75), (461, 95), (452, 100), (425, 101), (420, 108),
              (412, 108), (408, 101), (330, 101), (265, 101), (262, 95), (275, 90), (325, 90), (322, 60)])])
# 471 HAN show; the bar (345-485, 50-93) with a dripping strip under the letters (250-425)
_add(471, [D(235, 58, 4.5, 3.5),
           P([(345, 52), (360, 49), (420, 48), (470, 49), (482, 55), (486, 72), (482, 90), (470, 93), (430, 94),
              (426, 100), (420, 105), (400, 104), (330, 104), (280, 105), (255, 104), (250, 99), (262, 95), (300, 93),
              (345, 92), (343, 70)])])
# 476 the bar pulls back to x 358-475; the strip (302-426) under it
_add(476, [P([(360, 50), (420, 48), (462, 49), (472, 56), (475, 75), (470, 92), (440, 96), (426, 98), (420, 103),
              (380, 104), (320, 103), (302, 101), (305, 95), (330, 93), (355, 92), (358, 70)])])
# 481 HAND shows; a round blob at the right end (412-458, 50-103) and the thin strip under the letters
_add(481, [P([(418, 56), (430, 50), (448, 50), (456, 58), (458, 80), (455, 98), (440, 103), (420, 102), (413, 90),
              (412, 70)]),
           S([(252, 99), (300, 99), (350, 99), (400, 99), (424, 98)], [3, 4, 4, 4, 3]), D(342, 103, 3, 3)])

# 482 the bar comes back along DRAWN (173-458, 101-147), RAW shows under its middle; the blob stays at the right of HAND
_add(482, [P([(418, 56), (430, 52), (446, 53), (452, 62), (452, 82), (446, 90), (425, 91), (414, 84), (413, 66)]),
           P([(173, 120), (176, 107), (183, 101), (277, 101), (285, 107), (330, 107), (340, 101), (440, 100),
              (455, 105), (458, 120), (452, 133), (360, 134), (350, 140), (250, 140), (245, 147), (185, 147),
              (175, 140)])])
# 484 two stacked bars: the upper one (143-458, 101-128) and a block down the left (143-210) to y 184
_add(484, [P([(420, 56), (432, 53), (450, 55), (457, 64), (456, 82), (448, 88), (428, 88), (418, 80), (417, 64)]),
           P([(143, 110), (147, 103), (160, 102), (283, 103), (290, 110), (330, 110), (340, 101), (400, 100),
              (450, 100), (458, 108), (458, 122), (450, 128), (330, 128), (320, 124), (210, 127), (210, 170),
              (205, 182), (190, 184), (150, 183), (143, 175)])])
# 486 the left block widens (143-258) and drops to y 200, cut by a pink band at y 145-151; the upper bar right
#     (333-458, 87-117); RAW shows between them
_add(486, [P([(143, 108), (147, 100), (160, 99), (228, 99), (232, 113), (246, 113), (250, 104), (258, 104),
              (258, 145), (190, 145), (190, 151), (226, 152), (226, 195), (220, 200), (150, 201), (143, 195)]),
           P([(340, 88), (400, 87), (450, 88), (458, 95), (458, 112), (450, 117), (340, 117), (333, 110),
              (333, 95)])])
# 488 the left block (143-283, 97-203) with D showing in a notch at its top right; the right bar (350-430, 80-113)
#     with drips
_add(488, [P([(143, 104), (148, 97), (205, 97), (210, 110), (240, 112), (245, 100), (283, 100), (285, 140),
              (190, 140), (190, 153), (280, 153), (284, 165), (282, 196), (275, 203), (150, 203), (143, 196)]),
           P([(350, 82), (420, 80), (430, 86), (432, 105), (425, 113), (410, 114), (408, 126), (402, 130), (398, 116),
              (370, 114), (366, 124), (360, 124), (358, 113), (350, 110)])])
# 490 as 488, the right bar longer and lower (350-457, 80-130)
_add(490, [P([(143, 104), (148, 97), (205, 97), (210, 110), (240, 112), (245, 100), (283, 100), (285, 140),
              (190, 140), (190, 153), (280, 153), (284, 165), (282, 200), (275, 207), (150, 207), (143, 200)]),
           P([(350, 82), (440, 80), (455, 86), (457, 110), (450, 128), (420, 130), (405, 118), (370, 115),
              (360, 120), (352, 112)])])
# 493 DRAWN shows; the left stroke (143-190) turns into a lower bar over TITLES (143-370, 165-207), a thin dash
#     above it, the upper bar along the bottom of HAND with a blob at the right (350-405, 80-133)
_add(493, [P([(143, 120), (146, 113), (160, 112), (190, 113), (190, 165), (220, 166), (340, 166), (365, 168),
              (370, 180), (368, 200), (360, 207), (150, 207), (143, 200)]),
           S([(230, 162), (265, 161), (303, 162)], [2.5, 3, 2.5]),
           P([(195, 98), (200, 94), (260, 94), (340, 92), (400, 92), (405, 100), (403, 128), (395, 133), (365, 133),
              (355, 125), (350, 104), (300, 104), (250, 104), (200, 104)])])

# 495 the left stroke (143-190, 110-200) and the lower bar over TITLES (143-370, 153-200) with TI showing; the band
#     under HAND and the blob at its right (343-403, 80-133); a drop at (433,127)
_add(495, [P([(143, 118), (147, 111), (165, 110), (190, 111), (205, 112), (215, 117), (205, 122), (190, 123),
              (190, 152), (300, 152), (355, 153), (368, 160), (370, 180), (365, 196), (355, 200), (150, 200),
              (143, 192)]),
           P([(195, 98), (200, 94), (260, 94), (340, 90), (395, 88), (403, 95), (403, 126), (395, 133), (365, 133),
              (352, 122), (345, 104), (300, 104), (250, 104), (200, 104)]), D(433, 127, 3, 3)])
# 497 the lower bar runs right to x 403 (157-203) with TITL showing in it; the left stroke thins (143-180)
_add(497, [P([(143, 125), (147, 118), (160, 117), (178, 120), (180, 156), (250, 157), (380, 157), (398, 160),
              (403, 175), (400, 196), (390, 203), (150, 203), (143, 196)]),
           HS([(212, 162), (275, 161), (335, 162)], [2, 2.5, 2]),
           P([(195, 98), (200, 94), (260, 94), (340, 92), (385, 92), (391, 100), (390, 126), (382, 133), (360, 133),
              (352, 122), (350, 104), (300, 104), (250, 104), (200, 104)])])
# 499 the lower bar (143-430, 150-203, a pink line through it) with TITLE showing; the band under HAND
#     and its right blob (350-397, 100-133)
_add(499, [P([(143, 158), (150, 150), (250, 150), (400, 150), (422, 154), (430, 168), (429, 192), (420, 202),
              (150, 203), (143, 196)]), HS([(210, 161), (275, 160), (337, 161)], [2, 2.5, 2]),
           P([(195, 98), (200, 94), (260, 94), (340, 92), (390, 92), (397, 100), (396, 126), (388, 133), (360, 133),
              (352, 122), (350, 104), (300, 104), (250, 104), (200, 104)])])

# 502 the bars break up: a cluster of blobs at the bottom left, a thin streak under TI, a blob at the right end of
#     TITLES (370-463, 153-193), drops
_add(502, [P([(143, 170), (150, 163), (170, 164), (190, 170), (205, 175), (210, 183), (200, 195), (180, 200),
              (155, 200), (143, 195)]), S([(203, 184), (240, 183), (290, 185)], [4, 3, 2]), D(147, 143, 4, 3),
           D(222, 155, 5, 4),
           P([(372, 165), (380, 156), (400, 153), (440, 154), (458, 160), (463, 172), (458, 186), (440, 193),
              (400, 193), (380, 190), (372, 180)])])
# 505 drops at the left, a dash under TI (210-257, 175), the right blob shrinks to (420-463, 153-187)
_add(505, [D(150, 150, 3, 3), D(160, 166, 4, 3), S([(210, 175), (235, 174), (257, 176)], [2.5, 3, 2]),
           D(400, 155, 2, 2),
           P([(420, 162), (430, 154), (450, 153), (462, 160), (463, 178), (455, 187), (435, 187), (422, 180)])])
# 508 a last speck at the right end of TITLES
_add(508, [D(456, 166, 5, 6)])
# 510 the title is set and clean
_add(510, [])

# 524 the exit: a thin upright drop at the right end of TITLES
_add(524, [D(442, 182, 4, 11)])
# 527 it swells into a blob (420-442, 166-193)
_add(527, [D(431, 180, 11, 13)])
# 528 larger (420-443, 166-196)
_add(528, [D(432, 181, 12, 15)])
# 529 a short rounded bar (397-440, 160-203)
_add(529, [P([(400, 167), (408, 160), (432, 160), (440, 168), (441, 194), (434, 203), (405, 203), (398, 196),
              (397, 178)])])
# 532 the bar eats S: (370-443, 160-203)
_add(532, [P([(373, 167), (382, 160), (432, 160), (441, 168), (443, 194), (436, 203), (380, 203), (371, 196),
              (370, 178)])])
# 535 it eats E: (347-443, 163-203)
_add(535, [P([(350, 170), (358, 163), (432, 163), (441, 170), (443, 194), (436, 203), (356, 203), (348, 196),
              (347, 180)])])
# 538 it eats L (307-428, 159-203); its right end drips down into a tail
_add(538, [P([(310, 165), (318, 160), (380, 159), (392, 163), (395, 172), (400, 178), (425, 183), (428, 195),
              (420, 200), (380, 203), (320, 203), (309, 195), (307, 180)])])
# 541 it eats T and I (267-387, 160-201); the tail breaks off as a dash
_add(541, [P([(270, 166), (280, 160), (370, 160), (382, 166), (386, 180), (383, 195), (375, 200), (285, 201),
              (272, 196), (267, 182)]), S([(395, 196), (420, 196)], [3, 2.5])])
# 544 TITLES is gone: a blob (187-330, 160-203) with a thin arm to the right and a drop at (395,197)
_add(544, [P([(190, 168), (200, 160), (300, 160), (365, 160), (370, 166), (355, 170), (330, 172), (325, 190),
              (315, 200), (200, 203), (190, 196), (187, 182)]), D(395, 197, 8, 5)])

# 547 the blob slides to the bottom left (153-293, 130-203) with a lobe rising at its left; a dash and a drop behind
_add(547, [P([(153, 140), (160, 131), (180, 130), (195, 136), (198, 150), (205, 158), (280, 158), (291, 165),
              (293, 190), (285, 201), (240, 203), (160, 203), (153, 195)]),
           S([(334, 162), (346, 161), (359, 162)], [3.5, 4.5, 3.5]), D(394, 195, 6, 5)])
# 550 the lobe rises to y 110 (153-190); the bar under it (153-287, 143-203); a drop and a drop
_add(550, [P([(153, 120), (158, 112), (175, 110), (188, 115), (191, 130), (196, 143), (275, 145), (286, 155),
              (287, 190), (280, 201), (240, 203), (160, 203), (153, 195)]),
           D(343, 162, 6.5, 5), D(392, 197, 5, 4)])
# 553 the lobe swells (150-217, 103-160) with a bump on its right, the bar under it (150-273, 160-217)
_add(553, [P([(150, 112), (158, 104), (185, 103), (202, 108), (215, 114), (217, 125), (208, 135), (200, 150),
              (215, 158), (265, 162), (273, 175), (270, 210), (260, 217), (160, 217), (150, 208)]),
           D(340, 162, 7, 5), D(390, 197, 3, 3)])

# 556 the lobe grows over the D of DRAWN (153-244, 107-160), the bar under it to x 273
_add(556, [P([(153, 115), (160, 107), (240, 107), (244, 115), (243, 150), (235, 156), (200, 158), (210, 165),
              (272, 172), (273, 200), (265, 207), (160, 207), (153, 200)]),
           D(338, 163, 3, 3), D(388, 197, 2.5, 2.5)])
# 559 a bar sweeps right over DRAWN (153-408, 106-147) with pink slits in it; the left block (153-230) down to y 207,
#     a streak and a drop
_add(559, [P([(155, 112), (165, 106), (395, 106), (406, 112), (408, 128), (402, 143), (390, 147), (220, 147),
              (205, 150), (200, 160), (230, 165), (228, 200), (220, 207), (160, 207), (153, 200)]),
           HS([(252, 119), (290, 119)], [2, 2]), HS([(285, 143), (312, 143)], [2.5, 2]),
           S([(197, 160), (230, 159), (263, 158)], [2.5, 2.5, 2]), D(260, 200, 9, 4)])
# 562 DRAWN is gone: the bar (153-452, 110-153) with a pink bay under its middle; the left block to y 210, a dash
_add(562, [P([(155, 117), (165, 110), (440, 110), (452, 118), (452, 145), (445, 153), (350, 153), (335, 148),
              (330, 140), (240, 138), (215, 140), (210, 150), (212, 200), (205, 210), (160, 210), (153, 203)]),
           D(225, 168, 13, 4)])

# 565 the bar breaks into pieces: the left piece (153-281, 107-160) with a foot to y 184, a middle dash, the right
#     piece (327-437, 107-153); a blob comes in from the right at the D of HAND; drops
_add(565, [P([(153, 113), (160, 107), (275, 107), (281, 115), (280, 152), (270, 160), (205, 160), (200, 170),
              (200, 180), (192, 184), (160, 184), (153, 178)]), D(305, 128, 18, 8),
           P([(328, 112), (340, 107), (430, 107), (437, 115), (436, 145), (428, 152), (380, 153), (365, 148),
              (345, 147), (330, 140), (327, 125)]), D(445, 90, 12, 17), D(222, 168, 11, 4), D(253, 200, 2, 2)])
# 568 the pieces shrink; a big blob (392-456, 50-153) eats the D of HAND
_add(568, [P([(153, 116), (160, 110), (275, 110), (281, 118), (280, 146), (272, 153), (160, 153), (153, 147)]),
           D(170, 165, 12, 10), D(188, 178, 8, 5), D(308, 133, 11, 4.5), D(368, 131, 21, 8),
           P([(395, 60), (405, 52), (440, 50), (455, 58), (456, 145), (448, 153), (405, 153), (395, 145), (392, 120),
              (396, 100)]), D(218, 170, 8, 3.5)])
# 572 a bar over AND (290-432, 50-90) with a streak under it; a blob (200-280, 110-147) and drops
_add(572, [P([(292, 62), (300, 52), (380, 50), (425, 51), (432, 58), (430, 85), (420, 90), (300, 88), (290, 80)]),
           S([(343, 90), (375, 91), (410, 90)], [2.5, 2.5, 2]),
           P([(202, 118), (210, 110), (270, 110), (280, 117), (280, 140), (272, 147), (210, 147), (200, 140)]),
           D(188, 118, 11, 5), D(182, 155, 11, 5), D(315, 137, 4, 7), D(383, 123, 6, 13), D(413, 118, 10, 5)])

# 575 a streaky bar covers AND (237-446, 47-93); the lower blob (220-286, 110-160) and drops
_add(575, [P([(240, 55), (250, 47), (440, 47), (446, 55), (444, 66), (410, 68), (380, 62), (340, 62), (320, 68),
              (300, 68), (300, 80), (290, 86), (250, 88), (240, 82)]),
           S([(320, 90), (370, 89), (423, 90)], [2, 2.5, 2]),
           P([(222, 135), (230, 125), (248, 123), (253, 113), (268, 110), (275, 115), (278, 128), (286, 133),
              (286, 150), (278, 158), (240, 160), (225, 158), (220, 148)]),
           D(193, 122, 6, 5), D(385, 122, 5, 8), D(433, 117, 6, 4), D(190, 153, 3.5, 3.5)])
# 579 HAND is gone: a streaky bar (193-410, 50-97) with pink slits; a small cluster of drops at (250-290, 120-163)
_add(579, [P([(195, 62), (205, 53), (400, 52), (410, 58), (408, 72), (380, 78), (350, 80), (330, 85), (290, 92),
              (250, 90), (210, 97), (196, 90), (193, 75)]), HS([(285, 76), (318, 75), (350, 76)], [2, 2, 2]),
           S([(345, 88), (372, 88), (400, 88)], [2, 2, 1.5]),
           D(265, 140, 9, 12), D(278, 152, 5, 5), D(290, 146, 4, 4)])
# 583 the bar breaks: a blob at the left (160-260, 50-100), a streak, a piece at the right (365-450, 50-86); drops
_add(583, [P([(163, 60), (175, 52), (240, 52), (258, 58), (260, 66), (220, 68), (215, 80), (200, 88), (180, 98),
              (165, 95), (160, 80)]), S([(283, 65), (300, 64), (317, 66)], [2.5, 2.5, 2]),
           P([(365, 68), (375, 60), (420, 58), (440, 50), (450, 55), (445, 75), (420, 82), (400, 86), (380, 85),
              (368, 78)]), D(270, 148, 6, 8), D(278, 135, 2, 2), D(282, 160, 2.5, 2)])

# 586 the last pieces: a hollow blob at the left (153-210, 53-97), streaks and drops along the top of the old HAND
_add(586, [D(181, 75, 28, 22), HD(183, 68, 10, 5),
           S([(227, 70), (237, 69), (247, 70)], [2, 2.5, 2]), D(225, 90, 5, 3), S([(283, 67), (303, 67)], [2.5, 2]),
           S([(370, 70), (388, 68), (407, 70)], [2.5, 3, 2]), D(380, 76, 2.5, 4), D(404, 90, 6, 7), D(424, 57, 6, 7),
           D(275, 153, 4, 7), D(282, 127, 1.5, 1.5)])
# 589 specks: drops at the left and one at the top right
_add(589, [D(160, 85, 6, 5), D(181, 99, 5, 3), S([(173, 54), (182, 60)], [1.5, 1]), D(420, 57, 2, 3),
           D(195, 77, 1.5, 1.5)])
# 592 the last specks
_add(592, [D(153, 73, 1.5, 1.5), D(173, 60, 1.5, 1.5), D(178, 99, 2.5, 2)])
# 593 gone (E06's curl starts elsewhere)
_add(593, [])

TIMES = [round(f / 30.0, 4) for f in FRAMES]
COLOURS = {"DRAWINGS": "#ffffff"}
STYLE = "flat"

# The title, letter by letter so the bars' reveal and eating can be followed with t_in/t_out (reference: a bold
# soft-serif caps face like Cooper Black; Alfa Slab One is the closest of ours, size 36 -> cap ~28 sim px).
TITLES = [
    {"text": "E", "cx": 266.9, "cy": 82.5, "size_px": 36, "colour": "#ffffff", "t_in": 15.3667, "t_out": 19.1667,
     "font": "Alfa Slab One", "weight": 400},
    {"text": "S", "cx": 295.6, "cy": 82.5, "size_px": 36, "colour": "#ffffff", "t_in": 15.5333, "t_out": 19.0667,
     "font": "Alfa Slab One", "weight": 400},
    {"text": "T", "cx": 325.6, "cy": 82.5, "size_px": 36, "colour": "#ffffff", "t_in": 15.7, "t_out": 19.0667,
     "font": "Alfa Slab One", "weight": 400},
    {"text": "E", "cx": 356.5, "cy": 82.5, "size_px": 36, "colour": "#ffffff", "t_in": 15.9667, "t_out": 18.9333,
     "font": "Alfa Slab One", "weight": 400},
    {"text": "E", "cx": 262.5, "cy": 133, "size_px": 36, "colour": "#ffffff", "t_in": 16.2667, "t_out": 18.5333,
     "font": "Alfa Slab One", "weight": 400},
    {"text": "S", "cx": 291.7, "cy": 133, "size_px": 36, "colour": "#ffffff", "t_in": 16.1333, "t_out": 18.6333,
     "font": "Alfa Slab One", "weight": 400},
    {"text": "T", "cx": 335.0, "cy": 133, "size_px": 36, "colour": "#ffffff", "t_in": 16.1333, "t_out": 18.6333,
     "font": "Alfa Slab One", "weight": 400},
    {"text": "U", "cx": 367.8, "cy": 133, "size_px": 36, "colour": "#ffffff", "t_in": 16.4333, "t_out": 18.6333,
     "font": "Alfa Slab One", "weight": 400},
    {"text": "T", "cx": 255.4, "cy": 184, "size_px": 34.5, "colour": "#ffffff", "t_in": 16.5, "t_out": 18.1333,
     "font": "Alfa Slab One", "weight": 400},
    {"text": "Í", "cx": 277.7, "cy": 184, "size_px": 34.5, "colour": "#ffffff", "t_in": 16.5, "t_out": 18.0333,
     "font": "Alfa Slab One", "weight": 400},
    {"text": "T", "cx": 300.0, "cy": 184, "size_px": 34.5, "colour": "#ffffff", "t_in": 16.5667, "t_out": 18.0333,
     "font": "Alfa Slab One", "weight": 400},
    {"text": "U", "cx": 329.0, "cy": 184, "size_px": 34.5, "colour": "#ffffff", "t_in": 16.5667, "t_out": 17.9333,
     "font": "Alfa Slab One", "weight": 400},
    {"text": "L", "cx": 355.7, "cy": 184, "size_px": 34.5, "colour": "#ffffff", "t_in": 16.5667, "t_out": 17.8333,
     "font": "Alfa Slab One", "weight": 400},
    {"text": "O", "cx": 382.5, "cy": 184, "size_px": 34.5, "colour": "#ffffff", "t_in": 16.7333, "t_out": 17.7333,
     "font": "Alfa Slab One", "weight": 400},
]
