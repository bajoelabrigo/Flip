"""52076951 E10 (Tercio inferior: barra amarillo pálido, «EASY TO USE», top-right quadrant over plain black),
drawing by drawing, read by eye off the grid and written by hand. Sim px. --box 400,0,580,145. 30 fps, video
15.93-19.2 s.
STATUS: done -- 35 entries: the entry 478-492 on ones (479 and 493 held), the small bar held 494-510, the pop 511-518
on ones, the hold 519-564 (one drawing, read at 519 and 545), the exit 565-575 on ones (566 held), empty from 576.
Read at 1.4-2.5x grid crops; checked with the red outline on the reference; accepted at about +-5 px.
What happens: a short pale-yellow dash flies in low at the right (478, x ~510-526, y ~127-139), shoots up into a long
thin stroke (480), sweeps up into a tall arc with its head at the top (481-482), rolls over into a fat crescent
(483) and splashes down into a slab with a spike and two arms like a check mark, the rest of the arc breaking into
dashes (484-485); the spike sinks into a flat slab with thin strands spraying round it (486-488), it squares up into
the small pale bar (489-492, a wavy slab) and holds (494-510, x ~449-501, y ~48-76); the bar pops (511-518) to the
full pale lime-yellow rough bar x ~410-546, y ~58-117.5; holds; exit: it shrinks (565-567), tilts down to the right as
it shrinks (568-571), a slanted dash (572-573), a speck (574-575); gone at 576.
Against the LIST: the bar is right (x 1236-1635 / y 177-350 in 1080p = sim 412-545 / 59-117; read 410-546 /
58-117.5). The entry is earlier than listed: the arc is 480-483 (16.0-16.1), the splash into the slab 484-488
(16.13-16.27, not 16.6), the small bar from 489 (16.3); the bluish-white spark burst is 497-506 (16.57-16.87), over
the small bar; the pop is 511-518 (17.03-17.27); the exit starts at 565 (18.83), gone at 576 (19.2). The words are
bigger than listed.
Lists: DRAWINGS (#f4f5a6, the pale lime-yellow liquid and bar).
Text (TITLES, front, one per word): «EASY TO USE», coral-red marker caps with a white outline and a soft pink-red
shadow, overflowing the bar on both sides (x ~383-571, centre y 83; caps ~30 px tall in sim = ~90 px in 1080p,
bigger than the LIST's 80). The words show small one by one on the forming slab: EASY at 484 (16.13 s), TO at 489,
USE at 493; they grow with the pop; on the exit the letters jumble and fly apart (the E off to the right, the O up)
and are gone by 571-572 (approximated by t_out).
Sparks (second pass): DRAWINGS_spark (#ffffff, glow #a9c8ff) -- the white bolts, blobs and dots of the bluish-white
spark burst over the small bar, 497-507 drawing by drawing (the held bar gets its own entries).
Not captured: the wide blue haze of the burst (only the list's glow); the letters scattering on the exit;
the soft shading inside the bar; specks under 1 px.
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


FRAMES = [478, 480, 481, 482, 483, 484, 485, 486, 487, 488, 489, 490, 491, 492, 494, 511, 512, 513, 514, 515, 516, 517, 518, 519, 565, 567, 568, 569, 570, 571, 572, 573, 574, 575, 576]
TIMES = [round(f / 30.0, 4) for f in FRAMES]

DRAWINGS = [
    # 0  (478) a short pale-yellow dash flies in low at the right (479 held)
    [S([(510, 139), (518, 133), (525.5, 127)], [1.2, 2, 1.2])],
    # 1  (480) it shoots up into a long thin stroke
    [S([(513.3, 136.1), (527.2, 123.3), (538.3, 106.7), (546.7, 92.8), (551, 81.7), (553.3, 77.8)],
       [0.8, 1.6, 2.2, 2.6, 3, 2.5])],
    # 2  (481) it sweeps up into a tall arc, the head at the top left
    [S([(511.7, 9.4), (525.6, 17.8), (539.4, 28.9), (547.8, 40), (551.7, 53.9), (552.2, 70.6), (549.4, 84.4),
        (543.9, 101.1)], [5, 4.5, 4.2, 3.5, 3, 2.8, 2.5, 1.5])],
    # 3  (482)
    [S([(511.7, 9.4), (521, 15), (537.8, 26.1), (548.9, 40), (552.8, 56.7), (553.3, 73.3), (548.9, 90), (542.2, 101.1)],
       [5, 4.8, 4.2, 3.5, 3, 2.8, 2.5, 1.5])],
    # 4  (483) the arc rolls over into a fat crescent at the left; its right side thins and breaks
    [P([(467.5, 52.5), (470, 37.5), (480, 25), (492.5, 15), (507.5, 8), (520, 7.5), (530, 11), (540, 18), (545, 24),
        (540, 27), (530, 22), (520, 18), (510, 17), (500, 22), (490, 32.5), (480, 47.5), (474, 60), (470, 61.5)]),
     S([(543, 23), (548, 32), (551, 45), (552, 57), (551.5, 63)], [2, 1.5, 1.2, 1.2, 0.8]),
     S([(552.5, 80), (549, 90), (545, 97.5)], [1.2, 1.5, 1])],
    # 5  (484) it splashes down into a slab with a spike and two arms (a check mark); the arc breaks into dashes
    [P([(433.5, 44), (441, 47.5), (447.5, 56), (456, 60), (466, 50), (476, 35), (484.5, 22.5), (487.5, 24), (486, 35),
        (481, 50), (478.5, 60), (493.5, 57.5), (508.5, 50), (518.5, 45), (526, 41.5), (522.5, 47.5), (513.5, 57.5),
        (506, 67.5), (506, 72.5), (483.5, 72.5), (453.5, 71.5), (447.5, 67.5), (441, 57.5), (434.5, 50)]),
     S([(496, 16), (503, 12), (510, 10), (514, 10)], [2.5, 3, 2.5, 1.5]),
     S([(521, 17.5), (526, 21), (531, 25)], [1.2, 1.3, 1]), S([(538.5, 27.5), (541, 31), (543.5, 35)], [2, 2, 1.5]),
     S([(551, 50), (552.5, 57.5)], [1.3, 1]), S([(551, 77.5), (548.5, 90)], [1.2, 0.8])],
    # 6  (485)
    [P([(434, 44.5), (442.5, 48.5), (450, 58.5), (457.5, 61), (467.5, 46), (477.5, 31), (485, 21.5), (487.5, 24.5),
        (485, 38.5), (482.5, 56), (495, 53.5), (510, 47.5), (525, 41), (522.5, 47.5), (515, 58.5), (507.5, 69.5),
        (490, 72.5), (467.5, 72.5), (450, 71), (440, 61), (435, 53.5)]),
     S([(497, 13), (505, 11), (515, 11)], [2, 2.5, 1.5]), S([(522.5, 17.5), (527.5, 21)], [1.2, 1]),
     S([(536, 23.5), (540, 28), (545, 33.5)], [2, 2, 1.5]), S([(551, 51), (552, 57.5)], [1.3, 1]),
     S([(551, 76), (549, 86)], [1.2, 0.8]), D(547.5, 88.5, 0.8, 0.8)],
    # 7  (486) the spike sinks: a flat slab, thin strands spray out round it
    [P([(443.5, 47.5), (456, 51), (473.5, 49.5), (478.5, 47.5), (488.5, 51), (503.5, 53.5), (516, 51), (518.5, 56),
        (511, 66), (503.5, 72.5), (478.5, 73.5), (458.5, 73.5), (448.5, 68.5), (443.5, 58.5)]),
     S([(421, 31), (426, 33.5), (431, 36)], [0.8, 1, 0.8]), S([(423.5, 38.5), (430, 40), (436, 41)], [0.8, 1, 0.8]),
     S([(431, 23.5), (433.5, 30), (436, 36)], [0.8, 1, 0.8]), S([(421, 58.5), (426, 60), (431, 61)], [0.8, 1, 0.8]),
     S([(493.5, 21), (500, 17), (506, 13.5)], [1.5, 2, 1.5]), D(516, 13.5, 1, 1),
     S([(531, 21), (535, 23.5), (538.5, 26)], [1, 1.2, 1]), S([(526, 38.5), (532, 36), (538.5, 33.5)], [0.8, 1.2, 1]),
     S([(528.5, 48.5), (536, 47), (543.5, 46)], [0.8, 1.2, 1]), S([(521, 53.5), (530, 55), (538.5, 56)], [0.8, 1.1, 0.8]),
     S([(523.5, 66), (528.5, 61)], [1, 0.8]), S([(551, 47.5), (552.5, 52.5)], [1, 0.8]), D(550, 83.5, 0.8, 1.2)],
    # 8  (487) the slab rounds off; the strands fly apart
    [P([(450, 52.5), (460, 49), (472.5, 50), (477.5, 49), (480, 52.5), (495, 55), (507.5, 54), (512.5, 51.5), (514, 55),
        (510, 62.5), (502.5, 70), (495, 72.5), (470, 72.5), (452.5, 72.5), (449, 67.5), (448.5, 57.5)]),
     S([(494, 18), (499, 14), (503, 11.5)], [1.5, 1.8, 1.2]), D(522.5, 15, 1, 1),
     S([(532.5, 22.5), (536, 25), (539, 27.5)], [1, 1.3, 1]), S([(437.5, 26), (436, 32), (435, 37.5)], [1, 1.2, 0.8]),
     D(426, 30, 1, 1.5), D(425, 50, 1, 1), S([(422.5, 56), (424, 59)], [0.9, 0.7]),
     S([(525, 40), (528.5, 38), (532.5, 36)], [1, 1.2, 1]), D(540, 42.5, 1, 1),
     S([(535, 52.5), (538, 53), (540, 54)], [1, 1.2, 1]), S([(522.5, 57.5), (525, 62.5)], [1, 0.8]), D(547.5, 50, 0.8, 0.8),
     D(551, 85, 0.8, 1.3)],
    # 9  (488)
    [P([(450, 50), (463.5, 47.5), (483.5, 45), (493.5, 44), (501, 50), (502.5, 62.5), (498.5, 70), (488, 67), (478.5, 65),
        (468.5, 65), (458.5, 70), (451, 72.5), (448.5, 62.5)]),
     S([(493.5, 20), (492, 22), (491, 24)], [1.3, 1.5, 1]), D(521, 15, 0.8, 0.8), S([(532, 22), (535, 23)], [1, 0.8]),
     S([(536, 35), (546, 32), (556, 29)], [1, 1.5, 1]), D(546, 42.5, 1, 1), D(531, 60, 1, 1)],
    # 10  (489) the slab squares up into the small bar
    [P([(450, 54.5), (470, 52.5), (490, 51), (500, 51), (501.5, 58.5), (501, 71), (490, 76), (470, 77.5), (452.5, 74.5),
        (449, 66)]),
     S([(490, 21), (491.5, 26)], [1.3, 1]), D(530, 21, 1, 1), S([(556, 28), (559, 29)], [1, 0.8]),
     S([(539, 63.5), (542.5, 68.5)], [1.2, 0.8])],
    # 11  (490)
    [P([(450, 51), (468.5, 48.5), (488.5, 49.5), (498.5, 51), (501, 58.5), (500, 71), (488.5, 77.5), (468.5, 77.5),
        (451, 76), (448.5, 63.5)]),
     S([(491, 18.5), (488.5, 26)], [1.3, 1]), S([(539, 20.5), (543, 21.5)], [1, 0.8]), D(556, 29.5, 1, 1),
     S([(538.5, 63.5), (541, 71)], [1.2, 0.8]), D(556, 63.5, 1, 1)],
    # 12  (491) the bar wobbles: a wavy slab
    [P([(450, 46), (465, 44), (480, 44.5), (495, 43.5), (501, 45), (503, 52), (502.5, 66), (500, 72), (485, 73),
        (470, 72.5), (455, 74), (450, 72), (449, 60)])],
    # 13  (492) (493 held)
    [P([(450, 48), (465, 46.5), (480, 46), (495, 46), (500, 47), (501.5, 53), (501, 68), (498, 75), (485, 76),
        (465, 76), (452, 75), (449, 70), (448.8, 55)])],
    # 14  (494) the small pale bar, held to 510 (the spark burst over it, 497-507: DRAWINGS_spark)
    [RR(449, 48.5, 501.5, 76, 4)],
    # 15  (511) the bar starts to pop
    [RR(446.7, 50, 505, 76, 4.5)],
    # 16  (512)
    [RR(445, 50, 507, 77.7, 5)],
    # 17  (513)
    [RR(442.9, 50, 508.6, 78.6, 5.5)],
    # 18  (514)
    [RR(438.6, 50, 512.9, 84.3, 6.5)],
    # 19  (515)
    [RR(430.7, 52, 522.9, 95, 8)],
    # 20  (516)
    [RR(420.7, 55.7, 535, 106.4, 9.5)],
    # 21  (517)
    [RR(416.4, 55.7, 538.6, 110, 10)],
    # 22  (518)
    [RR(414.3, 57.9, 541.4, 113.6, 10.5)],
    # 23  (519) the full pale lime-yellow rough bar, held to 564
    [P([(420, 58.5), (440, 58), (460, 58.3), (480, 58), (500, 58.2), (520, 57.9), (536, 58.5), (543, 62), (545.8, 70),
       (546, 85), (545.8, 100), (544.5, 112), (538, 117), (520, 117.5), (500, 117.3), (480, 117.5), (460, 117.2),
       (440, 117.5), (420, 117.2), (413, 114), (410.6, 105), (410.4, 88), (410.6, 70), (413, 62)])],
    # 24  (565) exit: the bar starts to shrink (566 held)
    [RR(414.7, 60, 541.3, 116.5, 11)],
    # 25  (567)
    [RR(419.3, 62, 536, 114.7, 10.5)],
    # 26  (568) it tilts down to the right as it shrinks
    [RQ([(426.7, 66), (530, 69), (530, 111.3), (426.7, 108.5)], 9)],
    # 27  (569)
    [RQ([(441.3, 71.3), (513.3, 76.7), (511.3, 104.7), (440.7, 98)], 7)],
    # 28  (570)
    [RQ([(461.3, 81.3), (496, 86.7), (494.7, 99.3), (460.7, 93.3)], 4)],
    # 29  (571)
    [RQ([(467, 85), (489, 89), (488, 97), (466, 92)], 2.5)],
    # 30  (572) a slanted dash
    [S([(472, 88), (477.5, 89.7), (483, 91.5)], [2, 2.2, 1.8])],
    # 31  (573)
    [S([(475, 88), (480, 91)], [1.2, 1])],
    # 32  (574) a speck
    [D(477, 87.5, 1.2, 0.8)],
    # 33  (575)
    [D(477, 89, 0.6, 0.5)],
    # 34  (576) gone
    [],
] # end DRAWINGS

# ---- the bluish-white spark burst over the small bar (light, second pass), 497-507: the white bolts, blobs and the
#      dots they leave, read drawing by drawing off 3.5x crops; glow = GLOW_spark ----
_SPARK = {
    497: [
          S([(449, 40), (447, 50), (449, 73), (451, 79), (460, 80), (461, 90), (463, 101), (457, 109)], [0.5, 1.3, 1.3, 1.3, 1.3, 1.3, 1.3, 0.5]),
          S([(449, 43), (460, 45), (471, 47), (484, 50)], [0.5, 1.0, 1.0, 0.5]),
          S([(505, 20), (505, 35), (507, 48), (506, 60)], [0.5, 1.2, 1.2, 0.5]), D(506, 39, 2, 2), D(457, 38, 1, 1),
          D(504, 57, 1.5, 1.5)],
    498: [
          S([(447, 41), (449, 63), (449, 79), (456, 80), (461, 86), (464, 94), (466, 100), (459, 107)], [0.5, 1.3, 1.3, 1.3, 1.3, 1.3, 1.3, 0.5]),
          S([(449, 41), (460, 45), (470, 49)], [0.5, 1.0, 0.5]),
          S([(504, 20), (506, 31), (507, 41), (509, 57)], [0.5, 1.2, 1.2, 0.5]), D(507, 42, 2.5, 2.5),
          D(509, 66, 1, 1), D(456, 40, 1, 1)],
    499: [S([(441, 47), (455, 40), (470, 33), (486, 28), (497, 21)], [0.5, 1.2, 1.2, 1.2, 0.5]),
          D(486, 30, 4.5, 4.5), S([(450, 44), (458, 42), (467, 40)], [0.5, 1.0, 0.5]), D(427, 79, 4, 4),
          S([(427, 79), (439, 67), (450, 56)], [0.5, 1.2, 0.5]),
          S([(427, 79), (433, 96), (440, 100), (457, 99), (469, 97), (470, 104)], [0.5, 1.2, 1.2, 1.2, 1.2, 0.5]),
          D(521, 69, 2.5, 2.5), S([(507, 68), (515, 69), (524, 71)], [0.5, 1.0, 0.5]), D(524, 74, 1, 1)],
    501: [S([(444, 50), (450, 44), (470, 45), (490, 45), (497, 46)], [0.5, 1.5, 1.5, 1.5, 0.5]),
          S([(502, 24), (503, 34), (504, 44)], [0.5, 1.0, 0.5]), D(497, 40, 2, 2), D(509, 26, 1, 1),
          D(430, 61, 3, 3), S([(430, 61), (426, 76), (430, 84), (436, 93), (440, 98)], [0.5, 1.2, 1.2, 1.2, 0.5]),
          S([(466, 101), (471, 99), (479, 93), (487, 86), (493, 77), (496, 74)], [0.5, 1.2, 1.2, 1.2, 1.2, 0.5]),
          D(444, 102, 1, 1), D(480, 100, 1, 1)],
    502: [S([(423, 62), (428, 52), (437, 48), (445, 47)], [0.5, 2.5, 2.5, 0.5]),
          S([(483, 21), (496, 31), (504, 43), (516, 51), (526, 61), (527, 69), (521, 71)], [0.5, 1.5, 1.5, 1.5, 1.5, 1.5, 0.5]),
          D(494, 38, 1, 1), D(487, 89, 1, 1), D(494, 91, 1.3, 1.3), D(478, 97, 1, 1), D(467, 102, 1, 1),
          D(440, 103, 1, 1), D(423, 74, 1.3, 1.3), D(420, 69, 1, 1), D(504, 79, 1.5, 1.5)],
    503: [S([(424, 62), (428, 52), (437, 48), (444, 47)], [0.5, 2.5, 2.5, 0.5]),
          S([(483, 21), (496, 31), (504, 41), (514, 50), (524, 60), (529, 70), (523, 71)], [0.5, 1.5, 1.5, 1.5, 1.5, 1.5, 0.5]),
          D(494, 38, 1, 1), D(487, 89, 1, 1), D(494, 92, 1.3, 1.3), D(478, 97, 1, 1), D(467, 102, 1, 1),
          D(440, 103, 1, 1), D(423, 74, 1.3, 1.3), D(420, 69, 1, 1), D(504, 79, 1.5, 1.5)],
    504: [
          S([(510, 44), (520, 46), (516, 51), (519, 57), (523, 59), (527, 64), (530, 70), (524, 73)], [0.5, 1.2, 1.2, 1.2, 1.2, 1.2, 1.2, 0.5]),
          D(421, 54, 2, 2), D(436, 44, 1, 1), D(440, 46, 1, 1), D(447, 51, 1, 1), D(418, 69, 1, 1),
          D(422, 74, 1.3, 1.3), D(506, 79, 1.5, 1.5), D(488, 89, 1, 1), D(494, 92, 1, 1), D(478, 97, 1, 1),
          D(468, 102, 1, 1), D(440, 103, 1, 1), D(499, 49, 1, 1), D(503, 39, 1, 1), D(482, 21, 1, 1)],
    505: [D(421, 54, 2, 2), D(436, 44, 1, 1), D(523, 59, 2, 2), D(521, 45, 1, 1), D(531, 72, 2, 2), D(523, 74, 1, 1),
          D(528, 73, 1, 1), D(506, 79, 1.5, 1.5), D(488, 89, 1, 1), D(494, 92, 1, 1), D(499, 37, 1, 1),
          D(440, 103, 1, 1), D(469, 102, 1, 1), D(419, 69, 1, 1), D(422, 74, 1, 1)],
    506: [D(421, 54, 2, 2), D(436, 44, 1, 1), D(523, 59, 2, 2), D(521, 45, 1, 1), D(531, 71, 2, 2), D(523, 74, 1, 1),
          D(528, 73, 1, 1), D(506, 79, 1.5, 1.5), D(488, 89, 1, 1), D(421, 74, 1, 1), D(499, 37, 1, 1),
          D(482, 21, 1, 1), D(440, 104, 1, 1)],
    507: [D(421, 54, 1.6, 1.6), D(436, 44, 1, 1), D(523, 59, 1.6, 1.6), D(531, 71, 1.6, 1.6), D(523, 74, 1, 1),
          D(506, 79, 1.2, 1.2), D(488, 89, 0.8, 0.8)],
}
# the small bar is held 494-510: 496-508 get their own entries for the sparks (496 and 500 and 508 clean)
for _f in range(496, 509):
    _i = next((k for k, f in enumerate(FRAMES) if f > _f), len(FRAMES))
    FRAMES.insert(_i, _f)
    DRAWINGS.insert(_i, DRAWINGS[_i - 1])
TIMES = [round(f / 30.0, 4) for f in FRAMES]
DRAWINGS_spark = [_SPARK.get(f, []) for f in FRAMES]

ORDER = ["DRAWINGS", "DRAWINGS_spark"]
COLOURS = {"DRAWINGS": "#f4f5a6", "DRAWINGS_spark": "#ffffff"}
GLOW_spark = ("#a9c8ff", 14, 0.9)
STYLE = "flat"
TITLES = [
    # one title: three separate words overlapped in our font (wider than the marker face)
    {"text": "FÁCIL DE USAR", "cx": 478, "cy": 83, "size_px": 39, "colour": "#f26a5e", "t_in": 16.3, "t_out": 19.0,
     "front": True, "stroke": (13.3, "#ffffff"), "shadow": ("#f39aa0", 3.1, 4.0), "font": "Bangers", "weight": 400},
]
