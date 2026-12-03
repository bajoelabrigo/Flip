"""52059047 E12 (Tercio inferior: morado sobre blanco, «FULL COLOR / CONTROL», lower right over the purple smoke),
drawing by drawing, read by eye off the grid and written by hand. Sim px. --box 380,190,600,350. 25 fps, video
19.92-24.36 s. Same design as E10 (small purple bar over a wider white bar) but read off its own frames.
STATUS: done -- 49 entries: the entry 498-524 on ones (501 held), the splash-off 526-540 every 2 frames, the hold
542-593 (one drawing, read at 532-540, 560 and 575), the exit 594-598 every 2 frames and 599-608 on ones, empty from
609. Read at 2.2-3.5x grid crops; checked with the red outline on the reference; accepted at about +-5 px.
What happens: a small purple drop flies in from below at the right (498-500), rounds up (502-504) and bends into a
hook (505) that throws a thick arm out to the left: a curl (506), a long band with the hook at its right end (507);
the band's left end bends down into an S on its side (508-509) and winds up into a C while the hook pinches off as a
blob (510-511); the C's top arm breaks off as a drop and the rest becomes a J-shaped blob (512), a round blob (513-515)
that flattens (516) and spreads into an arch over white liquid pouring out of it (517); the arch curls round at the
right while the white runs down in a thick column (518), folds into a fat slab with a knob on top while the column
grows a foot (519), stretches into a long purple bar while the white spreads under it into a wide blob with a purple
swirl in it (520-522); both square off into bars (523-524, the purple swirl thinning to a streak) and pull in to their
size (526): the purple bar x 429-531, y 234-268 (radius 9) over the white bar x 415-545, y 271.5-315.5 (radius 11).
528-540: purple flicks splash up off the top of the purple bar and curl over, spikes fly off its right end, white
spikes off the white bar's left end and white flicks under it. Exit: the white bar swells (594-599, to x 397-564), then
shrinks to nothing (600-605) while the purple bar swells (599-603, to x 409-550) and then shrinks to a sliver (604-608).
The LIST is about right on places; it says E12 starts at 20.20 -- the first drop shows at 498 (19.92); and E12 is
entered by a purple curl that becomes the purple bar while the white comes out from under it (no separate white blob).
Lists, back to front: DRAWINGS_purple (#a560f2, the purple liquid and bar), DRAWINGS (#ffffff, the white liquid and
bar), DRAWINGS_pfront (#a560f2, the purple swirl lying on the white, 521-524).
Text (TITLES, front): «FULL COLOR» white with a darker purple drop shadow on the purple bar (cap height about 9 px,
centre 480,252.5); «CONTROL» purple with a dark purple drop shadow on the white bar (cap height about 18 px, centre
480,294). The letters pop in one by one at random places (521-534) and some come in big (the «C» and «O» at the left
end of the white bar, 522-526): approximated by t_in. In the exit the text swells and shrinks with its bar (a TITLE
cannot scale): it stays put and leaves with its bar.
Not captured: the soft gloss sweeps over the bars (526-532 purple, 548-560 purple, 590 and 594-598 white); the
darker shading inside the purple curl; the finest purple/white wisps of the splash-off and the thin bits still
flying at 542-545 (the hold starts at 542 with none); the purple letter blobs at the white bar's left end 522-526
(text, not liquid; one blob is drawn at 521 where it still reads as a drop); 501, 525, 527, 529, 531, 533, 535, 537,
539, 541, 595, 597 are held from the drawing before; the smoke background is never drawn.
Gloss (2026-12-01): DRAWINGS_gloss, a see-through pale list in front of the bar (OPACITY_gloss), bands of the bar
shape read off the grid frame by frame (hold frames put in by _gloss): pale pink light over the purple bar (528-532,
548-553, 587-591); the tints on the white bar are the purple letters, not drawn. Their soft edges are drawn hard.

TITLE AUDIT (2026-12-02): the source promo's own marketing text («FULL COLOR / CONTROL») is not copied: the titles say
«TU NOMBRE / PROFESIÓN» (neutral sample text the user edits) at the same place; sizes and letter positions refitted to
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


FRAMES = [498, 499, 500, 502, 503, 504, 505, 506, 507, 508, 509, 510, 511, 512, 513, 514, 515, 516, 517, 518, 519, 520, 521, 522, 523, 524, 526, 528, 530, 532, 534, 536, 538, 540, 542, 594, 596, 598, 599, 600, 601, 602, 603, 604, 605, 606, 607, 608, 609]
TIMES = [round(f / 25.0, 4) for f in FRAMES]

DRAWINGS = [
    # 0  (498)
    [],
    # 1  (499)
    [],
    # 2  (500)
    [],
    # 3  (502)
    [],
    # 4  (503)
    [],
    # 5  (504)
    [],
    # 6  (505)
    [],
    # 7  (506)
    [],
    # 8  (507)
    [],
    # 9  (508)
    [],
    # 10  (509)
    [],
    # 11  (510)
    [],
    # 12  (511)
    [],
    # 13  (512)
    [],
    # 14  (513)
    [],
    # 15  (514) a white drop
    [D(468.5, 280, 4.5, 5.5)],
    # 16  (515)
    [D(468, 270.5, 6, 6.5)],
    # 17  (516)
    [D(467, 264, 4, 5)],
    # 18  (517) the white pours out under the purple
    [P([(464, 234), (480, 236), (495, 238), (499, 250), (498, 262), (494, 270), (484, 272), (476, 268), (470, 256),
        (465, 245)]), D(464, 258.5, 2.5, 3)],
    # 19  (518)
    [P([(468.5, 230), (484.5, 233.5), (499, 249), (509.5, 276), (514, 299), (512, 313), (498, 321), (487, 319.5),
        (478, 306), (475.5, 281), (473, 249)]), D(464, 261.5, 2, 1.8)],
    # 20  (519)
    [P([(480, 280), (500, 280), (512, 281), (516, 295), (517, 326), (512, 338), (495, 341), (470, 341), (458, 336),
        (457, 328), (463, 323), (475, 320), (478, 305), (478, 285)])],
    # 21  (520)
    [P([(482, 285), (510, 285), (521, 286), (529, 312.5), (526, 333), (515, 341), (460, 341), (435, 338), (428, 330),
        (433, 322), (450, 322), (470, 318), (477, 305)])],
    # 22  (521)
    [P([(407, 277), (434.5, 272.5), (443, 280), (450, 292), (465, 302), (480, 300), (495, 288), (498, 268),
        (509.5, 268), (534.5, 282), (547, 300), (546, 313.5), (534.5, 327), (507, 338.5), (471, 347.5),
        (434.5, 347.5), (412, 336), (403, 313.5), (403, 286)])],
    # 23  (522)
    [P([(400.5, 273.5), (434.5, 270), (460, 271), (478, 274.5), (470, 280), (460, 285), (462, 291), (471, 299),
        (485, 300), (503, 291), (512, 280), (530, 269), (543.5, 272.5), (559.5, 296), (562, 309), (553, 325),
        (516, 338.5), (471, 347.5), (425.5, 346), (403, 336), (398, 309), (398, 286)])],
    # 24  (523) the white squares off, the notch closing
    [P([(399.5, 280), (405, 270), (420, 267), (460, 267), (480, 268), (497, 271), (490, 277), (470, 282), (460, 290),
        (470, 298), (500, 297), (515, 286), (520, 270), (561, 269.5), (565.5, 285.5), (563, 312.5), (552, 319.5),
        (506, 326), (461, 336), (424.5, 337.5), (404, 331), (399.5, 312.5)])],
    # 25  (524) a white slab, slanting at the bottom
    [RQ([(399.5, 268), (565, 269), (565, 321), (400, 331)], 9)],
    # 26  (526) the white bar
    [RR(411, 270, 549.5, 318.5, 11), D(492, 321, 1, 2.5)],
    # 27  (528) white flicks splash down under it
    [RR(415, 271.5, 545, 313.5, 11), S([(445, 328), (450, 322), (455, 316)], [1, 2, 1.5]),
     S([(458, 327), (461, 320)], [1, 1.5]), S([(470, 318), (469, 324), (468, 328)], [1.5, 1.5, 1]),
     S([(491, 317), (492, 324), (497, 327), (500, 323)], [1.5, 2, 1.5, 1])],
    # 28  (530)
    [RR(415.5, 271, 545, 315, 11), S([(440, 322), (447, 330), (455, 333)], [1, 2, 1]),
     S([(462, 317), (460, 326), (457, 333)], [1.5, 1.5, 0.8]), S([(489, 318), (492, 325), (499, 326), (502, 321)],
     [1.5, 2, 1.5, 1])],
    # 29  (532) white spikes at the left end, flicks below
    [RR(415, 271.5, 545, 315, 11), S([(410, 280), (417, 282)], [1, 2.5]),
     S([(437, 320), (442, 326), (450, 327), (455, 323)], [1, 2, 2, 1]), S([(458, 318), (455, 328), (452, 337)],
     [1.5, 2, 1]), S([(470, 317), (468, 325), (466, 331)], [1.5, 1.5, 1]),
     S([(494, 318), (496, 325), (502, 326), (504, 321)], [1.5, 2, 1.5, 1])],
    # 30  (534)
    [RR(415, 271.5, 545, 316, 11), S([(410, 272), (417, 278)], [1, 2]), S([(409, 288), (416, 284)], [1, 2]),
     S([(437, 318), (442, 326), (450, 327), (453, 321)], [1, 2.5, 2, 1]), S([(460, 317), (458, 328), (456, 338)],
     [1.5, 1.5, 0.8]), D(492, 320, 2, 3)],
    # 31  (536)
    [RR(415, 271.5, 545, 315, 11), S([(408, 268), (416, 275)], [1, 2]), S([(411, 298), (417, 290)], [1, 2]),
     S([(440, 322), (444, 327), (450, 326), (452, 321)], [1, 2, 1.5, 1]), D(459.5, 334, 1.5, 3)],
    # 32  (538)
    [RR(415, 271.5, 545, 315, 11), S([(401, 271), (414, 279)], [1, 2]), S([(406, 306), (414, 296)], [1, 2]),
     D(441, 321, 2.5, 2.5)],
    # 33  (540)
    [RR(415, 271.5, 545, 315, 11), S([(401, 272), (416, 277)], [1, 2]), S([(407, 303), (414, 292)], [1, 1.8]),
     D(442, 319, 2, 2)],
    # 34  (542) hold: the white bar
    [RR(415, 271.5, 545, 315.5, 11)],
    # 35  (594)
    [RR(406, 272, 556, 321.5, 12)],
    # 36  (596)
    [RR(397, 272, 564, 326, 13)],
    # 37  (598)
    [RR(397, 273.5, 563, 327, 13)],
    # 38  (599)
    [RR(400.5, 275, 560.5, 326, 13)],
    # 39  (600) the white bar shrinks
    [RR(408, 275, 553, 322, 12)],
    # 40  (601)
    [RR(426.5, 278, 535, 313, 10)],
    # 41  (602)
    [RR(459, 282.5, 501.5, 296.5, 5)],
    # 42  (603)
    [RR(471, 284, 490, 290.5, 3)],
    # 43  (604)
    [RR(477, 284.5, 485, 288, 1.5)],
    # 44  (605)
    [D(479, 286.5, 1.2, 1)],
    # 45  (606)
    [],
    # 46  (607)
    [],
    # 47  (608)
    [],
    # 48  (609)
    [],
] # end DRAWINGS

DRAWINGS_purple = [
    # 0  (498) a small purple drop flies in from below at the right
    [D(519.5, 229, 3.5, 6.5, 35)],
    # 1  (499) it grows into a slanted drop
    [D(527, 225, 11, 6, -35)],
    # 2  (500)
    [D(535, 221, 17, 7, -22)],
    # 3  (502) it rounds up, moving right
    [D(554.5, 215.5, 10.5, 8.5, -25)],
    # 4  (503)
    [D(558, 214.5, 10, 8.5, -20)],
    # 5  (504)
    [D(563, 216, 13, 10, -10)],
    # 6  (505) the drop bends into a hook
    [P([(556, 212), (562, 208), (570, 207), (578, 211), (583, 220), (585, 232), (583, 245), (577, 253), (568, 258),
        (558, 262), (550, 261), (548, 255), (550, 245), (555, 237), (560, 232), (562, 225), (557, 220), (554, 216)])],
    # 7  (506) the hook throws a thick arm out to the left: a curl
    [P([(475, 218), (481, 215), (500, 220), (519, 227), (535, 231), (548, 233), (561.5, 229), (561, 220), (562, 214),
        (567, 210), (576, 214), (583.5, 227), (583.5, 239), (576, 249), (560, 257), (533.5, 261), (510, 258),
        (489, 250.5), (476, 242), (472, 230)])],
    # 8  (507) the arm shoots out left into a long band, the hook up at its right end
    [P([(420, 231), (431, 210), (450, 207.5), (483, 214.5), (517, 225), (542, 231), (558, 229), (564.5, 221),
        (567, 214.5), (571, 212.5), (580, 216.5), (585, 229), (583, 241.5), (571, 253), (542, 258), (517, 254),
        (483, 245), (450, 246), (433, 248), (423, 241.5)])],
    # 9  (508) its left end bends down: an S on its side
    [P([(408, 247.5), (417, 231), (429, 216), (446, 211), (467, 212), (496, 222.5), (525, 235), (544, 242.5),
        (560, 239), (566, 231), (567, 221.5), (572, 216.5), (580, 219), (585, 229), (583, 241), (575, 249.5),
        (558, 255), (542, 251.5), (512.5, 241), (483, 235), (458, 233), (446, 235), (441, 247.5), (444, 268),
        (442, 279), (433, 284), (421, 281), (410, 268)])],
    # 10  (509)
    [P([(408, 236.5), (417, 226), (429, 215), (446, 210), (475, 213), (500, 221), (525, 236), (542, 242), (560, 239),
        (567, 232.5), (568, 222), (573, 216), (583, 218), (588, 228), (585, 243), (575, 252), (558, 255.5),
        (542, 252.5), (517, 245), (487.5, 236.5), (458, 233), (437.5, 236.5), (431, 247), (442, 268), (444, 274),
        (437.5, 283), (425, 284.5), (414.5, 276), (406, 257)])],
    # 11  (510) the left end winds up into a C, the hook pinches off as a blob at the right
    [P([(506.5, 228), (493, 221.5), (470, 210), (453, 207), (433, 211.5), (413, 226.5), (401.5, 246.5), (399, 263),
        (406.5, 283), (423, 297), (443, 300), (463, 293), (478, 278), (484, 261.5), (480, 251.5), (471.5, 250),
        (460, 256.5), (450, 261.5), (440, 260), (434, 251.5), (435, 241.5), (443, 233), (460, 230.5), (486.5, 234),
        (503, 233)]),
     D(568, 241, 13, 9), S([(575, 240), (583, 234), (589, 230)], [4, 3, 2])],
    # 12  (511) the C fills out, its lower arm swelling
    [P([(450, 211.5), (440, 207), (423, 213), (406.5, 230), (395, 250), (391.5, 266.5), (396.5, 286.5), (413, 298),
        (436.5, 305), (460, 300), (480, 286.5), (492.5, 266.5), (493, 253), (486.5, 241.5), (473, 238.5),
        (460, 246.5), (453, 260), (443, 267), (430, 268), (421.5, 260), (420, 243), (426.5, 226.5), (440, 218),
        (448, 216.5)]),
     D(495, 224, 3.5, 3.5), D(568, 242, 9, 10), S([(575, 240), (585, 236), (592, 234)], [4, 3, 2.5])],
    # 13  (512) the top arm breaks off as a drop; the rest is a J-shaped blob
    [P([(456.5, 230), (473, 226.5), (486.5, 230), (496.5, 246.5), (497, 263), (490, 280), (476.5, 291.5), (460, 297),
        (436.5, 295), (420, 286.5), (403, 285), (391.5, 273), (391.5, 256.5), (400, 248), (408, 249), (411.5, 258),
        (413, 270), (423, 276), (438, 273), (448, 265), (450.5, 246.5)]),
     D(430.5, 214, 7.5, 4.5, -20), D(493.5, 221, 3, 3.5), D(569.5, 236.5, 8.5, 8.5), D(590, 235, 2.5, 2)],
    # 14  (513) the J gathers into a round blob with a tail down at the left; drops round it
    [P([(455, 232), (462, 222), (475, 218), (487, 220), (495, 228), (496, 243), (492, 255), (483, 265), (472, 275),
        (463, 282), (458, 280), (460, 270), (455, 258), (450, 245)]), D(491.5, 218.5, 2, 1.5),
     D(424, 217, 4.5, 4), D(403.5, 277, 10.5, 11), D(569, 234, 6, 5.5), D(590.5, 235.5, 1.2, 1.2)],
    # 15  (514) a round blob; a white drop under it
    [D(473.5, 232.5, 20.5, 19.5), D(420.5, 218.5, 3.5, 3), D(568.5, 233.5, 5.5, 5.5), D(407, 283, 8, 9),
     D(469, 272, 5, 4)],
    # 16  (515)
    [D(474.5, 228.5, 19.5, 18.5, -10), D(417, 220, 1.8, 1.8), D(566, 233, 4, 4), D(409, 286.5, 7, 7)],
    # 17  (516) the blob flattens into a wide drop, a white drop under it
    [P([(458, 218), (468, 212), (484, 209), (498, 211), (506, 218), (506, 226), (498, 233), (487, 237), (483, 245),
        (475, 248), (467, 244), (462, 236), (456, 228)]), D(410.5, 288, 5.5, 6), D(565, 233.5, 3, 3),
     D(418, 222, 1.2, 1.2)],
    # 18  (517) it spreads into an arch over a white blob pouring out of it at the left
    [P([(461, 221), (471, 211), (503, 207), (530, 212), (553, 222), (564, 235), (567, 251), (562, 267), (548, 272),
        (539, 267), (537, 251), (539, 240), (530, 234), (512, 233), (500, 236), (499, 255), (496, 271),
        (484.5, 276), (475.5, 269), (466, 250), (461, 236)]), D(412, 289, 5, 5.5)],
    # 19  (518) the arch curls round at the right; the white runs down in a thick column, a purple rim on its left
    [P([(468, 224), (468.5, 217), (480, 210.5), (516, 211), (553, 218), (573, 231), (578.5, 249), (573, 269.5),
        (559.5, 283), (539, 288), (523, 283), (513, 267), (516, 256), (530, 251), (541, 247), (539, 238),
        (525, 233), (503, 233), (484.5, 232), (471, 228.5)]),
     S([(470, 232), (471, 260), (472, 290), (476, 310), (487, 321), (498, 322)], [3, 3.5, 3.5, 4, 3, 2]),
     D(412.5, 289, 4.5, 4.5)],
    # 20  (519) the purple folds into a fat slab, a knob on top; the white column grows a foot
    [P([(462, 263), (466, 250), (475.5, 240), (490, 236), (500, 232), (505, 226), (500, 223), (490, 221), (487, 215),
        (492, 209.5), (502, 209), (510, 213), (530, 215), (553, 217), (575.5, 228.5), (589, 244.5), (589, 262.5),
        (575.5, 276), (539, 284.5), (507, 283), (475.5, 281), (464, 274)]),
     S([(457, 325), (465, 320), (476, 317)], [3, 3, 2]), D(414, 287.5, 3.5, 3.5)],
    # 21  (520) the slab stretches out left into a bar, its right end curling up; the white foot spreads left
    [P([(423, 249), (430, 236), (471, 233), (516, 234.5), (548, 237.5), (555, 226), (566, 221), (584.5, 223),
        (593.5, 235.5), (592.5, 253.5), (580, 267), (553, 274), (516, 278.5), (480, 285.5), (453, 287), (430, 278.5),
        (423, 263)]),
     S([(428, 328), (435, 321), (455, 318), (472, 314), (478, 300)], [3.5, 4, 4, 3.5, 3]),
     D(511, 212.5, 7.5, 5.5), D(414, 283, 2.5, 2.5)],
    # 22  (521) the purple is a long bar; the white spreads under it into a wide blob with a purple swirl in it
    [P([(391, 252), (393.5, 225), (425.5, 222.5), (516, 229.5), (562, 225), (571, 221), (584.5, 222.5), (591, 234),
        (589, 250), (571, 257), (516, 263.5), (471, 270.5), (425.5, 272), (398, 268)]),
     D(517, 203, 5, 3.5), D(397, 316, 7, 9)],
    # 23  (522) the purple bar squares off
    [RQ([(384.5, 217), (556, 219.5), (556, 266), (385, 268)], 10)],
    # 24  (523) the purple bar is formed; letters pop in on both bars (text)
    [RR(399.5, 215, 556, 266, 10)],
    # 25  (524)
    [RR(402, 216, 553, 264, 10)],
    # 26  (526) both bars pull in to their size; the letters pop in (text)
    [RR(422, 229, 536, 266, 9), D(514.5, 215, 2, 2)],
    # 27  (528) purple flicks splash up off the top of the bar
    [RR(428, 232.5, 531, 267, 9), S([(466, 231), (467, 224), (466.5, 217)], [1.5, 2.5, 1]),
     S([(484, 232), (486, 222), (489, 214), (490.5, 209)], [1.5, 2.5, 2, 1]),
     S([(449.5, 232), (455, 229), (461, 229)], [1, 1.5, 1])],
    # 28  (530)
    [RR(429, 233, 531, 269.5, 9), S([(468, 232), (467, 222), (466, 213)], [1.5, 2.5, 1]),
     S([(486, 232), (489, 220), (494, 211), (497, 207)], [1.5, 2.5, 2, 1]), S([(477, 231), (477, 218)], [1, 0.8]),
     S([(443, 238), (452, 234), (461, 234)], [1, 1.5, 1])],
    # 29  (532) the flicks curl over at their tips; a splash off the right end
    [RR(429, 234, 531, 269, 9), S([(466, 234), (466, 222), (468, 210), (471, 205)], [1.5, 2.5, 2, 1]),
     S([(480, 234), (484, 222), (488, 212), (492, 208)], [1.5, 2.5, 2.5, 1.5]),
     S([(488, 212), (494, 207), (500, 209), (502, 215)], [1.5, 2, 1.5, 1]), S([(496, 234), (495, 220)], [1.5, 1]),
     S([(523, 238), (532, 237), (540, 239)], [3, 2.5, 1.5])],
    # 30  (534)
    [RR(429, 234, 531, 267, 9), S([(528, 238), (537, 236), (545, 237)], [3, 2.5, 1.5]),
     S([(470, 233), (468, 222), (468, 210), (470, 204)], [1.5, 2.5, 2, 1]),
     S([(486, 232), (489, 220), (494, 212), (500, 209)], [1.5, 2.5, 2, 1]),
     S([(494, 230), (500, 226), (503, 220), (500, 216)], [1.5, 2, 1.5, 1]), D(438, 232, 3, 1.5)],
    # 31  (536) the flicks thin into curls and fly off; spikes off the right end
    [RR(429, 234, 531, 268, 9), S([(527, 238), (538, 237), (548, 239)], [3.5, 3, 1.5]),
     S([(528, 234), (531, 227), (533, 222)], [1.5, 1.2, 0.8]), S([(537, 247), (543, 249), (548, 251)], [1, 1.2, 0.8]),
     S([(484, 222), (486, 214), (491, 209), (496, 210)], [1.5, 2, 1.5, 1]),
     S([(499, 222), (505, 226), (507, 233)], [1, 1.5, 1]), D(469, 205, 2, 1.2), S([(480, 236), (482, 226)], [1, 0.8])],
    # 32  (538)
    [RR(429, 234, 531, 268, 9), S([(527, 238), (540, 237), (556, 238)], [3.5, 2.5, 1]),
     S([(530, 236), (536, 228), (542, 222)], [1.5, 1.5, 0.8]), S([(530, 240), (542, 246), (552, 251)], [1.5, 1.2, 0.8]),
     S([(490, 222), (493, 214), (498, 212)], [1, 1.5, 1]), S([(501, 220), (506, 225), (507, 232)], [1, 1.5, 1]),
     D(469, 205, 1.5, 1)],
    # 33  (540) last purple bits
    [RR(429, 234, 531, 268, 9), S([(527, 238), (540, 237), (553, 240)], [3, 2.5, 1]),
     S([(530, 236), (538, 228), (545, 226)], [1.2, 1.2, 0.8]), S([(532, 242), (545, 248), (552, 252)], [1.2, 1.2, 0.8]),
     D(494, 215, 2, 2), S([(527, 217), (531, 210), (533, 205)], [1, 1, 0.6])],
    # 34  (542) hold (read at 532-540 and 560): the small purple bar over the white bar
    [RR(429, 234, 531, 268, 9)],
    # 35  (594) exit: the white bar swells first
    [RR(429, 234, 531, 267, 9)],
    # 36  (596)
    [RR(429, 233, 530, 266, 9)],
    # 37  (598)
    [RR(428, 232.5, 531, 266.5, 9)],
    # 38  (599) then the purple bar
    [RR(425.5, 231, 534.5, 266, 10)],
    # 39  (600) the purple bar swells
    [RR(420, 226.5, 540, 265, 11)],
    # 40  (601)
    [RR(410.5, 220.5, 548, 265, 12)],
    # 41  (602)
    [RR(409, 219, 550, 265, 12)],
    # 42  (603)
    [RR(411.5, 220, 547, 263.5, 12)],
    # 43  (604) and shrinks
    [RR(420, 224.5, 540, 263, 11)],
    # 44  (605)
    [RR(443, 238, 516.5, 261, 8)],
    # 45  (606)
    [RR(464.5, 248, 495.5, 258.5, 4)],
    # 46  (607) a sliver
    [RR(472.5, 253, 487.5, 258.5, 2)],
    # 47  (608) a last speck
    [D(479, 256, 3, 1)],
    # 48  (609)
    [],
] # end DRAWINGS_purple

DRAWINGS_pfront = [
    # 0  (498)
    [],
    # 1  (499)
    [],
    # 2  (500)
    [],
    # 3  (502)
    [],
    # 4  (503)
    [],
    # 5  (504)
    [],
    # 6  (505)
    [],
    # 7  (506)
    [],
    # 8  (507)
    [],
    # 9  (508)
    [],
    # 10  (509)
    [],
    # 11  (510)
    [],
    # 12  (511)
    [],
    # 13  (512)
    [],
    # 14  (513)
    [],
    # 15  (514)
    [],
    # 16  (515)
    [],
    # 17  (516)
    [],
    # 18  (517)
    [],
    # 19  (518)
    [],
    # 20  (519)
    [],
    # 21  (520)
    [],
    # 22  (521) the purple swirl inside the white
    [S([(420, 290), (428, 297), (440, 303), (452, 306)], [1.5, 3, 3.5, 2])],
    # 23  (522)
    [S([(422, 285), (432, 292), (445, 295), (458, 296), (470, 295)], [3, 6, 7, 5, 2])],
    # 24  (523)
    [S([(425, 283), (435, 289), (448, 292), (460, 293)], [2, 4, 4, 2])],
    # 25  (524) the swirl is a thin streak
    [S([(434, 276), (450, 279), (470, 281), (490, 280), (502, 277)], [1.5, 4, 4.5, 4, 1.5])],
    # 26  (526)
    [],
    # 27  (528)
    [],
    # 28  (530)
    [],
    # 29  (532)
    [],
    # 30  (534)
    [],
    # 31  (536)
    [],
    # 32  (538)
    [],
    # 33  (540)
    [],
    # 34  (542)
    [],
    # 35  (594)
    [],
    # 36  (596)
    [],
    # 37  (598)
    [],
    # 38  (599)
    [],
    # 39  (600)
    [],
    # 40  (601)
    [],
    # 41  (602)
    [],
    # 42  (603)
    [],
    # 43  (604)
    [],
    # 44  (605)
    [],
    # 45  (606)
    [],
    # 46  (607)
    [],
    # 47  (608)
    [],
    # 48  (609)
    [],
] # end DRAWINGS_pfront

ORDER = ["DRAWINGS_purple", "DRAWINGS_gloss", "DRAWINGS", "DRAWINGS_pfront"]   # back to front
COLOURS = {"DRAWINGS": "#ffffff", "DRAWINGS_purple": "#a560f2", "DRAWINGS_pfront": "#a560f2", "DRAWINGS_gloss": "#f2c8fb"}
OPACITY_gloss = 0.65   # the pale pink light is see-through
STYLE = "flat"
TITLES = [
    {"text": "TU NOMBRE", "cx": 480, "cy": 252.5, "size_px": 13, "colour": "#ffffff", "t_in": 20.84, "t_out": 24.24,
     "front": True},
    {"text": "PROFESIÓN", "cx": 480, "cy": 294, "size_px": 18.3, "colour": "#9a55ee", "t_in": 20.88, "t_out": 24.1,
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
H = _at(_P, 542)   # the hold purple bar
DRAWINGS_gloss = _gloss({
    # pale pink light over the purple bar: as the splash comes off (528-532), and two sweeps in the hold
    528: GB(_at(_P, 528), 445, None), 529: GB(_at(_P, 529), 470, None), 530: GB(_at(_P, 530), 470, None),
    531: GB(_at(_P, 531), 490, None), 532: GB(_at(_P, 532), 505, None), 533: [],
    548: GB(H, None, 500), 549: GB(H, None, 505), 550: GB(H, None, None), 551: GB(H, 490, None),
    552: GB(H, 505, None), 553: GB(H, 515, None), 554: [],
    587: GB(H, None, 455), 588: GB(H, None, 490), 589: GB(H, None, None), 590: GB(H, 450, None),
    591: GB(H, 495, None), 592: [],
})

# soft edges: each gloss band fades out at both sides, as the reference's light does
GRADIENT_gloss = ([(0.0, "#f2c8fb", 0.0), (0.5, "#f2c8fb", 1.0), (1.0, "#f2c8fb", 0.0)], 0.0)
