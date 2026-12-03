"""52059047 E08 (Redes: círculo morado con logo, «YOUR LOGO», lower right over the purple smoke), drawing by drawing,
read by eye off the grid and written by hand. Sim px. --box 420,200,540,330. 25 fps, video 14.80-18.64 s.
STATUS: done -- 25 entries: the entry 370-378 on ones (374 held from 373), 380-391 every 2-4 frames, the words
coming in 393-400, the hold 402-449 (one drawing, read at 420), the exit 450-464 (450-454 read at 452, 455-457 at
456, 458-460 at 460, then 461-464 on ones), empty from 466. Read at 2-3x grid crops (461, 463 and 464 off the 1x
overview tiles only); checked with the red outline on the reference; accepted at about +-6 px.
Read off its own frames, not from E06 (same design in orange).
What happens: a small lilac drop (370) stands up into a bean with a white tooth (371), bends into a crescent (372)
and an arch (373), closes into a ring (375) and fills into a disc (376-378) inside white swirls (an arc over the top,
crescents down the right, an arc under it); the white «your logo» mark (a drop/flame shape: a HOLE of its rough
outline, the Flip logo goes there) shows in it from 378; the disc overshoots into a big circle (382-387, r about 52)
with white streaks breaking into specks on its rim, then shrinks and rises to rest (391-393, centre 480,251, 42 x 44,
a darker rim at its lower right counted as body). The words come in with white streaks and drops under them
(391-400). Exit: white smears in from the left under the words (450-454) and the words melt into two white bars
(455) that break into two rows of drops (458-464); the circle swells a little (455-460), shrinks (461) into a small
ball with the mark in its top (462), a bead (463) and a speck (464).
Lists, back to front: DRAWINGS_purple (#c98af2, the lilac circle), DRAWINGS (#ffffff, the white liquid).
Text (TITLES, front): «YOUR» and «LOGO», white with a purple drop shadow, centred under the circle (x 437-527, caps
y about 301-313, cap height about 11 px). They write on letter by letter with a little wave (YOUR about 391-394, LOGO
about 395-399; t_in mid-way) and melt into the white bars in the exit.
Not captured: the soft gloss sweeps over the circle (about 393-396 and 446); the darker lilac shading and inner
white swirls of the entry (drawn flat, the swirls as a few strokes); 374, 379, 381, 383, 385-386, 388-390 are held from
the drawing before; the letters' wave and their melting are not drawn (they just end); the drop rows under the words
(458-470) are simplified and the last specks (465-470) are not drawn; the mark's position in the swollen circle
(455-460) is approximate (about +-5 px); the smoke background is never drawn.
Gloss (2026-12-01): DRAWINGS_gloss, a see-through pale list in front of the bar (OPACITY_gloss), bands of the bar
shape read off the grid frame by frame (hold frames put in by _gloss): two pale pink sweeps over the circle (392-396,
442-445). Their soft edges are drawn hard.
TITLE AUDIT (2026-12-03): the source promo's own English sample text («YOUR LOGO») is not copied: the titles say «TU
LOGO» (Spanish sample text the user edits) at the same place; sizes and letter positions refitted to the old line
widths (measured with PIL on the same font). Everything above about the text describes the reference. Size 15 kept;
the two words re-spaced round the old line centre."""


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


FRAMES = [370, 371, 372, 373, 375, 376, 377, 378, 380, 382, 384, 387, 391, 393, 397, 400, 402, 450, 455, 458, 461, 462, 463, 464, 466]
TIMES = [round(f / 25.0, 4) for f in FRAMES]

DRAWINGS_purple = [
    # 0  (370) a small slanted lilac drop
    [P([(444, 281), (447, 278), (451, 283), (456, 291), (457, 296), (452, 296), (447, 290)])],
    # 1  (371) it stands up into a bean
    [P([(442, 265), (446, 260), (451, 262), (452, 272), (453, 282), (457, 292), (456, 297), (450, 297), (444, 288),
        (441, 276)])],
    # 2  (372) it bends over to the right into a crescent
    [P([(452, 294), (447, 282), (448, 270), (453, 262), (463, 255), (475, 257), (481, 254), (479, 248), (472, 243),
        (463, 243), (453, 247), (444, 255), (438, 265), (438, 278), (443, 290)])],
    # 3  (373) an arch, its right arm coming down; held for 374
    [P([(445, 288), (441, 278), (440, 265), (447, 252), (463, 243), (483, 242), (497, 250), (503, 265), (503, 273),
        (498, 278), (492, 273), (490, 260), (477, 252), (460, 257), (447, 270), (446, 283)])],
    # 4  (375) the arch closes into a ring, a drop off its left
    [P([(450, 265), (448, 285), (457, 295), (477, 300), (497, 297), (508, 282), (510, 259), (500, 244), (483, 240),
        (463, 244), (453, 252)]), HD(481, 268, 15, 14), D(442, 276, 3.5, 4)],
    # 5  (376) the ring fills out into a disc with a dark hole off centre
    [P([(448, 275), (452, 260), (465, 252), (485, 250), (503, 255), (512, 270), (510, 288), (500, 298), (480, 303),
        (462, 300), (450, 290)]),
     HP([(473, 262), (482, 257), (492, 262), (493, 272), (486, 280), (476, 280), (472, 271)]), D(438, 273, 4, 4)],
    # 6  (377)
    [P([(446, 282), (450, 265), (460, 256), (478, 253), (498, 256), (510, 265), (513, 280), (508, 295), (495, 303),
        (478, 306), (460, 302), (450, 295)]),
     HP([(476, 276), (483, 268), (493, 270), (497, 280), (490, 287), (480, 286)]), D(436, 271, 4, 4)],
    # 7  (378) a lilac disc; the white logo mark shows in it (hole)
    [P([(443, 270), (447, 255), (460, 243), (478, 237), (497, 240), (507, 252), (508, 270), (500, 283), (485, 290),
        (465, 290), (450, 283)]),
     HP([(462, 262), (466, 252), (472, 246), (480, 244), (488, 248), (490, 258), (487, 268), (480, 275), (470, 275),
         (463, 270)]), D(433, 269, 3.5, 4)],
    # 8  (380) the disc swells; the mark grows
    [P([(437, 262), (445, 245), (460, 233), (480, 229), (500, 234), (512, 250), (514, 268), (508, 288), (495, 300),
        (478, 306), (458, 303), (443, 290), (436, 277)]),
     HP([(466, 262), (470, 245), (478, 232), (484, 233), (490, 245), (496, 258), (492, 268), (482, 270), (472, 270)])],
    # 9  (382) the full circle, big, overshooting
    [D(482, 268, 52, 52),
     HP([(468, 262), (470, 248), (477, 238), (490, 231), (505, 228), (512, 236), (513, 250), (509, 262), (500, 270),
         (487, 274), (474, 270)])],
    # 10  (384)
    [D(478.5, 268, 51, 51),
     HP([(461, 262), (463, 248), (470, 238), (480, 231), (492, 227), (499, 232), (502, 248), (500, 263), (493, 271),
         (480, 274), (468, 271)])],
    # 11  (387) the clean circle, still big
    [D(480.5, 267, 53, 54),
     HP([(461, 262), (463, 248), (470, 238), (482, 230), (496, 228), (504, 234), (506, 248), (503, 262), (495, 270),
         (482, 273), (468, 270)])],
    # 12  (391) it shrinks and rises towards its rest
    [D(480, 256.5, 47, 45.5),
     HP([(461, 265), (463, 251), (470, 241), (482, 233), (496, 231), (504, 237), (506, 251), (503, 265), (495, 273),
         (482, 276), (468, 273)])],
    # 13  (393) the circle at rest (read at 420): hold to 449
    [D(480, 251, 42, 44),
     HP([(461, 262), (463, 248), (470, 238), (480, 231), (492, 228), (499, 233), (502, 248), (500, 262), (493, 270),
         (480, 273), (468, 270)])],
    # 14  (397)
    [D(480, 251, 42, 44),
     HP([(461, 262), (463, 248), (470, 238), (480, 231), (492, 228), (499, 233), (502, 248), (500, 262), (493, 270),
         (480, 273), (468, 270)])],
    # 15  (400)
    [D(480, 251, 42, 44),
     HP([(461, 262), (463, 248), (470, 238), (480, 231), (492, 228), (499, 233), (502, 248), (500, 262), (493, 270),
         (480, 273), (468, 270)])],
    # 16  (402) hold to 449
    [D(480, 251, 42, 44),
     HP([(461, 262), (463, 248), (470, 238), (480, 231), (492, 228), (499, 233), (502, 248), (500, 262), (493, 270),
         (480, 273), (468, 270)])],
    # 17  (450) the circle still at rest; white smears in from the left under the words (read at 452)
    [D(480, 251, 42, 44),
     HP([(461, 262), (463, 248), (470, 238), (480, 231), (492, 228), (499, 233), (502, 248), (500, 262), (493, 270),
         (480, 273), (468, 270)])],
    # 18  (455) the circle swells (read at 456); held to 457
    [D(481, 248, 50, 47),
     HP([(461, 272), (463, 256), (472, 244), (485, 236), (498, 234), (504, 242), (505, 258), (502, 272), (493, 280),
         (480, 283), (467, 280)])],
    # 19  (458) (read at 460) held to 460
    [D(483, 251, 49, 47.5),
     HP([(461, 268), (464, 250), (473, 238), (487, 229), (500, 227), (506, 236), (507, 252), (503, 266), (494, 276),
         (480, 281), (467, 278)])],
    # 20  (461) it shrinks
    [D(480.5, 253.5, 37.5, 38.5),
     HP([(465, 266), (467, 252), (474, 242), (486, 235), (497, 233), (502, 241), (503, 254), (500, 266), (492, 274),
         (480, 278), (469, 275)])],
    # 21  (462) a small ball, the mark filling its top (hole)
    [D(481, 267, 19, 23),
     HP([(463, 262), (470, 250), (481, 245), (492, 248), (499, 258), (495, 265), (485, 268), (472, 268)])],
    # 22  (463) a bead
    [D(480.5, 272, 7.5, 7.5)],
    # 23  (464) a speck
    [D(480, 276, 2.5, 2.5)],
    # 24  (466) gone (the last specks of the word row not drawn)
    [],
] # end DRAWINGS_purple

DRAWINGS = [
    # 0  (370)
    [],
    # 1  (371) a white tooth on it
    [S([(441, 272), (446, 278), (452, 280), (458, 280)], [2, 3, 2, 0.8])],
    # 2  (372)
    [S([(445, 258), (441, 267), (441, 276), (447, 283)], [1.5, 3.5, 3.5, 1.5]),
     S([(470, 250), (478, 253), (481, 254)], [1, 1.5, 0.8])],
    # 3  (373) a white sheet over the left of the arch, streaks at the right
    [P([(437, 272), (437, 260), (443, 250), (453, 244), (458, 243), (455, 248), (465, 250), (468, 256), (458, 260),
        (450, 262), (445, 270), (441, 278)]),
     S([(470, 253), (480, 256)], [1.5, 1]), S([(490, 262), (497, 266), (501, 268)], [1, 2, 1])],
    # 4  (375) a white swoosh over the top and a crescent down the right
    [P([(443, 262), (453, 242), (467, 230), (480, 227), (497, 235), (513, 245), (517, 252), (507, 252), (493, 247),
        (473, 244), (460, 250), (450, 262), (445, 269)]),
     S([(500, 255), (507, 270), (505, 290), (495, 302), (480, 307), (467, 308)], [1.5, 3, 3, 3, 2.5, 1])],
    # 5  (376) white swirls round it: an arc over the top, crescents at the right, an arc under it
    [P([(442, 253), (448, 243), (462, 234), (478, 229), (493, 228), (505, 230), (510, 234), (503, 237), (493, 236),
        (483, 240), (475, 246), (468, 255), (472, 262), (466, 268), (460, 262), (452, 258), (445, 258)]),
     S([(492, 245), (503, 255), (508, 268), (506, 285), (500, 295), (490, 302)], [2, 4, 5, 5, 4, 2]),
     S([(509, 243), (515, 252), (518, 262), (516, 272)], [1.5, 3, 3, 1.5]),
     S([(455, 292), (465, 298), (478, 300), (492, 297), (502, 290)], [1, 2.5, 3, 2.5, 1]), D(480, 305, 4, 2, -20)],
    # 6  (377) the white swirl covers the top and right
    [P([(445, 265), (450, 252), (462, 243), (478, 237), (492, 236), (503, 240), (512, 250), (517, 262), (518, 275),
        (513, 292), (505, 300), (498, 300), (502, 290), (505, 278), (502, 265), (495, 256), (483, 252), (470, 254),
        (462, 262), (458, 272), (462, 285), (470, 292), (462, 295), (452, 287), (447, 276)]),
     S([(462, 232), (478, 228), (493, 227), (503, 233)], [1, 2.5, 2.5, 1]),
     S([(513, 240), (518, 252), (520, 265), (517, 275)], [1, 2.5, 2.5, 1]),
     S([(455, 300), (468, 306), (485, 308), (500, 303)], [1, 2.5, 3, 1])],
    # 7  (378) a white crescent under it, arcs over and round it
    [P([(438, 268), (442, 262), (448, 272), (457, 282), (470, 287), (485, 288), (497, 283), (503, 276), (505, 288),
        (497, 298), (482, 303), (465, 302), (450, 297), (441, 285)]),
     S([(453, 240), (465, 233), (480, 230), (495, 232), (505, 237)], [1, 3, 4, 3, 1]),
     S([(500, 232), (512, 242), (518, 258), (516, 275), (508, 288)], [1, 3, 3.5, 3, 1]),
     S([(510, 228), (520, 238), (525, 250)], [1, 2, 1]),
     S([(441, 290), (455, 303), (475, 308), (495, 304), (507, 295)], [1, 2, 2.5, 2, 1])],
    # 8  (380) white wraps the lower left, a crescent down the right
    [P([(424, 280), (430, 265), (438, 250), (445, 242), (452, 240), (448, 250), (443, 262), (445, 278), (455, 290),
        (470, 296), (487, 296), (500, 290), (505, 283), (508, 293), (498, 305), (480, 312), (458, 310), (440, 303),
        (428, 295)]),
     S([(498, 233), (510, 245), (517, 262), (517, 280), (510, 297), (498, 310)], [1.5, 4, 4, 4, 3, 1]),
     S([(450, 312), (470, 318), (495, 316)], [1, 2, 1])],
    # 9  (382) white streaks round the left, bottom and right rim
    [S([(428, 300), (425, 285), (426, 268), (432, 252), (442, 240)], [2, 4, 4, 3, 1.5]),
     S([(440, 296), (455, 305), (475, 310), (497, 308), (512, 300), (522, 290)], [1, 3, 4, 3.5, 3, 1]),
     S([(523, 262), (527, 280), (522, 298)], [1, 3, 1]), D(505, 224, 5, 3, 30),
     S([(425, 305), (435, 312), (445, 318)], [1, 2, 1])],
    # 10  (384) the streaks thin into arcs on the rim
    [S([(428, 248), (435, 238), (445, 231)], [1, 3, 1.5]), S([(432, 262), (437, 250), (445, 240)], [1, 2, 1]),
     S([(520, 275), (522, 290), (515, 300)], [1, 3, 1]), S([(437, 305), (445, 313), (458, 318)], [1, 3, 2]),
     S([(495, 312), (505, 308), (512, 300)], [1, 2.5, 1]), D(510, 232, 2, 3, 30), D(491, 224, 2, 1.5)],
    # 11  (387) specks round it
    [D(445, 235, 3, 1.5), D(440, 240, 1.5, 1.5), S([(425, 295), (435, 302), (443, 305)], [1, 2, 1]),
     D(487, 317, 4, 1.2), D(462, 315, 2, 1.2)],
    # 12  (391) a white streak and splash under it as the words begin
    [S([(420, 314), (435, 313), (452, 312)], [1, 2.5, 1])],
    # 13  (393) streaks under the first word
    [S([(441, 312), (460, 311), (481, 311)], [1.5, 2.5, 1.5]), S([(420, 313), (429, 313)], [2, 1.5])],
    # 14  (397) streaks under the words as the second one comes in
    [S([(500, 311), (520, 311), (536, 311)], [1.5, 2.5, 1.5]), S([(457, 310), (470, 310)], [1.5, 1]),
     S([(480, 313), (497, 313)], [1.5, 1]), D(436, 312, 3, 1.5)],
    # 15  (400) the last drops at the right
    [D(533, 310, 3, 2), D(538, 311, 2, 1.5), S([(502, 315), (515, 315)], [1.2, 1]), S([(525, 317), (533, 317)], [1.2, 1])],
    # 16  (402)
    [],
    # 17  (450)
    [S([(421, 307), (432, 306), (440, 308)], [2, 3, 2]), S([(422, 316), (430, 316)], [2, 1.5])],
    # 18  (455) the words melt into white bars
    [S([(422, 306), (450, 305), (480, 305), (510, 305), (535, 306)], [2, 3, 3, 3, 2]),
     S([(430, 315), (460, 315), (490, 316), (520, 316)], [2, 2.5, 2.5, 2])],
    # 19  (458) the bars break into two rows of drops
    [D(450, 305, 3, 2), D(460, 305, 2.5, 2), D(485, 305, 4, 2), D(510, 305, 4, 2), D(532, 305, 3, 2),
     D(440, 317, 2, 1.5), D(470, 317, 3, 2), D(485, 317, 2, 1.5), D(495, 317, 2.5, 2), D(520, 317, 3, 2),
     D(532, 317, 3, 2)],
    # 20  (461)
    [D(455, 305, 2, 2), D(467, 305, 2.5, 2), D(490, 305, 3, 2), D(512, 305, 3, 2), D(430, 317, 1.5, 1.5),
     D(457, 317, 2, 1.5), D(472, 317, 2.5, 2), D(492, 317, 2, 2), D(515, 317, 2.5, 2), D(535, 317, 2.5, 2)],
    # 21  (462)
    [D(455, 305, 1.5, 1.5), D(467, 305, 2, 2), D(490, 305, 2.5, 2), D(512, 305, 2.5, 2), D(457, 317, 1.5, 1.5),
     D(472, 317, 2, 2), D(492, 317, 2, 2), D(515, 317, 2, 2), D(535, 317, 2, 1.5)],
    # 22  (463)
    [D(467, 305, 1.5, 1.5), D(490, 305, 2, 1.5), D(512, 305, 2, 1.5), D(472, 317, 1.5, 1.5), D(492, 317, 1.5, 1.5),
     D(515, 317, 1.5, 1.5)],
    # 23  (464)
    [D(490, 305, 1.5, 1.2), D(512, 305, 1.5, 1.2), D(492, 317, 1.2, 1.2), D(515, 317, 1.2, 1.2)],
    # 24  (466)
    [],
] # end DRAWINGS

ORDER = ["DRAWINGS_purple", "DRAWINGS_gloss", "DRAWINGS"]   # back to front
COLOURS = {"DRAWINGS_purple": "#c98af2", "DRAWINGS": "#ffffff", "DRAWINGS_gloss": "#f8d0fc"}
OPACITY_gloss = 0.7   # the pale pink light is see-through
STYLE = "flat"
TITLES = [
    {"text": "TU", "cx": 457.1, "cy": 307, "size_px": 15, "colour": "#ffffff", "t_in": 15.7, "t_out": 18.12,
     "front": True},
    {"text": "LOGO", "cx": 495.5, "cy": 307, "size_px": 15, "colour": "#ffffff", "t_in": 15.88, "t_out": 18.2,
     "front": True},
]

# The «Tu logo» slot over the «your logo» mark hole in the purple circle during the hold (ref_pack.logo): centre and side in sim px, times in s.
LOGOS = [{"cx": 482, "cy": 251, "size": 37, "t_in": 15.72, "t_out": 18.2}]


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

_C = DRAWINGS_purple
H = _at(_C, 402)   # the hold circle (with the mark's hole)
DRAWINGS_gloss = _gloss({
    # a sweep of pale light from the top left over the circle as the words come in (392-396)
    392: GD(_at(_C, 392), None, 690), 393: GB(_at(_C, 393), None, 490), 394: GB(_at(_C, 394), None, 515),
    395: GB(_at(_C, 395), None, None), 396: GB(_at(_C, 396), 490, None), 397: [],
    # the sweep at the end of the hold (442-445)
    442: GB(H, None, 475), 443: GB(H, None, 505), 444: GD(H, None, 770), 445: GB(H, 490, None), 446: [],
})

# soft edges: each gloss band fades out at both sides, as the reference's light does
GRADIENT_gloss = ([(0.0, "#f8d0fc", 0.0), (0.5, "#f8d0fc", 1.0), (1.0, "#f8d0fc", 0.0)], 0.0)
