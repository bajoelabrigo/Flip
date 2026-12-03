"""52589536 E04 (Redes: círculo violeta Threads, split screen RIGHT pane, bottom), drawing by drawing, read by eye off
the grid and written by hand. Sim px. --box 430,240,640,340. 24 fps, a new drawing every frame; video 9.04-12.88 s.
STATUS: done -- 40 entries: the flame entrance and the drift 217-233 on ones, the settled circle 235-245 (one drawing,
234 and the slight sway ignored), the swell as the bar gets ready 246-249 on ones, the bar wiping out 250-254 on ones
(255 held), the hold 256-296 (one circle; the bar's creeping blobs read at 256, 270 and 285), the exit 297-308 (298, 300, 302 between,
held), empty from 309 (the pane cuts to black at 310).
Read at 1.7-2.5x grid crops; checked with the red outline on the reference; accepted at about +-5 px.
What happens: violet flame licks rise at x ~495-545 from y ~342 (217-220, the middle one curling over at its top),
join under a round top into a flaming ring (221), a disc with licks hanging (222), a circle with the Threads glyph and
shrinking drips (223-225); it drifts left (226-233) and sets at (466,286) r ~29 (235); it swells a little (246-249)
while a thin white line runs ahead (247-252), then sits back at (480,287) r ~29 while the lilac-violet bar wipes out
from behind it to the right (250-254) and gets two round blobs on its top edge, a knob at its right end and a bulge
under it (hold: x ~500-602, y ~262-307). Exit: the circle swells to r ~37 and the bar stretches to x ~615 (297-301),
both shrink to the right (303-306), a dash (307), a speck (308); gone at 309.
The LIST is about right on the shapes; corrections: the circle settles at x ~1400 (sim 466) first and only moves to
~1440 (sim 480) as the bar comes out; the bar comes out at 250-254 (10.42-10.58), its blobs are at sim ~(541,262) and
(591,262) plus a knob at (611,280); the glyph is a hole; the exit swell is 297-301 (12.38-12.54), the shrink 303-308,
gone at 309 (12.875).
Lists (back to front): DRAWINGS_bar (#b46ef5, the lilac-violet bar), DRAWINGS (#a64cf2, the flames and the circle,
the Threads glyph a hole for the Flip logo), DRAWINGS_white (#ffffff, the thin white line that runs ahead of the bar).
Text (TITLES, front): «JUDITH HARVEY» white brush caps, x ~518-591, cap y ~272-283 (cap height ~10.5 at 3.5x),
centre (554,277), from 252 (10.5 s); «model» dark purple lowercase, x ~536-567, centre (551,294), x-height ~7, from 253
(10.542 s); both shrink out with the bar to 305 (gone 12.75 s).
Not captured: the white rim of the circle and the white inner edges of the flames (body), the soft lilac glow and
halo round the circle (light), the slight see-through of the bar, the white side wisps at 221, the faint white
frame corners at 251-252 (drawn only as the thin line), the slight bob of the hold (one drawing) and the last specks
of 309.
TITLE AUDIT (2026-12-03): the source promo's own English sample text («model») is not copied: the titles say «modelo»
(Spanish sample text the user edits) at the same place; sizes and letter positions refitted to the old line widths
(measured with PIL on the same font). Everything above about the text describes the reference. The name is kept."""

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


def RT(c, r, hole=False):
    """A rounded triangle (or any polygon): its corners as read, each rounded with radius r like RQ."""
    import math
    pts, n4 = [], len(c)
    for i in range(n4):
        (px, py), (cx, cy), (nx, ny) = c[i - 1], c[i], c[(i + 1) % n4]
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


FRAMES = [217, 218, 219, 220, 221, 222, 223, 224, 225, 226, 227, 228, 229, 230, 231, 232, 233, 235, 246, 247, 248, 249, 250, 251, 252, 253, 254, 256, 270, 285, 297, 299, 301, 303, 304, 305, 306, 307, 308, 309]
TIMES = [round(f / 24.0, 4) for f in FRAMES]

DRAWINGS_bar = [
    # 0  (217)
    [],
    # 1  (218)
    [],
    # 2  (219)
    [],
    # 3  (220)
    [],
    # 4  (221)
    [],
    # 5  (222)
    [],
    # 6  (223)
    [],
    # 7  (224)
    [],
    # 8  (225)
    [],
    # 9  (226)
    [],
    # 10  (227)
    [],
    # 11  (228)
    [],
    # 12  (229)
    [],
    # 13  (230)
    [],
    # 14  (231)
    [],
    # 15  (232)
    [],
    # 16  (233)
    [],
    # 17  (235)
    [],
    # 18  (246)
    [],
    # 19  (247)
    [],
    # 20  (248)
    [],
    # 21  (249)
    [],
    # 22  (250) a lilac-violet slab wipes out to the right
    [RR(490, 266, 538, 308, 2)],
    # 23  (251)
    [RR(495, 266, 563, 305, 2)],
    # 24  (252)
    [RR(500, 267, 579, 305, 3)],
    # 25  (253) the bar reaches its length, a blob rises on its top edge
    [RR(500, 265, 588, 306, 3), D(533, 264, 5, 4)],
    # 26  (254)
    [RR(500, 267, 590, 308, 3), D(538, 264, 9, 7)],
    # 27  (256) the hold: the bar with two round blobs on its top edge
    [RR(500, 262, 602, 307, 3), D(541, 262, 7, 5), D(591, 262, 6, 5), D(611, 280, 7, 6), D(575, 307, 10, 4)],
    # 28  (270) the blobs on the bar's edges creep and bubble during the hold
    [RR(500, 262, 600, 307, 3), D(531, 262, 8, 6), D(579, 258, 6, 5), D(609, 276, 8, 7), D(528, 305, 12, 3)],
    # 29  (285)
    [RR(500, 262, 600, 307, 3), D(533, 262, 7, 5), D(562, 261, 11, 6), D(577, 257, 5, 4), D(606, 277, 8, 8),
     D(522, 305, 11, 4)],
    # 30  (297) the bar stretches, its blobs swell
    [RR(500, 261, 612, 308, 3), D(555, 258, 6, 4), D(574, 257, 8, 4), D(619, 284, 8, 8)],
    # 31  (299)
    [RR(500, 262, 615, 309, 3), D(568, 258, 8, 5), D(582, 256, 7, 5), D(622, 287, 9, 10), D(580, 309, 10, 4)],
    # 32  (301)
    [RR(500, 262, 612, 305, 3), D(577, 258, 5, 4), D(614, 282, 5, 6)],
    # 33  (303)
    [RR(500, 264, 602, 308, 3), D(580, 260, 5, 4), D(615, 276, 4, 4)],
    # 34  (304)
    [RR(505, 269, 588, 307, 3), D(614, 279, 4, 3)],
    # 35  (305)
    [RR(512, 280, 555, 294, 2)],
    # 36  (306)
    [RR(522, 284, 540, 290, 2)],
    # 37  (307)
    [],
    # 38  (308)
    [],
    # 39  (309)
    [],
] # end DRAWINGS_bar

DRAWINGS = [
    # 0  (217) violet flame licks rise at the pane's lower middle
    [P([(497, 325), (500, 332), (501, 342), (493, 342), (494, 333)]),
     P([(516, 302), (520, 312), (518, 322), (521, 332), (520, 342), (511, 342), (512, 330), (514, 318), (513, 308)]),
     P([(528, 304), (531, 314), (533, 324), (532, 342), (524, 342), (525, 328), (527, 316)]),
     P([(540, 310), (543, 322), (542, 342), (534, 342), (536, 326), (538, 316)])],
    # 1  (218) taller
    [P([(497, 320), (500, 328), (501, 342), (493, 342), (494, 330)]),
     P([(514, 286), (519, 296), (517, 308), (521, 320), (520, 342), (510, 342), (511, 326), (513, 312), (512, 298)]),
     P([(529, 290), (533, 300), (531, 312), (534, 324), (533, 342), (525, 342), (526, 326), (527, 308)]),
     P([(539, 288), (543, 300), (541, 314), (544, 328), (543, 342), (535, 342), (537, 324), (536, 304)])],
    # 2  (219)
    [P([(498, 291), (502, 302), (500, 316), (503, 328), (502, 342), (493, 342), (494, 326), (496, 308)]),
     P([(516, 274), (521, 286), (519, 300), (523, 316), (521, 342), (509, 342), (511, 322), (512, 300), (513, 284)]),
     P([(530, 278), (535, 290), (533, 304), (537, 318), (536, 342), (525, 342), (527, 320), (528, 296)]),
     P([(540, 282), (544, 296), (542, 312), (545, 326), (544, 342), (536, 342), (538, 320), (537, 298)])],
    # 3  (220) the middle lick curls over at its top
    [P([(497, 278), (502, 290), (499, 304), (503, 320), (502, 342), (493, 342), (494, 322), (493, 300), (495, 286)]),
     P([(514, 262), (520, 258), (526, 261), (529, 270), (526, 282), (530, 298), (527, 316), (529, 342), (512, 342), (514, 318), (512, 296), (516, 280), (513, 270)]),
     P([(536, 266), (541, 276), (539, 292), (544, 310), (543, 342), (531, 342), (533, 318), (532, 290), (534, 276)])],
    # 4  (221) the licks join under a round top: a flaming ring
    [P([(494, 272), (500, 262), (510, 257), (522, 256), (534, 258), (544, 264), (550, 274), (549, 290), (546, 304), (545, 320), (543, 336), (537, 336), (536, 320), (532, 334), (526, 336), (524, 320), (520, 336), (513, 336), (512, 320), (508, 336), (500, 336), (498, 320), (494, 304), (492, 288)]),
     HD(510, 288, 4, 8), HD(533, 288, 3, 7)],
    # 5  (222) a disc with licks hanging under it
    [P([(494, 280), (500, 266), (510, 259), (522, 257), (534, 260), (542, 268), (546, 280), (545, 296), (542, 310), (544, 322), (542, 336), (535, 336), (534, 322), (528, 336), (520, 336), (518, 322), (512, 336), (504, 336), (503, 322), (498, 312), (494, 298)])],
    # 6  (223) the disc rounds out with the Threads glyph, drips hanging under it
    [D(518, 284, 28, 27), S([(498, 302), (497, 316), (498, 326)], [3, 2.5, 1.2]), S([(512, 308), (512, 322)], [3, 1.2]),
     S([(530, 308), (531, 320)], [3, 1.2]), S([(542, 300), (543, 314)], [2.5, 1.2]), HD(518, 288, 9.5, 9.5)],
    # 7  (224)
    [D(516.5, 283.5, 26.5, 26.5), S([(500, 304), (501, 318), (502, 326)], [3, 2, 1]), S([(518, 308), (519, 322)], [3, 1.2]),
     S([(534, 304), (535, 318)], [2.5, 1.2]), HD(516, 288, 9.5, 9.5)],
    # 8  (225) a round circle, the drips shrinking
    [D(518, 284, 28, 29), S([(505, 310), (506, 318)], [3, 2]), S([(530, 310), (531, 318)], [3, 2]), HD(518, 283, 10, 10)],
    # 9  (226) the circle starts to drift left
    [D(515, 283, 27, 29), HD(516, 283, 10, 10)],
    # 10  (227) the circle drifts left and a little down
    [D(514, 288, 27, 29), HD(512.5, 286, 10, 10)],
    # 11  (228)
    [D(512, 286, 28.5, 29), HD(509, 287, 10, 10)],
    # 12  (229)
    [D(509, 286, 29, 30), HD(505, 285, 10, 10)],
    # 13  (230)
    [D(497, 286, 29, 30), HD(498, 284, 10, 10)],
    # 14  (231)
    [D(486, 286, 29, 29), HD(481, 285, 10, 10)],
    # 15  (232)
    [D(477, 285, 29, 30), HD(479, 285, 10, 10)],
    # 16  (233)
    [D(472.5, 286, 27.5, 29), HD(472, 285, 10, 10)],
    # 17  (235) it settles at the left of the pane (234 held); held to 243 (the slight sway ignored)
    [D(466, 286, 28.5, 29.5), HD(465, 284.5, 10, 10)],
    # 18  (246) the circle swells as the bar gets ready (235 hold lasts to 245)
    [D(468, 286, 29, 30), HD(464, 284, 10, 10)],
    # 19  (247)
    [D(467, 286, 29, 30), HD(466, 284, 10.5, 10.5)],
    # 20  (248)
    [D(469, 286, 30, 31), HD(470, 283, 10.5, 10.5)],
    # 21  (249)
    [D(471, 287, 31, 32), HD(471, 284, 11, 11)],
    # 22  (250) the circle settles back at its place as the bar wipes out from behind it
    [D(474, 285.5, 27, 27.5), HD(474, 285.5, 10, 10)],
    # 23  (251)
    [D(478, 287, 29, 28), HD(478, 285, 10, 10)],
    # 24  (252)
    [D(478, 288, 29, 29), HD(478, 287, 10, 10)],
    # 25  (253)
    [D(479.5, 286.5, 28.5, 28.5), HD(478.5, 285.5, 10, 10)],
    # 26  (254) (255 held)
    [D(480, 286, 29, 28.5), HD(479, 285.5, 10, 10)],
    # 27  (256) the hold, to the exit (the slight bob ignored)
    [D(480, 287, 29, 28), HD(479, 286, 10, 10)],
    # 28-29  (270, 285) the same circle (new drawings for the bar's moving blobs)
    [D(480, 287, 29, 28), HD(479, 286, 10, 10)],
    [D(480, 287, 29, 28), HD(479, 286, 10, 10)],
    # 30  (297) exit: the circle swells (296 still the hold)
    [D(474, 283.5, 34, 37), HD(472, 282, 13, 14)],
    # 31  (299) biggest (298 between)
    [D(474, 285, 37, 37.5), HD(470, 283, 13, 14)],
    # 32  (301) (300 held)
    [D(472, 285, 35, 34), HD(472, 285, 13, 13)],
    # 33  (303) shrinking (302 between)
    [D(481, 288.5, 29, 32), HD(477, 284, 11, 12)],
    # 34  (304)
    [D(489, 287.5, 24, 24.5), HD(489, 285, 9, 11)],
    # 35  (305) a small circle and a short bar
    [D(510, 287.5, 10, 10), HD(510, 287, 4, 4)],
    # 36  (306)
    [D(520, 287, 5, 4.5)],
    # 37  (307) a violet dash
    [D(527, 287, 5, 2)],
    # 38  (308) a speck; gone at 309, the pane cuts to black at 310
    [D(526, 286, 2, 1)],
    # 39  (309)
    [],
] # end DRAWINGS

DRAWINGS_white = [
    # 0  (217)
    [],
    # 1  (218)
    [],
    # 2  (219)
    [],
    # 3  (220)
    [],
    # 4  (221)
    [],
    # 5  (222)
    [],
    # 6  (223)
    [],
    # 7  (224)
    [],
    # 8  (225)
    [],
    # 9  (226)
    [],
    # 10  (227)
    [],
    # 11  (228)
    [],
    # 12  (229)
    [],
    # 13  (230)
    [],
    # 14  (231)
    [],
    # 15  (232)
    [],
    # 16  (233)
    [],
    # 17  (235)
    [],
    # 18  (246)
    [],
    # 19  (247) a white streak flicks out at the right
    [S([(510, 266), (519, 265)], [0.8, 0.8])],
    # 20  (248)
    [S([(515, 266), (530, 265)], [1, 1])],
    # 21  (249)
    [S([(522, 265), (546, 265)], [1, 1])],
    # 22  (250) a thin white line runs ahead along the bar's top
    [S([(538, 265), (585, 265)], [1, 1])],
    # 23  (251) the white line frames the bar's future right end
    [S([(563, 266), (597, 266), (597, 308), (586, 308)], [1, 1, 1, 1])],
    # 24  (252)
    [S([(547, 308), (597, 308), (597, 287)], [1, 1, 1])],
    # 25  (253) the white line shrinks to a dash under the bar
    [S([(526, 307), (563, 307)], [0.9, 0.9])],
    # 26  (254)
    [S([(517, 308), (538, 308)], [0.9, 0.9])],
    # 27  (256)
    [],
    # 28  (270)
    [],
    # 29  (285)
    [],
    # 30  (297)
    [],
    # 31  (299)
    [],
    # 32  (301)
    [],
    # 33  (303)
    [],
    # 34  (304)
    [],
    # 35  (305)
    [],
    # 36  (306)
    [],
    # 37  (307)
    [],
    # 38  (308)
    [],
    # 39  (309)
    [],
] # end DRAWINGS_white


# --- The bright white edges (DRAWINGS_edge, white, in front, with the lilac halo as its glow) ---------------------
# The circle's white ring sits just inside its edge all round (the violet past it is the halo), so it is a ring on our
# own circle (the disc right before the glyph hole), drawing by drawing. The flame licks have white cores, read one
# by one; the drips under the disc keep a white line down their middle.
def _ring(d, k=0.95, hw=1.3):
    out = []
    for j, it in enumerate(d):
        if it[0] == "d" and j + 1 < len(d) and d[j + 1][0] == "hd" and it[3] > 8:
            cx, cy, rx, ry = it[1], it[2], it[3] * k, it[4] * k
            pts = [(round(cx + rx * math.cos(a * 0.2618), 1), round(cy + ry * math.sin(a * 0.2618), 1))
                   for a in range(25)]
            out.append(S(pts, [hw] * len(pts)))
    return out


_LICKS = [
    # 0  (217)
    [S([(515, 306), (513, 320), (515, 338)], [0.5, 1.2, 1]), S([(529, 308), (528, 322), (529, 338)], [0.5, 1.2, 1]),
     S([(540, 314), (539, 326), (540, 338)], [0.5, 1.1, 1]), S([(497, 328), (496, 338)], [0.5, 1])],
    # 1  (218)
    [S([(515, 290), (513, 305), (516, 318), (513, 332)], [0.5, 1.4, 1.4, 1]),
     S([(531, 292), (529, 308), (531, 322), (529, 334)], [0.5, 1.4, 1.4, 1]),
     S([(540, 295), (538, 310), (541, 325)], [0.5, 1.2, 1]), S([(499, 315), (497, 326), (498, 334)], [0.5, 1.2, 1])],
    # 2  (219)
    [S([(498, 294), (496, 310), (498, 324), (497, 336)], [0.5, 1.4, 1.4, 1]),
     S([(515, 277), (512, 295), (515, 312), (512, 328), (514, 338)], [0.5, 1.4, 1.6, 1.4, 1]),
     S([(531, 281), (529, 298), (532, 314), (529, 330)], [0.5, 1.4, 1.6, 1]),
     S([(541, 285), (539, 300), (542, 316), (540, 332)], [0.5, 1.4, 1.4, 1])],
    # 3  (220) the middle lick curls over
    [S([(500, 280), (497, 295), (500, 310), (497, 325), (499, 334)], [0.5, 1.4, 1.6, 1.4, 1]),
     S([(515, 268), (518, 262), (524, 262)], [1, 1.2, 0.6]),
     S([(515, 272), (511, 290), (514, 305), (511, 320), (513, 334)], [0.5, 1.6, 1.6, 1.4, 1]),
     S([(542, 275), (537, 292), (540, 308), (535, 325), (538, 336)], [0.5, 1.6, 1.6, 1.4, 1])],
    # 4  (221) the ring: the white inner arch and four strands down the licks
    [S([(497, 295), (498, 280), (505, 268), (518, 262), (532, 265), (542, 275), (545, 290)], [0.6, 1.4, 1.6, 1.6, 1.6, 1.4, 0.6]),
     S([(501, 298), (500, 316), (502, 334)], [0.6, 1.4, 1]), S([(517, 300), (516, 318), (518, 334)], [0.6, 1.4, 1]),
     S([(532, 298), (531, 316), (533, 334)], [0.6, 1.4, 1]), S([(542, 300), (543, 316), (541, 332)], [0.6, 1.2, 0.8])],
    # 5  (222) the disc's rim arch and the hanging licks
    [S([(496, 296), (497, 280), (505, 266), (520, 260), (534, 263), (543, 274), (545, 292)], [0.6, 1.4, 1.6, 1.6, 1.6, 1.4, 0.6]),
     S([(500, 300), (499, 318), (501, 334)], [0.6, 1.4, 1]), S([(520, 304), (520, 320), (521, 334)], [0.6, 1.4, 1]),
     S([(540, 302), (542, 318), (541, 332)], [0.6, 1.2, 0.8])],
    # 6  (223) the drips' white lines (the ring comes from the disc)
    [S([(498, 304), (497, 316), (498, 326)], [1, 1, 0.6]), S([(512, 310), (512, 322)], [1, 0.6]),
     S([(530, 310), (531, 320)], [1, 0.6]), S([(542, 302), (543, 314)], [1, 0.6])],
    # 7  (224)
    [S([(500, 306), (501, 318), (502, 326)], [1, 0.8, 0.5]), S([(518, 310), (519, 322)], [1, 0.5]), S([(534, 306), (535, 318)], [1, 0.5])],
]
DRAWINGS_edge = [(_LICKS[i] if i < len(_LICKS) else []) + _ring(d) for i, d in enumerate(DRAWINGS)]
GLOW_edge = ("#c890ff", 9, 0.6)   # the lilac halo round the circle and the licks

ORDER = ["DRAWINGS_bar", "DRAWINGS", "DRAWINGS_white", "DRAWINGS_edge"]   # back to front
COLOURS = {"DRAWINGS_bar": "#b46ef5", "DRAWINGS": "#a64cf2", "DRAWINGS_white": "#ffffff", "DRAWINGS_edge": "#ffffff"}
assert len(DRAWINGS_edge) == len(DRAWINGS) == len(DRAWINGS_bar) == len(DRAWINGS_white) == len(TIMES)
STYLE = "flat"
TITLES = [
    {"text": "JUDITH ÁLVAREZ", "cx": 555.5, "cy": 277, "size_px": 9, "colour": "#ffffff", "t_in": 10.5,
     "t_out": 12.75, "front": True},
    {"text": "modelo", "cx": 551, "cy": 294, "size_px": 8.3, "colour": "#6a3aa0", "t_in": 10.542,
     "t_out": 12.75, "front": True},
]

# The «Tu logo» slot over the Threads glyph hole in the circle during the hold (ref_pack.logo): centre and side in sim px, times in s.
LOGOS = [{"cx": 479.5, "cy": 286.5, "size": 18, "t_in": 10.4583, "t_out": 12.375}]
