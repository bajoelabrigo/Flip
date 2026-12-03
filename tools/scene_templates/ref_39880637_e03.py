"""39880637 E03 (Tercio inferior: gota blanca y verde, centro, arriba), drawing by drawing, read by eye off the grid
and written by hand. Sim px. --box 250,0,390,120 (centre pane, x 213-427). 30 fps, video 12.77-18.03 s.
STATUS: done -- 35 drawings plus the empty end: entry 383-421 on twos (383, 385 ... 401, 403, 405-409 with 402, 404,
406, 408 redrawn where the white changed; then 411, 413, 415, 417, 419), the hold 421-523 (one drawing), the exit
524-540 (524, 527, 530, 532, then on ones 534-540), empty from 541. Read at 2x crops (the hold at 3x); colour
side-by-side checks of every entry drawing (a correction pass moved 397-411 by 3-10 px), the hold and the exit;
accepted at about +-6 px.
What happens: a white drop falls in at the top (383), stretches (385), balls up (387), slides down to the right (389),
hooks into a crescent (391) and a U (393), curls into a C while a pale-amber drop appears under it (395), stretches
right into a long white blob over a round amber blob (397); a green leaf shows under the white (399), grows into a
cap (401-403) and fills the top-bar shape at the left (405-408) while the amber curls into a C and a ring with a white
crescent inside (401-409); the green squares into the top bar (409-411), the white thins to arcs, the amber spreads
into a wide cloud (409-411) and flattens into the bottom bar (413-419). Hold: green 262-376 x 36-64 over amber
263-376 x 68-99, corners ~8 px. Exit: both swell (524-532, to about 252-386 x 31-102), the green squeezes to the
centre (534-539) and the amber after it (536-540).
Lists, back to front: DRAWINGS_yellow (#f8c46c, the amber liquid and the bottom bar), DRAWINGS_green (#5ccf5c, the
green liquid and the top bar), DRAWINGS (#ffffff, the white liquid). Footage seen through the amber ring and slab is a
hole. RR() is a rounded bar from its corners and radius as read.
Text (TITLES, front): FULL COLOR (white, on the green bar, x 288-350, caps y 47-55) and CONTROL (tan-amber, on the
amber bar, x 295-343, caps y 80-88), cap height ~8.3 px -> size_px 11.5, read at 3x on 450. They write on letter by
letter (FULL COLOR about 405-418, CONTROL about 413-426): t_in is set about halfway; they go with the squeeze.
Gloss (2026-12-01): the bars' soft light in the hold, read frame by frame, as see-through lists in front:
DRAWINGS_glossg (#b4ffb4, mint on the green bar: in from the right 430-432, recedes to the left 439-444; in from the left
463-465, leaves to the right 475-478) and DRAWINGS_glossy (#fff8b0, pale yellow on the amber bar: in from the left
441-449, a flicker 455-456, on to 470, recedes to the left 471-473). Their soft, blotchy edges are drawn as straight
hard edges.
Not captured: the text growing with the bars in the exit and its
letter-by-letter write-on; the white letters and amber specks over the green while it forms (405-411, read as text,
not liquid); the white glints on the amber in 413-419 are reduced to one or two thin arcs; between the drawn exit
frames 524-532 the bars hold for 1-2 frames.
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


FRAMES = [383, 385, 387, 389, 391, 393, 395, 397, 399, 401, 402, 403, 404, 405, 406, 407, 408, 409, 411, 413, 415, 417, 419, 421, 524, 527, 530, 532, 534, 535, 536, 537, 538, 539, 540, 541]
TIMES = [round(f / 30.0, 4) for f in FRAMES]

DRAWINGS_yellow = [
    # 0  (383)  a small white drop at the top
    [],
    # 1  (385)  it stretches down to the right
    [],
    # 2  (387)  a fat white blob, small fingers at the left
    [],
    # 3  (389)  it slides down to the right
    [],
    # 4  (391)  a crescent hooking down
    [],
    # 5  (393)  a U: a lobe at the left, an arm up at the right
    [],
    # 6  (395)  a white C; a yellow drop under it
    [P([(316, 64), (323, 66), (327, 73), (326, 82), (328, 90), (323, 97), (315, 97), (311, 90), (312, 80), (310, 72)])],
    # 7  (397)  the white stretches right into a long blob; the yellow is a round blob
    [P([(295, 65), (305, 62), (315, 64), (323, 70), (326, 80), (322, 92), (312, 100), (300, 101), (290, 96), (285, 85), (286, 73)]),
     HD(318, 83, 2.5, 6)],
    # 8  (399)  a green leaf under the white; the yellow curls into an S
    [P([(292, 52), (302, 50), (305, 57), (312, 62), (320, 67), (324, 74), (322, 82), (314, 85), (310, 80), (304, 77), (297, 80), (292, 87), (297, 94), (307, 95), (312, 92), (317, 90), (322, 94), (320, 100), (307, 102), (292, 102), (282, 99), (276, 90), (278, 80), (284, 72), (288, 64), (289, 57)])],
    # 9  (401)  a green cap over a yellow C
    [P([(272, 63), (280, 57), (295, 55), (312, 56), (326, 58), (326, 64), (312, 64), (298, 66), (290, 72), (287, 82), (292, 92), (305, 97), (318, 97), (326, 100), (322, 107), (305, 111), (288, 108), (276, 100), (270, 88), (270, 74)])],
    # 10  (402)
    [P([(272, 63), (280, 57), (295, 55), (312, 56), (326, 58), (326, 64), (312, 64), (298, 66), (290, 72), (287, 82), (292, 92), (305, 97), (318, 97), (326, 100), (322, 107), (305, 111), (288, 108), (276, 100), (270, 88), (270, 74)])],
    # 11  (403)  the green widens to the left
    [P([(281, 67), (274, 77), (272, 90), (276, 102), (286, 110), (301, 112), (316, 110), (326, 105), (329, 100), (321, 98), (309, 100), (296, 98), (288, 91), (288, 81), (294, 73), (306, 68), (316, 68), (321, 65), (308, 62), (294, 62)])],
    # 12  (404)
    [P([(281, 67), (274, 77), (272, 90), (276, 102), (286, 110), (301, 112), (316, 110), (326, 105), (329, 100), (321, 98), (309, 100), (296, 98), (288, 91), (288, 81), (294, 73), (306, 68), (316, 68), (321, 65), (308, 62), (294, 62)])],
    # 13  (405)  the green fills a bar shape at the left; the yellow rings round
    [P([(283, 70), (295, 70), (299, 76), (295, 84), (298, 92), (307, 94), (317, 88), (323, 78), (333, 72), (343, 78), (347, 92), (343, 104), (333, 112), (317, 117), (300, 117), (285, 112), (276, 102), (274, 89), (277, 78)])],
    # 14  (406)
    [P([(285, 68), (298, 66), (305, 72), (312, 66), (328, 66), (340, 72), (348, 85), (347, 100), (338, 110), (320, 115), (300, 114), (286, 108), (279, 95), (280, 80)]),
     HP([(302, 82), (310, 78), (320, 82), (330, 90), (325, 100), (310, 103), (300, 98), (298, 90)])],
    # 15  (407)  a white crescent inside the yellow ring
    [P([(282, 72), (295, 66), (315, 65), (335, 68), (348, 78), (352, 92), (345, 105), (330, 112), (310, 114), (290, 112), (278, 104), (274, 90), (277, 80)]),
     HP([(300, 78), (315, 75), (328, 80), (332, 92), (322, 100), (305, 100), (297, 92)])],
    # 16  (408)
    [P([(283, 72), (296, 67), (316, 66), (336, 69), (350, 80), (354, 94), (347, 107), (330, 114), (308, 116), (289, 112), (278, 104), (275, 90), (278, 80)]),
     HP([(300, 80), (315, 76), (328, 82), (333, 94), (320, 102), (305, 102), (297, 94)])],
    # 17  (409)  the green squares into the top bar; the yellow spreads into a wide cloud
    [P([(280, 90), (286, 77), (300, 71), (320, 68), (340, 69), (355, 75), (366, 87), (368, 100), (360, 108), (345, 110), (332, 115), (310, 117), (290, 115), (278, 105)]),
     HP([(300, 87), (312, 81), (325, 83), (330, 93), (320, 103), (305, 104), (296, 97)])],
    # 18  (411)
    [P([(272, 95), (280, 80), (295, 71), (320, 67), (345, 68), (362, 73), (373, 83), (375, 95), (368, 103), (355, 105), (340, 108), (325, 113), (305, 115), (288, 112), (276, 105)]),
     HP([(305, 90), (318, 87), (330, 93), (326, 103), (310, 105), (300, 100)])],
    # 19  (413)  the yellow cloud flattens into a slab with a footage gap below
    [P([(268, 85), (275, 75), (290, 69), (315, 66), (345, 66), (370, 67), (376, 72), (376, 90), (372, 97), (355, 99), (340, 102), (330, 108), (310, 112), (285, 113), (270, 108), (265, 97)]),
     HP([(292, 92), (305, 88), (320, 90), (330, 98), (325, 110), (305, 112), (292, 105)])],
    # 20  (415)
    [P([(266, 80), (275, 70), (300, 66), (340, 66), (370, 67), (376, 72), (376, 95), (372, 100), (355, 102), (340, 108), (330, 115), (310, 118), (285, 117), (270, 112), (264, 100)]),
     HP([(295, 98), (310, 95), (325, 100), (322, 112), (305, 114), (295, 108)])],
    # 21  (417)  the bottom bar; a thin white arc under it
    [RR(263, 68, 376, 99, 8)],
    # 22  (419)
    [RR(263, 68, 376, 99, 8)],
    # 23  (421)  hold: green bar over the amber bar, corners ~8 px
    [RR(263, 68, 376, 99, 8)],
    # 24  (524)  exit: both bars swell
    [RR(261, 69, 380, 99, 8)],
    # 25  (527)
    [RR(255, 70, 383, 100, 8)],
    # 26  (530)
    [RR(253, 70, 385, 102, 8)],
    # 27  (532)
    [RR(253, 70, 386, 101, 8)],
    # 28  (534)
    [RR(254, 70, 384, 101, 8)],
    # 29  (535)  the green squeezes to the centre, then the amber
    [RR(255, 70, 384, 100, 8)],
    # 30  (536)
    [RR(258, 70, 380, 99, 8)],
    # 31  (537)
    [RR(265, 69, 374, 97, 7.8)],
    # 32  (538)
    [RR(286, 68, 352, 85, 4.7)],
    # 33  (539)
    [RR(307, 67, 331, 74, 1.9)],
    # 34  (540)
    [RR(314, 66, 325, 70, 1.1)],
    # 35  (541)  gone
    [],
]

DRAWINGS_green = [
    # 0  (383)  a small white drop at the top
    [],
    # 1  (385)  it stretches down to the right
    [],
    # 2  (387)  a fat white blob, small fingers at the left
    [],
    # 3  (389)  it slides down to the right
    [],
    # 4  (391)  a crescent hooking down
    [],
    # 5  (393)  a U: a lobe at the left, an arm up at the right
    [],
    # 6  (395)  a white C; a yellow drop under it
    [],
    # 7  (397)  the white stretches right into a long blob; the yellow is a round blob
    [],
    # 8  (399)  a green leaf under the white; the yellow curls into an S
    [P([(305, 45), (312, 41), (320, 44), (322, 50), (315, 51), (308, 50)])],
    # 9  (401)  a green cap over a yellow C
    [P([(270, 58), (278, 50), (290, 46), (305, 44), (318, 46), (328, 52), (318, 56), (300, 55), (285, 57), (275, 62)])],
    # 10  (402)
    [P([(270, 58), (278, 50), (290, 46), (305, 44), (318, 46), (328, 52), (318, 56), (300, 55), (285, 57), (275, 62)])],
    # 11  (403)  the green widens to the left
    [P([(268, 58), (270, 50), (280, 43), (295, 38), (310, 37), (322, 40), (332, 45), (342, 52), (345, 58), (335, 60), (322, 57), (310, 56), (300, 57), (290, 58), (280, 62), (272, 63)])],
    # 12  (404)
    [P([(268, 58), (270, 50), (280, 43), (295, 38), (310, 37), (322, 40), (332, 45), (342, 52), (345, 58), (335, 60), (322, 57), (310, 56), (300, 57), (290, 58), (280, 62), (272, 63)])],
    # 13  (405)  the green fills a bar shape at the left; the yellow rings round
    [P([(263, 40), (275, 37), (290, 36), (305, 37), (318, 40), (330, 45), (340, 50), (345, 57), (338, 62), (325, 60), (312, 58), (300, 60), (285, 62), (275, 66), (265, 65), (262, 55)])],
    # 14  (406)
    [P([(263, 38), (280, 35), (300, 35), (315, 37), (330, 42), (340, 50), (343, 58), (335, 62), (320, 60), (300, 62), (285, 64), (270, 66), (263, 60)])],
    # 15  (407)  a white crescent inside the yellow ring
    [P([(262, 40), (275, 37), (300, 37), (320, 38), (335, 42), (343, 50), (345, 60), (338, 65), (320, 62), (300, 63), (285, 66), (275, 68), (270, 71), (265, 66), (262, 58)])],
    # 16  (408)
    [P([(262, 40), (275, 37), (300, 37), (320, 38), (335, 41), (343, 48), (345, 58), (340, 64), (325, 62), (300, 63), (285, 66), (278, 72), (272, 68), (265, 66), (262, 58)])],
    # 17  (409)  the green squares into the top bar; the yellow spreads into a wide cloud
    [P([(262, 44), (266, 38), (290, 37), (320, 37), (345, 37), (365, 38), (372, 42), (372, 56), (368, 62), (340, 62), (310, 62), (290, 62), (282, 64), (278, 70), (272, 66), (265, 62), (262, 54)])],
    # 18  (411)
    [P([(262, 44), (266, 37), (300, 36), (340, 36), (368, 37), (374, 44), (374, 56), (368, 63), (340, 63), (300, 63), (285, 64), (280, 70), (273, 68), (265, 64), (262, 56)])],
    # 19  (413)  the yellow cloud flattens into a slab with a footage gap below
    [RR(262, 36, 376, 64, 8),
     D(275, 66, 3, 3)],
    # 20  (415)
    [RR(262, 36, 376, 64, 8)],
    # 21  (417)  the bottom bar; a thin white arc under it
    [RR(262, 36, 376, 64, 8)],
    # 22  (419)
    [RR(262, 36, 376, 64, 8)],
    # 23  (421)  hold: green bar over the amber bar, corners ~8 px
    [RR(262, 36, 376, 64, 8)],
    # 24  (524)  exit: both bars swell
    [RR(260, 35, 381, 65, 8)],
    # 25  (527)
    [RR(254, 32, 384, 65, 8)],
    # 26  (530)
    [RR(252, 31, 385, 64, 8)],
    # 27  (532)
    [RR(253, 31, 385, 65, 8)],
    # 28  (534)
    [RR(258, 34, 380, 65, 8)],
    # 29  (535)  the green squeezes to the centre, then the amber
    [RR(265, 37.5, 373, 65, 7.6)],
    # 30  (536)
    [RR(286, 49, 352, 66, 4.7)],
    # 31  (537)
    [RR(307, 61, 331, 67, 1.7)],
    # 32  (538)
    [RR(314, 64, 324, 67, 0.8)],
    # 33  (539)
    [D(319, 66, 2, 1)],
    # 34  (540)
    [],
    # 35  (541)  gone
    [],
]

DRAWINGS = [
    # 0  (383)  a small white drop at the top
    [D(291, 30.5, 6, 2.5, 25)],
    # 1  (385)  it stretches down to the right
    [P([(281, 16), (286, 18), (290, 25), (296, 33), (297, 38), (292, 39), (285, 32), (280, 24), (279, 18)])],
    # 2  (387)  a fat white blob, small fingers at the left
    [P([(290, 8), (305, 6), (316, 9), (320, 18), (318, 28), (310, 33), (295, 33), (287, 31), (290, 26), (285, 22), (290, 19), (286, 15)])],
    # 3  (389)  it slides down to the right
    [P([(287, 15), (298, 12), (308, 13), (318, 18), (328, 28), (337, 38), (345, 47), (343, 52), (335, 50), (325, 44), (312, 37), (300, 32), (290, 30), (283, 28), (288, 25), (282, 22), (286, 19)])],
    # 4  (391)  a crescent hooking down
    [P([(303, 29), (310, 27), (316, 24), (316, 19), (321, 18), (327, 22), (333, 25), (342, 32), (350, 42), (352, 52), (350, 63), (344, 72), (335, 79), (324, 82), (318, 81), (323, 74), (330, 64), (331, 54), (327, 45), (318, 39), (308, 35)])],
    # 5  (393)  a U: a lobe at the left, an arm up at the right
    [P([(267, 60), (275, 57), (285, 60), (295, 68), (305, 74), (315, 73), (322, 68), (326, 60), (326, 50), (328, 43), (330, 40), (332, 30), (334, 28), (338, 32), (337, 42), (342, 44), (343, 50), (338, 55), (342, 62), (340, 70), (335, 78), (325, 84), (310, 86), (295, 86), (280, 85), (270, 80), (266, 72), (265, 65)])],
    # 6  (395)  a white C; a yellow drop under it
    [P([(262, 45), (268, 35), (280, 27), (295, 24), (310, 24), (320, 27), (323, 33), (318, 38), (305, 38), (295, 42), (290, 48), (290, 55), (296, 62), (305, 66), (315, 68), (318, 72), (305, 74), (290, 74), (275, 70), (265, 62), (261, 53)])],
    # 7  (397)  the white stretches right into a long blob; the yellow is a round blob
    [P([(279, 53), (283, 46), (290, 38), (298, 32), (308, 30), (316, 33), (325, 40), (340, 42), (355, 44), (365, 48), (368, 56), (362, 62), (345, 62), (330, 61), (315, 58), (300, 56), (290, 56)])],
    # 8  (399)  a green leaf under the white; the yellow curls into an S
    [P([(282, 36), (290, 33), (298, 27), (302, 22), (312, 22), (318, 28), (330, 31), (345, 32), (355, 34), (362, 38), (364, 46), (360, 54), (352, 57), (340, 57), (330, 57), (318, 55), (308, 50), (300, 46), (292, 44), (284, 42)])],
    # 9  (401)  a green cap over a yellow C
    [P([(300, 44), (305, 36), (315, 31), (328, 33), (340, 38), (355, 41), (366, 45), (371, 52), (368, 60), (356, 62), (342, 58), (328, 53), (315, 49), (305, 47)])],
    # 10  (402)
    [P([(300, 44), (305, 36), (315, 31), (328, 33), (340, 38), (355, 41), (366, 45), (371, 52), (368, 60), (356, 62), (342, 58), (328, 53), (315, 49), (305, 47)]),
     D(345, 88, 2, 3)],
    # 11  (403)  the green widens to the left
    [P([(303, 29), (310, 25), (320, 26), (325, 30), (340, 30), (355, 29), (367, 32), (370, 42), (369, 54), (365, 62), (355, 65), (340, 64), (330, 60), (323, 52), (313, 44), (305, 38)])],
    # 12  (404)
    [P([(303, 29), (310, 25), (320, 26), (325, 30), (340, 30), (355, 29), (367, 32), (370, 42), (369, 54), (365, 62), (355, 65), (340, 64), (330, 60), (323, 52), (313, 44), (305, 38)]),
     D(355, 84, 5, 8)],
    # 13  (405)  the green fills a bar shape at the left; the yellow rings round
    [P([(301, 29), (308, 23), (314, 26), (321, 29), (341, 28), (356, 28), (368, 31), (371, 41), (369, 56), (364, 63), (351, 64), (336, 63), (326, 58), (316, 49), (308, 41), (301, 36)]),
     D(340, 90, 5, 9, -20),
     D(300, 104, 9, 4)],
    # 14  (406)
    [P([(305, 32), (312, 25), (322, 27), (342, 28), (359, 28), (370, 32), (373, 44), (371, 57), (365, 64), (352, 66), (342, 64), (335, 59), (325, 52), (315, 44)]),
     P([(308, 72), (318, 68), (328, 70), (333, 78), (330, 88), (322, 92), (315, 88), (318, 80), (310, 78)])],
    # 15  (407)  a white crescent inside the yellow ring
    [P([(309, 33), (315, 27), (323, 27), (332, 31), (347, 30), (362, 29), (371, 33), (373, 45), (372, 58), (367, 66), (352, 67), (337, 65), (327, 61), (319, 53), (312, 45)]),
     S([(318, 68), (330, 70), (338, 78), (340, 90), (335, 100)], [3, 4, 5, 4, 2]),
     P([(275, 100), (282, 95), (292, 95), (300, 100), (298, 108), (285, 110), (277, 106)])],
    # 16  (408)
    [P([(309, 33), (315, 27), (323, 27), (332, 31), (347, 30), (362, 29), (371, 33), (373, 45), (372, 58), (367, 66), (352, 67), (337, 65), (327, 61), (319, 53), (312, 45)]),
     S([(320, 70), (333, 75), (342, 85), (343, 95), (338, 103)], [2.5, 3.5, 5, 5, 2.5])],
    # 17  (409)  the green squares into the top bar; the yellow spreads into a wide cloud
    [P([(335, 41), (360, 39), (372, 41), (376, 48), (374, 58), (365, 61), (345, 61), (338, 53)]),
     S([(305, 78), (320, 73), (335, 76), (345, 85), (345, 95), (338, 103)], [3, 4, 5, 5, 4, 2]),
     S([(285, 105), (300, 110), (320, 109), (332, 105)], [1.5, 2.5, 2.5, 1.5])],
    # 18  (411)
    [S([(305, 81), (318, 75), (332, 77), (340, 85)], [3, 4, 4, 2.5]),
     S([(285, 103), (300, 109), (320, 110), (335, 106)], [1.5, 2.5, 2.5, 1.5])],
    # 19  (413)  the yellow cloud flattens into a slab with a footage gap below
    [S([(290, 78), (305, 72), (322, 72), (335, 78)], [2, 3, 3, 2]),
     S([(275, 98), (285, 108), (300, 112)], [1.5, 2, 1.5])],
    # 20  (415)
    [S([(280, 80), (300, 72), (320, 70), (340, 75)], [1.5, 2.5, 2.5, 1.5]),
     S([(330, 90), (345, 98), (352, 105)], [1.5, 2, 1.5])],
    # 21  (417)  the bottom bar; a thin white arc under it
    [S([(290, 104), (300, 108), (312, 108)], [1, 1.5, 1])],
    # 22  (419)
    [D(300, 106, 1.5, 1)],
    # 23  (421)  hold: green bar over the amber bar, corners ~8 px
    [],
    # 24  (524)  exit: both bars swell
    [],
    # 25  (527)
    [],
    # 26  (530)
    [],
    # 27  (532)
    [],
    # 28  (534)
    [],
    # 29  (535)  the green squeezes to the centre, then the amber
    [],
    # 30  (536)
    [],
    # 31  (537)
    [],
    # 32  (538)
    [],
    # 33  (539)
    [],
    # 34  (540)
    [],
    # 35  (541)  gone
    [],
]

ORDER = ["DRAWINGS_yellow", "DRAWINGS_green", "DRAWINGS", "DRAWINGS_glossy", "DRAWINGS_glossg"]   # back to front
COLOURS = {"DRAWINGS_yellow": "#f8c46c", "DRAWINGS_green": "#5ccf5c", "DRAWINGS": "#ffffff", "DRAWINGS_glossy": "#fff8b0",
           "DRAWINGS_glossg": "#b4ffb4"}
OPACITY_glossy = 0.7   # the pale yellow light on the amber bar is see-through
OPACITY_glossg = 0.7   # the mint light on the green bar is see-through
STYLE = "flat"
TITLES = [{"text": "TU NOMBRE", "cx": 319, "cy": 51, "size_px": 11.5, "colour": "#ffffff", "t_in": 13.73,
           "t_out": 17.87, "front": True},
          {"text": "PROFESIÓN", "cx": 319, "cy": 84, "size_px": 9.6, "colour": "#c8915a", "t_in": 14.0,
           "t_out": 17.97, "front": True}]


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


G = (262, 36, 376, 64, 8)   # the green bar in the hold
Y = (263, 68, 376, 99, 8)   # the amber bar in the hold
_gloss({
    "DRAWINGS_glossg": {
        430: GB(G, 320, None), 431: GB(G, 270, None), 432: GB(G, None, None),
        439: GB(G, None, 350), 440: GB(G, None, 335), 441: GB(G, None, 320), 442: GB(G, None, 300),
        443: GB(G, None, 280), 444: [],
        463: GB(G, None, 300), 464: GB(G, None, 330), 465: GB(G, None, None),
        475: GB(G, 300, None), 476: GB(G, 320, None), 477: GB(G, 350, None), 478: [],
    },
    "DRAWINGS_glossy": {
        441: GB(Y, None, 295), 442: GB(Y, None, 305), 444: GB(Y, None, 315), 446: GB(Y, None, 335),
        447: GB(Y, None, 355), 448: GB(Y, None, 370), 449: GB(Y, None, None),
        455: GB(Y, None, 290), 456: GB(Y, 330, None), 457: GB(Y, None, None),
        471: GB(Y, None, 320), 472: GB(Y, None, 285), 473: [],
    },
})

# soft edges: each gloss band fades out at both sides, as the reference's light does
GRADIENT_glossg = ([(0.0, "#b4ffb4", 0.0), (0.5, "#b4ffb4", 1.0), (1.0, "#b4ffb4", 0.0)], 0.0)
GRADIENT_glossy = ([(0.0, "#fff8b0", 0.0), (0.5, "#fff8b0", 1.0), (1.0, "#fff8b0", 0.0)], 0.0)
