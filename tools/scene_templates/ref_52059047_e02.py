"""52059047 E02 (Tercio inferior: barra morada «STYLISH LOOK», left pane of the three-way split screen -- the footage
is not drawn), drawing by drawing, read by eye off the grid and written by hand. Sim px. 25 fps, on ones.
--box 0,0,214,120.
STATUS: done -- 61 drawings: the entrance 251-277 on ones, the hold 278 (to 333), a white flourish over the bar
334-354 on ones (bar unchanged), the exit 354-365 on ones, empty 366.
The story: a purple drop appears high in the pane (251), hooks into a crescent and flings left into a long arc along
the top (252-254), whose left end curls under (255) and rolls into an S (256-257); the S lies down into a wave with a
loop on the right (258-259; footage shows through as a tongue under the loop), opens into a long slab with a horn at
the top right (260-261), thickens and evens out (262-264), squares off into a tilted bar (265-268) that levels out
(269-271) while purple droplets pop off round it and fade (271-277). A white drop rides in with it: it lands on the
slab's left end (259-261), runs into a comma along the bottom (262-264), stands up into a tall S across the bar
(265), hooks over to the right end (266-268) and shrinks into a blob and dots there (269-276). Hold: a rounded violet
bar x 45-167, y 53-89, radius 8. Then a thin white flourish travels over the bar from left to right (334-353): a glint
on the top left corner, a bracket, a cross, a comma along the bottom, a C, a ), a Y, a C and arc, a ) and hook round
the right end, breaking into drops (352-354). Exit: the bar swells to x 29-184 (354-359), draws back in (360-362) and
shrinks to a small tilted tag, a sliver and a speck (363-365).
Lists: DRAWINGS_purple (#b45ee8, back), DRAWINGS (#ffffff, the white liquid); DRAWINGS_front unused. Flat violet: the
pinkish light sweeping over the bar's left half at 265-268 and 336-349 is a soft gloss, not a gradient -- not drawn.
Text (TITLES, front): STYLISH LOOK (white with a darker shadow, caps y 64-76, x 64-150), read at 2.2x on 300. Letters
pop in at random 264-272 (t_in 10.72 s, about halfway); they swell and shrink with the bar at the exit (a title
cannot: t_out 14.5 s when the bar shrinks to a tag). The white flourish passes behind the letters in the reference.
Not captured: the soft gloss sweeps (265-268, 336-349); the hold drawing leaves out the last few purple specks of
277-279; specks under ~1.5 px left out; the white strokes of the flourish are about ±3-5 px.
Gloss (2026-12-01): DRAWINGS_gloss, a see-through pale list in front of the bar (OPACITY_gloss), bands of the bar
shape read off the grid frame by frame (hold frames put in by _gloss): the pink light on the left end as the bar
squares off (264-269) and the one that runs along with the white flourish (339-347). Their soft edges are drawn hard.
TITLE AUDIT (2026-12-03): the source promo's own English sample text («STYLISH LOOK») is not copied: the titles say
«CON ESTILO» (Spanish sample text the user edits) at the same place; sizes and letter positions refitted to the old
line widths (measured with PIL on the same font). Everything above about the text describes the reference."""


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


def RRT(cx, cy, w, h, r, ang):
    """A rounded bar of size w x h centred on (cx, cy), turned by ang degrees (read off the grid)."""
    import math
    kind, pts = RR(-w / 2, -h / 2, w / 2, h / 2, r)
    c, s = math.cos(math.radians(ang)), math.sin(math.radians(ang))
    return (kind, [(round(cx + x * c - y * s, 1), round(cy + x * s + y * c, 1)) for x, y in pts])


FRAMES = [251, 252, 253, 254, 255, 256, 257, 258, 259, 260, 261, 262, 263, 264, 265, 266, 267, 268, 269, 270, 271, 272, 273, 274, 275, 276, 277, 278, 334, 335, 336, 337, 338, 339, 340, 341, 342, 343, 344, 345, 346, 347, 348, 349, 350, 351, 352, 353, 354, 355, 356, 357, 358, 359, 360, 361, 362, 363, 364, 365, 366]
TIMES = [round(f / 25.0, 4) for f in FRAMES]

DRAWINGS_purple = [
    # 0  (251) a purple drop appears high in the pane
    [D(146, 54, 5, 2.5)],
    # 1  (252) it hooks up into a small crescent
    [S([(162, 38), (165, 46), (160, 53), (152, 57), (145, 56)], [2.0, 4.0, 5.0, 4.0, 2.0])],
    # 2  (253) the crescent flings left into a hook along the top
    [P([(88, 28), (104, 20), (122, 17), (141, 19), (157, 26), (166, 35), (169, 45), (164, 53), (158, 54), (159, 47),
        (154, 41), (145, 37), (132, 35), (113, 34), (97, 34), (88, 32)])],
    # 3  (254) the hook stretches into a long arc dipping to the left
    [P([(47, 61), (50, 50), (63, 34), (81, 21), (104, 14), (132, 15), (154, 23), (167, 33), (168, 43), (159, 46),
        (141, 40), (118, 37), (95, 39), (77, 46), (63, 55), (54, 64), (50, 66)])],
    # 4  (255) the arc's left end curls under into a hook
    [P([(63, 83), (50, 78), (42, 64), (43, 51), (54, 38), (72, 26), (91, 19), (113, 16), (136, 16), (152, 18),
        (160, 26), (157, 32), (145, 31), (127, 30), (109, 32), (91, 38), (75, 46), (63, 57), (59, 68), (68, 66),
        (77, 71), (79, 78), (72, 83)])],
    # 5  (256) the hook rolls into an S: a top arm and a loop under it
    [P([(35, 59), (38, 43), (50, 29), (68, 20), (91, 17), (113, 19), (129, 16), (143, 16), (150, 19), (148, 23),
        (136, 23), (118, 26), (100, 28), (82, 32), (70, 43), (68, 57), (75, 59), (86, 49), (104, 45), (122, 47),
        (129, 54), (125, 67), (109, 78), (91, 85), (72, 88), (54, 84), (41, 75)])],
    # 6  (257) the S swings: a curl at the left, a long arm out to the right; a drop flies off the top
    [P([(29, 52), (32, 39), (43, 30), (54, 27), (61, 33), (52, 39), (47, 48), (49, 62), (57, 66), (72, 62), (91, 50),
        (113, 37), (136, 31), (154, 34), (166, 43), (166, 52), (157, 56), (150, 50), (136, 46), (118, 50), (100, 62),
        (86, 75), (70, 91), (59, 91), (45, 80), (34, 66)]),
     D(121, 11, 10, 5, -10)],
    # 7  (258) the S lies down into a wave with a loop on the right; footage shows as a tongue under the loop
    [P([(27, 64), (31, 78), (41, 87), (59, 94), (82, 94), (104, 87), (127, 78), (145, 73), (163, 73), (179, 69),
        (187, 57), (186, 42), (177, 28), (163, 21), (150, 21), (136, 23), (118, 32), (100, 44), (82, 55), (63, 64),
        (45, 66), (36, 62)]),
     HP([(118, 62), (126, 59), (135, 55), (147, 54), (149, 57), (140, 62), (136, 68), (135, 76), (128, 76), (120, 70)]),
     D(114, 10, 6, 5)],
    # 8  (259) the wave rolls up into a loop on the right; a piece breaks off at the left
    [P([(68, 63), (72, 52), (91, 41), (113, 32), (136, 20), (159, 16), (177, 20), (187, 34), (190, 50), (184, 68),
        (168, 79), (145, 86), (122, 85), (100, 79), (79, 75), (70, 70)]),
     HP([(129, 47), (141, 43), (159, 41), (172, 45), (175, 57), (172, 63), (169, 53), (159, 49), (145, 49), (134, 50)]),
     P([(31, 74), (38, 72), (50, 81), (53, 87), (45, 88), (34, 81)]), D(109, 10, 5, 5)],
    # 9  (260) the loop opens: the liquid lies as a long slab with a hook at the right end
    [P([(32, 80), (34, 66), (43, 55), (54, 44), (72, 41), (95, 44), (118, 48), (141, 51), (157, 51), (163, 44),
        (166, 34), (154, 27), (136, 25), (129, 21), (136, 15), (159, 14), (177, 18), (188, 30), (193, 47), (188, 66),
        (172, 79), (150, 86), (122, 88), (91, 84), (68, 82), (50, 80), (38, 84), (32, 87)]),
     D(105, 13, 4, 4)],
    # 10  (261) the slab fills out, the hook a small horn at the top right
    [P([(20, 73), (27, 55), (45, 44), (68, 39), (95, 38), (122, 39), (145, 41), (163, 44), (175, 33), (182, 30),
        (188, 37), (193, 55), (191, 73), (182, 82), (159, 88), (132, 89), (104, 89), (82, 92), (59, 96), (41, 96),
        (27, 87)]),
     D(103, 13, 3.5, 3.5)],
    # 11  (262) the slab thickens; its left end swells
    [P([(20, 77), (22, 66), (34, 54), (50, 44), (72, 40), (100, 38), (127, 41), (150, 41), (168, 38), (175, 32),
        (182, 31), (191, 36), (195, 50), (191, 68), (179, 79), (159, 85), (132, 86), (104, 87), (77, 90), (54, 95),
        (36, 94), (25, 88)]),
     D(103, 12, 3, 3)],
    # 12  (263) the slab evens out
    [P([(20, 75), (27, 64), (45, 55), (68, 48), (91, 43), (118, 39), (141, 37), (154, 41), (168, 45), (182, 44),
        (190, 48), (190, 62), (182, 75), (159, 84), (132, 88), (104, 89), (82, 93), (59, 100), (36, 98), (25, 91)]),
     D(103, 15, 3, 3)],
    # 13  (264) the slab's right half lifts and rounds
    [P([(27, 69), (32, 55), (45, 51), (68, 47), (91, 44), (113, 38), (132, 31), (150, 29), (168, 30), (182, 37),
        (187, 51), (186, 69), (177, 80), (154, 85), (127, 86), (104, 89), (82, 96), (59, 98), (36, 96), (28, 85)])],
    # 14  (265) the slab squares off into a tilted bar
    [P([(27, 62), (30, 57), (60, 50), (100, 44), (140, 38), (172, 34), (180, 36), (184, 45), (186, 60), (186, 70),
        (182, 75), (150, 82), (110, 88), (70, 95), (38, 99), (32, 96), (28, 80)])],
    # 15  (266) the bar untilts a little
    [P([(29, 55), (33, 50), (80, 45), (130, 40), (170, 35), (180, 37), (184, 50), (185, 72), (180, 79), (140, 85),
        (90, 92), (40, 99), (33, 97), (30, 80)])],
    # 16  (267) less tilt
    [P([(31, 56), (35, 51), (80, 48), (130, 44), (170, 40), (176, 42), (180, 55), (182, 75), (177, 80), (130, 86),
        (80, 92), (38, 98), (34, 95), (32, 80)])],
    # 17  (268) less tilt, a little shorter
    [P([(34, 58), (38, 53), (90, 50), (140, 46), (168, 43), (173, 46), (175, 60), (176, 80), (171, 84), (120, 88),
        (70, 91), (42, 93), (38, 90), (35, 75)])],
    # 18  (269) the bar nearly level
    [RRT(107, 70, 131, 37, 9, -1.5)],
    # 19  (270) level
    [RRT(106, 69, 125, 36, 8, -0.5)],
    # 20  (271) level; purple droplets pop off the top and the left end
    [RRT(106, 71, 123, 36, 8, 0), D(115, 46, 3, 2.5), D(122, 45, 3, 3), D(130, 48, 2, 2), D(34, 56, 4, 3),
     D(173, 81, 2, 2)],
    # 21  (272) level; purple droplets pop off round it
    [RR(45, 52, 168, 89, 8), D(118, 41, 5, 4), D(129, 48, 2.5, 2.5), D(32, 59, 4, 3), D(93, 93, 4, 5),
     D(43, 83, 3, 3), D(172, 82, 2, 2)],
    # 22  (273) droplets round the bar
    [RR(45, 51, 169, 89, 8), D(120, 38, 4, 4), D(132, 42, 2.5, 2.5), D(113, 48, 2, 2), D(29, 56, 4, 3),
     D(95, 93, 4, 5), D(43, 83, 3, 3), D(179, 80, 3, 2)],
    # 23  (274) the droplets spread out
    [RR(45, 52, 167, 89, 8), D(94, 46, 3, 3), D(109, 46, 2, 2), D(123, 45, 3, 3), D(129, 40, 2.5, 2.5),
     D(29, 57, 4, 4), D(41, 82, 3, 3), D(95, 96, 3, 4), D(179, 84, 3, 3), D(170, 57, 2, 2)],
    # 24  (275) the droplets drift
    [RR(45, 52, 167, 89, 8), D(93, 45, 2.5, 2.5), D(111, 48, 3, 3), D(123, 45, 3, 3), D(132, 40, 2.5, 2.5),
     D(27, 57, 3.5, 3.5), D(41, 82, 3, 3), D(95, 99, 3, 3), D(122, 93, 2, 2), D(86, 92, 2, 2), D(182, 82, 3, 3),
     D(170, 57, 3, 3)],
    # 25  (276) the droplets shrink
    [RR(45, 52, 167, 89, 8), D(93, 45, 2.5, 2.5), D(113, 48, 2.5, 2.5), D(132, 39, 2, 2), D(27, 57, 3, 3),
     D(38, 81, 2, 2), D(93, 103, 3, 4), D(86, 93, 2, 2), D(122, 93, 2, 2), D(172, 58, 3, 3), D(182, 82, 2.5, 2.5)],
    # 26  (277) the last droplets
    [RR(45, 53, 167, 89, 8), D(93, 48, 2, 2), D(113, 46, 2, 2), D(23, 57, 3, 3), D(34, 82, 2.5, 2.5),
     D(93, 103, 3, 3), D(172, 57, 3, 3), D(186, 82, 2.5, 2.5)],
    # 27  (278-333) the hold: the violet rounded bar
    [RR(45, 53, 167, 89, 8)],
    # 28  (334) the hold bar under the white glint
    [RR(45, 52, 167, 88, 8)],
    # 29  (335) the hold bar
    [RR(45, 52, 167, 88, 8)],
    # 30  (336) the hold bar
    [RR(45, 52, 167, 88, 8)],
    # 31  (337) the hold bar
    [RR(45, 52, 167, 88, 8)],
    # 32  (338) the hold bar
    [RR(45, 52, 167, 88, 8)],
    # 33  (339) the hold bar
    [RR(45, 52, 167, 88, 8)],
    # 34  (340) the hold bar
    [RR(45, 52, 167, 88, 8)],
    # 35  (341) the hold bar
    [RR(45, 52, 167, 88, 8)],
    # 36  (342) the hold bar
    [RR(45, 52, 167, 88, 8)],
    # 37  (343) the hold bar
    [RR(45, 52, 167, 88, 8)],
    # 38  (344) the hold bar
    [RR(45, 52, 167, 88, 8)],
    # 39  (345) the hold bar
    [RR(45, 52, 167, 88, 8)],
    # 40  (346) the hold bar
    [RR(45, 52, 167, 88, 8)],
    # 41  (347) the hold bar
    [RR(45, 52, 167, 88, 8)],
    # 42  (348) the hold bar
    [RR(45, 52, 167, 88, 8)],
    # 43  (349) the hold bar
    [RR(45, 52, 167, 88, 8)],
    # 44  (350) the hold bar
    [RR(45, 52, 167, 88, 8)],
    # 45  (351) the hold bar
    [RR(45, 52, 167, 88, 8)],
    # 46  (352) the hold bar
    [RR(45, 52, 167, 88, 8)],
    # 47  (353) the hold bar
    [RR(45, 52, 167, 88, 8)],
    # 48  (354) the exit: the bar swells
    [RR(39, 50, 172, 86, 9)],
    # 49  (355) swells
    [RR(32, 47, 179, 89, 9)],
    # 50  (356) swells
    [RR(30, 47, 181, 90, 9)],
    # 51  (357) at its widest
    [RR(29, 47, 184, 90, 9)],
    # 52  (358) at its widest
    [RR(29, 47, 184, 90, 9)],
    # 53  (359) at its widest
    [RR(30, 47, 183, 90, 9)],
    # 54  (360) draws back in
    [RR(34, 48, 179, 89, 9)],
    # 55  (361) draws in
    [RR(39, 49, 175, 88, 8)],
    # 56  (362) shrinks, the letters squeeze
    [RR(50, 51, 162, 82, 7)],
    # 57  (363) a small tag tilting anticlockwise
    [RRT(107, 67.5, 48, 14, 3, -3)],
    # 58  (364) a sliver
    [RRT(108, 65, 19, 5.5, 1.5, -6)],
    # 59  (365) a speck
    [RRT(107.5, 65.5, 8, 2.5, 1, -10)],
    # 60  (366)
    [],
] # end DRAWINGS_purple

DRAWINGS = [
    # 0  (251)
    [],
    # 1  (252)
    [],
    # 2  (253)
    [],
    # 3  (254)
    [],
    # 4  (255)
    [],
    # 5  (256)
    [],
    # 6  (257) a white drop in the curl
    [D(59, 43, 4, 5, 30)],
    # 7  (258) the white drop flies up left
    [D(58, 47, 5, 7, 30)],
    # 8  (259) a tall white drop at the left
    [D(57, 51, 5, 10, 20)],
    # 9  (260) the white drop lands on the slab's left end
    [P([(50, 48), (57, 45), (61, 52), (60, 65), (58, 75), (52, 74), (48, 62)]), D(59, 43, 2, 2)],
    # 10  (261) the white blot on the left end
    [P([(52, 55), (58, 52), (62, 60), (66, 75), (67, 85), (60, 88), (52, 82), (50, 68)]), D(58, 45, 2.5, 2.5),
     D(47, 86, 1, 1)],
    # 11  (262) the white blot runs down the left end
    [P([(50, 66), (55, 63), (58, 70), (62, 80), (70, 85), (73, 92), (68, 98), (60, 97), (54, 90), (50, 80)]),
     D(58, 46, 2, 2), D(53, 58, 3, 4)],
    # 12  (263) the white runs into a comma along the bottom left
    [P([(52, 67), (58, 72), (65, 78), (80, 80), (90, 85), (93, 92), (85, 98), (72, 100), (60, 96), (54, 85), (52, 75)]),
     D(53, 61, 3, 3.5), D(59, 47, 1.5, 1.5)],
    # 13  (264) the white comma curls up at its right end
    [P([(55, 82), (65, 86), (80, 85), (90, 80), (95, 73), (102, 72), (106, 80), (103, 90), (93, 98), (80, 102),
        (65, 100), (55, 92)]),
     D(53, 62, 3, 3)],
    # 14  (265) the white comma stands up into a tall S across the bar
    [P([(68, 92), (80, 89), (91, 88), (104, 79), (113, 65), (118, 52), (127, 42), (136, 45), (138, 54), (132, 63),
        (122, 72), (113, 83), (100, 92), (86, 97), (72, 96)]),
     D(54, 64, 3, 3), D(58, 83, 2.5, 2.5)],
    # 15  (266) the S hooks over to the right; white dots
    [P([(97, 79), (104, 66), (113, 52), (127, 41), (143, 39), (157, 46), (159, 55), (150, 58), (141, 52), (129, 51),
        (120, 57), (111, 71), (102, 82)]),
     D(54, 64, 3, 3), D(62, 89, 3, 3), D(78, 91, 3.5, 3)],
    # 16  (267) the hook slides to the right end
    [P([(116, 54), (125, 44), (141, 41), (157, 44), (168, 54), (170, 66), (163, 72), (154, 68), (150, 59), (141, 52),
        (129, 54), (120, 59)]),
     D(56, 63, 3, 3), D(59, 85, 2, 2), D(63, 90, 3, 3), D(84, 89, 3, 3)],
    # 17  (268) the hook shrinks onto the right end
    [P([(146, 48), (152, 42), (162, 41), (170, 47), (171, 58), (168, 70), (163, 78), (158, 72), (160, 62), (156, 52),
        (150, 50)]),
     D(57, 65, 2.5, 2.5), D(63, 85, 2, 2), D(66, 91, 2.5, 2.5), D(85, 90, 2.5, 2.5)],
    # 18  (269) the white gathers into a blob at the right end
    [P([(160, 70), (166, 68), (170, 74), (170, 85), (165, 91), (157, 91), (154, 86), (158, 80)]), D(144, 46, 3, 2.5),
     D(63, 88, 2, 2), D(75, 88, 2, 2), D(86, 89, 2, 2)],
    # 19  (270) the white blob sinks to the bottom right corner
    [D(161, 85, 8, 7, -20), D(146, 46, 3, 2.5), D(166, 67, 2, 2), D(66, 88, 2, 2)],
    # 20  (271) the white blob shrinks
    [D(163, 86, 6, 5), D(165, 70, 2.5, 2.5), D(145, 43, 2.5, 2.5), D(68, 89, 2, 2)],
    # 21  (272) a white blot at the bottom right
    [D(150, 87, 6, 4), D(157, 83, 3, 3), D(144, 46, 2, 2)],
    # 22  (273) two white dots left
    [D(144, 85, 3, 3), D(165, 63, 2, 2)],
    # 23  (274) one white dot
    [D(144, 84, 3, 3)],
    # 24  (275) one white dot
    [D(144, 83, 3, 3)],
    # 25  (276) a white speck
    [D(142, 81, 2, 2)],
    # 26  (277) a white speck
    [D(142, 80, 1.5, 1.5)],
    # 27  (278)
    [],
    # 28  (334) a white glint curls in over the bar's top left corner
    [S([(44, 49), (47, 47), (51, 48)], [0.8, 1.5, 0.8])],
    # 29  (335) it lengthens along the corner
    [S([(46, 49), (52, 48), (58, 49), (61, 52)], [0.8, 2.0, 2.0, 0.8])],
    # 30  (336) it bends down into a bracket; a white drop at the bottom left corner
    [S([(51, 48), (57, 47), (63, 49), (67, 53), (68, 58)], [0.8, 2.5, 3.0, 2.5, 1.0]), D(44, 84, 3, 1.5)],
    # 31  (337) the bracket swings down; the bottom drop stretches along the edge
    [S([(54, 49), (62, 52), (67, 57), (70, 62)], [1.0, 2.5, 2.5, 1.0]),
     S([(48, 84), (54, 83), (60, 82)], [0.8, 2.0, 0.8])],
    # 32  (338) the white bracket and the bottom drop meet in a white cross on the bar's left
    [S([(57, 50), (60, 56), (64, 62), (68, 68), (71, 72)], [1.0, 3.0, 3.0, 3.0, 1.5]),
     S([(52, 86), (58, 83), (64, 78), (68, 73)], [1.5, 3.0, 3.0, 1.0])],
    # 33  (339) the cross slides down; its right leg sweeps along the bottom
    [S([(59, 48), (62, 56), (65, 66), (66, 74), (76, 82), (88, 85), (92, 82)], [1.0, 2.5, 3.0, 3.0, 3.0, 3.0, 1.5]),
     S([(54, 86), (60, 82), (65, 76)], [1.5, 3.0, 1.0])],
    # 34  (340) the white runs down and right along the bottom
    [S([(62, 61), (65, 70), (70, 78), (80, 83), (92, 85), (95, 82)], [1.0, 3.0, 3.0, 3.5, 3.0, 1.5]),
     S([(58, 84), (62, 79), (66, 72)], [1.5, 3.0, 1.0])],
    # 35  (341) a white comma along the bottom
    [S([(64, 68), (70, 78), (80, 84), (92, 86), (99, 84)], [1.0, 3.0, 3.5, 3.0, 1.5])],
    # 36  (342) the comma whips up into a white C over the letters
    [S([(92, 49), (84, 51), (80, 57), (79, 66), (80, 74), (86, 81), (96, 82), (102, 78)],
       [1.0, 3.0, 3.0, 3.0, 3.0, 3.5, 3.0, 1.5])],
    # 37  (343) the C widens
    [S([(94, 51), (84, 51), (77, 56), (75, 65), (77, 74), (84, 82), (96, 85), (104, 82)],
       [1.0, 3.0, 3.0, 3.0, 3.0, 3.5, 3.0, 1.5])],
    # 38  (344) the C breaks into a cap at the top and a blob at the bottom
    [S([(80, 52), (88, 50), (94, 53)], [1.0, 3.0, 1.0]), S([(90, 84), (98, 83), (104, 80), (108, 76)], [1.5, 3.5, 3.0, 1.0])],
    # 39  (345) it flips into a ) and travels right
    [S([(86, 51), (96, 50), (104, 54), (106, 60), (107, 68), (106, 78), (104, 84), (98, 90)],
       [1.0, 3.0, 3.0, 3.0, 3.0, 3.0, 2.5, 1.0])],
    # 40  (346) the ) curls into a white hook with a small arm
    [S([(86, 52), (94, 52), (100, 54), (106, 58), (108, 66), (108, 74), (106, 80)], [1.0, 2.5, 3.0, 3.0, 3.0, 3.0, 1.5]),
     S([(108, 66), (112, 62), (118, 58), (121, 56)], [2.0, 2.5, 2.0, 1.0])],
    # 41  (347) a white Y over the middle of the bar
    [S([(96, 50), (102, 56), (108, 63), (110, 70), (110, 80)], [1.0, 3.0, 3.0, 3.0, 1.5]),
     S([(124, 52), (118, 57), (112, 64)], [1.0, 3.0, 2.0])],
    # 42  (348) the Y opens into an arc over the top and a C under it
    [S([(116, 52), (126, 49), (136, 51), (142, 56)], [1.0, 3.0, 3.0, 1.0]),
     S([(108, 54), (105, 62), (107, 72), (114, 80), (120, 84)], [1.0, 3.0, 3.0, 3.0, 1.0])],
    # 43  (349) the white flings to the right end as a ) and fades from the middle
    [S([(150, 50), (158, 52), (164, 58), (166, 66), (164, 74), (160, 78)], [1.0, 3.0, 3.0, 3.0, 2.5, 1.0]),
     S([(110, 60), (113, 70), (120, 78), (130, 82), (136, 81)], [1.0, 2.5, 3.0, 2.5, 1.0]), D(134, 51, 2, 2)],
    # 44  (350) the white ) at the right end with a swoosh under the last letters
    [S([(156, 60), (160, 66), (162, 73), (160, 80), (156, 84)], [1.0, 3.0, 3.5, 3.0, 1.0]),
     S([(123, 81), (130, 84), (138, 85), (144, 83)], [1.0, 3.0, 3.0, 1.0])],
    # 45  (351) the ) and the swoosh join into one hook round the right end
    [S([(157, 57), (162, 63), (164, 71), (162, 78), (154, 82), (140, 82), (127, 80)], [1.0, 2.5, 3.0, 3.0, 3.0, 2.0, 1.0]),
     D(151, 51, 2, 2), D(136, 53, 1.5, 1.5)],
    # 46  (352) the hook breaks into drops
    [S([(162, 52), (164, 58), (163, 66)], [3.0, 3.0, 1.5]), D(162, 74, 3, 3), D(156, 83, 4, 2.5, -20),
     D(136, 85, 2, 1.5), D(137, 51, 1.5, 1.5)],
    # 47  (353) a white curl and two drops at the right end
    [S([(156, 53), (162, 56), (166, 62), (166, 67)], [1.0, 3.0, 2.5, 1.0]), D(164, 72, 2, 3), D(158, 80, 3, 2.5)],
    # 48  (354) the drops scatter off the right end
    [D(160, 51, 4, 3), D(167, 64, 1.5, 1.5), D(170, 66, 2, 1), D(166, 76, 3, 2.5, -40), D(157, 83, 3, 2.5)],
    # 49  (355)
    [],
    # 50  (356)
    [],
    # 51  (357)
    [],
    # 52  (358)
    [],
    # 53  (359)
    [],
    # 54  (360)
    [],
    # 55  (361)
    [],
    # 56  (362)
    [],
    # 57  (363)
    [],
    # 58  (364)
    [],
    # 59  (365)
    [],
    # 60  (366)
    [],
] # end DRAWINGS

DRAWINGS_front = [
    # 0  (251)
    [],
    # 1  (252)
    [],
    # 2  (253)
    [],
    # 3  (254)
    [],
    # 4  (255)
    [],
    # 5  (256)
    [],
    # 6  (257)
    [],
    # 7  (258)
    [],
    # 8  (259)
    [],
    # 9  (260)
    [],
    # 10  (261)
    [],
    # 11  (262)
    [],
    # 12  (263)
    [],
    # 13  (264)
    [],
    # 14  (265)
    [],
    # 15  (266)
    [],
    # 16  (267)
    [],
    # 17  (268)
    [],
    # 18  (269)
    [],
    # 19  (270)
    [],
    # 20  (271)
    [],
    # 21  (272)
    [],
    # 22  (273)
    [],
    # 23  (274)
    [],
    # 24  (275)
    [],
    # 25  (276)
    [],
    # 26  (277)
    [],
    # 27  (278)
    [],
    # 28  (334)
    [],
    # 29  (335)
    [],
    # 30  (336)
    [],
    # 31  (337)
    [],
    # 32  (338)
    [],
    # 33  (339)
    [],
    # 34  (340)
    [],
    # 35  (341)
    [],
    # 36  (342)
    [],
    # 37  (343)
    [],
    # 38  (344)
    [],
    # 39  (345)
    [],
    # 40  (346)
    [],
    # 41  (347)
    [],
    # 42  (348)
    [],
    # 43  (349)
    [],
    # 44  (350)
    [],
    # 45  (351)
    [],
    # 46  (352)
    [],
    # 47  (353)
    [],
    # 48  (354)
    [],
    # 49  (355)
    [],
    # 50  (356)
    [],
    # 51  (357)
    [],
    # 52  (358)
    [],
    # 53  (359)
    [],
    # 54  (360)
    [],
    # 55  (361)
    [],
    # 56  (362)
    [],
    # 57  (363)
    [],
    # 58  (364)
    [],
    # 59  (365)
    [],
    # 60  (366)
    [],
] # end DRAWINGS_front

ORDER = ["DRAWINGS_purple", "DRAWINGS_gloss", "DRAWINGS", "DRAWINGS_front"]   # back to front
COLOURS = {"DRAWINGS_purple": "#b45ee8", "DRAWINGS": "#ffffff", "DRAWINGS_front": "#b45ee8", "DRAWINGS_gloss": "#f2a6fb"}
OPACITY_gloss = 0.65   # the pink light is see-through
STYLE = "flat"
TITLES = [{"text": "CON ESTILO", "cx": 106, "cy": 70, "size_px": 13.5, "colour": "#ffffff", "t_in": 10.72,
           "t_out": 14.5, "front": True}]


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

_P = DRAWINGS_purple
DRAWINGS_gloss = _gloss({
    # the pink light on the bar's left end as it squares off (264-269)
    264: GB(_at(_P, 264), None, 50), 265: GB(_at(_P, 265), None, 65), 266: GB(_at(_P, 266), None, 95),
    267: GB(_at(_P, 267), None, 95), 268: GB(_at(_P, 268), None, 95), 269: GB(_at(_P, 269), None, 120),
    270: [],
    # the pink light that runs along the bar with the white flourish (339-347), left to right
    339: GB(_at(_P, 339), None, 60), 340: GB(_at(_P, 340), None, 72), 341: GB(_at(_P, 341), None, 78),
    342: GB(_at(_P, 342), None, 110), 343: GB(_at(_P, 343), None, 130), 344: GB(_at(_P, 344), None, 150),
    345: GB(_at(_P, 345), 110, None), 346: GB(_at(_P, 346), 135, None), 347: GB(_at(_P, 347), 150, None),
})

# soft edges: each gloss band fades out at both sides, as the reference's light does
GRADIENT_gloss = ([(0.0, "#f2a6fb", 0.0), (0.5, "#f2a6fb", 1.0), (1.0, "#f2a6fb", 0.0)], 0.0)
