"""52589536 E05 (Redes: cuadrado magenta Telegram, black, TOP LEFT quadrant), drawing by drawing, read by eye off the
grid and written by hand. Sim px. --box 30,20,290,170. 24 fps, a new drawing every frame; video 12.96-16.83 s.
STATUS: done -- 44 entries: the flame entrance 311-328 on ones, the tilted square resting 329-338 (one drawing, the
slight jitter ignored), the turn upright and the bar flipping out 339-350 on ones, the hold 352-388 (one drawing, read
at 352 and checked at 370 and 386; 351 between), the swell 389-392 (392 held to 396), the shrink 397-403, empty from 404.
Read at 1.5-2.2x grid crops; checked with the red outline on the reference; accepted at about +-5 px.
What happens: two violet flame licks rise at x ~82-126 from y ~158 (311-312), join with a curling top while a third
flame rises at x ~185-215 (313-316), the licks join under a flat top edge (317), a flaming square with licks swirling
at its left and hanging under it (318-319), the square sets with the Telegram glyph, trailing licks and drips
(320-322), tips and slides left (323-328) and rests tilted ~27 deg at x ~40-125, y ~46-128 (329-338). At 339-344 it
turns upright at x ~72-139, y ~55-116 while a pink-lilac slab flips out from behind it (340), swings out to the right
(341) and straightens into the bar x ~139-261, y ~60-93 with the lower blob-bar x ~139-215, y ~98-115 (342-345); round
splatter blobs swell on the bars' edges (346-352) while a thin white line runs along the top and frames the bar's
right end (344-350). Exit: the square and bars swell (389-396), shrink (397-399), a small tilted square and bar
(400), a sliver (401), a dash (402), a speck (403); gone at 404.
The LIST is about right on the places; corrections: the square does not straighten at 14.29 -- it rests tilted at the
far top left 329-338 (13.71-14.08) and turns upright 339-344 (14.13-14.33) as the bar flips out (340 = 14.17); the
bar's top is at y ~180-279 in 1080p (not 185-310) and the lower blob-bar at y ~294-345 (not 310-370); the splatter
blobs cycle round the bars all through the hold (not only at the entrance); the swell is 389-396 (16.21-16.5), the
shrink 397-403, gone at 404 (16.83).
Lists (back to front): DRAWINGS_bar (#d880f5, the pink-lilac bar, blob-bar and splatter), DRAWINGS (#c040e8, the
flames and the magenta-violet square, the Telegram glyph a round hole for the Flip logo), DRAWINGS_white (#ffffff, the
thin white line along the bar).
Text (TITLES, front): «THERESA HALE» white brush caps with a dark purple shadow, x ~144-255, cap y ~68-83, centre
(199,76), from 341 (14.208 s); «blogger» dark purple lowercase, x ~161-195, centre (178,105), x-height ~7, pops in
342-344 (from 14.25 s); both shrink out with the bar to 402 (gone 16.75 s).
Not captured: the white inner edges of the flames and the glowing white rim of the square (body), the soft violet
glow round the square and the flames, the slight see-through of the bars, the looping splatter blobs and the white
drops of the hold (one drawing, the 352 splatter), the white line under the blob-bar at 352 (kept as a dash only),
the slight bob of the hold."""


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


FRAMES = [311, 312, 313, 314, 315, 316, 317, 318, 319, 320, 321, 322, 323, 324, 325, 326, 327, 328, 329, 339, 340, 341, 342, 343, 344, 345, 346, 347, 348, 349, 350, 352, 389, 390, 391, 392, 397, 398, 399, 400, 401, 402, 403, 404]
TIMES = [round(f / 24.0, 4) for f in FRAMES]

DRAWINGS_bar = [
    # 0  (311)
    [],
    # 1  (312)
    [],
    # 2  (313)
    [],
    # 3  (314)
    [],
    # 4  (315)
    [],
    # 5  (316)
    [],
    # 6  (317)
    [],
    # 7  (318)
    [],
    # 8  (319)
    [],
    # 9  (320)
    [],
    # 10  (321)
    [],
    # 11  (322)
    [],
    # 12  (323)
    [],
    # 13  (324)
    [],
    # 14  (325)
    [],
    # 15  (326)
    [],
    # 16  (327)
    [],
    # 17  (328)
    [],
    # 18  (329)
    [],
    # 19  (339)
    [],
    # 20  (340) a pink-lilac slab flips out tilted behind the square
    [RQ([(110, 54), (131, 48), (135, 79), (115, 84)], 2)],
    # 21  (341) the slab swings out to the right, round blobs under it
    [RQ([(122, 55), (189, 46), (192, 77.5), (128, 88)], 2), D(160, 84, 6, 5), D(172, 83, 6, 5)],
    # 22  (342) the bar nearly straight, the lower blob-bar out
    [RQ([(128, 57), (221, 50.5), (224.5, 81), (132, 89)], 2), RQ([(132, 91), (191, 88), (193, 108), (134, 111)], 2)],
    # 23  (343)
    [RQ([(134, 59.5), (238, 54), (240, 83), (136, 88)], 2), RQ([(135, 93.5), (209.5, 92), (209.5, 110.5), (135, 112)], 2), D(203, 112, 3, 3)],
    # 24  (344) the bar straight, the lower blob-bar under it
    [RQ([(139, 59), (248.5, 57.5), (248.5, 89), (139, 90)], 2), RQ([(139, 94), (214, 95), (214, 111.5), (139, 112.5)], 2)],
    # 25  (345)
    [RQ([(138, 59.5), (253.5, 58.5), (253.5, 91), (138, 91.5)], 2), RQ([(138, 96), (214, 96), (214, 112.5), (138, 113.5)], 2), D(202.5, 114.5, 3, 3)],
    # 26  (346) splatter blobs start to swell on its edges
    [RQ([(138, 59.5), (257.5, 59.5), (257.5, 92), (138, 93)], 2), D(169, 58, 6, 4),
     RQ([(138, 98), (214, 98), (214, 113), (138, 114.5)], 2), D(195, 116, 4, 4)],
    # 27  (347)
    [RQ([(139, 59.5), (259, 59.5), (259, 93), (139, 93)], 2), D(169, 57, 11, 4),
     RQ([(139, 98), (214, 98), (214, 114.5), (139, 115.5)], 2), D(197.5, 116.5, 5, 4), D(205, 115, 3, 3)],
    # 28  (348) a round blob swells on the bar's top, another under the blob-bar
    [RQ([(139, 60), (260, 60), (260, 92.5), (139, 92.5)], 2), D(168, 58, 10, 6),
     RQ([(139, 95), (214, 96), (214, 114), (139, 115)], 2), D(202, 116, 8, 5)],
    # 29  (349)
    [RQ([(139, 60), (260, 60), (260, 93.5), (139, 93.5)], 2), D(152.5, 58.5, 6, 5), D(165, 55, 7.5, 7.5), D(177.5, 58.5, 4, 3),
     RQ([(139, 96), (214, 97.5), (214, 113.5), (139, 113.5)], 2), D(200, 119, 10, 6), D(190, 118, 5, 4)],
    # 30  (350) splatter blobs on both edges
    [RQ([(139, 60.5), (261, 60.5), (261, 93), (139, 93)], 2), D(150, 57, 5, 4), D(166, 56, 9, 8), D(177.5, 59.5, 5, 4),
     D(235, 57, 3, 3), D(247.5, 58, 4, 3), D(259, 80, 4, 6),
     RQ([(139, 98), (215, 99), (215, 114.5), (139, 115.5)], 2), D(197, 119, 10, 5)],
    # 31  (352) the hold: the bar and blob-bar with round splatter on their edges
    [RQ([(139, 59.5), (261, 60.5), (261, 93), (139, 93)], 2), D(157.5, 50.5, 7.5, 7.5), D(172.5, 54.5, 6, 6), D(147.5, 56.5, 4, 4),
     D(160, 56, 12, 5), D(230, 55.5, 3, 3), D(245, 56.5, 5, 5), D(257, 64, 7, 6), D(260, 85, 6, 7), D(254, 92, 5, 4),
     RQ([(139, 98), (216, 98), (216, 114.5), (139, 115.5)], 2), D(195, 120.5, 6, 6), D(207.5, 110.5, 5, 5),
     D(212.5, 100.5, 5, 4), D(202.5, 123, 4, 4)],
    # 32  (389) the bar stretches
    [RQ([(136.5, 58), (267.5, 58), (267.5, 93.5), (136.5, 94.5)], 2), RQ([(136.5, 99), (219, 99), (219, 117.5), (136.5, 118.5)], 2),
     D(192.5, 125, 1.5, 1.5), D(200, 120, 2.5, 2.5), D(205, 114.5, 1.5, 1.5)],
    # 33  (390)
    [RQ([(134.5, 57), (273.5, 57), (273.5, 93.5), (134.5, 94.5)], 2), RQ([(134.5, 99), (220.5, 99), (220.5, 119), (134.5, 120)], 2),
     D(191.5, 131, 1.5, 1.5), D(199, 120, 2.5, 2.5)],
    # 34  (391)
    [RQ([(133, 57), (275, 57), (275, 93.5), (133, 94.5)], 2), RQ([(133, 99), (221, 99), (221, 120), (133, 120)], 2),
     D(191, 131.5, 1.5, 1.5), D(193.5, 122.5, 2.5, 2.5)],
    # 35  (392)
    [RQ([(131.5, 56), (276, 56), (276, 94.5), (131.5, 96)], 2), RQ([(131.5, 99), (222.5, 99), (222.5, 120), (131.5, 121)], 2),
     D(192.5, 121.5, 2.5, 2.5), D(208, 122.5, 2.5, 2.5), D(189.5, 130.5, 1.5, 1.5)],
    # 36  (397)
    [RQ([(133, 61), (270, 61), (270, 91), (133, 91)], 2), RQ([(133, 96), (222, 96), (222, 119), (133, 119)], 2)],
    # 37  (398)
    [RQ([(135, 61), (267, 61), (267, 94), (135, 94)], 2), RQ([(135, 99), (219, 99), (219, 119), (135, 119)], 2)],
    # 38  (399)
    [RQ([(138, 61), (258, 63), (258, 93), (138, 93)], 2), RQ([(138, 96), (212, 96), (212, 116), (138, 116)], 2)],
    # 39  (400)
    [RQ([(153, 73), (227, 83), (223, 97), (150, 91)], 2), RQ([(155, 93), (197, 98), (195, 106), (153, 101)], 1.5)],
    # 40  (401)
    [RQ([(163, 81), (191, 86), (190, 92), (162, 88)], 1.5)],
    # 41  (402)
    [S([(166, 85), (181, 88)], [2.5, 1.5])],
    # 42  (403)
    [],
    # 43  (404)
    [],
] # end DRAWINGS_bar

DRAWINGS = [
    # 0  (311) two small violet flame licks at the quadrant's lower left
    [P([(90, 134), (93, 142), (97, 150), (96, 157), (82, 157), (81, 150), (85, 143)]),
     P([(120, 128), (124, 138), (126, 150), (124, 159), (108, 159), (107, 150), (112, 142), (117, 140)])],
    # 1  (312) two violet flame licks rise at the quadrant's lower left
    [P([(98, 102), (100, 110), (97, 120), (99, 130), (97, 145), (95, 157), (84, 157), (82, 148), (85, 135), (83, 122), (88, 112)]),
     P([(125, 107), (127, 118), (124, 130), (127, 145), (124, 157), (107, 157), (106, 148), (110, 138), (113, 125), (117, 115), (120, 122)])],
    # 2  (313) they join at the top; a small flame at the right
    [P([(80, 158), (79, 140), (82, 125), (84, 110), (90, 100), (97, 86), (99, 95), (96, 104), (104, 102), (112, 100), (118, 99), (124, 97), (131, 97), (128, 104), (126, 118), (128, 135), (126, 158), (115, 158), (113, 140), (110, 125), (106, 140), (104, 158)]),
     P([(190, 162), (192, 152), (196, 148), (198, 155), (202, 145), (205, 153), (210, 150), (213, 162)])],
    # 3  (314) the cluster grows a curling top; a drop and the right flame rise
    [P([(80, 157), (79, 135), (82, 115), (88, 105), (96, 100), (105, 90), (112, 80), (118, 75), (126, 74), (133, 77), (144, 84), (146, 92), (142, 100), (136, 97), (132, 95), (130, 105), (131, 125), (128, 140), (126, 157), (112, 157), (110, 135), (106, 125), (102, 140), (100, 157)]),
     S([(154, 132), (154, 140), (154, 147)], [0.5, 2, 2.5]),
     P([(188, 160), (186, 148), (190, 140), (194, 132), (197, 140), (200, 125), (205, 135), (210, 128), (212, 145), (214, 160)])],
    # 4  (315)
    [P([(80, 158), (79, 135), (83, 115), (92, 103), (102, 97), (112, 90), (122, 80), (130, 70), (137, 58), (141, 62), (138, 72), (146, 70), (152, 72), (155, 82), (152, 92), (145, 95), (138, 100), (140, 120), (137, 140), (134, 158), (122, 158), (118, 140), (112, 125), (106, 140), (102, 158)]),
     S([(154, 120), (154, 135), (154, 152)], [0.5, 2.5, 3]),
     P([(184, 158), (182, 140), (186, 125), (187, 105), (192, 115), (196, 105), (198, 120), (205, 112), (210, 125), (213, 145), (212, 160)])],
    # 5  (316) the licks tower up, the top one curls right; the right flame grows
    [P([(80, 150), (78, 120), (80, 100), (88, 90), (96, 88), (104, 90), (108, 80), (118, 68), (124, 58), (130, 55), (138, 60), (150, 62), (160, 62), (166, 66), (164, 74), (158, 78), (152, 74), (147, 80), (150, 95), (153, 110), (158, 130), (160, 148), (156, 152), (150, 140), (146, 120), (142, 105), (136, 98), (130, 110), (124, 125), (120, 140), (118, 157), (112, 150), (110, 130), (104, 115), (100, 125), (98, 148), (92, 140), (88, 125), (84, 140), (82, 150)]),
     P([(182, 95), (188, 98), (192, 100), (196, 92), (202, 108), (208, 120), (214, 135), (217, 150), (214, 160), (205, 160), (200, 150), (194, 140), (186, 125), (181, 110)])],
    # 6  (317) the flames join under a flat top: the square's top edge forms
    [P([(78, 150), (76, 115), (80, 90), (86, 80), (94, 76), (100, 82), (106, 90), (112, 78), (118, 62), (122, 54), (150, 52), (186, 53), (190, 60), (186, 68), (184, 85), (192, 90), (200, 100), (206, 115), (210, 135), (212, 160), (203, 160), (198, 145), (192, 130), (186, 140), (182, 160), (172, 150), (170, 125), (164, 110), (158, 130), (155, 155), (148, 150), (146, 125), (140, 110), (130, 120), (126, 150), (120, 160), (114, 145), (110, 120), (104, 140), (100, 152), (92, 135), (88, 120), (84, 140), (82, 150)])],
    # 7  (318) a flaming square with licks swirling at its left and hanging under it
    [P([(84, 100), (86, 92), (92, 88), (100, 86), (108, 90), (118, 90), (127, 56), (160, 55), (193, 57), (196, 75), (200, 95), (204, 115), (206, 135), (208, 158), (200, 158), (197, 140), (192, 125), (186, 140), (184, 150), (178, 135), (172, 122), (162, 118), (150, 112), (140, 108), (130, 115), (126, 140), (122, 152), (116, 140), (115, 118), (108, 108), (100, 112), (92, 120), (86, 115)])],
    # 8  (319)
    [P([(84, 100), (88, 90), (98, 86), (110, 88), (120, 85), (124, 56), (158, 54), (192, 56), (194, 80), (196, 105), (200, 120), (206, 135), (207, 150), (202, 152), (196, 135), (190, 128), (170, 128), (150, 126), (132, 124), (120, 122), (110, 118), (100, 122), (90, 118), (85, 110)])],
    # 9  (320) the square sets with the Telegram glyph, licks trailing at its left, drips under it
    [RQ([(127, 54), (193, 54), (193, 109), (127, 110)], 3),
     S([(128, 70), (112, 66), (98, 70), (86, 78)], [4, 3, 2, 0.8]), S([(128, 84), (110, 86), (96, 96)], [4, 2.5, 0.8]),
     S([(126, 98), (114, 104), (106, 112)], [3, 2, 0.6]), S([(124, 108), (123, 126), (123, 139)], [3, 2, 1]),
     S([(200, 108), (202, 130), (203, 156)], [3, 1.8, 1]), HD(161, 85, 18, 18)],
    # 10  (321)
    [RQ([(120, 55), (190, 55), (192, 113), (121, 114)], 3),
     S([(122, 76), (108, 74), (96, 78), (88, 84)], [3.5, 2.5, 1.5, 0.6]), S([(122, 92), (108, 96), (98, 106)], [3.5, 2, 0.6]),
     S([(192, 98), (196, 104)], [2.5, 1]), HD(157, 83, 18, 18)],
    # 11  (322)
    [RQ([(122, 56), (187, 54), (189, 114), (122, 115)], 3),
     S([(124, 72), (110, 68), (98, 72)], [3, 2, 0.8]), S([(124, 80), (108, 84), (96, 92)], [3, 2, 0.8]),
     S([(122, 95), (110, 100), (102, 108)], [2.5, 1.5, 0.6]), HD(154, 82.5, 18, 18)],
    # 12  (323) the square starts to tilt and slide left
    [RQ([(117.5, 57.5), (182.5, 53), (186, 114), (120, 117)], 3),
     S([(120, 75), (108, 78), (100, 85)], [2.5, 1.5, 0.6]), S([(120, 95), (110, 100), (104, 108)], [2, 1.2, 0.5]),
     HD(150, 84, 18, 18)],
    # 13  (324)
    [RQ([(110, 57.5), (174, 53), (180, 112.5), (114, 118)], 3), HD(142.5, 85.5, 18, 18)],
    # 14  (325)
    [RQ([(95, 62), (159, 51), (169, 109), (103, 118)], 3), HD(131, 85.5, 18, 18)],
    # 15  (326) it tips further as it slides left
    [RQ([(67, 68), (128, 48), (143, 103), (83, 120)], 3), HD(105, 85, 17, 17)],
    # 16  (327)
    [RQ([(53, 70), (113, 48), (135, 101), (73, 122)], 3), HD(93, 85, 17, 17)],
    # 17  (328)
    [RQ([(46, 72), (104, 47), (128, 101), (69, 125)], 3), HD(86, 85, 17, 17)],
    # 18  (329) it rests tilted ~27 deg at the top left, held to 338 (the slight jitter ignored)
    [RQ([(40, 74), (98, 46), (125, 101), (65, 128)], 3), HD(81, 87, 17, 17)],
    # 19  (339) it starts to turn back upright
    [RQ([(43, 74), (98, 49), (125, 105), (65, 127)], 3), HD(84, 88, 17, 17)],
    # 20  (340) it turns upright as the bar flips out from behind it
    [RQ([(48, 67), (118, 48), (129, 103), (65, 123)], 3), HD(87, 84.5, 17, 17)],
    # 21  (341)
    [RQ([(59.5, 63), (123, 51), (133.5, 108.5), (68.5, 119.5)], 3), HD(96, 84.5, 17, 17)],
    # 22  (342)
    [RQ([(66, 57), (130, 52.5), (135.5, 114), (72, 117)], 3), HD(100.5, 84.5, 17, 17)],
    # 23  (343)
    [RQ([(71, 57), (135.5, 54), (138, 113), (73, 116)], 3), HD(103, 84.5, 17, 17)],
    # 24  (344) upright
    [RQ([(71, 56), (136, 55), (139, 115), (72.5, 116)], 3), HD(103.5, 84, 17, 17)],
    # 25  (345)
    [RQ([(72.5, 56), (137.5, 55), (139, 115), (74, 116)], 3), HD(104, 83.5, 17, 17)],
    # 26  (346)
    [RQ([(72.5, 55.5), (138.5, 54.5), (139, 116), (72.5, 116)], 3), HD(105, 83.5, 17, 17)],
    # 27  (347)
    [RQ([(72.5, 55.5), (138.5, 54.5), (139, 115.5), (73.5, 115.5)], 3), HD(106, 83.5, 17, 17)],
    # 28  (348)
    [RQ([(72.5, 56), (138.5, 55), (139, 116), (73.5, 116)], 3), HD(106, 84, 17, 17)],
    # 29  (349)
    [RQ([(73.5, 56), (138.5, 55), (139, 116), (74, 116)], 3), HD(106, 83.5, 17, 17)],
    # 30  (350)
    [RQ([(72.5, 56), (138.5, 55), (139, 116), (73.5, 116)], 3), HD(106, 84.5, 17, 17)],
    # 31  (352) the hold, to 388 (351 between; the looping splatter and the slight bob ignored)
    [RQ([(72.5, 55.5), (138.5, 54.5), (139, 115.5), (73.5, 115.5)], 3), HD(106, 83.5, 17, 17)],
    # 32  (389) exit: the square swells (the splatter now only scattered drops)
    [RQ([(63.5, 52.5), (134.5, 52.5), (136, 119), (64.5, 118.5)], 3), HD(99, 83, 19.5, 19.5),
     D(167, 41, 1.5, 1.5)],
    # 33  (390)
    [RQ([(56, 50.5), (133, 50), (133, 120), (57, 120)], 3), HD(93.5, 83, 20, 20), D(170, 30.5, 1.5, 1.5)],
    # 34  (391)
    [RQ([(54, 50.5), (132, 49), (132, 120), (54, 120)], 3), HD(92.5, 83, 20, 20)],
    # 35  (392) biggest
    [RQ([(53, 50.5), (130.5, 49), (131.5, 122.5), (54, 119)], 3), HD(92, 83, 20, 20)],
    # 36  (397) starting to shrink (392 held to 396)
    [RQ([(55, 49), (133, 49), (133, 121), (57, 119)], 3), HD(93, 81, 20, 20)],
    # 37  (398)
    [RQ([(63, 51), (135, 51), (133, 119), (63, 117)], 3), HD(97, 82, 18, 18)],
    # 38  (399)
    [RQ([(77, 53), (140, 53), (138, 113), (75, 111)], 3), HD(107, 81, 15, 15)],
    # 39  (400) a small tilted square and bar
    [RQ([(117, 61), (155, 66), (150, 101), (112, 96)], 2), HD(132, 81, 7, 7)],
    # 40  (401) a tilted sliver
    [RQ([(152, 77), (164, 79), (162, 91), (150, 89)], 2), HD(157, 84, 3, 3)],
    # 41  (402) a dash
    [D(166, 85, 3, 3)],
    # 42  (403) a speck; gone at 404
    [D(173.5, 86.5, 3.5, 1.5, 10)],
    # 43  (404)
    [],
] # end DRAWINGS

DRAWINGS_white = [
    # 0  (311)
    [],
    # 1  (312)
    [],
    # 2  (313)
    [],
    # 3  (314)
    [],
    # 4  (315)
    [],
    # 5  (316)
    [],
    # 6  (317)
    [],
    # 7  (318)
    [],
    # 8  (319)
    [],
    # 9  (320)
    [],
    # 10  (321)
    [],
    # 11  (322)
    [],
    # 12  (323)
    [],
    # 13  (324)
    [],
    # 14  (325)
    [],
    # 15  (326)
    [],
    # 16  (327)
    [],
    # 17  (328)
    [],
    # 18  (329)
    [],
    # 19  (339)
    [],
    # 20  (340)
    [],
    # 21  (341)
    [],
    # 22  (342)
    [],
    # 23  (343)
    [],
    # 24  (344) a thin white line runs along the bar's top
    [S([(165, 57.5), (182, 57.5)], [0.8, 0.8])],
    # 25  (345)
    [S([(175, 57.5), (200, 57.5)], [0.8, 0.8])],
    # 26  (346)
    [S([(189, 57), (225, 57)], [0.8, 0.8])],
    # 27  (347)
    [S([(207, 56.5), (265, 56.5)], [0.8, 0.8])],
    # 28  (348) the thin white line frames the bar's right end
    [S([(239, 57.5), (265, 57.5), (265, 97.5), (242.5, 97.5)], [1, 1, 1, 1])],
    # 29  (349)
    [S([(220, 116), (220, 98.5), (265, 98.5), (265, 82)], [1, 1, 1, 1])],
    # 30  (350)
    [S([(220, 99), (220, 116), (190, 116)], [1, 1, 1])],
    # 31  (352)
    [S([(157.5, 116.5), (180, 116.5)], [0.8, 0.8])],
    # 32  (389)
    [],
    # 33  (390)
    [],
    # 34  (391)
    [],
    # 35  (392)
    [],
    # 36  (397)
    [],
    # 37  (398)
    [],
    # 38  (399)
    [],
    # 39  (400)
    [],
    # 40  (401)
    [],
    # 41  (402)
    [],
    # 42  (403)
    [],
    # 43  (404)
    [],
] # end DRAWINGS_white


ORDER = ["DRAWINGS_bar", "DRAWINGS", "DRAWINGS_white"]   # back to front
COLOURS = {"DRAWINGS_bar": "#d880f5", "DRAWINGS": "#c040e8", "DRAWINGS_white": "#ffffff"}
STYLE = "flat"
TITLES = [
    {"text": "THERESA HALE", "cx": 200.5, "cy": 76, "size_px": 13, "colour": "#ffffff", "t_in": 14.208,
     "t_out": 16.75, "front": True},
    {"text": "blogger", "cx": 178, "cy": 105, "size_px": 10, "colour": "#6a2a98", "t_in": 14.25,
     "t_out": 16.75, "front": True},
]

# The «Tu logo» slot over the Telegram glyph hole in the square during the hold (ref_pack.logo): centre and side in sim px, times in s.
LOGOS = [{"cx": 106.5, "cy": 84.5, "size": 30, "t_in": 14.4167, "t_out": 16.2083}]
