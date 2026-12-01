"""52589536 E06 (Redes: caja violeta Twitch, black, TOP RIGHT quadrant), drawing by drawing, read by eye off the grid
and written by hand. Sim px. --box 370,20,600,160. 24 fps, a new drawing every frame; video 12.96-16.79 s.
STATUS: done -- 40 entries: the flame entrance 311-327 on ones, the small box 328 (held to 337), the box growing and
sinking 338-345 on ones, the hold 345-388 (one box, read at 345 and checked at 346, 352, 370 and 388; 356, 366 and 376 only for
the flickering spark lines), the swell
389-392 (392 held to 396), the shrink 397-402, empty from 403.
Read at 1.1-1.7x grid crops; checked with the red outline on the reference; accepted at about +-5 px.
What happens: one violet flame lick rises at x ~463 from y ~150 (311-312), grows tall with a second lick at its right
(313-314), bends over into a hook at its top (315) that spreads into a flat flaming top bar with the licks hanging
under it (316-318); the bar widens into the box's top edge with the Twitch glyph at its left (319-320), a flaming box
x ~408-553, y ~34-87 with flames hanging under its middle (321-324) whose drips thin out (325-327) into a small flat box
(328-337); it grows and sinks (338-345) to the box x ~390-571, y ~57-121 of the hold. Exit: it swells and skews a
little (389-396, biggest x ~375-587, y ~54-127), tips down to the right as it shrinks (397-400), a tilted sliver (401),
a dash (402); gone at 403.
The LIST is about right on the box; corrections: the licks rise one by one in the quadrant's middle (x ~455-500), not in
a row; the flaming box sets already at 321-324 (13.38-13.5) and is small (x ~1225-1660, y ~100-250 in 1080p) until
337, then grows and sinks to its hold place 338-345 (14.08-14.38); the hold box is x ~1170-1713, y ~171-363; the words
pop in with the box, not later: line 1 from 317 (13.21 s), line 2 from 323 (13.46 s); the exit is 389-402 (16.21-16.75),
gone at 403 (16.79). Line 2 reads «나를 따르라» (3x-5x crops: the third syllable has no round ㅇ, so it is not «아»;
«따» could also be «다» in the blur), not «나른 아르라».
Lists: DRAWINGS (#9a58f2, the violet flames and box, one flat colour; the Twitch glyph a hole of its rough outline
for the Flip logo). The box's inner vignette is not clearly visible at 4x (the box reads as one flat violet), so no
second list.
Text (TITLES, front): «넬리 로페스» white Hangul with a dark purple shadow, x ~459-546, y ~71-88, centre (502,79),
from 317 (13.208 s); «나를 따르라» dark violet Hangul, x ~458-543, y ~96-110, centre (500,103), from 323 (13.458 s);
both shrink out with the box to 400 (gone 16.708 s). Both pop in letter by letter (not captured: one t_in each).
Not captured: the thick glowing white frame of the box (body) and the white inner edges of the flames, the purple
glow outside the box, the thin white/grey spark lines that flicker round the box at the entrance and all through the
hold and the thin white frame lines at 339-347 (light), the faint lighter centre of the box, the slight bob of the
hold (one drawing)."""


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


FRAMES = [311, 312, 313, 314, 315, 316, 317, 318, 319, 320, 321, 322, 323, 324, 325, 326, 327, 328, 338, 339, 340, 341, 342, 343, 344, 345, 356, 366, 376, 389, 390, 391, 392, 397, 398, 399, 400, 401, 402, 403]
TIMES = [round(f / 24.0, 4) for f in FRAMES]

DRAWINGS = [
    # 0  (311) a small violet flame lick at the quadrant's middle
    [P([(463, 123), (467, 132), (469, 142), (468, 150), (459, 150), (460, 140), (462, 132)])],
    # 1  (312)
    [P([(467, 101), (470, 112), (468, 122), (471, 135), (470, 150), (458, 150), (459, 135), (463, 122), (462, 110)])],
    # 2  (313) it grows tall; a second lick at its right
    [P([(467, 78), (469, 90), (466, 100), (472, 112), (474, 130), (472, 151), (458, 151), (458, 135), (462, 120), (461, 105), (465, 92)]),
     P([(490, 131), (494, 138), (497, 151), (483, 151), (484, 142), (488, 138)])],
    # 3  (314)
    [P([(466, 66), (472, 72), (470, 85), (467, 95), (472, 108), (477, 125), (476, 150), (456, 150), (455, 130), (460, 115), (462, 100), (465, 85)]),
     P([(494, 118), (497, 130), (499, 150), (481, 150), (483, 138), (490, 132)])],
    # 4  (315) the tall lick bends over into a hook at its top
    [P([(443, 66), (460, 63), (472, 63), (474, 70), (470, 78), (463, 82), (461, 95), (466, 108), (472, 125), (474, 149), (452, 149), (450, 130), (452, 110), (456, 95), (458, 80), (455, 72), (445, 71)]),
     P([(493, 103), (497, 118), (500, 135), (499, 149), (480, 149), (482, 135), (487, 125), (490, 112)])],
    # 5  (316) the hook spreads into a flat top, the licks join under it
    [P([(438, 64), (455, 61), (470, 62), (482, 63), (480, 70), (470, 74), (466, 85), (470, 100), (476, 112), (480, 125), (486, 115), (492, 110), (496, 125), (498, 149), (482, 149), (479, 138), (476, 149), (452, 149), (448, 130), (450, 110), (455, 95), (458, 80), (452, 72), (440, 70)])],
    # 6  (317) a flat flaming top bar with the licks hanging under it
    [P([(425, 60), (450, 59), (475, 58), (488, 60), (487, 70), (478, 72), (484, 90), (493, 110), (497, 130), (496, 150), (482, 150), (478, 135), (474, 148), (462, 150), (455, 135), (452, 110), (450, 90), (452, 72), (428, 70)])],
    # 7  (318)
    [P([(421, 60), (460, 58), (500, 57), (508, 60), (505, 70), (495, 72), (490, 85), (495, 110), (496, 130), (494, 150), (480, 150), (476, 135), (470, 148), (460, 150), (454, 130), (450, 105), (448, 85), (445, 72), (432, 72), (430, 84), (423, 82)])],
    # 8  (319) the top widens into a box edge with the Twitch glyph at its left
    [P([(420, 52), (470, 50), (510, 49), (533, 52), (532, 58), (510, 61), (498, 62), (500, 90), (502, 120), (500, 150), (490, 152), (485, 140), (480, 150), (468, 152), (455, 140), (448, 120), (443, 100), (422, 96), (420, 75)]),
     RQ([(425, 62), (440, 62), (440, 88), (425, 88)], 2, hole=True)],
    # 9  (320)
    [P([(411, 48), (460, 46), (510, 46), (548, 47), (548, 58), (530, 62), (512, 66), (506, 85), (503, 110), (500, 135), (496, 152), (486, 152), (480, 140), (474, 152), (462, 152), (455, 130), (448, 110), (445, 94), (413, 92), (411, 70)]),
     RQ([(416, 52), (440, 52), (440, 85), (416, 85)], 2, hole=True)],
    # 10  (321) a flaming box with flames hanging under its middle
    [P([(410, 36), (480, 35), (553, 36), (554, 60), (553, 80), (545, 82), (540, 70), (520, 72), (512, 80), (510, 110), (508, 140), (503, 153), (492, 152), (486, 135), (480, 152), (468, 153), (458, 140), (448, 120), (442, 100), (440, 90), (412, 88), (410, 60)]),
     RQ([(416, 44), (442, 44), (442, 76), (416, 76)], 2, hole=True)],
    # 11  (322)
    [P([(408, 34), (480, 33), (551, 34), (552, 60), (551, 83), (530, 84), (515, 85), (513, 110), (510, 140), (505, 153), (492, 150), (488, 130), (484, 152), (470, 153), (458, 150), (450, 130), (444, 110), (440, 92), (410, 88), (408, 60)]),
     RQ([(413, 42), (440, 42), (440, 79), (413, 79)], 2, hole=True)],
    # 12  (323) the box sets with the Twitch glyph; flames drip from its middle
    [P([(403, 30), (480, 29), (557, 30), (558, 55), (557, 83), (530, 84), (523, 90), (515, 95), (505, 100), (495, 110), (490, 130), (488, 150), (484, 150), (482, 125), (476, 118), (470, 125), (466, 150), (462, 150), (460, 120), (455, 100), (448, 90), (443, 85), (405, 83), (403, 60)]),
     S([(452, 90), (450, 120), (454, 150)], [3, 2, 0.8]), RR(410, 37, 443, 77, 2, hole=True)],
    # 13  (324)
    [P([(405, 30), (480, 29), (551, 30), (552, 55), (551, 85), (520, 86), (505, 88), (498, 100), (496, 125), (494, 145), (490, 146), (488, 120), (482, 110), (476, 120), (472, 145), (468, 145), (466, 115), (458, 100), (456, 120), (455, 146), (450, 146), (448, 110), (445, 90), (407, 86), (405, 60)]),
     RR(408, 40, 441, 77, 2, hole=True)],
    # 14  (325) the drips thin out
    [RR(403, 30, 557, 81, 3), S([(478, 80), (476, 110), (475, 140)], [4, 2, 0.6]), S([(492, 80), (491, 105), (490, 125)], [3, 1.5, 0.5]),
     S([(462, 80), (460, 95)], [2, 0.5]), RR(410, 37, 442, 76, 2, hole=True)],
    # 15  (326)
    [RR(403, 30, 555, 83, 3), S([(482, 82), (481, 110), (483, 138)], [2.5, 1, 0.5]), S([(456, 82), (455, 95)], [1.5, 0.5]),
     RR(410, 37, 442, 77, 2, hole=True)],
    # 16  (327)
    [RR(403, 29, 557, 81, 3), S([(483, 80), (481, 93)], [2, 0.6]), RR(410, 37, 443, 76, 2, hole=True)],
    # 17  (328) a small flat box
    [RR(403, 29, 555, 83, 3), RR(410, 37, 443, 77, 2, hole=True)],
    # 18  (338) the box starts to grow and sink (328 held to 337)
    [RR(398, 32.5, 559, 87, 3), RR(413, 45, 442, 78, 2, hole=True)],
    # 19  (339)
    [RR(399, 38, 562, 93, 3), RR(412, 52, 445, 85, 2, hole=True)],
    # 20  (340)
    [RR(397, 43, 563, 102, 3), RR(413, 56, 447, 91, 2, hole=True)],
    # 21  (341)
    [RR(395, 49, 567.5, 110, 3), RR(406, 60, 445, 97.5, 2, hole=True)],
    # 22  (342)
    [RR(390, 52.5, 576, 115, 3), RR(405, 62.5, 442.5, 101.5, 2, hole=True)],
    # 23  (343)
    [RR(391, 54, 570, 117, 3), RR(400, 62.5, 439, 101.5, 2, hole=True)],
    # 24  (344)
    [RR(390, 55, 570, 121.5, 3), RR(405, 65, 442.5, 106.5, 2, hole=True)],
    # 25  (345) the box at its full size: the hold, to 388 (the slight bob ignored)
    [RR(390.5, 57, 570.5, 120.5, 3), RR(406, 66.5, 445, 106.5, 2, hole=True)],
    # 26-28  (356, 366, 376) the same box: new drawings for the flickering spark lines (DRAWINGS_edge)
    [RR(390.5, 57, 570.5, 120.5, 3), RR(406, 66.5, 445, 106.5, 2, hole=True)],
    [RR(390.5, 57, 570.5, 120.5, 3), RR(406, 66.5, 445, 106.5, 2, hole=True)],
    [RR(390.5, 57, 570.5, 120.5, 3), RR(406, 66.5, 445, 106.5, 2, hole=True)],
    # 29  (389) exit: the box swells and skews a little
    [RQ([(388, 59), (572, 57), (575, 119), (386, 118)], 3), RR(402, 68, 438, 110, 2, hole=True)],
    # 30  (390)
    [RQ([(383, 57), (578, 55.5), (581, 124.5), (381, 119)], 3), RR(399, 71, 433, 112, 2, hole=True)],
    # 31  (391)
    [RQ([(377, 55.5), (581, 53.5), (584, 124.5), (374.5, 122)], 3), RR(394, 67, 434, 112, 2, hole=True)],
    # 32  (392) biggest, held to 396
    [RR(375, 53.5, 587, 127, 3), RR(394, 68, 433, 113, 2, hole=True)],
    # 33  (397)
    [RR(374.5, 55.5, 584, 123.5, 3), RR(394, 68, 433, 112, 2, hole=True)],
    # 34  (398)
    [RR(381, 55.5, 581, 126, 3), RR(398, 69, 435, 113, 2, hole=True)],
    # 35  (399) it shrinks, tipping down to the right
    [RQ([(393, 59), (568, 72.5), (563, 122.5), (388, 110)], 3), RQ([(402, 65), (441, 68), (440, 106), (401, 103)], 2, hole=True)],
    # 36  (400)
    [RQ([(428, 65.5), (535, 82), (530, 115.5), (424.5, 99)], 2), RQ([(433, 72.5), (455, 75.5), (453, 97), (432, 94)], 1.5, hole=True)],
    # 37  (401) a tilted sliver
    [RQ([(463, 72), (500, 79), (497, 91), (459, 82)], 2)],
    # 38  (402) a dash
    [S([(473, 88), (488, 91)], [2.5, 1.5])],
    # 39  (403)
    [],
] # end DRAWINGS

# --- The bright white edges (DRAWINGS_edge, white, in front, with the purple halo as its glow) --------------------
# Everything here is outlined in glowing white: the box's thick frame and a thin white line round every flame lick
# and drip, so the edges are strokes along our own outlines (the box a little thicker), plus the thin white spark
# lines that zigzag round the box at the entrance and flicker through the hold, read drawing by drawing.
def _outline(d):
    out = []
    for it in d:
        if it[0] == "p":
            pts = list(it[1]) + [it[1][0]]
            xs = [x for x, _ in it[1]]
            hw = 1.8 if max(xs) - min(xs) > 120 else 1.0
            out.append(("s", pts, [hw] * len(pts)))
        elif it[0] == "s":
            out.append(("s", it[1], [max(0.5, h * 0.35) for h in it[2]]))
    return out


_SPARKS = {
    # 5  (316) a zigzag spark right of the licks
    5: [S([(487, 107), (490, 95), (500, 92), (507, 88), (511, 86), (515, 99), (519, 110), (516, 117)], [0.4, 0.6, 0.6, 0.6, 0.6, 0.6, 0.6, 0.4])],
    # 9  (320) sparks flicking off the top
    9: [S([(416, 25), (420, 33), (418, 42)], [0.4, 0.6, 0.4]), S([(468, 40), (478, 34), (489, 30), (493, 38)], [0.4, 0.6, 0.6, 0.4])],
    # 11  (322)
    11: [S([(404, 20), (410, 26), (417, 32)], [0.4, 0.6, 0.4]), S([(556, 38), (560, 55), (555, 70), (560, 90)], [0.4, 0.6, 0.6, 0.4])],
    # 13  (324) a spark across the box's top
    13: [S([(458, 28), (467, 35), (483, 39), (508, 41), (525, 51), (537, 60), (537, 66)], [0.4, 0.6, 0.6, 0.6, 0.6, 0.6, 0.4]),
         S([(552, 45), (557, 49), (562, 53)], [0.4, 0.6, 0.4])],
    # 25  (345) the hold: a spark down the left of the box, one down its middle, white lines under it
    25: [S([(434, 52), (440, 60), (445, 71), (443, 85), (444, 98), (442, 109)], [0.4, 0.6, 0.6, 0.6, 0.6, 0.4]),
         S([(492, 40), (497, 55), (503, 70), (508, 85), (512, 100), (515, 112), (517, 123)], [0.4, 0.6, 0.6, 0.6, 0.6, 0.6, 0.4]),
         S([(388, 124.6), (420, 124.6), (453, 124.6)], [0.5, 0.8, 0.5]), S([(507, 124.6), (540, 124.6), (574, 124.6)], [0.5, 0.8, 0.5]),
         S([(567, 44), (575, 50), (584, 59)], [0.4, 0.6, 0.4])],
    # 26  (356)
    26: [S([(501, 40), (510, 46), (520, 48), (526, 52)], [0.4, 0.6, 0.6, 0.4]), S([(536, 52), (540, 57)], [0.5, 0.4]),
         S([(545, 63), (555, 70), (562, 74), (570, 80)], [0.4, 0.6, 0.6, 0.4]),
         S([(428, 63), (440, 70), (436, 82), (445, 92), (440, 102)], [0.4, 0.6, 0.6, 0.6, 0.4]),
         S([(403, 102), (408, 115), (411, 130)], [0.4, 0.6, 0.4]), S([(422, 140), (430, 136), (436, 134)], [0.4, 0.6, 0.4]),
         S([(515, 109), (520, 125), (522, 140)], [0.4, 0.6, 0.4]), S([(486, 134), (490, 140)], [0.5, 0.4])],
    # 27  (366) a long spark from the top down round the left, another down the right of the words
    27: [S([(507, 40), (513, 52), (490, 55), (467, 57), (449, 71), (434, 90), (432, 107), (442, 113)],
           [0.4, 0.6, 0.6, 0.6, 0.6, 0.6, 0.6, 0.4]),
         S([(505, 102), (509, 119), (513, 132), (528, 138)], [0.4, 0.6, 0.6, 0.4]),
         S([(505, 45), (520, 40), (540, 40), (559, 41), (568, 48), (572, 57), (568, 65)], [0.4, 0.6, 0.6, 0.6, 0.6, 0.6, 0.4])],
}
DRAWINGS_edge = [_outline(d) + _SPARKS.get(i, []) for i, d in enumerate(DRAWINGS)]
GLOW_edge = ("#b070ff", 10, 0.65)   # the purple halo outside the box and round the licks

ORDER = ["DRAWINGS", "DRAWINGS_edge"]   # back to front
COLOURS = {"DRAWINGS": "#9a58f2", "DRAWINGS_edge": "#ffffff"}
assert len(DRAWINGS_edge) == len(DRAWINGS) == len(TIMES)
STYLE = "flat"
TITLES = [
    {"text": "넬리 로페스", "cx": 502, "cy": 79, "size_px": 19, "colour": "#ffffff", "t_in": 13.208,
     "t_out": 16.708, "front": True},
    {"text": "나를 따르라", "cx": 500, "cy": 103, "size_px": 16, "colour": "#4e2490", "t_in": 13.458,
     "t_out": 16.708, "front": True},
]

# The «Tu logo» slot over the Twitch glyph hole in the box during the hold (ref_pack.logo): centre and side in sim px, times in s.
LOGOS = [{"cx": 426, "cy": 87.5, "size": 34, "t_in": 14.375, "t_out": 16.2083}]
