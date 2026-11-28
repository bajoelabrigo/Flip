"""22815458 E07 (Explosión: bola blanca y cortinilla de círculos -- a small white ball with a cyan rim appears at the
singer's head, swells until it covers the whole frame, then cyan dots open in the white, grow into round holes with a
cyan rim and a dark centre, the holes meet and leave a white web, the web snaps into strands and tadpole drops that
shrink to specks), drawing by drawing: 26 drawings at 24 drawings/s (22.2667 s on; footage moves, so the held frames
were taken as every fifth frame), read by eye off the grid and written by hand. White body (sheet with HD holes);
the cyan list is the white one with the holes smaller (the cyan rim of each hole; while the holes are new they are
all cyan) and the drops fatter; cyan glow. --box 0,0,640,360. Sim px. The outlined rock shards and the small white
triangle at (330, 200) that show from 22.9 s on are E08 (debris), not drawn here."""


def S(pts, hws):
    return ("s", pts, hws)


def D(cx, cy, rx, ry, ang=0.0):
    return ("d", cx, cy, rx, ry, ang)


def HD(cx, cy, rx, ry, ang=0.0):
    return ("hd", cx, cy, rx, ry, ang)


def P(outline):
    return ("p", outline)


SHEET = P([(-40, -40), (680, -40), (680, 400), (-40, 400)])


def SH(holes, k=1.0):
    """The white sheet with round holes (cx, cy, r) or (cx, cy, rx, ry), each scaled by k."""
    out = [SHEET]
    for h in holes:
        rx, ry = (h[2], h[2]) if len(h) == 3 else (h[2], h[3])
        out.append(HD(h[0], h[1], rx * k, ry * k))
    return out


FR = [668, 669, 671, 672, 673, 674, 676, 677, 678, 679, 681, 682, 683, 684, 686, 687, 688, 689, 691, 692, 693, 694,
      696, 697, 698, 699]
TIMES = [round(f / 30.0, 4) for f in FR]

H14 = [(470, 55, 61, 45), (71, 199, 57, 56), (276, 167, 44, 39), (521, 212, 46, 45), (147, 51, 21, 20),
       (275, 375, 47), (35, 375, 22)]
H15 = [(471, 66, 69, 60), (74, 199, 70, 72), (277, 172, 60, 52), (526, 212, 60, 55), (142, 56, 38, 33),
       (275, 390, 66), (115, 390, 40)]
H16 = [(478, 65, 78, 70), (143, 45, 57, 60), (85, 196, 72, 82), (282, 171, 75, 72), (528, 207, 72, 72),
       (278, 390, 90), (120, 390, 60)]
H17 = [(468, 60, 85, 80), (108, 40, 82, 70), (70, 196, 84, 85), (280, 171, 72, 72), (523, 207, 72, 72),
       (285, 385, 85), (100, 385, 60)]

DRAWINGS_white = [
    # 0  a small white ball at the singer's head
    [D(300, 146, 30, 28)],
    # 1
    [D(295, 148, 31, 31)],
    # 2  the ball swells
    [D(293, 151, 64, 71)],
    # 3
    [D(292, 152, 105, 111)],
    # 4
    [D(291, 151, 115, 132)],
    # 5
    [D(295, 151, 116, 132)],
    # 6  the ball keeps growing
    [D(296, 170, 168, 160)],
    # 7
    [D(318, 190, 222, 225)],
    # 8  only the corners are left
    [D(300, 170, 275, 290)],
    # 9
    [D(310, 165, 285, 300)],
    # 10 the frame is white: two cyan dots open
    SH([(477, 53, 20, 19), (67, 183, 20, 20)]),
    # 11 more dots
    SH([(474, 53, 26, 24), (70, 189, 26, 28), (280, 170, 10, 9), (522, 206, 6, 6)]),
    # 12 the dots grow
    SH([(468, 47, 39, 33), (71, 194, 37, 34), (279, 169, 21, 17), (520, 206, 20, 17), (270, 365, 14)]),
    # 13
    SH([(468, 47, 38, 33), (71, 196, 37, 36), (280, 169, 20, 17), (521, 206, 20, 17), (270, 366, 16)]),
    # 14 the holes grow, a dark centre in each
    SH(H14),
    # 15
    SH(H15),
    # 16 the holes nearly touch
    SH(H16),
    # 17
    SH(H17),
    # 18 the holes meet: a white web with strands
    SH(H17, 1.14) + [S([(110, 118), (165, 135)], [0.6, 1.5]), S([(414, 141), (471, 149)], [1.5, 0.6]),
                     D(500, 300, 25, 5, 8)],
    # 19 the web snaps into blobs and strands
    [D(179, 145, 13, 22), D(275, 52, 28, 10), D(418, 180, 18, 15), D(193, 277, 15, 25), D(445, 262, 38, 14),
     D(505, 306, 22, 6, 10), D(150, 130, 12, 6),
     S([(197, 270), (300, 268), (400, 264)], [2, 1, 2]), S([(300, 60), (340, 100), (380, 140), (415, 172)],
                                                           [1.5, 1, 1, 1.5])],
    # 20 tadpole drops
    [D(278, 52, 24, 12), D(177, 140, 8, 17), S([(329, 69), (370, 120), (400, 160)], [0.6, 1.2, 1]),
     D(414, 176, 14, 14), D(195, 277, 20, 14), S([(205, 282), (260, 286), (285, 287)], [8, 3, 0.6]),
     D(390, 280, 26, 20), S([(370, 275), (340, 272)], [10, 0.6]), D(505, 305, 22, 5, 8)],
    # 21
    [D(278, 52, 22, 11), D(176, 140, 8, 16), S([(326, 69), (370, 125), (404, 165)], [0.6, 1, 1]),
     D(418, 176, 14, 14), D(197, 275, 20, 15), S([(215, 277), (300, 282), (340, 282)], [7, 2, 0.5]),
     D(390, 279, 25, 20), S([(370, 276), (335, 273)], [9, 0.6]), D(505, 304, 22, 5, 8)],
    # 22 the drops shrink
    [D(275, 48, 10, 6), D(337, 86, 6, 7), S([(337, 90), (345, 100)], [4, 0.5]), D(404, 174, 10, 9),
     S([(400, 168), (380, 140)], [5, 0.5]), D(173, 141, 4, 7), D(200, 268, 14, 9),
     S([(210, 268), (250, 268)], [4, 0.5]), D(383, 277, 16, 13), S([(370, 274), (335, 270)], [5, 0.5])],
    # 23
    [D(277, 51, 6, 6), D(335, 86, 4, 5), D(408, 172, 7, 6), S([(404, 168), (390, 155)], [3, 0.5]),
     D(172, 142, 3, 5), D(205, 273, 8, 5), S([(212, 273), (228, 273)], [2.5, 0.5]), D(380, 279, 10, 7),
     S([(372, 279), (352, 279)], [3, 0.5])],
    # 24 specks
    [D(174, 143, 3, 3), D(333, 83, 1.5, 1.5), D(410, 174, 3, 3), D(204, 271, 2.5, 2.5), D(379, 277, 2.5, 2.5)],
    # 25 last specks
    [D(176, 144, 3, 3), D(333, 83, 1.5, 1.5), D(408, 174, 3, 3), D(203, 271, 2.5, 2.5), D(379, 277, 2.5, 2.5)],
]


def _cyan(items, k):
    """The cyan rim: the ball and drops fatter; the holes smaller (none at first, so new holes read all cyan)."""
    shrink = 0.0 if k <= 13 else (0.55 if k == 14 else 0.7)
    out = []
    for it in items:
        if it[0] == "s":
            out.append(("s", it[1], [w * 1.8 + 1.5 for w in it[2]]))
        elif it[0] == "d":
            g = 14 if it[3] > 25 else 3
            out.append(("d", it[1], it[2], it[3] + g, it[4] + g, it[5]))
        elif it[0] == "hd":
            if shrink:
                out.append(("hd", it[1], it[2], it[3] * shrink, it[4] * shrink, it[5]))
        else:
            out.append(it)
    return out


DRAWINGS = [_cyan(d, k) for k, d in enumerate(DRAWINGS_white)]

COLOURS = {"DRAWINGS": "#22d6e2", "DRAWINGS_white": "#ffffff"}
STYLE = "flat"
GLOW = ("#14c4d8", 20, 0.7)
