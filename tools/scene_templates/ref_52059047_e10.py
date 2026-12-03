"""52059047 E10 (Tercio inferior: morado sobre blanco, «PERFECT / DESIGN», top right over the purple smoke), drawing
by drawing, read by eye off the grid and written by hand. Sim px. --box 395,10,580,165. 25 fps, video 19.84-24.36 s.
STATUS: done -- 36 entries: the entry 496-516 on ones (517 held from 516), the settling 518, 520, 523 (drops dying
out), the hold 527-595 (one drawing, read at 560), the exit 596-608 (596-598 and 599-600 one drawing each), empty from
609. Read at 2.2-5x grid crops; every drawing checked with the red outline on the reference (cl.sh); accepted at about
+-5 px. The list put the start at 19.92 s: the frames show the purple streak and the white tip at 496 (19.84 s).
What happens: a purple streak flicks in at the top right (496-497) and stretches into a leaf (498) whose left end balls
up into a lobe (499), rears into a hook (500-501) and folds over into a lump (502) that spreads right into a slab
(503-504) and squares into the small bar (505-511, a drip hanging off its right end until 506), then slides down into
place (512-518, x 430-532, y 54-87, radius 8). Under it a white curl comes up from the bottom left (496-498), grows into
an arch (499-501) whose right foot hooks up into a U (502-503) and closes into a loop (504); the tail swings down left
(505-506), the shape folds into a wave with a round head at the right (507-509), flattens into a ragged slab (510-512)
and squares into the white bar (513-516, x 416-543, y 93-132, radius 8), with a purple drip landing on it (512-513).
White swooshes and drops cross the purple bar (513-523); purple drops round the white bar (514-523). Exit: both bars
swell (596-598), the white bar shrinks back (599) and snaps down to a sliver (601-603); the purple bar grows (599-603)
and then shrinks (604-607) to a sliver at 479,65 (608).
Lists, back to front: DRAWINGS (#ffffff, the white curl and bar), DRAWINGS_purple (#8a4ff5, the purple liquid and bar,
in front of the white: its drip lands on the white slab), DRAWINGS_front (#ffffff, white swooshes and specks over the
purple bar).
Text (TITLES, front): «PERFECT» (white with a darker purple shadow, centred 481,70 in the purple bar, cap height about
10 px) and «DESIGN» (lavender purple with a dark purple shadow, centred 479.5,111 in the white bar, cap height about
19 px), read at 2.5x on 523 and 560. The letters pop in one by one at scattered places inside the liquid (P at 507,
D 509, DE I 512, PE F T 512-514, the rest by about 520): t_in about halfway. DESIGN goes with the white bar (601),
PERFECT shrinks with the purple bar (604-607); the scaling of the letters is not captured.
Not captured: the pale pink-white wash that sweeps over both bars at 514-523 (gloss, drawn flat) and the lighter
shading streaks inside the purple during the entry (505-506); the white bar's thin purple drop shadow; specks under
~1 px; the letters' scale in the exit; the smoke background is never drawn.
Gloss (2026-12-01): DRAWINGS_gloss, a see-through pale list in front of the bar (OPACITY_gloss), bands of the bar
shape read off the grid frame by frame (hold frames put in by _gloss): the pale lavender light over the purple bar
(516-523); the lavender tint over the white bar (514-519) is not drawn. Their soft edges are drawn hard.
TITLE AUDIT (2026-12-03): the source promo's own English sample text («PERFECT / DESIGN») is not copied: the titles
say «DISEÑO / PERFECTO» (Spanish sample text the user edits) at the same place; sizes and letter positions refitted to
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


FRAMES = [496, 497, 498, 499, 500, 501, 502, 503, 504, 505, 506, 507, 508, 509, 510, 511, 512, 513, 514, 515, 516, 518, 520, 523, 527, 596, 599, 601, 602, 603, 604, 605, 606, 607, 608, 609]
TIMES = [round(f / 25.0, 4) for f in FRAMES]

DRAWINGS_purple = [
    # 0  (496) a purple streak flicks in at the top right
    [D(560.5, 21.5, 6, 2.5, -40)],
    # 1  (497)
    [D(554, 30, 13.5, 4, -42)],
    # 2  (498) a leaf
    [P([(496.7, 64.2), (510, 57), (525, 49), (540, 40), (553, 31), (559.6, 22.9), (558, 33), (552, 45), (541.7, 56.9),
        (528, 64), (515, 67), (503, 67)])],
    # 3  (499) its left end balls up into a lobe
    [P([(462.5, 62), (465.8, 55), (475, 50.8), (487.5, 53), (499, 59.2), (512.5, 51.7), (533, 39), (550, 28.75),
        (557.5, 25.8), (557.5, 35), (550, 49.6), (537.5, 62), (520.8, 71.7), (500, 75.4), (479, 72.5), (466.7, 69)])],
    # 4  (500) the lobe rears up: a hook
    [P([(440.8, 29.6), (450, 24.6), (466.7, 23.3), (479, 29.6), (485.4, 42), (489.6, 54.6), (493.75, 60), (508, 54.6),
        (529, 42), (545.8, 32.9), (553, 33.75), (550, 46.25), (537.5, 58.75), (520.8, 69), (500, 75.4), (475, 74.6),
        (460.4, 67), (456, 54.6), (452, 42), (441.7, 33.75)])],
    # 5  (501)
    [P([(427, 36.7), (433, 25.4), (450, 20.8), (471, 22.1), (481, 30.4), (485.4, 42.9), (489.6, 56.7), (500, 57.5),
        (516.7, 51.25), (533, 40.8), (541.7, 38.75), (540.8, 49.2), (529, 61.7), (512.5, 72), (491.7, 76.25),
        (470.8, 74.2), (458, 66), (452, 57.5), (441.7, 66.7), (433, 65.8), (427, 53)])],
    # 6  (502) the hook folds over into a lump with a short tail at the right
    [P([(425, 33.3), (431, 25.8), (445.8, 22.9), (466.7, 22.9), (483, 28.3), (498, 31.25), (500, 39.6), (495.8, 48),
        (489.6, 52), (500, 56.25), (512.5, 54), (518.75, 58.3), (514.6, 64.6), (502, 68.75), (483, 75), (466.7, 77),
        (456, 70.8), (450, 66.7), (437.5, 68.75), (427, 62.5), (424, 48)])],
    # 7  (503) the lump spreads right into a slab, a drip hangs under it
    [P([(425, 32.9), (429, 24.6), (445.8, 20.4), (466.7, 20.4), (475, 26.25), (491.7, 23.3), (508, 23.3),
        (520.8, 28.3), (523, 34.6), (512.5, 40), (500, 42), (491.7, 53), (485.4, 59.6), (493.75, 72), (493.75, 78),
        (485.4, 78), (473, 72), (462.5, 66), (450, 68), (431, 66), (426, 55.4)])],
    # 8  (504) the slab squares into a bar, its right end curling down
    [P([(426, 35.8), (429, 25.4), (445.8, 23.3), (471, 27.5), (491.7, 25.4), (512.5, 24.6), (529, 27.5),
        (535.4, 35.8), (534, 50.4), (531, 57.5), (527, 52), (520.8, 46.25), (508, 44.2), (496, 48.3), (483, 54.6),
        (479, 65), (475, 69.2), (462.5, 67), (450, 65), (431, 65), (426, 54.6)])],
    # 9  (505) a purple bar, its right end dripping down
    [P([(421.8, 31.8), (427.3, 25), (468, 26.4), (531.8, 23.6), (538.6, 29.5), (540, 45.5), (538.6, 52.3),
        (536.4, 62.7), (533, 61.4), (531.8, 52.3), (518, 49), (495.5, 53.6), (477, 63.6), (454.5, 67.3), (427.3, 67.3),
        (421.8, 61.4)])],
    # 10  (506)
    [P([(420.5, 32.7), (422.7, 28.2), (454.5, 27.3), (461.4, 30.5), (491, 27.3), (531.8, 25.9), (540, 31.8),
        (541.8, 46.4), (541.8, 55.5), (537.7, 64.5), (534, 66.8), (531.8, 60), (525, 55.5), (509, 55.5), (491, 60),
        (472.7, 64.5), (445.5, 66.8), (425, 65.5), (420.5, 57.7)])],
    # 11  (507) the purple bar squares up
    [RQ([(419, 28), (541, 27.3), (542, 68), (420.5, 69)], 5)],
    # 12  (508)
    [RQ([(420.5, 30.9), (538.6, 30), (541, 67.3), (420.5, 68.2)], 5)],
    # 13  (509)
    [RQ([(420, 29), (538.6, 29), (541, 68), (420.5, 69)], 5)],
    # 14  (510)
    [RQ([(420, 31), (539, 31), (540, 69.5), (420.5, 70)], 6)],
    # 15  (511)
    [RR(420.5, 33, 538.6, 69, 7)],
    # 16  (512) a purple drip lands on the white slab
    [RR(421.8, 36.4, 538.6, 72, 8), D(528, 94, 8, 3.5, -15)],
    # 17  (513)
    [RR(423.6, 41.8, 536.4, 77.3, 8), P([(507, 101), (515, 95), (525, 92), (535, 91), (537, 95), (528, 99), (518, 104),
                                           (510, 106)])],
    # 18  (514) the two bars take shape
    [RR(427, 46.4, 534, 79, 7), D(550, 106, 1.5, 1.5), D(502, 156, 1, 1)],
    # 19  (515)
    [RR(427.5, 49.3, 533, 83, 7)],
    # 20  (516)
    [RR(428, 52.3, 532.7, 86.4, 7)],
    # 21  (518) both bars in place; drops round them
    [RR(429, 52, 532, 86, 8), D(426, 93, 2, 2), D(484, 140, 2, 2), D(415, 121, 1.5, 1.5), D(552, 106, 1, 1)],
    # 22  (520)
    [RR(430, 53, 532, 87, 8), D(426, 95, 2, 2), D(484, 141, 2, 2)],
    # 23  (523)
    [RR(430, 53.5, 532, 87, 8), D(428, 92.8, 1.5, 1.5), D(486, 141.6, 1.5, 1.5)],
    # 24  (527-597) the hold: one drawing
    [RR(430, 54, 532, 87, 8)],
    # 25  (596-598) the exit: both bars swell
    [RR(427, 52.8, 533, 87, 9)],
    # 26  (599) the white bar shrinks back, the purple grows
    [RR(420.8, 48.8, 539, 86.8, 10)],
    # 27  (601) the white bar snaps down to a sliver
    [RR(420, 47.6, 541, 86.8, 10)],
    # 28  (602)
    [RR(420, 47.2, 540, 84.8, 10)],
    # 29  (603)
    [RR(422, 47.6, 538, 84.4, 10)],
    # 30  (604) the purple bar shrinks
    [RR(426.8, 48.8, 532, 82.8, 9)],
    # 31  (605)
    [RR(438, 52, 522, 79.2, 8)],
    # 32  (606)
    [RR(461.6, 59.6, 497.2, 70.4, 4)],
    # 33  (607)
    [RR(471.4, 62.6, 486.4, 67.6, 2)],
    # 34  (608) a sliver
    [RR(475.6, 64.4, 482, 66.4, 1)],
    # 35  (609)
    [],
] # end DRAWINGS_purple

DRAWINGS = [
    # 0  (496) the tip of a white curl at the bottom left
    [D(415, 157, 3, 4)],
    # 1  (497)
    [S([(406, 130), (412, 138), (420, 148), (426, 158)], [2.5, 4, 4, 3])],
    # 2  (498) a white C
    [S([(421, 113), (412, 122), (408, 135), (410, 148), (415, 162)], [2, 4, 5, 5, 4])],
    # 3  (499) the C grows into an arc
    [S([(464, 108), (452, 103), (437, 103), (423, 110), (410, 122), (405, 138), (406, 152), (407, 159)],
       [3, 5, 6, 7, 8, 8, 6, 3])],
    # 4  (500) the arc arches over and hooks down at the right
    [S([(406, 160), (405, 145), (412, 125), (425, 110), (445, 101), (463, 100), (477, 107), (485, 118), (488, 130)],
       [3, 7, 8, 8, 7, 6, 5, 4, 2.5])],
    # 5  (501)
    [P([(400, 115), (405, 103), (420.8, 95), (445.8, 88.75), (466.7, 88.75), (483, 97), (495.8, 109.6), (501, 124),
        (503, 136.7), (512.5, 149), (510, 156.7), (502, 155.4), (491.7, 147), (485.4, 132.5), (481, 120),
        (470.8, 109.6), (454, 103), (433, 107.5), (416.7, 120), (408, 136.7), (407, 150), (405, 157), (400, 156),
        (397, 145), (397, 128)])],
    # 6  (502) the white arch, its right foot curling up
    [P([(400, 100), (416.7, 89.6), (441.7, 84.6), (466.7, 84.6), (483, 91.7), (498, 102), (506, 116.7), (510, 133),
        (520.8, 134), (531, 135.4), (533, 141.7), (527, 148), (516.7, 152), (506, 154), (495.8, 148), (489.6, 133),
        (485.4, 121), (479, 110.4), (466.7, 104), (445.8, 104), (429, 110.4), (416.7, 123), (410, 137.5), (408, 146),
        (404, 151), (399, 148), (397, 135), (397, 115)])],
    # 7  (503) the foot hooks up into a U at the right
    [P([(408, 100), (420.8, 90.8), (445.8, 82.5), (466.7, 84.6), (483, 93), (497, 103), (502, 113),
        (506, 126), (511, 136), (516, 139), (521, 136), (525, 128), (528, 114), (533, 105.4), (539, 106), (544, 115),
        (545, 126), (540, 142), (530, 150), (515, 154), (503, 150), (495, 140), (490, 128), (487, 115), (480, 106),
        (467, 100), (448, 99), (430, 106), (418, 117), (411, 132), (409, 142), (404, 147), (399, 143), (398, 125),
        (400, 112)])],
    # 8  (504) the U closes into a loop
    [P([(399, 114), (416.7, 94), (441.7, 81.7), (466.7, 80.8), (487.5, 88), (500, 98.3), (512.5, 95.4), (529, 94.2),
        (545.8, 98.3), (556, 110.8), (560.4, 127.5), (556, 144), (545.8, 156.7), (530, 161), (515, 162), (507, 159),
        (503, 150), (500, 135), (494, 120), (483, 108), (466.7, 102), (445.8, 103), (430, 110), (415, 120), (405, 127),
        (400, 127)]),
     HD(536, 130.6, 11, 21)],
    # 9  (505) a thin white tail at the left, a loop at the right, a leaf crossing it
    [P([(418, 93.2), (436, 84), (459, 77.3), (481.8, 74), (504.5, 77.3), (522.7, 81.8), (545.5, 86.4), (561.4, 95.5),
        (571.8, 113.6), (570.5, 136.4), (559, 150), (536.4, 159), (518, 160), (506.8, 152), (500, 136.4),
        (495.5, 120.5), (488.6, 106.8), (477.3, 97.7), (459, 91), (441, 91), (425, 95.5), (419, 96.4)]),
     HP([(525, 111.4), (536.4, 106.8), (547.7, 113.6), (552.3, 131.8), (547.7, 145.5), (538.6, 143), (531.8, 131.8),
         (525, 120.5)]),
     S([(478, 134), (486, 122), (496, 110), (505, 102)], [2.5, 5.5, 6, 5])],
    # 10  (506) the tail swings down left: a figure like «ꝺ»
    [P([(462, 85), (461.4, 78), (472.7, 73.6), (495.5, 75.9), (518, 82.7), (541, 85), (559, 91.8), (571.8, 110),
        (575, 128), (570.5, 146.4), (554.5, 153), (536.4, 152), (520, 152), (505, 150), (490, 153), (463.6, 154),
        (445.5, 151), (443, 146.4), (459, 130.5), (475, 114.5), (486, 100.9), (481.8, 91.8), (472.7, 89.5)]),
     HP([(529.5, 110), (540, 107.7), (548, 114), (550, 128), (546, 141.8), (537, 141), (531, 130)])],
    # 11  (507) the white folds into a wave: a tail at the left, a big round head at the right
    [P([(409, 139.5), (427, 148.6), (454.5, 151.8), (482, 148.6), (497.7, 139.5), (502, 146.4), (509, 155.5),
        (522.7, 162.3), (545.5, 162.3), (563.6, 153), (572.7, 137.3), (575, 114.5), (568, 98.6), (554.5, 88),
        (531.8, 84), (513.6, 85), (495.5, 89.5), (484, 98.6), (472.7, 112.3), (459, 126), (441, 135), (422.7, 138)]),
     HP([(534, 112.3), (545.5, 119), (554.5, 132.7), (557, 142), (547.7, 142), (541, 130.5)])],
    # 12  (508) the tail tip curls up
    [P([(407, 126.4), (409, 140), (427, 149), (454.5, 151.4), (482, 149), (500, 144.5), (509, 153.6), (522.7, 161.8),
        (545.5, 162.7), (563.6, 156), (575, 137.7), (575, 117.3), (568, 103.6), (554.5, 92.3), (536.4, 86.4),
        (518, 85.5), (500, 87.7), (482, 94.5), (463.6, 106), (445.5, 119.6), (427, 126.4), (418, 124), (414.5, 117.3),
        (413.6, 108.2), (410, 106), (406.8, 111.8)]),
     HP([(531.8, 124), (545.5, 128.6), (554.5, 137.7), (545.5, 140), (536.4, 134.5)])],
    # 13  (509) the wave flattens
    [P([(406.8, 123.6), (409, 142), (427, 151), (459, 153), (486, 148.6), (500, 142), (507, 151), (518, 160),
        (536.4, 162), (556.8, 157.7), (572.7, 144), (576, 123.6), (570.5, 103), (556.8, 89.5), (536.4, 84),
        (513.6, 85), (491, 89.5), (468, 101), (450, 114.5), (434, 121.4), (420.5, 119), (414.5, 112.3), (411, 106.4),
        (408, 110)]),
     HP([(536.4, 119), (550, 126), (556.8, 139.5), (547.7, 139.5), (541, 130.5)])],
    # 14  (510) a fat white slab, its left tip still curled up
    [P([(406.8, 121.8), (409, 140), (422.7, 149), (454.5, 151.4), (491, 151.4), (513.6, 150), (527, 151.4),
        (525, 158), (536.4, 162.7), (554.5, 162.7), (566, 153.6), (569, 135.5), (568, 113), (561, 99.5),
        (545.5, 90.4), (522.7, 86.8), (491, 90.4), (459, 101.8), (436, 110.9), (422.7, 108.6), (416, 101.8),
        (411, 98.6), (408, 104)])],
    # 15  (511) the white flattens into a ragged slab
    [P([(411.4, 99.5), (441, 97.3), (468, 95), (513.6, 92.7), (545.5, 95), (552, 106.4), (557, 122), (554.5, 136),
        (547.7, 140.5), (536.4, 139), (513.6, 141.8), (482, 143.6), (445.5, 147.3), (418, 146.4), (410, 140.5),
        (409, 120), (410, 104)])],
    # 16  (512)
    [P([(413.6, 96.4), (445.5, 94), (491, 95.5), (522.7, 96.4), (545.5, 98.6), (550, 109), (549, 127.3), (546, 140),
        (513.6, 141.8), (468, 144), (427, 145.5), (414.5, 141.8), (412.7, 123.6), (412.7, 105.5)])],
    # 17  (513) the slab squares up; a white splash under the purple bar
    [P([(416, 97.7), (445.5, 94.5), (491, 94.5), (536.4, 93.2), (543, 97.7), (545.5, 113.6), (544.5, 138.6),
        (513.6, 141), (468, 141.8), (422.7, 141.8), (416, 136.4), (414.5, 118)])],
    # 18  (514)
    [RR(416, 94.5, 544.5, 132, 8)],
    # 19  (515)
    [RR(416, 93.5, 543, 133, 8)],
    # 20  (516)
    [RR(416, 94.5, 543, 134, 8)],
    # 21  (518)
    [RR(416, 93, 543, 132, 8)],
    # 22  (520)
    [RR(416, 93, 543, 132, 8)],
    # 23  (523)
    [RR(416, 93, 543, 132, 8)],
    # 24  (527)
    [RR(416, 93, 543, 132, 8)],
    # 25  (597)
    [RR(411, 92.8, 548, 136, 10)],
    # 26  (599)
    [RR(420.8, 95.6, 539, 131.6, 9)],
    # 27  (601)
    [RR(465, 106.4, 498, 116.4, 3)],
    # 28  (602)
    [RR(475, 108.8, 489.2, 112.8, 2)],
    # 29  (603)
    [D(483.5, 110, 3.5, 1)],
    # 30  (604)
    [],
    # 31  (605)
    [],
    # 32  (606)
    [],
    # 33  (607)
    [],
    # 34  (608)
    [],
    # 35  (609)
    [],
] # end DRAWINGS

DRAWINGS_front = [
    # 0  ()
    [],
    # 1  ()
    [],
    # 2  ()
    [],
    # 3  ()
    [],
    # 4  ()
    [],
    # 5  ()
    [],
    # 6  ()
    [],
    # 7  ()
    [],
    # 8  ()
    [],
    # 9  ()
    [],
    # 10  ()
    [],
    # 11  ()
    [],
    # 12  ()
    [],
    # 13  ()
    [],
    # 14  ()
    [],
    # 15  ()
    [],
    # 16  ()
    [],
    # 17  (513) a white splash under the purple bar, specks on it
    [D(433, 79, 11, 3, -10), D(434, 56.8, 1.5, 1.5), D(468, 71.8, 1, 1), D(511, 68, 1, 1)],
    # 18  (514)
    [S([(423, 75), (435, 72), (450, 70), (465, 69)], [1.5, 3, 2.5, 1])],
    # 19  (515)
    [S([(423, 81), (435, 77), (452, 74), (470, 72)], [1.5, 3, 3, 1]), D(513.6, 88, 1.5, 1.5), D(544.5, 69, 1, 1),
     D(511, 43, 1, 1), D(529.5, 48.6, 1, 1)],
    # 20  (516)
    [S([(436, 75), (455, 72), (475, 70), (495, 70)], [1.2, 2.5, 2.5, 1]), D(432, 43, 1, 1), D(529.5, 50, 1.5, 1.5),
     D(493, 54.5, 1.5, 1.5)],
    # 21  (518)
    [D(456, 46, 2, 2), D(439, 73, 1.5, 1.5)],
    # 22  (520)
    [D(457, 45.6, 2, 2)],
    # 23  (523)
    [D(459, 43.6, 2, 2), D(532, 63.6, 1.5, 1.5), D(476, 88, 1.5, 1.5)],
    # 24  (527)
    [],
    # 25  (597)
    [],
    # 26  (599)
    [],
    # 27  (601)
    [],
    # 28  (602)
    [],
    # 29  (603)
    [],
    # 30  (604)
    [],
    # 31  (605)
    [],
    # 32  (606)
    [],
    # 33  (607)
    [],
    # 34  (608)
    [],
    # 35  (609)
    [],
] # end DRAWINGS_front

ORDER = ["DRAWINGS", "DRAWINGS_purple", "DRAWINGS_gloss", "DRAWINGS_front"]   # back to front
COLOURS = {"DRAWINGS": "#ffffff", "DRAWINGS_purple": "#8a4ff5", "DRAWINGS_front": "#ffffff", "DRAWINGS_gloss": "#dcc4ff"}
OPACITY_gloss = 0.6   # the pale lavender light is see-through
STYLE = "flat"
TITLES = [
    {"text": "DISEÑO", "cx": 481, "cy": 70, "size_px": 14, "colour": "#ffffff", "t_in": 20.6, "t_out": 24.28,
     "front": True},
    {"text": "PERFECTO", "cx": 479.5, "cy": 111, "size_px": 19.3, "colour": "#9466f5", "t_in": 20.64, "t_out": 24.04,
     "front": True},
]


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


def GD(body, ua, ub):
    """A band of light crossing on the diagonal (from the top left to the bottom right): the part of `body` where
    ua <= x + y <= ub (either None for no edge)."""
    return GB(body, None if ua is None else (ua + 10, ua - 370), None if ub is None else (ub + 10, ub - 370))

_P = DRAWINGS_purple
DRAWINGS_gloss = _gloss({
    # the pale light over the purple bar as it settles (516-523): in at the right, across, out at the left
    516: GB(_at(_P, 516), 470, None), 517: GB(_at(_P, 517), 480, None), 518: GB(_at(_P, 518), 490, None),
    519: GB(_at(_P, 519), 440, None), 520: GB(_at(_P, 520), None, 480), 521: GB(_at(_P, 521), None, 470),
    522: GB(_at(_P, 522), None, 470), 523: GB(_at(_P, 523), None, 455), 524: [],
})

# soft edges: each gloss band fades out at both sides, as the reference's light does
GRADIENT_gloss = ([(0.0, "#dcc4ff", 0.0), (0.5, "#dcc4ff", 1.0), (1.0, "#dcc4ff", 0.0)], 0.0)
