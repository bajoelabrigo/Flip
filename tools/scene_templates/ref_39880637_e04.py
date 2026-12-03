"""39880637 E04 (Tercio inferior: rizo amarillo y rojo, right pane of the three-way split), drawing by drawing, read by
eye off the grid and written by hand. Sim px. --box 430,225,640,335. 30 fps, video 12.77-17.73 s.
STATUS: done -- 35 drawings plus the empty end: entry 383-426 on twos (odd frames, each held two; 423 held to 426),
the hold 427-514 (one drawing), the exit 515-525 on twos then 525-531 on ones, empty from 532. Read at 2-3.5x crops,
side-by-side checks of every entry drawing and of 470, 517, 527; accepted at about +-6 px.
What happens: a small yellow blob with a thin curl at the bottom right of the pane (383) stretches into a crescent
(385), rears up into a C (387-389) and a slanted tongue with threads dripping down (391-397), balls up into a head at
the top right (399-401) and slaps left into a wedge (403) that lies down as the top bar with splashes up its right end
(405-413). Meanwhile red ticks rise at the pane's bottom left (391-393), fan into four strokes (395-397), merge into a
thick swoosh arching right (399-401), land as a fat blob with a slit (403) and square into the bottom bar (405-409).
White: a crescent and a dab (403), two rings over the yellow (405-409), a big hook down into the red (411-413) that
balls into a comma (415), thins to a smile (419) and a dash (423). Hold: yellow 498-587 x 259-281 over red 508-596 x
286-310. Exit: both swell a little (515-521), the red squeezes to the centre (525-528), then the yellow (527-531).
Lists, back to front: DRAWINGS_red (#ec385c), DRAWINGS_mid (#f04f70) and DRAWINGS_pink (#f27192) -- the red bar's
left-to-right gradient as three flat x bands, made by _bands() from the red bars of entry 12 (407) on, cut at 45% and
75% of each bar's width --, DRAWINGS_yellow (#fde276), DRAWINGS (#ffffff, the white rings and hooks).
RR() is a rounded bar from its corners (x0, y0, x1, y1) and radius as read.
Text (TITLES, front): USE FOR (dark brown #8a5a2c on the yellow bar, x 524-561, caps y 266-274) and STORIES (white on
the red bar, x 533-570, caps y 294-301), cap height 7.5-8 px, read at 3.5x on 470. The letters write on one by one
(USE FOR about 403-421, STORIES about 409-427): t_in about halfway. They go with the squeeze (t_out 17.6 / 17.5).
Gloss (2026-12-01): the bars' soft light in the hold, read frame by frame, as see-through lists in front:
DRAWINGS_glossr (#ffb0c8, pale pink on the red bar: opens from the middle 445-448, covers it to 460, pulls to the middle
461-466, covers it again and leaves to the right 469-475) and DRAWINGS_glossy (#fff6c8, cream on the yellow bar: three
small flickers at its left 426, 430-431, 434, then a wash over it 437-443 that leaves to the right). Their soft,
blotchy edges are drawn as straight hard edges.
Not captured: the yellow strands are simplified to one or two threads; the pale streaks of towel seen between the red
strokes at 399-401 are left as red; the dark text glyphs appearing in the yellow at 403-409 are not holes; the red
dotted trail is a few drops; specks under ~1 px dropped.
TITLE AUDIT (2026-12-03): the source promo's own English sample text («USE FOR / STORIES») is not copied: the titles
say «PARA TUS / HISTORIAS» (Spanish sample text the user edits) at the same place; sizes and letter positions refitted
to the old line widths (measured with PIL on the same font). Everything above about the text describes the reference."""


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


FRAMES = [383, 385, 387, 389, 391, 393, 395, 397, 399, 401, 403, 405, 407, 409, 411, 413, 415, 417, 419, 421, 423, 427, 515, 517, 519, 521, 523, 525, 526, 527, 528, 529, 530, 531, 532]
TIMES = [round(f / 30.0, 4) for f in FRAMES]

DRAWINGS_red = [
    # 0  (383)
    [],
    # 1  (385)
    [],
    # 2  (387)
    [],
    # 3  (389)
    [],
    # 4  (391-392) red ticks rise at the bottom left of the pane
    [S([(442, 326), (446, 314), (449, 307)], [0.8, 1.2, 0.6]), S([(447, 326), (451, 316)], [0.8, 0.8])],
    # 5  (393-394) three red strokes rising to the right
    [S([(440, 328), (448, 312), (456, 298), (463, 288)], [1, 1.8, 1.5, 0.6]),
     S([(447, 328), (455, 312), (462, 300), (467, 294)], [1, 1.5, 1.2, 0.6]),
     S([(436, 328), (442, 315), (448, 305)], [0.8, 1.2, 0.6])],
    # 6  (395-396) four red strokes curve up to the right
    [S([(440, 330), (447, 312), (458, 293), (472, 278), (490, 265), (497, 262)], [1, 2, 2.5, 2.5, 1.8, 0.8]),
     S([(447, 330), (455, 315), (465, 300), (478, 288), (492, 280)], [1, 1.8, 2, 1.5, 0.6]),
     S([(436, 328), (442, 312), (450, 298), (460, 285)], [0.8, 1.5, 1.2, 0.6]),
     S([(452, 330), (460, 318), (468, 308)], [0.8, 1.2, 0.6])],
    # 7  (397-398) the red strokes fatten into a fan sweeping right
    [S([(436, 328), (443, 310), (452, 295), (465, 280), (482, 268), (500, 260), (510, 258)], [1, 2, 3, 3.5, 3, 2.5, 2]),
     S([(444, 328), (452, 312), (463, 297), (478, 285), (495, 276), (510, 272)], [1, 2, 3, 3, 2.5, 2]),
     S([(450, 330), (460, 316), (472, 304), (486, 294), (500, 288)], [1, 2, 2.5, 2, 1]),
     S([(434, 322), (440, 306), (447, 293), (455, 282)], [0.8, 1.5, 1.5, 0.6])],
    # 8  (399-400) the red fan merges into one thick swoosh arching over to the right
    [P([(452, 306), (453, 294), (458, 283), (466, 272), (475, 262), (487, 257), (500, 256), (512, 260), (521, 267),
        (528, 278), (533, 289), (535, 296), (529, 296), (522, 287), (513, 279), (502, 274), (490, 272), (478, 274),
        (468, 280), (461, 288), (457, 298), (455, 306)]),
     S([(440, 318), (444, 306), (452, 290), (463, 276)], [0.6, 1, 1, 0.6])],
    # 9  (401-402) the swoosh slides down to the right into a long band
    [P([(464, 284), (468, 272), (476, 263), (490, 259), (503, 262), (513, 270), (523, 280), (533, 290), (546, 297),
        (558, 300), (564, 305), (558, 308), (546, 310), (534, 307), (521, 301), (509, 294), (499, 286), (489, 280),
        (479, 278), (470, 281)]),
     S([(447, 312), (452, 300), (458, 290)], [0.6, 1, 0.6]), S([(460, 262), (470, 258)], [0.6, 0.8]),
     D(441, 318, 1, 1.5)],
    # 10  (403-404) the red lands as a fat blob split by a slit, a dotted trail behind it
    [P([(510, 267), (520, 275), (530, 280), (545, 282), (560, 285), (575, 287), (585, 290), (589, 297), (587, 305),
        (580, 307), (560, 309), (545, 309), (530, 310), (520, 309), (512, 305), (509, 295), (507, 280), (506, 270)]),
     HS([(540, 294), (560, 293), (588, 293)], [0.8, 1.2, 1.5]),
     D(465, 262, 3, 1.5, -10), D(482, 268, 4, 2, 20), D(495, 275, 3, 1.5, 30), D(458, 285, 1.5, 1), D(450, 300, 1, 1.5)],
    # 11  (405-406) the red squares into the bottom bar, a tail at its left end; dots behind
    [P([(512, 278), (530, 278), (555, 279), (580, 281), (592, 283), (596, 290), (596, 303), (591, 310), (575, 312),
        (550, 312), (530, 313), (518, 315), (510, 316), (506, 308), (507, 295), (508, 285)]),
     D(480, 270, 3, 1.5, 20), D(495, 276, 3, 1.5, 30), D(505, 282, 3, 2, 40)],
    # 12  (407-408) the red bottom bar; dots behind it
    [RR(509, 281, 595, 309, 7), D(495, 265, 2, 1), D(470, 270, 1, 1)],
    # 13  (409-410) the red bar slides down under the yellow
    [RR(509, 286, 596, 312, 7)],
    # 14  (411-412) the red bar
    [RR(509, 286, 595, 309, 8)],
    # 15  (413-414) the red bar
    [RR(508, 286, 596, 310, 8)],
    # 16  (415-416)
    [RR(508, 286, 596, 310, 8)],
    # 17  (417-418)
    [RR(508, 286, 596, 310, 8)],
    # 18  (419-420)
    [RR(508, 286, 596, 310, 8)],
    # 19  (421-422)
    [RR(508, 286, 596, 310, 8)],
    # 20  (423-426)
    [RR(508, 286, 596, 310, 8)],
    # 21  (427-) the hold: a red bar under a yellow bar
    [RR(508, 286, 596, 310, 8)],
    # (515) the exit: both bars swell
    [RR(505, 286, 599, 312, 8)],
    # (517) swelling
    [RR(504, 286, 600, 314, 8)],
    # (519) full size
    [RR(502, 286, 601, 314, 8)],
    # (521) starting back
    [RR(504, 286, 600, 312, 8)],
    # (523) shrinking
    [RR(505, 286, 597, 312, 8)],
    # (525) the red bar pulls in
    [RR(511, 288, 590, 309, 7)],
    # (526) the red bar squeezes to the centre
    [RR(525, 294, 572, 305, 4)],
    # (527) the red is a sliver; the yellow pulls in
    [RR(539, 284, 556, 289, 2)],
    # (528) the yellow squeezes
    [RR(544, 287, 550, 289, 1)],
    # (529) a yellow sliver
    [],
    # (530) a yellow speck
    [],
    # (531) the last speck
    [],
    # (532) gone
    [],
] # end DRAWINGS_red

DRAWINGS_yellow = [
    # 0  (383-384) a small yellow blob at the bottom right, a thin curl up its right end
    [P([(600, 327), (606, 322), (614, 320), (620, 317), (624, 312), (627, 306), (630, 304), (629, 309), (627, 316),
        (624, 322), (620, 328), (612, 331), (604, 331)])],
    # 1  (385-386) a long thin yellow crescent along the bottom
    [P([(568, 322), (575, 318), (585, 320), (600, 324), (612, 325), (620, 322), (626, 318), (630, 316), (628, 322),
        (620, 328), (605, 331), (590, 330), (578, 328), (570, 326)])],
    # 2  (387-388) the crescent's left end rears up into a C, a claw inside
    [P([(580, 264), (572, 266), (563, 272), (556, 281), (552, 292), (552, 302), (553, 312), (557, 320), (565, 326),
        (578, 330), (595, 333), (612, 333), (616, 331), (605, 330), (590, 328), (578, 325), (570, 320), (565, 313),
        (570, 310), (575, 306), (572, 300), (566, 297), (562, 292), (565, 284), (572, 276), (578, 270)])],
    # 3  (389-390) the C fattens: a broad head up to the right, a hooked inner edge
    [P([(554, 288), (562, 278), (570, 270), (582, 263), (594, 260), (598, 261), (590, 268), (582, 276), (574, 284),
        (568, 291), (563, 298), (561, 306), (566, 312), (564, 319), (569, 325), (580, 329), (595, 331), (612, 331),
        (608, 334), (590, 335), (572, 333), (562, 326), (556, 317), (552, 306), (553, 296)]),
     HD(567, 309, 2, 3)],
    # 4  (391-392) the head stretches up to the right into a slanted tongue; strands drip down its left
    [P([(602, 247), (608, 247), (610, 252), (606, 258), (598, 265), (588, 272), (578, 278), (570, 284), (566, 290),
        (563, 296), (560, 300), (562, 308), (568, 313), (576, 317), (584, 320), (578, 322), (568, 318), (560, 312),
        (556, 304), (553, 296), (553, 288), (556, 280), (562, 272), (572, 264), (582, 259), (592, 253)]),
     HS([(559, 292), (560, 302), (563, 309)], [1, 1.2, 1]),
     S([(590, 322), (600, 322)], [0.6, 0.6]), S([(605, 323), (612, 323)], [0.6, 0.6])],
    # 5  (393-394) the tongue widens at the top right; the strands thin
    [P([(602, 242), (610, 242), (615, 248), (614, 254), (608, 258), (602, 266), (596, 272), (588, 278), (578, 283),
        (570, 286), (565, 292), (561, 300), (561, 308), (566, 314), (574, 320), (570, 323), (562, 318), (557, 310),
        (555, 300), (556, 290), (558, 280), (565, 270), (574, 262), (584, 254), (593, 247)]),
     HS([(564, 296), (564, 306)], [1, 1]), S([(588, 326), (598, 326)], [0.6, 0.6])],
    # 6  (395-396) the yellow tongue stands up at the right, a notch in its top; strands thin to threads
    [P([(596, 234), (607, 233), (614, 240), (615, 250), (611, 258), (603, 266), (593, 273), (582, 280), (573, 285),
        (567, 292), (564, 300), (563, 310), (560, 312), (559, 302), (558, 292), (556, 286), (560, 276), (567, 267),
        (574, 258), (580, 248), (588, 240)]),
     HD(588, 253, 2.5, 2), S([(557, 288), (556, 300), (558, 310)], [1, 0.8, 0.6]), D(568, 313, 1.5, 1)],
    # 7  (397-398) the yellow is a flag on the right, a slot in it; threads below
    [P([(588, 234), (605, 234), (614, 244), (616, 256), (610, 265), (600, 272), (592, 279), (582, 283), (574, 286),
        (568, 292), (563, 296), (561, 288), (562, 280), (567, 272), (572, 264), (574, 254), (576, 244), (580, 237)]),
     HS([(582, 253), (590, 250), (598, 246)], [1.2, 1.5, 1]),
     S([(560, 290), (558, 302), (559, 312)], [1, 0.8, 0.6]), D(571, 316, 1.5, 1)],
    # 8  (399-400) the yellow balls up into a head at the top right, threads drip down its left
    [P([(580, 236), (590, 232), (602, 233), (612, 239), (618, 249), (616, 258), (608, 265), (600, 270), (592, 273),
        (584, 276), (576, 279), (568, 282), (563, 287), (561, 284), (566, 277), (573, 271), (578, 265), (578, 258),
        (574, 250), (573, 243)]),
     S([(563, 288), (561, 298), (560, 306)], [1, 0.8, 0.6]), S([(586, 277), (584, 285)], [1, 0.6]), D(565, 312, 1, 1)],
    # 9  (401-402) the head widens; drips below it
    [P([(575, 237), (587, 232), (602, 232), (615, 237), (622, 245), (625, 255), (620, 262), (612, 267), (602, 272),
        (595, 275), (582, 277), (572, 279), (566, 284), (563, 288), (562, 282), (567, 272), (571, 262), (570, 250),
        (571, 242)]),
     S([(564, 290), (563, 300), (565, 306)], [1, 0.8, 0.6]), S([(580, 279), (578, 290)], [1.2, 0.6]),
     D(590, 280, 1.2, 1.5), D(568, 312, 1, 1)],
    # 10  (403-404) the yellow stretches left over the red into a wedge
    [P([(516, 269), (525, 264), (540, 261), (552, 257), (560, 250), (565, 240), (572, 232), (590, 232), (602, 234),
        (615, 237), (622, 241), (625, 247), (620, 252), (610, 255), (600, 259), (590, 262), (580, 267), (572, 272),
        (562, 274), (550, 274), (537, 275), (527, 274), (520, 272)]),
     D(585, 270, 2, 3), D(593, 268, 1.5, 2.5)],
    # 11  (405-406) the yellow lies along the top as a bar with splashes up at the right
    [P([(510, 265), (517, 257), (527, 252), (545, 250), (565, 249), (580, 245), (590, 240), (600, 236), (607, 232),
        (610, 238), (606, 250), (600, 260), (595, 268), (590, 274), (580, 277), (555, 280), (530, 280), (512, 277),
        (508, 271)])],
    # 12  (407-408) the yellow top bar, splashes standing up at its right end
    [P([(503, 262), (515, 259), (533, 256), (551, 254), (565, 251), (573, 245), (580, 238), (588, 233), (592, 236),
        (590, 244), (597, 240), (600, 246), (596, 255), (591, 263), (582, 268), (578, 276), (560, 279), (542, 278),
        (524, 279), (510, 279), (503, 274)])],
    # 13  (409-410) the yellow bar thickens; spikes up at its right
    [P([(494, 265), (510, 263), (528, 263), (546, 261), (560, 260), (569, 255), (575, 248), (580, 241), (584, 237),
        (586, 241), (584, 248), (589, 253), (592, 262), (593, 275), (590, 287), (583, 292), (565, 292), (546, 293),
        (528, 293), (510, 292), (499, 286), (493, 275)]),
     S([(586, 252), (589, 244), (591, 238)], [1.5, 1.2, 0.6])],
    # 14  (411-412) the yellow bar, splashes up at its right end
    [RR(501, 260, 585, 281, 7), S([(574, 262), (578, 252), (582, 244)], [2.5, 1.8, 0.8]),
     S([(566, 262), (568, 255)], [1.5, 0.8])],
    # 15  (413-414) the yellow bar, a short spike at its right end
    [RR(500, 260, 586, 281, 7), S([(575, 262), (578, 254)], [1.8, 0.8])],
    # 16  (415-416)
    [RR(500, 260, 586, 280, 7)],
    # 17  (417-418)
    [RR(500, 260, 586, 280, 7)],
    # 18  (419-420)
    [RR(500, 260, 586, 280, 7)],
    # 19  (421-422)
    [RR(500, 260, 586, 280, 7)],
    # 20  (423-426)
    [RR(500, 260, 586, 280, 7)],
    # 21  (427-) the hold
    [RR(498, 259, 587, 281, 7)],
    # (515) the exit: both bars swell
    [RR(495, 258, 588, 281, 7)],
    # (517) swelling
    [RR(494, 257, 590, 282, 8)],
    # (519) full size
    [RR(492, 257, 591, 282, 8)],
    # (521) starting back
    [RR(492, 256, 591, 281, 8)],
    # (523) shrinking
    [RR(494, 256, 590, 281, 8)],
    # (525) the red bar pulls in
    [RR(495, 256, 589, 281, 8)],
    # (526) the red bar squeezes to the centre
    [RR(496, 257, 587, 281, 8)],
    # (527) the red is a sliver; the yellow pulls in
    [RR(502, 260, 582, 281, 7)],
    # (528) the yellow squeezes
    [RR(520, 270, 569, 283, 5)],
    # (529) a yellow sliver
    [RR(537, 279, 555, 283, 2)],
    # (530) a yellow speck
    [RR(542, 282, 550, 284, 1)],
    # (531) the last speck
    [D(546, 285, 1.5, 0.6)],
    # (532) gone
    [],
] # end DRAWINGS_yellow

DRAWINGS = [
    # 0  (383)
    [],
    # 1  (385)
    [],
    # 2  (387)
    [],
    # 3  (389)
    [],
    # 4  (391)
    [],
    # 5  (393)
    [],
    # 6  (395)
    [],
    # 7  (397)
    [],
    # 8  (399)
    [],
    # 9  (401)
    [],
    # 10  (403-404) a thin white crescent at the red's top left, a white dab
    [S([(508, 262), (504, 268), (507, 276)], [1, 1.5, 1]), D(541, 274, 4, 2.5)],
    # 11  (405-406) two white rings over the yellow bar, a white dab in the red
    [S([(530, 282), (522, 276), (522, 268), (530, 263), (540, 264), (546, 270)], [1.5, 1.8, 1.8, 1.5, 1.5, 1.2]),
     S([(546, 270), (552, 266), (558, 270), (556, 278), (548, 280), (543, 276)], [1.2, 1.5, 1.5, 1.5, 1.2, 1]),
     D(533, 307, 4, 1.5)],
    # 12  (407-408) white arcs between the bars, a white crescent in the red
    [S([(510, 262), (520, 259), (530, 262), (536, 268)], [1.2, 1.5, 1.5, 1]),
     S([(524, 282), (530, 276), (540, 275), (546, 281), (545, 288), (538, 292)], [1.5, 1.8, 1.8, 1.5, 1.2, 1]),
     S([(546, 280), (552, 284), (554, 290), (548, 292)], [1, 1.5, 1.5, 1]),
     S([(527, 306), (535, 305), (541, 302)], [1, 1.5, 1])],
    # 13  (409-410) a white loop on the yellow, a white hook in the red
    [S([(530, 288), (522, 282), (522, 274), (530, 268), (542, 267), (552, 272), (553, 281), (546, 287)],
       [1.2, 1.5, 1.5, 1.5, 1.5, 1.5, 1.2, 1]),
     S([(540, 309), (550, 309), (556, 304), (554, 300)], [1, 1.8, 1.8, 1])],
    # 14  (411-412) a big white hook from the yellow down into the red, a small arc and a dot
    [S([(544, 272), (552, 267), (560, 270), (564, 279), (562, 290), (556, 298), (548, 304)],
       [1.2, 1.8, 2.2, 2.5, 2.2, 1.8, 1]),
     S([(523, 272), (527, 266), (533, 266)], [1, 1.2, 1]), D(536, 300, 1.5, 1.5)],
    # 15  (413-414) the white hook thins; a dot
    [S([(546, 276), (554, 270), (562, 273), (565, 282), (562, 292), (555, 300), (547, 305)],
       [1.2, 1.8, 2.2, 2.4, 2, 1.6, 1]), D(537, 300, 1.5, 1.5)],
    # 16  (415-416) the white hook balls into a fat comma in the red; a slash in the yellow, a dot
    [P([(558, 279), (552, 284), (546, 291), (544, 298), (547, 304), (553, 307), (559, 304), (560, 298), (556, 294),
        (552, 292), (553, 286)]),
     S([(554, 272), (560, 268), (566, 265)], [0.8, 1.2, 0.8]), D(576, 292, 1, 1.2)],
    # 17  (417-418) the comma thins into a curved hook; the slash and a dot
    [S([(560, 282), (552, 288), (548, 296), (549, 304), (556, 308), (562, 306)], [0.8, 1.5, 2, 2, 1.5, 0.8]),
     S([(560, 270), (567, 264)], [1, 0.8]), D(570, 296, 1, 1.2)],
    # 18  (419-420) the hook is a white smile at the red bar's bottom; specks
    [S([(544, 300), (550, 305), (557, 306), (564, 303)], [1, 2, 2, 1]), D(542, 296, 1, 1)],
    # 19  (421-422) a small white crescent and a dot
    [S([(557, 305), (563, 305), (568, 302)], [0.8, 1.2, 0.8]), D(554, 304, 1, 1)],
    # 20  (423-426) a white dash fading out
    [S([(561, 306), (568, 305)], [0.6, 0.6])],
    # 21  (427-)
    [],
    # 22  (515)
    [],
    # 23  (517)
    [],
    # 24  (519)
    [],
    # 25  (521)
    [],
    # 26  (523)
    [],
    # 27  (525)
    [],
    # 28  (526)
    [],
    # 29  (527)
    [],
    # 30  (528)
    [],
    # 31  (529)
    [],
    # 32  (530)
    [],
    # 33  (531)
    [],
    # 34  (532)
    [],
] # end DRAWINGS

def _bands(lst, a, b, first=12):
    """The red bar's soft gradient as flat bands: the same bars (from entry `first` on) cut to the x band from a to b
    (fractions of each bar's own width)."""
    out = []
    for i, d in enumerate(lst):
        e = []
        if i >= first:
            for it in d:
                if it[0] == "p":
                    xs = [x for x, _ in it[1]]
                    x0, x1 = min(xs), max(xs)
                    e.append(it)
                    if a > 0:
                        e.append(RR(x0 - 20, 200, x0 + a * (x1 - x0), 360, 1, hole=True))
                    if b < 1:
                        e.append(RR(x0 + b * (x1 - x0), 200, x1 + 20, 360, 1, hole=True))
        out.append(e)
    return out


DRAWINGS_mid = _bands(DRAWINGS_red, 0.45, 0.75)
DRAWINGS_pink = _bands(DRAWINGS_red, 0.75, 1.0)

ORDER = ["DRAWINGS_red", "DRAWINGS_mid", "DRAWINGS_pink", "DRAWINGS_yellow", "DRAWINGS", "DRAWINGS_glossr",
         "DRAWINGS_glossy"]   # back to front
COLOURS = {"DRAWINGS_red": "#ec385c", "DRAWINGS_mid": "#f04f70", "DRAWINGS_pink": "#f27192",
           "DRAWINGS_yellow": "#fde276", "DRAWINGS": "#ffffff", "DRAWINGS_glossr": "#ffb0c8", "DRAWINGS_glossy": "#fff6c8"}
OPACITY_glossr = 0.7   # the pale pink light on the red bar is see-through
OPACITY_glossy = 0.6   # the cream light on the yellow bar is see-through
STYLE = "flat"
TITLES = [{"text": "PARA TUS", "cx": 542.5, "cy": 270, "size_px": 9.3, "colour": "#8a5a2c", "t_in": 13.73,
           "t_out": 17.6, "front": True},
          {"text": "HISTORIAS", "cx": 551.5, "cy": 297.5, "size_px": 8.2, "colour": "#ffffff", "t_in": 13.93,
           "t_out": 17.5, "front": True}]


# ------------------------------------------------------------------------------------------------------- the gloss
# The light on the bars during the hold, read by eye off the grid: soft pale sweeps that cross a bar and any shine
# that sits on it. Each gloss list is written as {frame: [shapes]}; a frame that is not in FRAMES is put in (the
# hold: every other list repeats the drawing showing then, the bars do not change), so a sweep moves drawing by
# drawing. A gloss drawing stays until the next one given for that list ([] ends it). Their soft edges are drawn hard.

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
    """A band of light across a bar: the part of `body` (a rounded bar (x0, y0, x1, y1, r), or a list of shapes)
    between x = xa and xb (each a number or None, or (x at y = -10, x at y = 370) for a slanted edge), and between
    y = ya and yb if given."""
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


def _gloss(lists):
    """lists: {gloss list name: {frame: shapes}}. Puts in the frames not yet in FRAMES and sets each gloss list."""
    g = globals()
    names = [n for n in g if (n == "DRAWINGS" or n.startswith("DRAWINGS_")) and n not in lists]
    keys = sorted({f for d in lists.values() for f in d})
    for f in keys:
        if f not in FRAMES:
            i = max(k for k, v in enumerate(FRAMES) if v < f)
            FRAMES.insert(i + 1, f)
            for n in names:
                g[n].insert(i + 1, g[n][i])
    for n, d in lists.items():
        cur, out = [], []
        for f in FRAMES:
            cur = d.get(f, cur) if f >= keys[0] else []
            out.append(cur)
        g[n] = out
    TIMES[:] = [round(f / 30.0, 4) for f in FRAMES]


R = (508, 286, 596, 310, 8)   # the red bar in the hold
Yb = (500, 260, 586, 280, 7)  # the yellow bar in the hold
_gloss({
    "DRAWINGS_glossr": {
        445: GB(R, 525, 570), 446: GB(R, 520, 585), 447: GB(R, 515, 590), 448: GB(R, None, None),
        461: GB(R, 520, 590), 467: GB(R, None, None),
        469: GB(R, 545, None), 470: GB(R, 558, None), 472: GB(R, 556, None), 473: GB(R, 570, None),
        474: GB(R, 585, None), 475: [],
    },
    "DRAWINGS_glossy": {
        426: GB(Yb, None, 530), 427: [], 430: GB(Yb, None, 535), 432: [], 434: GB(Yb, None, 530), 435: [],
        437: GB(Yb, None, 560), 438: GB(Yb, None, None), 442: GB(Yb, 545, None), 443: GB(Yb, 565, None), 444: [],
    },
})

# soft edges: each gloss band fades out at both sides, as the reference's light does
GRADIENT_glossr = ([(0.0, "#ffb0c8", 0.0), (0.5, "#ffb0c8", 1.0), (1.0, "#ffb0c8", 0.0)], 0.0)
GRADIENT_glossy = ([(0.0, "#fff6c8", 0.0), (0.5, "#fff6c8", 1.0), (1.0, "#fff6c8", 0.0)], 0.0)
