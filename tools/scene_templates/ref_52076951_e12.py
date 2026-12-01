"""52076951 E12 (Tercio inferior: barra lima, «SMOOTH», bottom-right quadrant over plain black), drawing by drawing,
read by eye off the grid and written by hand. Sim px. --box 380,200,600,320. 30 fps, video 15.93-19.23 s.
STATUS: done -- 38 entries: the entry 478-494 on ones (479, 482, 485, 488 held), the small bar 495-510 (one drawing:
it only breathes by a pixel, read at 495, 497, 499, 501, 503, 505, 507, 509), the pop 511-522 on ones (521 held), the
hold 522-564 (one drawing, read at 522, 526, 545, 563, 564), the exit 565-576 on ones, empty from 577. Read at 2-3.5x
grid crops; checked with the red outline on the reference; accepted at about +-5 px.
What happens: a lime fleck appears at (409,237) (478), streaks down-right (480-482) and hits the bottom at y ~313
(483): a low splash, and a stroke rebounds up-right as a long thin line to (545,218) (484); the line breaks into
dashes and its tip splashes into arches with hanging strands (486), which fold into two thick diagonal streaks and a
cluster of strands at the right (487); the big streak slumps into a wedge (489), a low mesa with two horns (490-491),
flattens (492) and squares off into a small lime bar x ~452-505, y ~266-279 (493-510) inside a bluish-white electric
glow ring with white sparks (492-512); the letters come in one by one on the small bar (499-509); the bar pops
(511-522) to the full lime-green rough bar x ~385-576, y ~251-295, holds; exit: it squeezes in (565-569) while the
letters scatter, a small bar (570-572), a dash (573-574), a fading speck (575-576); gone at 577.
Where the LIST is off: the entry is one streak that bounces and splashes (not "strands spraying in") from 478 (15.93
s, right); the small bar forms at 493 (16.43), earlier than 16.9; the pop starts at 511 (17.03) and is full at 522
(17.4); the bar is right (1155-1727 / 749-886 in 1080p = 385-576 / 250-295; read 385-576.5 / 251-295); the exit is
565-576 (18.83-19.2). The word is bigger than listed: ~44 sim px tall with outline (~130 in 1080p, LIST 100).
Lists: DRAWINGS (#c8e63c, the lime liquid and bar).
Text (TITLES, front): «SMOOTH», white marker caps with a thick black outline and a teal offset shadow, centred on the
bar and slightly overflowing it (x ~395-565, centre 480,268; letters ~42 px tall); they come in one by one small on
the small bar (S 499 .. H 509), grow with the pop, and scatter and shrink on the exit (568-572), gone at 573.
Not captured: the bluish-white electric glow ring and the white spark blobs round the small bar (492-512) -- light,
skipped; the shading inside the bar; specks under ~1 px; the letters arriving one by one and scattering on the exit
(one TITLE with t_in at the first letter)."""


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


FRAMES = [478, 480, 481, 483, 484, 486, 487, 489, 490, 491, 492, 493, 494, 495, 511, 512, 513, 514, 515, 516, 517, 518,
          519, 520, 522, 565, 566, 567, 568, 569, 570, 571, 572, 573, 574, 575, 576, 577]
TIMES = [round(f / 30.0, 4) for f in FRAMES]

DRAWINGS = [
    # 0  (478) a lime fleck appears (479 held)
    [S([(407.5, 234), (409, 237.5), (411, 241)], [0.9, 1.3, 0.9])],
    # 1  (480) it streaks down-right, thickening at the bottom
    [S([(407.5, 235), (411, 241), (414.5, 247), (419, 254), (423, 261), (427, 268), (430.5, 274), (432.5, 278.5)],
       [0.8, 1.2, 1.4, 1.8, 2.3, 2.8, 3, 2.2])],
    # 2  (481) the streak slides down; a fleck is left behind at the top (482 held)
    [S([(411, 240.5), (413, 245)], [1, 0.8]),
     S([(419, 254.5), (422, 261), (425, 268.5), (430, 276), (436, 282), (441, 287), (444, 294), (447, 301), (451, 307),
        (455, 311)], [0.8, 1.3, 1.5, 1.7, 2, 2.2, 2, 2.2, 2.6, 2])],
    # 3  (483) it hits the bottom: a low splash, and a stroke rebounds up-right
    [S([(430, 313), (440, 313), (452, 313.5), (464, 313), (474, 312.5)], [0.8, 1.3, 1.5, 1.2, 0.6]),
     S([(438, 296), (440, 301), (438, 306), (436, 310), (438, 313)], [2, 2.2, 1.8, 1.5, 1.2]),
     S([(454, 313), (458, 308), (463, 302), (470, 297), (478, 292), (485, 285), (490, 280), (495, 278)],
       [1.2, 1.8, 2, 2, 2.2, 2.6, 2.8, 2]),
     S([(448, 303), (451, 307), (454, 311)], [0.8, 1, 0.6]),
     S([(413, 245), (415, 247)], [0.8, 0.6]), S([(420, 259), (422, 262)], [0.9, 0.7]),
     S([(426, 269), (429, 274)], [0.9, 0.7]), S([(434, 283), (439, 288), (444, 293)], [1, 1.2, 0.8])],
    # 4  (484) the stroke shoots up-right in a long thin line (485 held)
    [S([(465, 304), (472, 298), (480.5, 286.5), (490.5, 278), (499, 266), (507, 252), (517, 242), (529, 230), (539, 222),
        (545, 218)], [1, 1.8, 2, 2.2, 2.2, 2.4, 2.2, 2.4, 2.3, 1.5]),
     S([(427, 313), (440, 313), (452, 313.5), (464, 313), (472, 313.5), (478, 314)], [0.6, 1, 1.2, 1.1, 1, 0.6]),
     S([(465, 313), (472, 311.5), (478, 310), (483, 309)], [0.8, 1.2, 1.1, 0.6]),
     S([(437, 291), (438, 297), (436, 303), (435, 308), (435, 312)], [1.6, 1.8, 1.4, 1.2, 0.8]),
     S([(443, 292.5), (444.5, 296)], [1, 0.7]), S([(449, 309), (453, 312)], [1, 0.7]),
     S([(421, 259), (423, 263)], [0.8, 0.6]), S([(427, 271), (429, 273)], [0.8, 0.6])],
    # 5  (486) the line breaks into dashes; its tip splashes into arches with hanging strands
    [S([(491, 233), (497, 228), (505, 224), (514, 220.5), (524, 218), (534, 216.5), (541, 217), (546, 220), (549, 227),
        (550.5, 234), (550, 239)], [1.2, 1.8, 2, 2, 1.8, 1.8, 1.8, 1.8, 1.8, 1.6, 0.8]),
     S([(503, 214), (510, 212), (517, 211), (524, 211)], [0.8, 1.2, 1.2, 0.6]),
     S([(541, 218), (550, 220), (557, 223), (563, 225)], [1.4, 1.6, 1.6, 1]),
     S([(542, 229), (542.5, 235), (542, 242)], [1.6, 1.8, 1.4]),
     S([(514, 227), (520, 224.5), (527, 222)], [0.6, 1, 0.6]),
     S([(523, 233), (527, 230)], [1, 0.8]), D(515, 245, 1, 1), S([(508, 251), (510, 249)], [0.8, 0.6]),
     S([(502, 261), (506, 257)], [1, 0.8]), S([(492, 277), (496, 274)], [1.1, 0.8]), D(484, 287, 0.8, 0.8),
     S([(470, 299), (476, 297)], [1.1, 0.8]), S([(480, 311), (488, 309)], [1, 0.7]),
     S([(431, 291), (436, 290.5)], [1, 0.8]), S([(437, 294), (436, 299), (433, 304), (433, 308)], [1.2, 1.3, 1.2, 0.8]),
     S([(435, 311), (443, 311.5), (451, 311.5)], [1, 1, 0.7]), S([(446, 295), (447, 299)], [1, 0.7]),
     D(423, 263, 0.8, 0.8), D(429, 273, 0.8, 0.8)],
    # 6  (487) the arches fold into two thick diagonal streaks (head at lower left) and a cluster of strands (488 held)
    [S([(476, 244), (480, 241), (486, 237.5), (492, 234), (500, 229.5), (508, 225), (516, 222), (522, 220)],
       [3, 3.4, 3, 2.5, 2, 1.6, 1.2, 0.7]),
     S([(502, 238), (508, 234), (515, 229), (522, 224)], [2, 2, 1.5, 0.7]),
     S([(504, 215), (512, 213.5), (520, 212), (526, 210)], [1.5, 1.5, 1.4, 0.8]),
     S([(524, 236), (528, 229), (532, 223)], [0.8, 1.2, 0.8]), D(520, 240, 0.8, 0.8),
     S([(542, 222), (543, 232), (544, 242), (543.5, 252), (542, 262)], [1, 1.6, 1.6, 1.4, 0.8]),
     S([(546, 222), (549, 230), (553, 238), (556, 246), (556.5, 252)], [0.8, 1.2, 1.4, 1.8, 1.6]),
     S([(549, 229), (555, 232), (561, 233.5), (565, 233)], [0.8, 1.2, 1.4, 1.4]),
     S([(538, 240), (539, 248), (540, 256)], [0.6, 1, 0.6]),
     S([(504, 256), (507, 253)], [0.8, 0.6]), D(502, 258, 0.7, 0.7), S([(491, 277), (494, 274)], [1.1, 0.8]),
     D(482, 282, 0.7, 0.7), S([(467, 299), (474, 296)], [1, 0.8]), S([(482, 313), (486, 311)], [1, 0.8]),
     S([(424, 291), (429, 290.5), (434, 290)], [0.9, 1.1, 0.7]), S([(426, 300), (427, 304), (428, 308)], [1, 1.1, 0.8]),
     S([(428, 309), (431, 310), (434, 311)], [0.9, 1, 0.7]), S([(444, 297), (446, 301)], [1, 0.8]),
     S([(446, 313), (449, 314)], [1, 0.8]), D(423, 264, 0.6, 0.6)],
    # 7  (489) the big streak slumps into a wedge with two prongs
    [P([(464, 265), (464, 259), (468, 253), (474, 248), (480, 242), (486, 236), (488.5, 234), (486, 240), (481, 248),
       (479, 253), (484, 256), (490, 255.5), (494, 250), (498, 243), (497, 250), (494, 257), (490, 262), (482, 264),
       (472, 266.5)]),
     S([(500, 219), (508, 216.5), (515, 214), (521, 212)], [1.4, 1.5, 1.3, 0.7]),
     S([(526, 233), (528, 230.5), (530, 228)], [0.8, 1, 0.7]), D(522, 241, 0.8, 0.8), D(508, 253, 0.7, 0.7),
     S([(550, 231), (554, 235), (558, 238), (562, 238.5), (566, 238)], [0.8, 1.2, 1.2, 1, 0.8]),
     S([(552, 245), (557, 249), (561, 255), (564, 262)], [1, 1.3, 1.4, 1.6]),
     S([(546, 253), (545, 262), (543, 270), (542, 277)], [0.8, 1.3, 1.3, 1]),
     D(495, 273, 0.8, 0.8), D(475, 296, 0.8, 0.8), D(488, 311, 0.8, 0.7),
     S([(420, 296), (424, 294), (428, 292)], [1, 1.1, 0.7]), D(424, 305, 0.8, 0.8), S([(426, 311), (430, 311)], [0.9, 0.7]),
     D(444, 301, 0.7, 0.7), S([(446, 313), (450, 313)], [0.8, 0.6])],
    # 8  (490) the wedge spreads into a low mesa with two horns
    [P([(455, 276.5), (456, 271), (461, 267), (467, 263.5), (470, 257), (473, 251), (475.5, 248.5), (476, 254), (475, 261),
       (480, 263.5), (485, 262), (489, 257), (492, 252.5), (493.5, 258), (495, 265), (499, 270), (503, 274),
       (501, 276.5), (490, 277.5), (475, 278.5), (462, 279)]),
     S([(495, 222), (503, 219.5), (511, 216), (518, 213)], [0.8, 1.2, 1.2, 0.7]),
     S([(525, 233), (528, 231), (531, 229)], [0.8, 1, 0.6]),
     S([(551, 239), (556, 240.5), (561, 242)], [0.8, 1, 0.8]), D(567, 243, 0.8, 0.8),
     S([(555, 263), (560, 265), (565, 267)], [0.9, 1.1, 0.8]), S([(565, 269), (568, 277), (571, 285)], [1, 1.3, 1.1]),
     S([(547, 265), (545, 273), (543.5, 282), (542, 291)], [0.8, 1.1, 1.1, 0.7]), S([(539, 270), (540, 275)], [0.8, 0.6]),
     S([(415, 301), (417, 299)], [0.9, 0.7]), S([(419, 307), (423, 309)], [0.9, 0.7]), D(445, 309, 0.7, 0.7),
     D(491, 311, 0.7, 0.7), D(519, 260, 0.6, 0.6), D(477, 293, 0.6, 0.6)],
    # 9  (491) the mesa's horns sharpen; the last strands drift at the right
    [P([(455, 276), (455.5, 270), (458, 265.5), (465, 262), (470, 258), (473, 252), (475.5, 248), (475, 255), (474.5, 261),
       (478, 264), (484, 263), (488, 258), (491.5, 252.5), (492, 259), (494, 265), (498, 269), (502.5, 273),
       (502, 276.5), (492, 277.5), (478, 278), (465, 278)]),
     S([(497, 223), (502, 221), (507, 219)], [0.7, 0.9, 0.6]), S([(540, 263), (541.5, 268), (543, 273)], [0.8, 1, 0.7]),
     S([(556, 259), (561, 265), (566, 274), (570, 283)], [0.8, 1.1, 1.1, 0.8]),
     S([(552, 240), (556, 242.5), (560, 245)], [0.7, 0.8, 0.6]), D(541, 285, 0.7, 0.7), D(519.5, 260, 0.7, 0.9),
     S([(416, 305), (419, 308)], [0.9, 0.7])],
    # 10  (492) it flattens, the horns sink; a bluish-white spark glow ring flares round it (light, not drawn)
    [P([(452.5, 274), (453.5, 269), (457, 266.5), (462, 263), (465.5, 258.5), (469, 262), (474, 265), (482, 265),
       (487, 263), (490.5, 260.5), (494, 263), (499, 265), (502.5, 268), (503, 273), (501.5, 277), (490, 278),
       (478, 278.5), (465, 278.5), (455, 277.5)]),
     S([(555, 247), (558, 248.5), (561, 250)], [0.7, 0.8, 0.6]), S([(547, 267), (548, 277), (548.5, 286)], [0.7, 0.8, 0.6]),
     S([(574, 290), (576, 295), (578, 300)], [0.9, 1.1, 0.8]), D(511, 227, 0.7, 0.7)],
    # 11  (493) a small lime bar inside the glow
    [RR(452.5, 265.5, 506, 278.5, 4), D(563, 277, 0.7, 0.7), D(575, 306, 0.8, 0.8)],
    # 12  (494) it tips a little, lower at the right
    [RQ([(453, 263), (504, 265.5), (503.5, 279), (454, 277.5)], 4), D(581, 310, 0.9, 0.9)],
    # 13  (495) the small bar, held to 510 while the letters come in one by one (S at 499 .. H at 509)
    [RR(452.5, 266, 505, 278.5, 4.5)],
    # 14  (511) the bar starts to pop
    [RR(448.5, 265.5, 507.5, 279.5, 4.5)],
    # 15  (512)
    [RR(445, 264.5, 511, 280, 5)],
    # 16  (513)
    [RR(442.5, 263, 514.5, 281, 5.5)],
    # 17  (514)
    [RR(435.5, 262, 522.5, 282.5, 6)],
    # 18  (515)
    [RR(419.5, 258, 539, 287.5, 7.5)],
    # 19  (516)
    [RR(403.5, 254, 557, 289.5, 9)],
    # 20  (517)
    [RR(394.5, 253, 565.5, 292, 9.5)],
    # 21  (518)
    [RR(390.5, 254, 570, 293.5, 10)],
    # 22  (519)
    [RR(388.5, 253.5, 572, 295, 10)],
    # 23  (520) (521 held)
    [RR(386.5, 252.5, 574, 294, 10.5)],
    # 24  (522) the full lime-green rough bar, held to 564
    [P([(394, 252), (420, 251.5), (450, 252), (480, 251.5), (510, 251), (540, 251.5), (566, 252), (573, 254.5),
       (576, 260), (576.5, 273), (576, 287), (573.5, 293), (566, 295), (540, 295.5), (510, 295), (480, 295.5),
       (450, 295), (420, 295), (394, 295), (388, 292.5), (385.5, 286), (385, 273), (385.5, 260), (388, 254.5)])],
    # 25  (565) exit: the bar squeezes in
    [RR(390.5, 252, 571, 295, 10.5)],
    # 26  (566)
    [RR(393.5, 252.5, 567, 293, 10)],
    # 27  (567)
    [RR(398, 253.5, 561, 292, 9.5)],
    # 28  (568) the letters start to scatter
    [RR(407, 257.5, 553, 288.5, 8.5)],
    # 29  (569)
    [RR(429.5, 260, 531, 284.5, 6)],
    # 30  (570)
    [RR(456, 265.5, 506, 279, 4)],
    # 31  (571)
    [RR(466, 269, 496, 276.5, 3)],
    # 32  (572)
    [RR(472, 270.5, 490, 275, 2)],
    # 33  (573) a dash
    [S([(476.5, 273), (481, 273), (486, 273)], [1.4, 1.5, 1.4])],
    # 34  (574)
    [S([(478.5, 273), (484, 273)], [0.9, 0.9])],
    # 35  (575) a fading speck
    [D(481, 272.8, 1.5, 0.7)],
    # 36  (576)
    [D(481, 272.8, 0.6, 0.4)],
    # 37  (577)
    [],
] # end DRAWINGS

ORDER = ["DRAWINGS"]
COLOURS = {"DRAWINGS": "#c8e63c"}
STYLE = "flat"
TITLES = [
    {"text": "SMOOTH", "cx": 480.5, "cy": 268, "size_px": 55.9, "colour": "#ffffff", "t_in": 16.63, "t_out": 19.1,
     "front": True, "stroke": (16.8, "#111111"), "shadow": ("#2fa7a0", 3.9, 5.0), "font": "Bangers", "weight": 400},
]
