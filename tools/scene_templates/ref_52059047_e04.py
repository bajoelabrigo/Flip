"""52059047 E04 (Tercio inferior: rizo naranja, «EASY TO USE», right pane of the split screen, top), drawing by
drawing, read by eye off the grid and written by hand. Sim px. --box 427,0,640,160. 25 fps, video 10.12-14.64 s.
STATUS: done -- 42 entries: the entry 253-273 on ones, 274-289 held two frames each (the white flourishes thinning
out), the hold 290-354 (one drawing), the exit 355-365 on ones, empty from 366. Read at 2.2-4x grid crops; every
drawing checked with the red outline on the reference (cl.sh); accepted at about +-4 px.
What happens: a pale-orange drop flies in at the left edge of the pane (253), lands and swells into a lump (254-257)
that slumps with a foot to the right (258); an arm rises from it to the top right (259) and curls over into a hook
(260) that comes down into an arch over the «GAME OVER» neon (261), its left tail and a rising right lobe making an S
(262-263); the tail pulls in and the right lobe swells (264) into one big blob arching over the footage (265), which
lies down into a long drop round at the right (266) and stretches left into a bar (267-269) that sinks into place
(270-273, x 477-593 x 52-82, radius 9) with white streaks inside; thin white flourishes curl off above and below the
bar (271-289) and fade. Hold: the bar drifts down and grows about 3 px (53-82 at 282, 56-87 at 353): drawn once at its
middle. Exit: it swells to 454-616 x 52-93 (355-360), tilts anticlockwise and shrinks (361-364) to a sliver at 535,54
(365).
Lists, back to front: DRAWINGS_orange (#fbc46c, the liquid and the bar), DRAWINGS (#ffffff, the streaks and
flourishes). RR() is a rounded bar from its corners and radius; RQ() a tilted one from its four corners as read.
Text (TITLES, front): EASY TO USE (white with an orange-brown drop shadow, x 493-580, caps y 66-77, cap height about
11 px), read at 2.6x on 330. The letters write on one by one inside the liquid (about 265-279): t_in about halfway;
they go with the shrink.
Not captured: the bar's slow drift during the hold (about 3 px, see above); the gloss that brightens the bar's right
end at 356-357; the darker orange shading and inner swirls of the liquid in the entry (drawn flat); the white
flourishes are simplified to a few thin strokes per drawing (their curls and the finest hairs are not drawn); the
letters tilting with the bar in the exit; the footage (the «GAME OVER» neon) is never drawn.
Gloss (2026-12-01): DRAWINGS_gloss, a see-through pale list in front of the bar (OPACITY_gloss), bands of the bar
shape read off the grid frame by frame (hold frames put in by _gloss): the pale light as the bar sinks in (270-274),
two sweeps in the hold (322-328, 342-349) and the right end in the exit (356-357). Their soft edges are drawn hard.

TITLE AUDIT (2026-12-02): the source promo's own marketing text («EASY TO USE») is not copied: the titles say «FÁCIL DE
USAR» (neutral sample text the user edits) at the same place; sizes and letter positions refitted to the old line
widths (measured with PIL on the same font). Everything above about the text describes the reference."""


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


def RR(x0, y0, x1, y1, r, hole=False):
    """A rounded bar: the four corners (read off the grid) with arcs of radius r."""
    import math
    corners = []
    for cx, cy, a0 in ((x1 - r, y0 + r, -90), (x1 - r, y1 - r, 0), (x0 + r, y1 - r, 90), (x0 + r, y0 + r, 180)):
        corners.append([(cx + r * math.cos(math.radians(a0 + k * 30)), cy + r * math.sin(math.radians(a0 + k * 30)))
                        for k in range(4)])
    pts = []
    step = max(1.0, r * math.pi / 6)   # straight edges get points as close as the arc's, so the smoothing keeps corners
    for i, c in enumerate(corners):
        pts += c
        (ax, ay), (bx, by) = c[-1], corners[(i + 1) % 4][0]
        n = int(math.hypot(bx - ax, by - ay) / step)
        pts += [(ax + (bx - ax) * j / (n + 1), ay + (by - ay) * j / (n + 1)) for j in range(1, n + 1)]
    return ("hp" if hole else "p", [(round(x, 1), round(y, 1)) for x, y in pts])


def RQ(c, r, hole=False):
    """A tilted rounded bar: its four corners as read (top-left, top-right, bottom-right, bottom-left), each rounded
    with radius r (three points per corner) and the straight edges filled with points r apart."""
    import math
    pts = []
    for i in range(4):
        (px, py), (cx, cy), (nx, ny) = c[i - 1], c[i], c[(i + 1) % 4]
        k1 = min(r, math.hypot(px - cx, py - cy) / 2.5) / math.hypot(px - cx, py - cy)
        k2 = min(r, math.hypot(nx - cx, ny - cy) / 2.5) / math.hypot(nx - cx, ny - cy)
        ax, ay = cx + (px - cx) * k1, cy + (py - cy) * k1
        bx, by = cx + (nx - cx) * k2, cy + (ny - cy) * k2
        mx, my = cx + (ax + bx - 2 * cx) * 0.293, cy + (ay + by - 2 * cy) * 0.293
        pts += [(ax, ay), (mx, my), (bx, by)]
        ex, ey = nx - (nx - cx) * k2, ny - (ny - cy) * k2
        n = int(math.hypot(ex - bx, ey - by) / max(1.0, r))
        pts += [(bx + (ex - bx) * j / (n + 1), by + (ey - by) * j / (n + 1)) for j in range(1, n + 1)]
    return ("hp" if hole else "p", [(round(x, 1), round(y, 1)) for x, y in pts])


FRAMES = [253, 254, 255, 256, 257, 258, 259, 260, 261, 262, 263, 264, 265, 266, 267, 268, 269, 270, 271, 272, 273, 274, 276, 278, 280, 282, 284, 286, 288, 290, 355, 356, 357, 358, 359, 360, 361, 362, 363, 364, 365, 366]
TIMES = [round(f / 25.0, 4) for f in FRAMES]

DRAWINGS_orange = [
    # 0  (253) a pale-orange drop flies in at the left edge of the pane
    [P([(433, 70), (440, 64), (455, 66), (466, 67.5), (467.5, 69.5), (460, 74), (454, 80), (447.5, 84), (442.5, 82.5),
        (437.5, 77.5), (434, 74)])],
    # 1  (254) it lands and swells into a lump
    [P([(444, 36.5), (455, 34.5), (467.5, 36.5), (475, 41.5), (479, 50), (476, 59), (470, 66.5), (462.5, 69),
        (452.5, 74), (445, 81.5), (440, 81.5), (438, 71.5), (439.5, 59), (440, 44)])],
    # 2  (255) the lump stretches up and to the right
    [P([(445.5, 23), (455.5, 18.5), (467, 18), (481.5, 21.5), (493, 30), (500, 38.5), (495.5, 45.5), (484.5, 50),
        (473, 55.5), (461.5, 63), (450, 70.5), (443, 70), (441, 58.5), (441, 41.5), (443, 30)])],
    # 3  (256) a rounded blob with a knob at its top left
    [P([(451.5, 17.5), (457, 16), (461.5, 20.5), (473, 21.5), (487, 24.5), (498.5, 30.5), (505, 39), (501.5, 47.5),
        (493, 59), (481.5, 64.5), (470, 64.5), (455.5, 57.5), (447, 53), (445, 41.5), (445.5, 26)])],
    # 4  (257) the blob swells down
    [P([(453, 17.5), (458.5, 19), (464.5, 25), (478.5, 26.5), (493, 33.5), (501.5, 45), (505, 56.5), (501.5, 67.5),
        (493, 76.5), (478.5, 79.5), (464.5, 76.5), (454.5, 69), (447.5, 53.5), (448.5, 33.5)])],
    # 5  (258) it slumps, a foot pushing out at the lower right
    [P([(451.5, 28), (455.5, 29.5), (460, 35), (467, 32.5), (478.5, 31), (490, 36.5), (493, 48), (498.5, 56.5),
        (508.5, 61), (513, 71), (507, 79.5), (498.5, 82.5), (490, 85.5), (475.5, 87), (461.5, 84), (451.5, 78),
        (448.5, 65), (448.5, 45)])],
    # 6  (259) a lobe at the left and a thick arm rising from it to the top right
    [P([(453.5, 40), (463.5, 38.5), (476.5, 37.5), (486.5, 40), (493.5, 30), (503.5, 15), (511.5, 10), (523.5, 10),
        (530, 16.5), (531.5, 26.5), (528.5, 43.5), (521.5, 60), (513.5, 73.5), (503.5, 81.5), (490, 85), (473.5, 84),
        (460, 80), (451.5, 66.5), (450, 53.5)])],
    # 7  (260) the arm curls over to the right into a hook
    [P([(453.5, 52), (463.5, 48.5), (476.5, 48.5), (486.5, 52), (495, 38.5), (500, 22), (510, 10.5), (526.5, 4.5),
        (543.5, 2), (556.5, 3.5), (562.5, 12), (563.5, 25.5), (556.5, 35.5), (543.5, 37), (536, 36), (532, 33),
        (530, 45.5), (525, 58.5), (516.5, 70.5), (506.5, 78.5), (493.5, 83.5), (473.5, 84.5), (460, 80.5), (455, 68.5)])],
    # 8  (261) the hook comes down on the right into an arch over the footage, its foot kicking right
    [P([(456, 61), (474, 53), (490, 37), (502, 17), (518, 9), (542, 7), (558, 9), (570, 25), (572, 41), (578, 53),
        (588, 57), (596, 63), (592, 75), (574, 81), (554, 79), (544, 69), (538, 53), (535, 39), (532, 53), (526, 71),
        (514, 79), (494, 83), (474, 81), (462, 77), (456, 69)])],
    # 9  (262) an arch with its left tail pointing left and a lobe rising at the right (an S)
    [P([(468, 66), (482, 60), (494, 48), (496, 32), (502, 18), (518, 10), (538, 6), (558, 10), (568, 22), (572, 34),
        (577, 36), (584, 24), (594, 17), (604, 18), (610, 30), (608, 48), (602, 64), (590, 80), (570, 88), (550, 86),
        (540, 76), (536, 60), (532, 47), (528, 56), (524, 72), (514, 78), (490, 78), (474, 76)])],
    # 10  (263)
    [P([(468, 64.5), (482, 56.5), (494, 40.5), (500, 20.5), (514, 10.5), (534, 5), (554, 8.5), (566, 20.5), (572, 36.5),
        (578, 40.5), (586, 24.5), (596, 17), (606, 18.5), (610, 32.5), (608, 52.5), (600, 68.5), (586, 80.5), (566, 88.5),
        (548, 84.5), (540, 72.5), (536, 56.5), (532, 48.5), (528, 60.5), (522, 72.5), (510, 78.5), (490, 79.5),
        (474, 76.5)])],
    # 11  (264) the tail pulls in; the right lobe swells up to the top
    [P([(492, 57), (494, 37), (502, 21), (518, 11), (538, 5), (552, 7), (566, 3), (586, 1), (602, 5), (610, 17),
        (610, 41), (608, 65), (598, 81), (578, 88), (554, 87), (542, 77), (538, 57), (540, 45), (536, 41), (530, 45),
        (520, 53), (510, 65), (498, 67)])],
    # 12  (265) one big blob arching over the footage at its lower left
    [P([(482, 49), (484, 29), (498, 17), (518, 9), (550, 3), (582, 1), (598, 5), (604, 17), (606, 41), (604, 69),
        (594, 85), (570, 91), (546, 89), (536, 77), (534, 61), (522, 51), (506, 51), (490, 55), (486, 61)])],
    # 13  (266) the blob lies down into a long drop, round at the right, its tail to the left; white streaks inside
    [P([(466, 52), (474, 44), (498, 32), (530, 20), (554, 12), (578, 8), (594, 10), (603, 24), (604, 44), (600, 64),
        (588, 80), (570, 87), (550, 85), (538, 78), (530, 72), (510, 74), (490, 76), (470, 72), (465, 62)])],
    # 14  (267) the drop stretches left into a bar shape, still round and fat at the right
    [P([(472, 43), (488, 32), (523.5, 34), (541.5, 35.5), (552, 28.5), (570, 22), (591.5, 20.5), (602, 24.5),
        (607.5, 35.5), (605.5, 53.5), (598.5, 69.5), (584.5, 80.5), (566.5, 82.5), (550.5, 76.5), (541.5, 71),
        (523.5, 69.5), (505.5, 71), (488, 74.5), (475.5, 76.5), (472, 64.5), (471, 50)])],
    # 15  (268) a long bar with a bump at its top right
    [P([(473.5, 35.5), (488, 33.5), (523.5, 35.5), (559, 33.5), (577, 32), (591.5, 26.5), (600.5, 28), (604, 37),
        (603, 58.5), (595, 69.5), (577, 71), (559, 74.5), (541.5, 73), (516.5, 71), (488, 69.5), (473.5, 65.5),
        (471, 44.5)])],
    # 16  (269) it squares off, the bottom still sagging at the middle left
    [P([(480.5, 34.5), (505.5, 31.5), (541.5, 33), (577, 34.5), (597, 35), (600.5, 45.5), (599.5, 67), (595, 74.5),
        (559, 76), (523.5, 81.5), (505.5, 81.5), (488, 78), (479, 67), (479, 45.5)])],
    # 17  (270) the bar sinks into place; white strands start to peel off its bottom
    [P([(475.5, 45.5), (505.5, 43), (541.5, 42), (577, 40.5), (595, 42), (597, 52), (597, 70), (591.5, 75.5), (559, 77),
        (523.5, 79), (491.5, 78), (475.5, 75.5), (473.5, 59.5)])],
    # 18  (271)
    [P([(475.5, 50.5), (505.5, 48), (541.5, 44.5), (570, 43), (591.5, 44.5), (595, 53.5), (594.5, 71.5), (588, 77),
        (559, 78.5), (523.5, 80.5), (491.5, 80.5), (477, 77), (474.5, 64.5)])],
    # 19  (272)
    [P([(477, 51.5), (505.5, 50), (541.5, 48), (577, 47.5), (591.5, 49), (593, 58.5), (591.5, 73), (559, 83.5),
        (534.5, 83.5), (505.5, 82), (480.5, 82), (475.5, 65.5)])],
    # 20  (273)
    [P([(477, 52), (505.5, 50), (541.5, 49.5), (577, 49.5), (591.5, 51.5), (593, 60), (592.5, 74), (577, 79.5),
        (541.5, 79.5), (505.5, 81.5), (484.5, 81.5), (477, 74.5), (475.5, 60)])],
    # 21  (274-275) the bar settles (x 477-593); thin white flourishes curl off above and below it
    [RR(477, 52.5, 593, 80.5, 9)],
    # 22  (276-277)
    [RR(477, 53.5, 593, 82, 9)],
    # 23  (278-279)
    [RR(477, 53.5, 593, 82, 9)],
    # 24  (280-281)
    [RR(477, 53.5, 593, 82, 9)],
    # 25  (282-283) the flourishes thin out and spread
    [RR(477, 53, 593, 82, 9)],
    # 26  (284-285)
    [RR(477, 53, 593, 82, 9)],
    # 27  (286-287)
    [RR(477, 53, 593, 82, 9)],
    # 28  (288-289)
    [RR(477, 53, 593, 82, 9)],
    # 29  (290-354) the hold: one drawing (the bar drifts down and grows about 3 px over the hold: drawn at its middle)
    [RR(476, 55, 594.5, 84.5, 9)],
    # 30  (355) the exit: the bar swells
    [RR(468, 55, 602, 89, 10)],
    # 31  (356)
    [RR(458, 53, 612, 91, 11)],
    # 32  (357)
    [RR(455, 53, 615, 93, 11)],
    # 33  (358)
    [RR(454, 52, 616, 93, 11)],
    # 34  (359)
    [RR(455, 52, 615, 93.5, 11)],
    # 35  (360)
    [RR(457, 52, 613.5, 92.5, 11)],
    # 36  (361) it tilts anticlockwise
    [RQ([(462.5, 55), (606, 50.5), (608, 87), (462.5, 90)], 10)],
    # 37  (362) shrinking
    [RQ([(477, 57), (591, 50), (594, 74), (477, 83)], 8)],
    # 38  (363)
    [RQ([(510, 56.5), (559, 51), (561, 60.5), (512, 68)], 4)],
    # 39  (364)
    [RQ([(525.5, 53), (545.5, 51.5), (546, 56), (526, 58.5)], 2)],
    # 40  (365) a sliver
    [S([(531, 54.5), (535, 54), (539.5, 53)], [0.8, 0.8, 0.7])],
    # 41  (366) gone
    [],
] # end DRAWINGS_orange

DRAWINGS = [
    # 0  (253)
    [],
    # 1  (254)
    [],
    # 2  (255)
    [],
    # 3  (256)
    [],
    # 4  (257)
    [],
    # 5  (258)
    [],
    # 6  (259)
    [],
    # 7  (260)
    [],
    # 8  (261)
    [],
    # 9  (262)
    [],
    # 10  (263)
    [S([(544, 64), (551, 62), (558, 60)], [0.8, 1.2, 0.6])],
    # 11  (264)
    [S([(542, 63), (551, 62), (560, 60)], [0.8, 1.5, 0.6])],
    # 12  (265)
    [S([(548, 58), (556, 56), (560, 60), (556, 64), (546, 64)], [1, 1.2, 1.2, 1, 0.6])],
    # 13  (266)
    [S([(506, 52), (524, 51), (542, 50)], [1, 1.5, 0.8]), S([(510, 62), (524, 63), (538, 64)], [0.8, 1.2, 0.6])],
    # 14  (267)
    [S([(506, 51), (518, 53), (531, 55)], [0.8, 1.2, 0.6]), S([(506, 67), (515, 66), (524, 65)], [0.6, 1, 0.6]),
     S([(559, 47), (566, 49), (574, 52)], [0.6, 1.2, 0.6])],
    # 15  (268)
    [S([(491, 48), (514, 49.5), (538, 51)], [0.8, 1.2, 0.6]), S([(545, 58), (559, 62), (573, 66)], [0.6, 1.2, 0.6]),
     S([(566, 49), (572, 52), (577, 56)], [0.6, 1, 0.6])],
    # 16  (269)
    [S([(523.5, 72), (538, 74), (552, 75.5)], [0.6, 1.2, 0.6]), S([(506, 42.5), (524, 43.5), (541.5, 44.5)], [0.6, 1, 0.6])],
    # 17  (270)
    [S([(512, 80), (525, 83), (540, 84), (552, 82)], [0.6, 1, 1, 0.5])],
    # 18  (271)
    [S([(516, 97), (518, 90), (522, 84), (528, 81)], [1.5, 1.5, 1, 0.5]),
     S([(533, 92), (538, 84), (546, 82), (552, 86), (548, 91)], [0.6, 1, 1, 1, 0.6]),
     S([(520, 44), (530, 40), (542, 40), (552, 43)], [0.5, 1, 1, 0.5])],
    # 19  (272)
    [S([(514, 94), (516, 88), (520, 83)], [1.5, 1.2, 0.5]), S([(530, 86), (540, 90), (552, 92), (556, 88)], [0.6, 1, 1, 0.5]),
     S([(498, 36), (507, 40), (516, 43)], [0.5, 1, 0.5])],
    # 20  (273)
    [S([(502, 32), (508, 37), (516, 44)], [0.5, 1, 0.5]), D(524, 38.5, 1, 1), S([(520, 100), (524, 92), (530, 86)], [1.5, 1.5, 0.5]),
     S([(536, 96), (538, 90), (542, 85)], [1, 1.2, 0.5]), S([(552, 90), (558, 86), (565, 84)], [0.5, 1, 0.5]), D(484, 90, 1.5, 1.5)],
    # 21  (274)
    [S([(502, 31), (506, 36), (510, 41), (513, 45)], [1, 1.5, 1.2, 0.5]), S([(516, 81), (514, 90), (510, 98), (504, 102)], [1, 1.5, 1, 0.5]),
     S([(530, 81), (532, 92), (528, 100)], [1, 1.2, 0.5]), S([(545, 82), (552, 92), (560, 96)], [0.6, 1, 0.5]),
     S([(560, 82), (572, 88), (580, 88)], [0.5, 1, 0.5])],
    # 22  (276)
    [S([(500, 26), (504, 30), (506, 38), (510, 46)], [1, 1.2, 1.2, 0.6]), S([(484, 60), (486, 52), (490, 46)], [0.6, 1, 0.5]),
     D(534, 36, 1, 1), S([(506, 82), (504, 92), (510, 100)], [1, 1.5, 0.5]), S([(520, 82), (522, 94), (518, 104)], [1, 1.5, 0.5]),
     S([(540, 82), (546, 94), (552, 100)], [0.6, 1.2, 0.5]), S([(556, 82), (568, 90), (576, 90)], [0.5, 1, 0.5])],
    # 23  (278)
    [S([(500, 30), (504, 26), (506, 34), (508, 44), (512, 52)], [1, 1.2, 1.2, 1, 0.5]), S([(552, 30), (560, 38), (566, 48)], [0.5, 1, 0.5]),
     D(486, 44, 1, 1), S([(500, 84), (494, 92), (492, 100)], [1, 1.2, 0.6]), S([(512, 84), (516, 96), (510, 104)], [1, 1.5, 0.5]),
     S([(526, 84), (528, 91), (530, 98)], [1, 0.8, 0.5]), S([(552, 84), (562, 92), (572, 94)], [0.5, 1, 0.5])],
    # 24  (280)
    [S([(498, 30), (502, 26), (504, 36), (508, 46)], [0.8, 1, 1, 0.5]), S([(482, 40), (484, 45), (486, 50)], [0.8, 0.7, 0.5]),
     S([(556, 32), (560, 37), (564, 42)], [0.6, 0.6, 0.5]), S([(578, 48), (583, 50), (588, 52)], [0.5, 0.5, 0.4]),
     S([(500, 86), (494, 96), (498, 104)], [0.8, 1, 0.5]), S([(516, 86), (517, 93), (518, 100)], [1, 0.8, 0.5]),
     S([(560, 88), (566, 92), (572, 96)], [0.6, 0.6, 0.5]), S([(578, 92), (585, 95), (592, 98)], [0.5, 0.5, 0.4])],
    # 25  (282)
    [S([(468, 62), (471, 63.5), (474, 65)], [0.8, 0.7, 0.5]), S([(484, 38), (486, 44), (488, 50)], [0.8, 1, 0.5]),
     S([(548, 34), (552, 40), (556, 48)], [0.6, 1, 0.5]), S([(562, 36), (568, 42), (572, 50)], [0.6, 1, 0.5]),
     S([(500, 84), (496, 92), (500, 98)], [0.8, 1, 0.5]), D(508, 93, 1.5, 1.5), S([(560, 86), (568, 92), (574, 96)], [0.5, 1, 0.5]),
     D(579, 89, 1, 1), S([(592, 72), (595, 74), (598, 76)], [0.6, 0.5, 0.4])],
    # 26  (284)
    [S([(468, 62), (471, 64), (474, 66)], [0.8, 0.7, 0.5]), S([(478, 84), (477, 88), (476, 92)], [0.8, 0.7, 0.5]),
     S([(488, 36), (489, 39), (490, 42)], [0.6, 0.6, 0.5]), S([(548, 30), (554, 38), (558, 46)], [0.6, 1, 0.5]),
     S([(586, 38), (588, 42), (590, 46)], [0.6, 0.5, 0.4]), D(596.5, 52.5, 1, 1),
     S([(500, 86), (498, 94), (502, 100)], [0.6, 1, 0.5]), D(508, 96, 1.5, 1.5), D(575, 97.5, 2, 2),
     S([(562, 84), (564, 86), (566, 88)], [0.6, 0.6, 0.4])],
    # 27  (286)
    [S([(466, 64), (472, 68), (476, 72)], [0.5, 0.8, 0.5]), S([(476, 84), (475, 88), (474, 92)], [0.6, 0.5, 0.4]),
     S([(486, 36), (487, 40), (488, 44)], [0.5, 0.5, 0.4]), S([(550, 30), (552, 34), (554, 38)], [0.5, 0.5, 0.4]),
     S([(590, 44), (592, 47), (594, 50)], [0.5, 0.5, 0.4]), S([(598, 52), (602, 55), (606, 58)], [0.5, 0.5, 0.4]),
     D(483, 102, 1, 1), S([(496, 86), (495, 90), (494, 94)], [0.5, 0.5, 0.4]), D(583, 83, 1, 1)],
    # 28  (288)
    [S([(470, 42), (471, 46), (472, 50)], [0.4, 0.5, 0.4]), S([(586, 36), (588, 40), (590, 44)], [0.5, 0.5, 0.4]),
     S([(600, 58), (603, 61), (606, 64)], [0.5, 0.5, 0.4]), D(483, 97, 1, 1), D(508, 93.5, 0.8, 0.8)],
    # 29  (290)
    [],
    # 30  (355)
    [],
    # 31  (356)
    [],
    # 32  (357)
    [],
    # 33  (358)
    [],
    # 34  (359)
    [],
    # 35  (360)
    [],
    # 36  (361)
    [],
    # 37  (362)
    [],
    # 38  (363)
    [],
    # 39  (364)
    [],
    # 40  (365)
    [],
    # 41  (366)
    [],
] # end DRAWINGS

ORDER = ["DRAWINGS_orange", "DRAWINGS_gloss", "DRAWINGS"]   # back to front
COLOURS = {"DRAWINGS_orange": "#fbc46c", "DRAWINGS": "#ffffff", "DRAWINGS_gloss": "#fff6b4"}
OPACITY_gloss = 0.7   # the pale yellow light is see-through
STYLE = "flat"
TITLES = [{"text": "FÁCIL DE USAR", "cx": 535.5, "cy": 72, "size_px": 12.9, "colour": "#ffffff", "t_in": 10.88,
           "t_out": 14.52, "front": True}]


# ------------------------------------------------------------------------------------------------------- the gloss
# The light on the bar, read by eye off the grid: the soft pale sweeps that cross it and any shine that sits on it.
# DRAWINGS_gloss is written as {frame: [shapes]}; a frame that is not in FRAMES is put in (the hold: every other list
# repeats the drawing showing then, the bar does not change), so a sweep moves drawing by drawing.

def _dense(pts, step=3.0):
    """Points every `step` px along a closed outline, so the smoothing keeps straight edges straight."""
    import math
    out = []
    for i, (ax, ay) in enumerate(pts):
        bx, by = pts[(i + 1) % len(pts)]
        n = max(1, int(math.hypot(bx - ax, by - ay) / step))
        out += [(round(ax + (bx - ax) * j / n, 1), round(ay + (by - ay) * j / n, 1)) for j in range(n)]
    return out


def GB(body, xa, xb, ya=None, yb=None):
    """A band of light across the bar: the part of `body` (a rounded bar (x0, y0, x1, y1, r), or the shapes of a
    drawing) between x = xa and xb (each a number or None, or (x at y = -10, x at y = 370) for a slanted edge), and
    between y = ya and yb if given."""
    out = [RR(*body)] if isinstance(body, tuple) else list(body)
    t, b = -10, 370
    if xa is not None:
        at, ab = xa if isinstance(xa, tuple) else (xa, xa)
        out.append(HP(_dense([(-40, t), (at, t), (ab, b), (-40, b)], 6.0)))
    if xb is not None:
        bt, bb = xb if isinstance(xb, tuple) else (xb, xb)
        out.append(HP(_dense([(bt, t), (680, t), (680, b), (bb, b)], 6.0)))
    if ya is not None:
        out.append(HP(_dense([(-40, -40), (680, -40), (680, ya), (-40, ya)], 6.0)))
    if yb is not None:
        out.append(HP(_dense([(-40, yb), (680, yb), (680, 400), (-40, 400)], 6.0)))
    return out


def _at(lst, f):
    """The drawing of list `lst` showing at frame f (before any gloss frame is put in)."""
    return lst[max(k for k, v in enumerate(FRAMES) if v <= f)]


def _gloss(frames):
    g = globals()
    names = [n for n in g if n == "DRAWINGS" or (n.startswith("DRAWINGS_") and n != "DRAWINGS_gloss")]
    gl = [[] for _ in FRAMES]
    for f in sorted(frames):
        if f not in FRAMES:
            i = max(k for k, v in enumerate(FRAMES) if v < f)
            FRAMES.insert(i + 1, f)
            for n in names:
                g[n].insert(i + 1, g[n][i])
            gl.insert(i + 1, [])
        gl[FRAMES.index(f)] = frames[f]
    TIMES[:] = [round(f / 25.0, 4) for f in FRAMES]
    return gl

_O = DRAWINGS_orange
H = _at(_O, 290)   # the hold bar
DRAWINGS_gloss = _gloss({
    # the pale light on the bar's left part as it sinks into place (270-274)
    270: GB(_at(_O, 270), None, 560), 271: GB(_at(_O, 271), None, 545), 272: GB(_at(_O, 272), None, 540),
    273: GB(_at(_O, 273), None, 540), 274: GB(_at(_O, 274), None, 520),
    # two soft sweeps across the bar in the hold, left to right
    322: GB(H, None, 500), 323: GB(H, None, 510), 324: GB(H, None, 545), 325: GB(H, None, 585),
    326: GB(H, 520, None), 327: GB(H, 550, None), 328: GB(H, 570, None), 329: [],
    342: GB(H, None, 490), 343: GB(H, None, 515), 344: GB(H, None, 590), 345: GB(H, 505, None),
    346: GB(H, 540, None), 347: GB(H, 555, None), 348: GB(H, 575, None), 349: GB(H, 580, None), 350: [],
    # the light on the right end as the bar swells in the exit (356-357)
    356: GB(_at(_O, 356), 600, None), 357: GB(_at(_O, 357), 605, None),
})

# soft edges: each gloss band fades out at both sides, as the reference's light does
GRADIENT_gloss = ([(0.0, "#fff6b4", 0.0), (0.5, "#fff6b4", 1.0), (1.0, "#fff6b4", 0.0)], 0.0)
