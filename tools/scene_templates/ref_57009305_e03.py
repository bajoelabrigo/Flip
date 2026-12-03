"""57009305 E03 (Redes: TikTok, ola y barra blanca, three-pane split screen RIGHT pane), drawing by drawing, read by eye
off the grid and written by hand. Sim px. --box 440,220,620,330. 30 fps, a new drawing every frame; video 4.83-8.63 s.
STATUS: done -- 64 entries: the drop and ball 145-171 on ones, the full-size circle 172 (held to 182), the slide left
183-190 on ones (190 held to 196), the wave and bar 197-211 on ones, the hold 212-247 (one drawing), the exit 248-258
on ones, empty from 259. Read at 1.4-3x grid crops; checked with the red outline on the reference (152-165, 166-167,
175-210, 230, 248-254); accepted at about +-5 px.
What happens: a cornflower drop at (520,285) (145) swells into a ball (r 31 at 158, centre ~(527,276)), balloons to
~58x50 (162), bursts with white sheets and blobs inside (163-165), the TikTok CIRCLE shows inside a ring of blue drops
and white specks (166-167), shrinks to r ~22 (168-171), pops to r 28 at (529,281) (172-182), slides left to (485,282)
(183-190). At 197 a splash squirts right out of the circle, grows into a churning wave with crests and foam (198-205)
out to x ~600, the WHITE BAR shows through it (204-205) and the wave breaks into a splash over and under the bar
(206-208) and scattered drops (209-211) while the circle grows to r 31.5 at (492,286). Hold: circle (492,286) r 31.5,
bar x 512-603, y 272-298 (its left end behind the circle). Exit: the bar pops off after 247; the circle slides right
(248-251, a piece of the bar flickers back at 249), the glyph turns into a white splat (251), the whole thing is a white
splat with blue specks (252), it breaks into white pieces and drops (253-255) and specks fall (256-258); gone at 259.
Against the LIST: the bar goes one frame after 247 (8.27 s, not 8.33), the circle first sets at (529,281), not
straight at its corner, and only slides left at 183-190 (6.1-6.33 s); the last specks are at 258 (8.60), gone 8.63.
Lists (back to front): DRAWINGS_bar (#ffffff, the white bar), DRAWINGS (#78a6f7, the cornflower drop, ball, circle
and wave; the glyph a hole for the Flip logo), DRAWINGS_white (#ffffff, highlight arcs on the ball, the burst's white
sheets, foam, the exit splat and its drops).
Text (TITLES, front): «Nice Dance» cornflower #6d98f0 bold rounded sans on the bar, x ~521-596, cap top 280, baseline
290 (cap height ~10 at 2.8x), centre (558,285); pops in at 204 (6.80 s) inside the wave, goes with the bar at 248.
Inner streak (second pass): DRAWINGS_vein (#6492ec, the darker crescent band along the ball's bottom, 150-162).
Not captured: the darker and lighter blues inside the see-through wave (no clear lines over the footage), the many white specks
of the burst and the wave under ~2 px, the thin blue crescent under the circle at 168, the see-through edges of the
wave, the slight wobble of the hold (one drawing); the specks at 259-260 (lost in the white background).
TITLE AUDIT (2026-12-03): the source promo's own English sample text («Nice Dance») is not copied: the titles say
«Buen Baile» (Spanish sample text the user edits) at the same place; sizes and letter positions refitted to the old
line widths (measured with PIL on the same font). Everything above about the text describes the reference."""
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


def RR(x0, y0, x1, y1, r, hole=False):
    """A rounded bar: the four corners (read off the grid) with arcs of radius r."""
    corners = []
    for cx, cy, a0 in ((x1 - r, y0 + r, -90), (x1 - r, y1 - r, 0), (x0 + r, y1 - r, 90), (x0 + r, y0 + r, 180)):
        corners.append([(cx + r * math.cos(math.radians(a0 + k * 30)), cy + r * math.sin(math.radians(a0 + k * 30)))
                        for k in range(4)])
    pts = []
    step = max(1.0, r * math.pi / 6)
    for i, c in enumerate(corners):
        pts += c
        (ax, ay), (bx, by) = c[-1], corners[(i + 1) % 4][0]
        n = int(math.hypot(bx - ax, by - ay) / step)
        pts += [(ax + (bx - ax) * j / (n + 1), ay + (by - ay) * j / (n + 1)) for j in range(1, n + 1)]
    return ("hp" if hole else "p", [(round(x, 1), round(y, 1)) for x, y in pts])


def C(cx, cy, r):
    """The TikTok circle as read (centre, radius) with the glyph cut out as a rounded-square hole for the Flip logo
    (the glyph's box read at 2.8x on the hold: about 0.5 r left, 0.22 r right, 0.76 r up and 0.22 r down of the
    centre)."""
    return [D(cx, cy, r, r), RR(cx - 0.5 * r, cy - 0.76 * r, cx + 0.22 * r, cy + 0.22 * r, 0.2 * r, True)]


FRAMES = [145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 163, 164, 165,
          166, 167, 168, 169, 170, 171, 172, 183, 184, 185, 186, 187, 188, 189, 190, 197, 198, 199, 200, 201, 202,
          203, 204, 205, 206, 207, 208, 209, 210, 211, 212, 248, 249, 250, 251, 252, 253, 254, 255, 256, 257, 258,
          259]
TIMES = [round(f / 30.0, 4) for f in FRAMES]

DRAWINGS_bar = [[] for _ in FRAMES]
DRAWINGS_white = [[] for _ in FRAMES]
_B = {
    204: [RR(560, 272, 588, 296, 2)],
    205: [RR(552, 273, 587, 297, 2)],
    206: [RR(510, 272, 585, 298, 2)],
    207: [RR(510, 272, 587, 296, 2)],
    208: [RR(510, 272, 595, 297, 2)],
    209: [RR(510, 271, 600, 299, 2)],
    210: [RR(510, 271, 601, 299, 2)],
    211: [RR(510, 271, 602, 298, 2)],
    212: [RR(512, 272, 603, 298, 2)],
    249: [RR(526, 273, 545, 297, 2)],
}

DRAWINGS = [
    # 0  (145) a small cornflower drop appears
    [D(520, 285, 3, 3)],
    # 1  (146)
    [D(520, 284, 4, 4)],
    # 2  (147)
    [D(519, 284, 5, 5)],
    # 3  (148)
    [D(520, 284, 6, 6)],
    # 4  (149)
    [D(520, 282, 7.5, 7.5)],
    # 5  (150)
    [D(520, 281, 9, 9)],
    # 6  (151)
    [D(520, 280, 11, 11)],
    # 7  (152)
    [D(520, 278, 13, 13)],
    # 8  (153)
    [D(521, 277, 15, 15.5)],
    # 9  (154)
    [D(521, 278, 17, 17.5)],
    # 10  (155)
    [D(522, 278, 20, 21)],
    # 11  (156)
    [D(524, 276, 24, 25)],
    # 12  (157)
    [D(525, 276, 27, 28)],
    # 13  (158)
    [D(527, 276, 31, 29.5)],
    # 14  (159) the ball swells fast
    [D(532, 275, 38, 34.5)],
    # 15  (160)
    [D(530, 280, 46, 45)],
    # 16  (161)
    [D(527, 277, 49, 48)],
    # 17  (162) biggest, a little wider than tall
    [D(530, 275, 58, 50)],
    # 18  (163) it bursts: white sheets show inside
    [D(530, 272, 54, 53)],
    # 19  (164) bumpy, half white
    [P([(486, 262), (492, 248), (504, 236), (518, 229), (534, 227), (550, 231), (563, 240), (573, 252), (578, 268),
        (577, 285), (572, 300), (562, 312), (547, 320), (530, 323), (514, 320), (500, 312), (490, 300), (485, 285),
        (484, 272)])],
    # 20  (165) ragged and mottled
    [P([(489, 262), (495, 246), (508, 235), (522, 229), (538, 229), (553, 233), (566, 242), (577, 256), (583, 272),
        (582, 290), (575, 305), (562, 316), (545, 322), (528, 323), (512, 319), (499, 310), (490, 297), (487, 280)])],
    # 21  (166) the circle shows inside a ring of blue drops
    C(534, 287, 30) + [D(481, 242, 6, 5), D(492, 289, 8, 10), D(565, 231, 6, 5), D(581, 289, 6, 9),
                       D(523, 315, 8, 4), D(492, 257, 5, 6)],
    # 22  (167) the drops fly out and thin
    C(532, 280, 27) + [D(508, 231, 4, 3), D(566, 231, 4, 3), D(581, 284, 4, 6), D(492, 299, 5, 4), D(539, 315, 5, 3)],
    # 23  (168) a small clean circle
    C(530, 275, 23),
    # 24  (169)
    C(531, 277, 22),
    # 25  (170)
    C(529, 279, 22),
    # 26  (171)
    C(530, 279, 23.5),
    # 27  (172) it pops to full size; held to 182
    C(529, 281, 28),
    # 28  (183) it slides left
    C(526, 282, 28),
    # 29  (184)
    C(521, 282, 27.5),
    # 30  (185)
    C(514, 284, 28),
    # 31  (186)
    C(500, 283, 27),
    # 32  (187)
    C(494, 284, 26.5),
    # 33  (188)
    C(488, 282, 27),
    # 34  (189)
    C(486, 281, 27),
    # 35  (190) settled; held to 196
    C(485, 282, 27),
    # 36  (197) a splash squirts out to the right of the circle
    C(486, 280, 28) + [P([(505, 285), (512, 280), (520, 277), (525, 282), (522, 287), (515, 292), (507, 294)])],
    # 37  (198) the streak shoots right
    C(487, 280, 28) + [P([(507, 278), (515, 277), (525, 276), (535, 278), (542, 281), (539, 286), (530, 290),
                          (524, 297), (515, 301), (509, 296)])],
    # 38  (199)
    C(486, 280, 28) + [P([(505, 280), (515, 277), (525, 278), (527, 284), (522, 292), (520, 301), (512, 299),
                          (506, 294)])],
    # 39  (200) a long splashy wave
    C(486, 281, 28) + [P([(510, 278), (520, 272), (530, 275), (537, 270), (547, 277), (557, 280), (567, 282),
                          (575, 287), (570, 292), (560, 295), (550, 294), (540, 299), (530, 300), (520, 296),
                          (512, 292)]), S([(560, 295), (566, 302), (570, 308)], [2, 1.5, 1])],
    # 40  (201) the wave churns with crests
    C(487, 280, 28) + [P([(510, 271), (520, 266), (530, 268), (537, 263), (545, 266), (555, 264), (562, 266),
                          (570, 271), (577, 266), (587, 262), (594, 266), (587, 272), (580, 281), (575, 288),
                          (582, 296), (575, 298), (565, 292), (555, 291), (545, 296), (535, 298), (525, 294),
                          (515, 289), (509, 283)]), D(537, 306, 2, 2), D(577, 308, 2, 2)],
    # 41  (202)
    C(486, 280, 28) + [P([(510, 274), (517, 264), (527, 269), (537, 259), (547, 264), (557, 262), (567, 264),
                          (580, 267), (592, 262), (600, 267), (595, 274), (585, 282), (587, 297), (580, 302),
                          (570, 297), (560, 299), (550, 304), (540, 302), (530, 297), (520, 292), (512, 287)])],
    # 42  (203) foam in it
    C(486, 280, 28) + [P([(507, 280), (517, 270), (530, 275), (540, 267), (550, 272), (562, 275), (572, 272),
                          (582, 277), (592, 282), (585, 290), (582, 300), (575, 305), (567, 300), (557, 302),
                          (547, 307), (535, 305), (525, 302), (515, 297), (509, 290)])],
    # 43  (204) the white bar shows through the wave
    C(487, 282, 29) + [P([(509, 271), (517, 263), (527, 267), (537, 261), (547, 266), (557, 263), (570, 266),
                          (580, 261), (592, 266), (590, 278), (585, 288), (595, 303), (585, 308), (575, 301),
                          (562, 306), (550, 311), (540, 308), (530, 303), (519, 298), (510, 289)]),
                       HP([(562, 272), (587, 272), (587, 296), (562, 296)])],
    # 44  (205)
    C(488, 283, 30) + [P([(509, 272), (520, 262), (530, 267), (540, 259), (550, 264), (562, 262), (575, 267),
                          (587, 262), (595, 269), (590, 279), (592, 297), (587, 307), (577, 302), (565, 307),
                          (552, 311), (540, 307), (530, 302), (519, 297), (510, 287)]),
                       HP([(552, 273), (587, 273), (587, 297), (552, 297)])],
    # 45  (206) the wave breaks into a splash over and under the bar
    C(489, 284, 30.5) + [P([(535, 277), (540, 268), (545, 260), (551, 256), (557, 255), (564, 255), (570, 257),
                          (566, 262), (558, 264), (550, 270), (543, 278)]), D(578, 272, 4, 6),
                       P([(512, 288), (522, 291), (535, 296), (548, 300), (560, 303), (572, 304), (585, 302),
                          (580, 307), (565, 309), (548, 307), (532, 304), (518, 300), (510, 295)]),
                       D(597, 302, 3, 3), D(575, 298, 3, 2)],
    # 46  (207)
    C(490, 285, 31) + [P([(532, 274), (538, 264), (545, 254), (551, 249), (558, 248), (562, 251), (555, 256),
                          (549, 264), (542, 274)]),
                       P([(520, 293), (532, 298), (545, 303), (558, 307), (566, 309), (552, 311), (538, 308),
                          (525, 302), (516, 298)]),
                       D(578, 285, 4, 5), D(590, 295, 4, 4), D(598, 303, 3, 3), D(582, 305, 3, 3)],
    # 47  (208)
    C(491, 285, 31) + [P([(535, 265), (542, 256), (550, 250), (558, 248), (564, 250), (556, 255), (548, 261),
                          (541, 268)]),
                       P([(525, 297), (540, 302), (555, 305), (570, 307), (560, 311), (543, 309), (528, 304)]),
                       D(585, 303, 4, 3), D(595, 298, 3, 3), D(578, 262, 2, 2)],
    # 48  (209) drops scatter round the bar
    C(492, 286, 31.5) + [D(550, 265, 3, 3), D(569, 265, 3, 3), D(544, 302, 3, 3), D(559, 306, 3, 3), D(575, 306, 3, 2)],
    # 49  (210)
    C(492, 286, 31.5) + [D(532, 265, 2.5, 2.5), D(576, 299, 2.5, 2.5), D(535, 302, 2.5, 2), D(547, 299, 2, 2)],
    # 50  (211)
    C(492, 286, 31.5) + [D(539, 265, 2, 2), D(570, 265, 2, 2), D(570, 302, 2, 2)],
    # 51  (212) the hold, 212-247 (the bar pops off after 247)
    C(492, 286, 31.5),
    # 52  (248) the bar is gone
    C(491, 284, 29),
    # 53  (249) the circle slides right, a bit of the bar flickers back
    C(504, 282, 26),
    # 54  (250)
    C(513, 282, 26),
    # 55  (251) the glyph turns into a white splat
    C(520, 282, 27),
    # 56  (252) a white splat with blue specks in it
    [D(513, 274, 5, 5), D(536, 280, 6, 6), D(533, 298, 3, 3)],
    # 57  (253)
    [],
    # 58  (254)
    [],
    # 59  (255)
    [],
    # 60  (256)
    [],
    # 61  (257)
    [],
    # 62  (258)
    [],
    # 63  (259) gone
    [],
]

_W = {
    156: [S([(512, 255), (522, 253), (532, 255)], [1.2, 2, 1.2])],
    157: [S([(512, 254), (523, 250), (536, 253)], [1.2, 2.5, 1.2])],
    158: [S([(509, 254), (530, 249), (552, 253)], [1.2, 3, 1.2])],
    159: [S([(507, 251), (525, 247), (545, 253)], [1.2, 3, 1.2]), D(501, 254, 2, 1.5)],
    160: [S([(502, 249), (528, 245), (555, 249)], [1.2, 3, 1.2]), D(506, 253, 2, 2)],
    161: [S([(503, 255), (508, 250), (514, 247)], [1, 2, 1]), S([(522, 251), (533, 244), (545, 249)], [1, 2.5, 1])],
    163: [P([(502, 252), (513, 253), (516, 268), (513, 278), (516, 294), (507, 299), (499, 289), (497, 273),
             (499, 260)]),
          P([(537, 248), (553, 252), (561, 268), (563, 284), (556, 294), (545, 284), (542, 271), (533, 263)]),
          D(551, 290, 6, 5), D(526, 305, 5, 3)],
    164: [D(500, 262, 8, 10), D(512, 290, 7, 14), D(548, 262, 10, 12), D(556, 294, 9, 10), D(530, 306, 10, 6),
          D(495, 300, 5, 6)],
    165: [D(484, 254, 6, 6), D(508, 244, 7, 5), D(542, 240, 7, 5), D(555, 254, 6, 7), D(524, 278, 7, 8),
          D(497, 286, 6, 7), D(553, 283, 7, 6), D(529, 315, 6, 4)],
    166: [D(513, 247, 4, 3), D(544, 247, 4, 3), D(570, 268, 3, 4), D(573, 284, 3, 4), D(505, 299, 4, 3),
          D(552, 305, 4, 3)],
    167: [D(526, 242, 3, 2.5), D(558, 252, 3, 3), D(576, 289, 2.5, 3), D(500, 284, 3, 2.5), D(534, 302, 3, 2)],
    203: [P([(520, 288), (530, 285), (540, 288), (538, 294), (528, 297), (520, 294)])],
    204: [P([(520, 287), (530, 285), (540, 288), (538, 295), (528, 296), (521, 294)])],
    205: [P([(520, 281), (530, 279), (540, 282), (538, 290), (528, 292), (521, 289)])],
    251: [D(522, 280, 11, 9)],
    252: [P([(504, 253), (516, 245), (530, 248), (539, 242), (551, 248), (557, 259), (569, 271), (566, 286),
             (557, 295), (548, 289), (536, 295), (525, 292), (513, 295), (501, 289), (495, 277), (498, 265)]),
          HD(513, 274, 5, 5), HD(536, 280, 6, 6), HD(533, 298, 3, 3)],
    253: [D(498, 250, 7, 6), D(520, 248, 6, 8),
          P([(530, 250), (540, 245), (552, 250), (556, 258), (548, 256), (538, 254)]),
          D(555, 281, 8, 6), D(545, 292, 6, 4), D(533, 262, 4, 4), D(575, 262, 4, 5), D(506, 268, 3, 3)],
    254: [D(498, 239, 3, 3), D(536, 245, 7, 6), D(554, 242, 5, 5), D(566, 257, 5, 5), D(533, 257, 4, 4),
          D(569, 275, 6, 6), D(548, 275, 3, 3), D(501, 292, 6, 5), D(548, 298, 4, 4), D(519, 257, 3, 3)],
    255: [D(542, 242, 6, 5), D(554, 254, 5, 5), D(565, 275, 4, 4), D(524, 251, 3, 3), D(495, 292, 3, 3),
          D(512, 239, 3, 3)],
    256: [D(492, 300, 4, 4), D(484, 304, 3, 3), D(572, 288, 3, 3), D(576, 272, 2, 2), D(560, 316, 2, 2)],
    257: [D(490, 300, 3, 3), D(498, 296, 2, 2), D(574, 284, 2, 2), D(578, 272, 1.5, 1.5)],
    258: [D(487, 300, 3.5, 3), D(495, 296, 2, 2), D(571, 300, 2, 2)],
}
for _k, _f in enumerate(FRAMES):
    DRAWINGS_bar[_k] = _B.get(_f, DRAWINGS_bar[_k])
    DRAWINGS_white[_k] = _W.get(_f, [])
for _k, _f in enumerate(FRAMES):
    if 212 <= _f <= 247:
        DRAWINGS_bar[_k] = _B[212]

# ---- the inner streak (veta) of the ball, drawing by drawing: the darker blue crescent band along its bottom
#      (150-162) ----
_VEIN = {
    150: [S([(512, 285), (516, 288), (520, 289), (524, 288), (528, 285)], [0.5, 1.2, 1.5, 1.2, 0.5])],
    151: [S([(511, 284), (515, 288), (520, 290), (526, 288), (530, 284)], [0.5, 1.3, 1.6, 1.3, 0.5])],
    152: [S([(510, 283), (514, 288), (521, 291), (528, 288), (532, 283)], [0.5, 1.5, 2, 1.5, 0.5])],
    153: [S([(509, 283), (514, 289), (522, 292), (530, 289), (535, 283)], [0.5, 1.5, 2, 1.5, 0.5])],
    154: [S([(507, 285), (513, 292), (522, 295), (531, 292), (537, 285)], [0.5, 1.8, 2.2, 1.8, 0.5])],
    155: [S([(504, 285), (511, 293), (522, 297), (534, 293), (541, 285)], [0.5, 2, 2.5, 2, 0.5])],
    156: [S([(502, 286), (510, 295), (524, 300), (538, 295), (546, 286)], [0.5, 2.2, 3, 2.2, 0.5])],
    157: [S([(500, 287), (509, 297), (525, 303), (541, 297), (550, 287)], [0.5, 2.5, 3, 2.5, 0.5])],
    158: [S([(499, 288), (510, 298), (527, 303), (544, 298), (555, 288)], [0.5, 2.5, 3, 2.5, 0.5])],
    159: [S([(496, 290), (510, 302), (531, 308), (552, 302), (566, 290)], [0.5, 4, 5, 4, 0.5])],
    160: [S([(492, 293), (508, 304), (530, 309), (552, 304), (568, 293)], [0.5, 4.5, 5.5, 4.5, 0.5])],
    161: [S([(492, 291), (508, 304), (530, 310), (552, 304), (568, 291)], [0.5, 4, 5, 4, 0.5])],
    162: [S([(487, 297), (500, 308), (520, 314), (545, 312), (565, 303)], [0.5, 2, 2.5, 2, 0.5]),
          S([(507, 283), (515, 292), (527, 297)], [0.5, 1.5, 0.8])],
}
DRAWINGS_vein = [_VEIN.get(f, []) for f in FRAMES]

ORDER = ["DRAWINGS_bar", "DRAWINGS", "DRAWINGS_vein", "DRAWINGS_white"]   # back to front
COLOURS = {"DRAWINGS_bar": "#ffffff", "DRAWINGS": "#78a6f7", "DRAWINGS_vein": "#6492ec",
           "DRAWINGS_white": "#ffffff"}
STYLE = "flat"
TITLES = [
    {"text": "Buen Baile", "cx": 564, "cy": 285, "size_px": 11, "colour": "#6d98f0", "t_in": 6.8,
     "t_out": 8.2667, "front": True},
]

# The «Tu logo» slot over the TikTok glyph hole: one square over the slid circle and the hold (they differ ~5 px) (ref_pack.logo): centre and side in sim px, times in s.
LOGOS = [{"cx": 488, "cy": 278, "size": 24, "t_in": 6.3333, "t_out": 8.2667}]
