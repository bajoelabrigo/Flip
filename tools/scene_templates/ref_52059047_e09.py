"""52059047 E09 (Tercio inferior: barra azul lavanda, «USE ANY / FONTS», top left over the purple smoke), drawing by
drawing, read by eye off the grid and written by hand. Sim px. --box 50,15,265,160. 25 fps, video 19.88-24.32 s.
STATUS: done -- 35 entries: the entry 497-507 on ones (508 held from 507), 509-515 on ones, the settling bar at 517,
519, 521 (516, 518, 520 held), the drops dying out at 523, 525, 528, the hold 530-596 (one drawing, read at 560), the
exit 597-607 (600 and 602 held), empty from 608. Read at 2-5x grid crops; every drawing checked with the red outline
on the reference (cl.sh); accepted at about +-5 px. The list put the start at 20.15 s: the frames show the first drop
at 497 (19.88 s), so the element starts there.
What happens: a small periwinkle drop at 145,81 (497) swells (498-501) and flies up right as a slanted slug (502-503),
balls up at the top right (504) and slaps down to the left as a long diagonal slab (505-508) whose lower end folds
back under into a thick loop (509) while the top end hooks over to the right (510) and swells into a round lobe (511);
the whole thing pulls into one fat bean (512), flattens into a slanted slab (513-514), a tilted rounded bar (515) that
tilts the other way (517) and squares up (519-521) into the held bar (x 81-239, y 62-118, radius 9), white drops
flying off all round (502-530). Exit: the bar tilts anticlockwise and swells (597-602), then shrinks (603-606) to a
sliver at 160,91 (607).
Lists, back to front: DRAWINGS_blue (#8a93f0, the periwinkle liquid and bar), DRAWINGS_mid (#9099f2) and
DRAWINGS_light (#98a0f4) -- the bar's soft left-to-right gradient (bluer at the left, lighter lilac at the right; faint
but visible at 540-590) as flat x bands made by _bands() from the bar drawings, DRAWINGS (#ffffff, the white drops).
Text (TITLES, front): «USE ANY» (white with a blue drop shadow, x 113-207, caps y 70-87, cap height about 17 px) over
«FONTS» (white, x 112-205, caps y 90-112, cap height about 22 px), read at 3x on 560. The letters pop in one by one
at scattered places inside the liquid (F at 509, U 511, N 512, O 514, S/Y 517, A/T 519-521, all in by about 523):
t_in about halfway; they tilt and shrink out with the bar (603-606).
Not captured: the pale white wash that sweeps over the bar at 521-529 and the gloss sweeps at 593-602 (drawn flat);
the bar's darker fold shading in the entry (509-514); white specks under ~1 px and the last drops at 529-535 (the hold
starts clean at 530); the letters' tilt and scale in the exit; the smoke background is never drawn.
Gloss (2026-12-01): DRAWINGS_gloss, a see-through pale list in front of the bar (OPACITY_gloss), bands of the bar
shape read off the grid frame by frame (hold frames put in by _gloss): the pale wash as the bar squares up, ending as
a pale ring at the right end (521-532), and the sweep into the exit (593-601); flat bands, the wash's thin swirl lines
are not drawn. Their soft edges are drawn hard.
TITLE AUDIT (2026-12-03): the source promo's own English sample text («USE ANY / FONTS») is not copied: the titles say
«USA TUS / FUENTES» (Spanish sample text the user edits) at the same place; sizes and letter positions refitted to the
old line widths (measured with PIL on the same font). Everything above about the text describes the reference."""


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


FRAMES = [497, 498, 499, 500, 501, 502, 503, 504, 505, 506, 507, 509, 510, 511, 512, 513, 514, 515, 517, 519, 521, 523, 525, 528, 530, 597, 598, 599, 601, 603, 604, 605, 606, 607, 608]
TIMES = [round(f / 25.0, 4) for f in FRAMES]

DRAWINGS_blue = [
    # 0  (497) a small periwinkle drop
    [D(145, 81.5, 3.6, 4.5)],
    # 1  (498)
    [D(143.5, 82, 5.5, 3, -30)],
    # 2  (499)
    [D(144.5, 85.5, 7, 5.5)],
    # 3  (500)
    [P([(143, 82), (147, 77), (152, 74.5), (156, 77), (157, 82), (153, 87), (148, 91), (142, 92), (140, 88)])],
    # 4  (501)
    [P([(142, 84), (148, 78), (152, 72), (157, 69.5), (162, 71), (164, 77), (160, 83), (153, 88), (146, 92), (141, 92),
        (140, 88)])],
    # 5  (502) a slanted slug flying up right
    [P([(142, 86), (152.5, 70), (165, 59), (180, 50), (190, 49), (194.5, 54), (195.5, 61), (192.5, 67.5), (180, 75),
        (167.5, 81), (155, 88), (146, 91), (142.5, 89.5)])],
    # 6  (503)
    [P([(145.5, 87.75), (147.5, 76.5), (157.5, 64), (170, 50), (181, 39), (192.5, 34), (204, 32.75), (210, 39),
        (212.5, 49), (209.5, 56.5), (197.5, 65), (185, 74), (172.5, 80), (157.5, 86.5), (149, 89)])],
    # 7  (504) the slug balls up at the top right
    [P([(182, 35), (190, 27), (200, 24), (212, 26), (220, 33), (224, 42), (222, 53), (215, 64), (205, 72), (196, 76),
        (188, 72), (183, 63), (178, 52), (178, 42)])],
    # 8  (505) and slaps down left into a big slab
    [P([(148.6, 91.4), (147.7, 80), (154.3, 62.9), (167, 45.7), (180, 32.9), (188.6, 26.3), (205.7, 27.1), (217, 32.9),
        (221.4, 42.9), (220, 57), (211, 68.6), (197, 80), (182.9, 91.4), (168.6, 97), (157, 97.7), (150, 94.9)])],
    # 9  (506)
    [P([(86, 96), (90, 84), (104, 72), (128, 60), (152, 48.8), (172, 36), (188, 27.2), (204, 26.4), (212, 30),
        (215, 44), (212, 60), (200, 76), (180, 92), (160, 106), (140, 116), (120, 124.8), (104, 124.8), (90, 116),
        (85, 106)])],
    # 10  (507) a long diagonal slab, its lower left end hooked down
    [P([(67, 108.6), (74, 92.7), (85.5, 79), (108, 65.5), (131, 58.6), (153.6, 45), (171.8, 33.6), (190, 28.2),
        (203.6, 31.4), (210.5, 45), (209, 61), (199, 76.8), (176, 92.7), (153.6, 106.4), (131, 117.7), (121.8, 126.8),
        (117, 138), (110.5, 147.3), (99, 149.5), (85.5, 145), (74, 136), (68, 122)])],
    # 11  (509) the lower end folds back under: a thick loop, a notch in the right rim
    [P([(60.5, 127), (62.7, 109), (74, 86.4), (90, 72.7), (112.7, 59), (135.5, 50), (158, 40.9), (176, 31.8),
        (190, 29.5), (203.6, 34), (207, 49), (201, 65), (190, 74), (184.5, 83), (186.4, 99), (184.5, 113.6),
        (174, 127), (153.6, 138), (131, 147.3), (108, 153), (85.5, 151.6), (72, 145), (62.7, 138)])],
    # 12  (510) the top end hooks over to the right
    [P([(58, 117.7), (60.5, 101.8), (72, 86), (90, 74.5), (112.7, 65.5), (135.5, 58.6), (153.6, 51.8), (176, 40.5),
        (194.5, 31.4), (217.7, 24.6), (233, 29), (246.5, 38.8), (253, 50.4), (254, 64), (250, 75.4), (240.8, 80),
        (231, 75.4), (223.5, 71.5), (217.7, 73.5), (208, 83), (198.5, 96.5), (189, 114), (185.5, 117.7), (167, 131),
        (144.5, 142.7), (122, 149.5), (94.5, 151.8), (74, 147.3), (62.7, 136)])],
    # 13  (511) the hook swells into a big round lobe at the right
    [P([(60.5, 130.5), (62.7, 110), (74, 91.8), (94.5, 78.2), (117, 69), (131, 63.6), (135.5, 68.2), (149, 60),
        (167, 46.4), (185.5, 32.7), (198.5, 23), (217.7, 19.2), (233, 25), (246.5, 36.5), (256, 50), (260.8, 69),
        (258, 88.5), (248.5, 105.8), (233, 117.3), (217.7, 121), (202, 123), (187, 125), (167, 132.7), (149, 141.8),
        (131, 148.6), (108, 153), (85.5, 153), (69.5, 146.4), (62.7, 139.5)])],
    # 14  (512) one fat bean
    [P([(60.5, 131.8), (62.7, 113.6), (72, 102.7), (90, 91.4), (108, 86.8), (122, 80), (135.5, 70.9), (149, 57.3),
        (167, 43.6), (183, 40), (198.5, 32.3), (217.7, 28.5), (237, 32.3), (248.5, 40), (256, 51.5), (260.8, 70.8),
        (258, 90), (252, 105.4), (240.8, 117), (229, 126.5), (210, 136), (190, 145.5), (167, 154.5), (144.5, 156.8),
        (108, 156.8), (85.5, 154.5), (67, 145.5)])],
    # 15  (513) the bean flattens into a slanted slab
    [P([(60, 90), (67.5, 70), (85, 65), (115, 60), (145, 52.5), (175, 42.5), (200, 35), (225, 31), (245, 34),
        (255, 45), (259, 65), (255, 85), (245, 100), (225, 112.5), (200, 122.5), (175, 130), (150, 137.5), (125, 140),
        (100, 140), (80, 137.5), (65, 130), (60, 110)])],
    # 16  (514)
    [P([(62.5, 98.5), (67.5, 73.5), (90, 66), (125, 61), (160, 53.5), (190, 43.5), (215, 38.5), (240, 36),
        (252.5, 43.5), (259, 63.5), (257.5, 88.5), (250, 108.5), (235, 121), (210, 127.5), (180, 132.5), (150, 136),
        (125, 138.5), (100, 141), (77.5, 138.5), (65, 123.5)])],
    # 17  (515) a slightly tilted rounded bar
    [P([(65, 82), (70, 72), (90, 67), (150, 59.5), (200, 52), (240, 46), (252.5, 47), (259, 57), (260, 82),
        (257.5, 107), (250, 116), (230, 119.5), (175, 126), (125, 129.5), (90, 132), (72.5, 129.5), (66, 117),
        (64, 97)])],
    # 18  (517) the bar tilts the other way and squares up
    [RQ([(68, 66), (251, 49), (255, 115), (71, 133)], 9)],
    # 19  (519)
    [RQ([(77.5, 66), (242.5, 61), (245, 118.5), (80, 123.5)], 8)],
    # 20  (521) nearly the held bar; white drops fly off all round
    [RQ([(80, 64.5), (242.5, 62), (244, 118), (81, 121)], 8)],
    # 21  (523) the bar settles; a pale wash sweeps over it (not drawn), drops round it
    [RR(80, 62.5, 242, 117.5, 9)],
    # 22  (525)
    [RR(81, 62, 240, 118, 9)],
    # 23  (528)
    [RR(81, 62, 240, 118, 9)],
    # 24  (530-593) the hold: one drawing
    [RR(81, 62, 239, 118, 9)],
    # 25  (597) the exit: the bar tilts anticlockwise and swells
    [RQ([(74, 67.5), (245, 59), (249, 116), (76, 126)], 9)],
    # 26  (598)
    [RQ([(70, 68.5), (247.5, 53.5), (252.5, 113.5), (72.5, 132)], 9)],
    # 27  (599-600)
    [RQ([(67.5, 72), (250, 52), (256, 114.5), (70, 134.5)], 9)],
    # 28  (601-602)
    [RQ([(69, 72.5), (249, 51), (255, 115), (72.5, 135)], 9)],
    # 29  (603) and shrinks
    [RQ([(77.5, 73.5), (240, 56), (246, 111), (82.5, 130)], 9)],
    # 30  (604)
    [RQ([(95, 77), (220, 64.5), (225, 107), (99, 122)], 7)],
    # 31  (605)
    [RQ([(133, 84), (186, 79), (188, 97), (135, 102)], 3)],
    # 32  (606)
    [RQ([(148.6, 88.6), (171, 86), (171.6, 93.2), (149.4, 96)], 2)],
    # 33  (607) a sliver
    [RQ([(155.6, 89.8), (164.4, 88.8), (164.8, 92.8), (156, 94.4)], 1)],
    # 34  (608)
    [],
] # end DRAWINGS_blue

DRAWINGS = [
    # 0  (497)
    [],
    # 1  (498)
    [],
    # 2  (499)
    [],
    # 3  (500)
    [],
    # 4  (501)
    [],
    # 5  (502) white specks
    [D(188, 42.5, 1.5, 1.5), D(194, 88, 1.2, 2)],
    # 6  (503)
    [D(186.75, 40.75, 2, 1.5), D(194.5, 86.5, 1.5, 2.2), D(166.75, 62.25, 0.8, 0.8)],
    # 7  (504)
    [D(182, 38, 2, 1.5, 30), D(168, 64, 1.8, 1.5, 30), D(194, 73, 2, 1.2), D(195, 82, 2, 3), D(190, 98, 1, 1)],
    # 8  (505)
    [D(180, 36.3, 2, 1.5, 30), D(168.9, 64.9, 1.5, 1.5), D(196, 73, 2, 1.5, -20), D(194.9, 79, 2, 3),
     D(190.9, 99, 1.2, 1.2)],
    # 9  (506)
    [D(178, 36, 2, 1.5), D(187, 37, 1, 1), D(170, 66, 1.5, 1.2), D(195, 76.8, 1.5, 2.5), D(199, 72, 1.5, 1),
     D(191, 98, 1, 1.3), D(127, 118, 1.2, 1.2), D(134, 126.8, 1, 1), D(170, 123, 1, 1)],
    # 10  (507)
    [D(176, 34.5, 2, 1.5), D(184.5, 34.5, 1.5, 1.5), D(171, 66.8, 1.5, 1.2), D(194.5, 74.5, 2, 3),
     D(201, 71, 2, 1.5), D(191, 96, 1, 1.5), D(128.6, 117.7, 1.5, 1), D(134.5, 126.8, 1, 1), D(152.7, 131, 2, 1.5),
     D(172, 122, 1.5, 1)],
    # 11  (509)
    [D(181, 32.7, 2.5, 2), D(171, 36.4, 1.5, 1.5), D(195.5, 52.7, 1.2, 1.2), D(174, 69.5, 1.5, 1),
     D(195.5, 69.5, 1.5, 2), D(206, 69.5, 1.5, 1), D(192, 94.5, 1, 1.5), D(174, 121, 1.5, 1), D(156, 132, 1.5, 1)],
    # 12  (510)
    [D(178.6, 32.7, 2.5, 2), D(169.5, 36.8, 1.5, 1.5), D(193.6, 52.7, 1, 1.5), D(174, 68.6, 1.5, 1),
     D(195.5, 67.7, 1.5, 1.5), D(206.8, 67.7, 1.5, 2), D(198, 75.5, 1, 1), D(192, 93.6, 1, 1.5), D(115, 79, 1, 1),
     D(128.6, 121, 1, 1), D(175.5, 119, 1.5, 1), D(157, 131, 1.5, 1.2)],
    # 13  (511)
    [D(178.5, 30.8, 2.5, 2), D(168.5, 37.7, 1.5, 1.5), D(194, 52, 1, 1.5), D(195.4, 68.5, 1.5, 1.2),
     D(207.3, 68, 1.5, 2), D(175.4, 69, 1, 1), D(192.7, 92, 1, 1.5), D(176.5, 119, 1.5, 1)],
    # 14  (512)
    [D(176, 30.4, 3, 1.8, 15), D(167.7, 38, 1.5, 1.5), D(187.7, 38, 1.2, 1.2), D(193, 50.4, 1, 1.5),
     D(194.6, 68, 1.5, 1.5), D(207.7, 67.7, 1.5, 2), D(197, 74.6, 1, 1), D(177, 70.8, 1, 1), D(194, 92, 1, 1),
     D(237, 119, 1.2, 1.2), D(97, 47.7, 1, 1.5), D(116, 64.5, 1, 1.5), D(115, 82.7, 1, 1.5), D(133, 131, 1.5, 1)],
    # 15  (513)
    [D(173.5, 29, 2, 1.5), D(185, 36.5, 1.5, 1.5), D(166, 37.5, 1, 1), D(96.5, 49, 1.5, 1.5), D(164, 53.5, 1, 1.5),
     D(191.5, 48.5, 1, 1.5), D(195, 67.5, 1, 1), D(208, 66.5, 1.2, 1.2), D(116, 67.5, 1, 1.5), D(115, 85, 1.2, 1.8),
     D(237.5, 116.5, 1.5, 2), D(192.5, 92.5, 1, 1)],
    # 16  (514)
    [D(172.5, 28.5, 2, 1.5), D(185, 37, 1.5, 1.5), D(137.5, 35, 1, 1), D(95, 53.5, 1.5, 2), D(165, 57, 1.5, 1),
     D(116, 67.5, 1, 1), D(115, 87, 1.2, 1.8), D(238, 113.5, 1.5, 2), D(137.5, 133.5, 1.5, 1), D(192.5, 67.5, 1, 1),
     D(209, 67, 1, 1)],
    # 17  (515)
    [D(155, 25.5, 2, 1.5), D(185, 36, 2, 2), D(175, 32, 1.2, 1.2), D(136, 37, 1.2, 1.2), D(94, 56, 1.5, 2.5, 20),
     D(166, 58, 1.5, 1.5), D(239, 112, 1.5, 2), D(140, 137, 2, 1.5), D(160, 129.5, 1, 1), D(192.5, 69.5, 1, 1)],
    # 18  (517)
    [D(132.5, 39, 1.5, 1.5), D(150, 25, 2, 1.5), D(172.5, 25, 1, 1), D(181, 32.5, 2, 1.5), D(92.5, 57.5, 1.5, 2),
     D(159, 55, 1.5, 1.5), D(166, 57.5, 1.5, 1.5), D(145, 136, 1.5, 1), D(161, 126, 1, 1.5)],
    # 19  (519)
    [D(147.5, 24.5, 1.5, 1.5), D(180, 32, 1.5, 1.5), D(129, 41, 1, 1), D(97.5, 48.5, 1.5, 1), D(154, 57, 2, 1.5, -30),
     D(173.5, 51, 1.2, 1.2), D(166, 63.5, 1, 1), D(92.5, 61, 1.5, 1), D(166, 124.5, 2, 1.5), D(152.5, 135, 1.5, 1),
     D(240, 103.5, 1, 1.5), D(239, 81, 1, 1)],
    # 20  (521)
    [D(146, 25.5, 1.5, 2), D(177.5, 32, 1.5, 1.5), D(130, 44.5, 2, 1.5, -20), D(172.5, 51, 1.5, 1.5),
     D(149, 59.5, 2, 1.5, -20), D(95, 59.5, 1.5, 1.5), D(215, 61, 1.5, 1), D(224, 87, 1.5, 2.5), D(240, 102, 1.5, 1.5),
     D(237.5, 116, 2, 1.5), D(182.5, 118, 1.5, 1), D(172.5, 124.5, 2, 1.5), D(147.5, 128, 1.5, 1.5),
     D(157.5, 133.5, 1, 1), D(124, 122, 1, 1), D(152.5, 141, 1.2, 1.2)],
    # 21  (523)
    [D(142.5, 25, 1.5, 2), D(125, 45, 1.2, 1.2), D(94, 52.5, 1.5, 1), D(135, 59, 2, 1.5), D(169, 56, 1.5, 1),
     D(175, 61, 1.5, 1.5), D(182.5, 56, 1, 1), D(242.5, 97.5, 1.2, 1.2), D(125, 125, 1.5, 1), D(150, 125, 1.5, 1),
     D(180, 120, 2.5, 1.5, -20), D(185, 125, 1.5, 1.5), D(172.5, 131, 1.5, 1), D(147.5, 137.5, 1, 1)],
    # 22  (525)
    [D(141, 27, 1, 1), D(125, 47.5, 1.2, 1.2), D(165, 53.5, 2, 1.5, -20), D(129, 57, 2, 1.5), D(92.5, 54.5, 1.5, 1.5),
     D(90, 95, 1.5, 2), D(110, 118.5, 2, 1.5, 30), D(155, 123.5, 1.5, 1.5), D(182.5, 120, 1.5, 1),
     D(191, 131, 2, 1.5), D(152.5, 137, 1, 1)],
    # 23  (528)
    [D(141, 28.5, 1, 1), D(124, 56, 1.5, 1.5), D(140, 62, 1.5, 1.5), D(162.5, 55.5, 1.5, 1.5), D(207.5, 56, 1, 1),
     D(91, 57, 1, 1), D(92.5, 100, 1.5, 1.5), D(106.5, 109.5, 1.5, 2), D(157.5, 127, 1.5, 1.5), D(190, 132, 1.5, 1)],
    # 24  (530)
    [],
    # 25  (597)
    [],
    # 26  (598)
    [],
    # 27  (599)
    [],
    # 28  (601)
    [],
    # 29  (603)
    [],
    # 30  (604)
    [],
    # 31  (605)
    [],
    # 32  (606)
    [],
    # 33  (607)
    [],
    # 34  (608)
    [],
] # end DRAWINGS

def _bands(lst, a, b, first=12):
    """The bar's soft gradient as flat bands: the same bars (from entry `first` on) cut to the x band from a to b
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
                        e.append(RR(x0 - 20, 0, x0 + a * (x1 - x0), 360, 1, hole=True))
                    if b < 1:
                        e.append(RR(x0 + b * (x1 - x0), 0, x1 + 20, 360, 1, hole=True))
        out.append(e)
    return out


DRAWINGS_mid = _bands(DRAWINGS_blue, 0.4, 0.7, first=17)
DRAWINGS_light = _bands(DRAWINGS_blue, 0.7, 1.0, first=17)

ORDER = ["DRAWINGS_blue", "DRAWINGS_mid", "DRAWINGS_light", "DRAWINGS_gloss", "DRAWINGS"]   # back to front
COLOURS = {"DRAWINGS_blue": "#8a93f0", "DRAWINGS_mid": "#9099f2", "DRAWINGS_light": "#98a0f4", "DRAWINGS": "#ffffff",
           "DRAWINGS_gloss": "#e8eeff"}
OPACITY_gloss = 0.7   # the pale light is see-through
STYLE = "flat"
TITLES = [
    {"text": "USA TUS", "cx": 160, "cy": 78.5, "size_px": 23, "colour": "#ffffff", "t_in": 20.76, "t_out": 24.2,
     "front": True},
    {"text": "FUENTES", "cx": 159, "cy": 101, "size_px": 22.2, "colour": "#ffffff", "t_in": 20.6, "t_out": 24.2,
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

_B = DRAWINGS_blue
H = _at(_B, 530)   # the hold bar
DRAWINGS_gloss = _gloss({
    # the pale wash that sweeps over the bar as it squares up (521-532), ending as a pale ring at the right end
    521: GB(_at(_B, 521), None, 95), 522: GB(_at(_B, 522), None, 150), 523: GB(_at(_B, 523), None, 240),
    524: GB(_at(_B, 524), None, None), 525: GB(_at(_B, 525), 125, None), 526: GB(_at(_B, 526), 165, None),
    527: GB(_at(_B, 527), 190, None), 528: GB(_at(_B, 528), 195, None), 529: GB(_at(_B, 529), 200, None),
    530: GB(H, 205, None), 531: GB(H, 205, None), 532: GB(H, 215, None), 533: [],
    # the sweep at the end of the hold, on into the exit as the bar tilts (593-601)
    593: GB(H, None, 100), 594: GB(H, None, 120), 595: GB(H, None, 150), 596: GB(H, None, 215),
    597: GB(_at(_B, 597), None, None), 598: GB(_at(_B, 598), 120, None), 599: GB(_at(_B, 599), 170, None),
    600: GB(_at(_B, 600), 200, None), 601: GB(_at(_B, 601), 235, None), 602: [],
})

# soft edges: each gloss band fades out at both sides, as the reference's light does
GRADIENT_gloss = ([(0.0, "#e8eeff", 0.0), (0.5, "#e8eeff", 1.0), (1.0, "#e8eeff", 0.0)], 0.0)
