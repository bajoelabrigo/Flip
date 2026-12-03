"""28720706 T5 (Título: salida en línea verde -- a hair-thin white line with a green glow draws out from the middle
of the text along its centre (y ~190), stretches to both ends, doubles and thickens into two or three parallel
lines, its two ends flare into ragged white blobs (left ~x 150, right ~x 475) while the lines fade to dashes and the
text under them is wiped out, then each end blob breaks into a cloud of white chips and slivers that drift apart
and go to specks), drawing by drawing: 14 drawings every 1/30 s (52.5667 s on), read by eye off the grid and
written by hand as strokes, P outlines and chips (D). --box 125,155,515,240 (ends read in 125-195 and 440-515).

One flat tone: white body (DRAWINGS) with a thin bright-green rim and a strong green glow (GLOW); the rim is not
drawn as its own list (it is ~1 px, the glow carries it).

Text (NOT drawn, a text clip): it is the «EXPLOSION ELEMENTS» of T4 (yellow #ffd21a hand-drawn marker caps, red-orange
/ cyan offsets, x 162-475, cap band y 184-206). Exit: the line runs through it from 52.57; from 52.67 the letters
break up and smear along the lines and are gone at 52.77. No new text in this piece.
Sim px.
TITLE AUDIT (2026-12-03): the source promo's own English sample text («EXPLOSION ELEMENTS») is not copied: the titles
say «ELEMENTOS DE EXPLOSIÓN» (Spanish sample text the user edits) at the same place; sizes and letter positions
refitted to the old line widths (measured with PIL on the same font). Everything above about the text describes the
reference. The entry/exit notes describe the reference."""


def S(pts, hws):
    return ("s", pts, hws)


def D(cx, cy, rx, ry, ang=0.0):
    return ("d", cx, cy, rx, ry, ang)


def HS(pts, hws):
    return ("hs", pts, hws)


def HD(cx, cy, rx, ry, ang=0.0):
    return ("hd", cx, cy, rx, ry, ang)


def P(outline):
    return ("p", outline)


def HP(outline):
    return ("hp", outline)


TITLE = {"text": "ELEMENTOS DE EXPLOSIÓN", "cx": 318, "cy": 195, "size_px": 24.7, "colour": "#ffd21a",
         "font_look": "hand-drawn wobbly marker caps (the T4 text)", "t_in": 50.23, "t_out": 52.77,
         "exit": "struck through by the line 52.57, breaks up and smears along it 52.67-52.77"}

TIMES = [round((1577 + k) / 30.0, 4) for k in range(14)]

DRAWINGS = [
    # 0 a hair-thin line from the middle
    [S([(228, 190), (300, 190.5), (365, 190)], [0.3, 1, 0.3])],
    # 1 it stretches
    [S([(175, 191), (260, 190), (330, 190), (404, 190)], [0.3, 1.3, 1.3, 0.3])],
    # 2 nearly end to end, a second thin line under it
    [S([(170, 192), (250, 191), (350, 191), (455, 191)], [0.5, 1.8, 1.8, 0.5]),
     S([(200, 196), (300, 197), (400, 196)], [0.3, 0.8, 0.3])],
    # 3 two lines end to end, the ends start to swell
    [S([(150, 193), (250, 192.5), (360, 193), (470, 192)], [1, 4, 4, 1]),
     D(147, 193, 3, 6), D(473, 191, 3, 6)],
    # 4 three lines, the ends flare into blobs
    [S([(160, 194), (300, 193.5), (450, 194)], [2, 5, 2]), S([(165, 187), (300, 186), (450, 187)], [0.5, 1.5, 0.5]),
     P([(153, 178), (160, 175), (165, 180), (170, 182), (166, 188), (172, 192), (170, 200), (162, 205), (152, 207),
        (148, 203), (152, 197), (150, 190), (156, 185)]),
     P([(460, 178), (470, 175), (478, 176), (475, 182), (478, 187), (482, 195), (478, 200), (482, 205), (478, 210),
        (470, 205), (465, 200), (462, 190), (457, 185)])],
    # 5 big end blobs, the lines thin out
    [S([(165, 190), (250, 190), (330, 192), (400, 191), (460, 190)], [0.5, 1.3, 1, 1.3, 0.5]),
     S([(230, 198), (265, 198.5), (300, 199)], [0.3, 0.8, 0.3]),
     P([(156, 165), (160, 170), (165, 180), (172, 183), (178, 190), (170, 195), (168, 203), (155, 207), (147, 208),
        (145, 203), (150, 198), (152, 190), (155, 182), (152, 172)]),
     P([(465, 180), (472, 172), (480, 170), (488, 172), (485, 180), (478, 185), (480, 195), (485, 203), (490, 210),
        (492, 220), (485, 222), (478, 212), (472, 205), (468, 198), (465, 190)])],
    # 6 the blobs stretch and tear, only dashes of the lines
    [S([(200, 194), (215, 194.5), (230, 195)], [0.3, 0.8, 0.3]), S([(330, 193), (345, 193), (360, 193)], [0.3, 0.8, 0.3]),
     P([(158, 168), (165, 170), (172, 170), (180, 175), (176, 182), (168, 185), (170, 195), (175, 198), (168, 205),
        (160, 212), (150, 212), (145, 208), (155, 203), (152, 195), (160, 190), (156, 180), (162, 175)]),
     P([(468, 180), (475, 175), (482, 173), (490, 172), (500, 170), (503, 175), (495, 180), (488, 182), (485, 190),
        (478, 193), (480, 200), (488, 208), (495, 215), (500, 222), (495, 228), (488, 222), (480, 215), (470, 212),
        (470, 203), (472, 195), (468, 188)])],
    # 7 they break into chips
    [P([(153, 166), (162, 165), (170, 168), (163, 172), (155, 172)]), D(157, 184, 4, 4), D(173, 178, 5, 3, 20),
     P([(148, 214), (152, 208), (160, 206), (164, 210), (158, 215)]),
     P([(166, 212), (168, 204), (175, 200), (180, 206), (174, 215)]), D(173, 198, 3, 1),
     P([(470, 170), (480, 165), (488, 168), (482, 176), (472, 178)]), P([(490, 170), (500, 166), (505, 170), (495, 177)]),
     D(485, 180, 4, 2, -20), D(480, 192, 5, 5), D(460, 205, 4, 5, -30), D(487, 212, 5, 4, 40), D(495, 220, 3, 4, 40),
     D(487, 225, 2, 1.5)],
    # 8 smaller chips drifting apart
    [D(150, 172, 3, 2, 30), D(167, 175, 4, 2, 40), D(157, 185, 3, 2), D(170, 188, 1.5, 1.5), D(155, 198, 3, 1.5),
     D(150, 210, 5, 2, -20), D(167, 205, 2, 3), D(172, 210, 4, 3, -20),
     D(470, 170, 4, 3, -20), D(480, 172, 2, 2), D(497, 168, 5, 2, -20), D(487, 178, 3, 2), D(475, 193, 1.5, 1.5),
     D(485, 195, 3, 4), D(462, 205, 3, 4, -30), D(472, 208, 3, 1.5, 30), D(487, 215, 2, 3, 30), D(495, 220, 3, 2, 40),
     D(483, 225, 1.5, 1)],
    # 9 slivers
    [D(150, 163, 2, 1, 30), D(160, 163, 1, 2), D(175, 178, 1.5, 4, -40), D(178, 174, 0.8, 2), D(145, 192, 3, 1),
     D(155, 192, 1.5, 1), D(155, 203, 1.5, 1), D(148, 212, 2, 1), D(140, 215, 4, 1.5), D(160, 210, 1.5, 1),
     D(162, 215, 4, 2, -30), D(168, 208, 2, 1, -30),
     D(462, 172, 3, 1.5, -20), D(472, 170, 2, 1, -20), D(483, 173, 3, 1.5, -20), D(495, 168, 4, 2, -15),
     D(455, 178, 1.5, 1), D(480, 180, 2, 0.8), D(475, 195, 2, 0.6), D(478, 200, 3, 1.5), D(458, 213, 1.5, 2, -30),
     D(465, 215, 3, 1.5, 40), D(472, 220, 1.5, 1.5, 40), D(483, 224, 2.5, 1.2, 40)],
    # 10
    [D(165, 175, 1, 2.5, -30), D(170, 175, 0.8, 1.5), D(150, 190, 2, 0.8), D(155, 195, 1, 0.6), D(150, 207, 1, 0.6),
     D(147, 210, 1.5, 0.6), D(140, 215, 3, 1), D(162, 215, 3, 1.5, -30), D(170, 210, 1.2, 0.8),
     D(475, 165, 3, 0.8, -15), D(484, 172, 2, 0.8), D(495, 165, 3, 0.8, -15), D(460, 170, 1, 0.6), D(470, 177, 0.8, 0.8),
     D(480, 183, 1, 0.6), D(475, 197, 1, 0.5), D(480, 200, 1.5, 0.8), D(465, 210, 1, 1.5, 40), D(468, 216, 1, 0.8),
     D(475, 222, 0.8, 0.6), D(485, 228, 1.5, 1, 40)],
    # 11
    [D(165, 173, 1.5, 0.6, 20), D(170, 171, 0.6, 0.6), D(140, 215, 1.5, 0.6), D(145, 214, 1, 0.6),
     D(160, 213, 2, 1, -20), D(150, 211, 0.6, 0.6), D(157, 210, 0.6, 0.6),
     D(475, 165, 2, 0.6, -15), D(488, 168, 1, 0.5), D(498, 163, 1, 0.5), D(470, 175, 0.6, 0.6), D(485, 198, 0.6, 0.6),
     D(465, 215, 1, 0.6, 40), D(480, 225, 0.6, 0.6), D(490, 232, 0.8, 0.5)],
    # 12
    [D(167, 170, 1, 0.5), D(143, 216, 1, 0.5), D(160, 215, 1.5, 0.6, -20),
     D(477, 163, 1, 0.5, -15), D(493, 162, 0.6, 0.4), D(483, 218, 1, 0.5, 40), D(492, 232, 0.6, 0.4)],
    # 13 last specks
    [D(160, 217, 0.8, 0.5), D(490, 162, 0.6, 0.4)],
]

COLOURS = {"DRAWINGS": "#ffffff"}
STYLE = "flat"
GLOW = ("#28e010", 8, 0.85)     # thin bright-green rim + green glow
