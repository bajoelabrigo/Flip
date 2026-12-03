"""52589536 E07 (Redes: cuadrado azul Facebook, black, BOTTOM LEFT quadrant), drawing by drawing, read by eye off the
grid and written by hand. Sim px. --box 50,180,280,320. 24 fps, a new drawing every frame; video 12.96-16.83 s.
STATUS: done -- 44 entries: the drip entrance and the square 311-332 on ones (332 held to 333), the bar growing with
splats 334-347 (on twos-threes: 334, 336, 338, 341, 344, 347; the drawings between held), the hold 350-388 (one
square and bar, read at 350 and checked at 352, 370 and 386; the cycling splats read at 350, 360, 370, 380), the swell 389-397 (389 held to 390, 394 held to 396), the
tilt and shrink 398-403, empty from 404.
Read at 1.9-2.5x grid crops; checked with the red outline on the reference; accepted at about +-5 px.
What happens: a small blue blob appears at the quadrant's top (x ~156-172, y ~185, 311), widens into a short top edge
with drips hanging under it like icicles (312-315, the longest to y ~282), the drips fill into a ragged sheet (316-317)
that sets into a blue rounded square x ~121-205, y ~215-301 with the white Facebook rounded square forming in it
(318-322, final square x ~123-203, y ~226-308). It slides left (323-332) while a blue curl flicks out at its right
foot (326) and two blobs stream out (327); the pale-blue bar slides out from behind it (328, x ~150-199) and grows to
the right (to x ~246 at 334, ~254 at 341) with blue splats bursting on its top, right end and foot (328-347); a thin
white bracket frames the bar's right end at 344. Hold: square x ~67-129, y ~238-302, bar x ~129-254, y ~246-297.
Exit: they swell (389-397, biggest square x ~52-126, y ~231-308, bar to x ~267), tilt and shrink toward (155,268)
(398-401), a sliver (402), a dash (403); gone at 404 (16.83 s).
The LIST is wrong on the places: the drips start at the quadrant's top centre (x ~135-212 sim = 1080p ~400-640, from
y ~555 in 1080p, not x ~380-460, y ~700-800), the square sets at x ~370-610, y ~680-920 (1080p) at 319-322 and then
slides LEFT to its hold place x ~200-387, y ~714-906; the bar slides out at 328-336 (13.67-14.0) to x ~387-763, y
~739-892; the splats burst 328-347 (not only 13.79-14.04); the exit is 389-403 (16.21-16.79), gone at 404 (16.83).
Lists (back to front): DRAWINGS_bar (#d4e2fc, the pale-blue bar), DRAWINGS (#6898f2, the drips, the blue square and
the blue splats; the Facebook glyph's white rounded square a hole of its rough outline for the Flip logo),
DRAWINGS_white (#ffffff, the thin white bracket at 344 and a dash at 347).
Text (TITLES, front): «@YOURNAME» mid-blue brush caps with a darker blue shadow, x ~144-242, cap y ~255-270, centre
(193,262), from 331 (13.792 s); «subscribe» grey-blue rounded lowercase, x ~159-225, y ~274-286, centre (192,280),
from 331; both pop in letter by letter to 338 (not captured: one t_in each) and shrink out with the bar to 401 (gone
16.75 s).
Not captured: the colour change of the liquid (the drips read pale blue with blue edges, the square mid blue with a
pale rim: one flat colour for both), the white glowing rim of the square and its soft blue glow (light), the darker
streaks inside the forming square (body), the splats that keep cycling round the bar through the hold (one drawing,
the 350 splats) and the specks drifting off, the slight bob of the hold.
TITLE AUDIT (2026-12-03): the source promo's own English sample text («subscribe») is not copied: the titles say
«suscríbete» (Spanish sample text the user edits) at the same place; sizes and letter positions refitted to the old
line widths (measured with PIL on the same font). Everything above about the text describes the reference. The @handle
is kept."""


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


FRAMES = [311, 312, 313, 314, 315, 316, 317, 318, 319, 320, 321, 322, 323, 324, 325, 326, 327, 328, 329, 330, 331, 332, 334, 336, 338, 341, 344, 347, 350, 360, 370, 380, 389, 391, 392, 394, 397, 398, 399, 400, 401, 402, 403, 404]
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
    # 17  (328) the pale bar slides out from behind the square
    [RR(150, 247, 199, 294, 2)],
    # 18  (329)
    [RR(140, 246.4, 220, 294.4, 2)],
    # 19  (330)
    [RR(136, 246.8, 232, 294.4, 2)],
    # 20  (331)
    [RR(134, 246.8, 238, 295, 2)],
    # 21  (332) (held to 333)
    [RR(132, 248, 241.8, 295.5, 2)],
    # 22  (334)
    [RR(130, 246.8, 246.4, 294.5, 2)],
    # 23  (336) the bar at its full length; the words come in
    [RR(131.4, 247, 246.4, 293.6, 2)],
    # 24  (338)
    [RR(129, 246.8, 248.6, 295, 2)],
    # 25  (341)
    [RR(129, 244.5, 253, 296.8, 2)],
    # 26  (344)
    [RR(128, 244, 254.5, 296.8, 2)],
    # 27  (347)
    [RR(129, 245, 254.5, 297, 2)],
    # 28  (350) the hold, to 388 (read at 350 and 352; the slight bob ignored)
    [RR(129, 246.4, 254.5, 297.3, 2)],
    # 29-31  (360, 370, 380) the same bar (new drawings for the splats cycling round it, in DRAWINGS)
    [RR(129, 246.4, 254.5, 297.3, 2)],
    [RR(129, 246.4, 254.5, 297.3, 2)],
    [RR(129, 246.4, 254.5, 297.3, 2)],
    # 32  (389) exit: the splats are gone (held to 390)
    [RR(129, 244, 255, 297.5, 2)],
    # 33  (391) it starts to swell
    [RR(128.5, 244, 256.5, 299, 2)],
    # 34  (392)
    [RR(127.5, 242.5, 261, 298.5, 2)],
    # 35  (394) biggest, held to 396
    [RR(126, 241, 267.5, 301, 2)],
    # 36  (397)
    [RR(126, 241, 265, 301, 2)],
    # 37  (398) it starts to tilt and shrink
    [RQ([(127.5, 242), (260, 244.5), (259, 301), (127.5, 298)], 2)],
    # 38  (399)
    [RQ([(132.5, 244.5), (249, 250.5), (246, 299.5), (130, 294.5)], 2)],
    # 39  (400) a small tilted square and bar
    [RQ([(143.6, 254.5), (205, 264), (203, 291), (141.4, 283)], 2)],
    # 40  (401)
    [RQ([(154.5, 263.6), (181.8, 269.5), (179.5, 278.6), (153, 274)], 1.5)],
    # 41  (402)
    [],
    # 42  (403)
    [],
    # 43  (404)
    [],
] # end DRAWINGS_bar

DRAWINGS = [
    # 0  (311) a small blue blob appears at the quadrant's top
    [P([(156, 186), (164, 185), (172, 186), (172, 189), (166, 191), (158, 190)])],
    # 1  (312) it widens and a first drip hangs from it
    [P([(148, 186), (160, 185), (175, 185), (185, 186), (185, 190), (176, 191), (171, 193), (169, 198), (166, 199), (162, 195), (159, 191), (150, 190)])],
    # 2  (313) a short top edge with drips hanging like icicles
    [P([(141, 188), (160, 186), (180, 186), (196, 188), (196, 192), (188, 193), (183, 196), (178, 202), (175, 210), (170, 216), (165, 215), (162, 207), (158, 200), (153, 198), (150, 197), (147, 194), (142, 193)])],
    # 3  (314)
    [P([(134, 189), (150, 187), (180, 187), (205, 188), (207, 192), (202, 197), (195, 199), (188, 203), (183, 210), (178, 212), (174, 210), (172, 220), (170, 228), (166, 231), (162, 228), (160, 218), (156, 215), (152, 221), (148, 220), (146, 212), (144, 203), (140, 197), (135, 195)])],
    # 4  (315) the edge widens, the drips run long
    [P([(115, 191), (140, 189), (180, 189), (211, 190), (212, 198), (206, 209), (200, 215), (196, 220), (192, 224), (187, 230), (183, 244), (180, 247), (177, 240), (176, 237), (175, 250), (174, 277), (168, 282), (162, 275), (161, 250), (160, 239), (157, 236), (155, 237), (152, 249), (149, 250), (146, 240), (145, 225), (140, 217), (137, 205), (132, 202), (127, 204), (122, 200), (117, 204), (115, 200)])],
    # 5  (316) the drips fill in into a ragged sheet
    [P([(116, 195), (150, 194), (190, 194), (211, 195), (210, 220), (209.5, 240), (203, 250), (196, 252), (193, 257), (188, 260), (183, 260), (178, 262), (177.5, 287), (168.5, 290), (158.5, 287), (157, 267), (153, 257), (148.5, 262), (144, 257), (141, 235), (136, 230), (133, 225), (128.5, 227), (124.5, 222), (121, 227), (117.5, 224), (116, 210)])],
    # 6  (317) a blocky sheet with short drips at its foot
    [P([(118.5, 200), (160, 199), (209, 200), (209, 240), (208.5, 268.5), (207.5, 273.5), (200, 281), (192.5, 281), (187.5, 283.5), (180, 293.5), (155, 293.5), (150, 283.5), (149, 287.5), (141, 287.5), (139, 258.5), (135, 256), (130, 258.5), (125, 253.5), (120, 258.5), (118.5, 248.5), (118.5, 225)])],
    # 7  (318) the square forms; the glyph appears white (hole)
    [P([(121, 215), (160, 214.5), (205, 215), (205, 260), (204, 292.5), (202.5, 296), (196, 293.5), (183.5, 298.5), (178.5, 301), (141, 301), (140, 283.5), (136, 276), (131, 288.5), (123.5, 291), (121, 283.5), (121, 250)]),
     RR(144, 236, 176, 257, 6, hole=True)],
    # 8  (319) a rounded blue square with the Facebook glyph (hole of its white rounded square)
    [RR(122.5, 222.5, 203.5, 304, 5), RR(145, 240, 190, 282.5, 8, hole=True)],
    # 9  (320)
    [RR(123.5, 226, 202.5, 306.5, 5), RR(146, 244, 183.5, 287.5, 8, hole=True)],
    # 10  (321)
    [RR(124, 228.5, 202.5, 307.5, 5), RR(145, 246, 182.5, 288.5, 8, hole=True)],
    # 11  (322)
    [RR(123.5, 229.5, 201, 308.5, 5), RR(143.5, 248.5, 183.5, 291, 8, hole=True)],
    # 12  (323) the square starts sliding left
    [RR(123.7, 231, 200, 309, 5), RR(142, 249.5, 181.6, 290, 8, hole=True)],
    # 13  (324)
    [RR(122.6, 231, 197.9, 310, 5), RR(140, 249.5, 179.5, 290, 8, hole=True)],
    # 14  (325)
    [RR(121, 231, 194.7, 309, 5), RR(137, 250.5, 178, 291.6, 8, hole=True)],
    # 15  (326) a curl of liquid flicks out at its right foot
    [RR(116, 231, 190, 309, 5), RR(132, 250.5, 171.6, 291.6, 8, hole=True), S([(188, 297), (198, 296), (206, 292)], [3, 3, 2])],
    # 16  (327) two blobs stream out to the right
    [RR(108.8, 234.8, 176, 306, 5), RR(123, 251, 161, 289, 8, hole=True),
     P([(176, 242), (186, 241), (196, 241), (202, 244), (201, 250), (195, 252), (186, 249), (177, 248)]),
     S([(178, 296), (190, 293), (200, 291), (210, 292), (218, 288)], [2.5, 3, 2.5, 2.5, 4]), D(218, 288, 6, 4)],
    # 17  (328) the square slides left, blue splats burst round the bar
    [RR(92.7, 236.8, 155.5, 306.4, 5), RR(105.5, 251.8, 141.8, 288.2, 8, hole=True),
     D(173, 240, 9, 4), D(200, 247, 13, 6, -10), D(225, 289, 10, 7), S([(212, 293), (220, 291)], [2, 3]), D(186, 299, 6, 4),
     D(196, 288, 5, 5), D(161, 263, 6, 4)],
    # 18  (329)
    [RR(84, 238.4, 144, 300.8, 5), RR(97, 252, 132, 287, 8, hole=True),
     D(176, 240, 8, 4), D(206, 248, 11, 8), D(229, 289, 11, 9), D(161, 262, 7, 5), D(200, 284, 6, 4.5), D(188, 299, 6, 5),
     D(167, 248, 3, 2)],
    # 19  (330)
    [RR(79, 238.4, 139, 300.4, 5), RR(91, 253, 125, 287, 8, hole=True),
     D(179, 240, 7, 4.5), D(211, 248, 9, 8), D(242, 266, 7, 6), D(245, 278, 8, 6), D(231, 290, 9, 8), D(163, 258, 7, 5),
     D(191, 300, 5, 5), D(202, 291, 5, 4)],
    # 20  (331)
    [RR(77, 237.7, 136, 300.5, 5), RR(89.5, 252.7, 122.7, 286.8, 8, hole=True),
     D(184, 240, 7, 4.5), D(213, 248, 9, 8), D(245, 269, 8, 9), D(235, 289, 10, 9), D(166, 262, 7, 5.5), D(192, 299, 4, 4),
     D(202, 286, 4, 4)],
    # 21  (332)
    [RR(76, 240.5, 133.6, 301.4, 5), RR(88, 252.7, 121.4, 286.4, 8, hole=True),
     D(186, 241, 5, 4), D(221, 250, 6, 7), D(248, 270, 6.5, 8), D(243, 288, 8, 7), D(199, 300, 4, 4)],
    # 22  (334)
    [RR(73.6, 239.5, 131.4, 300, 5), RR(87, 252, 119, 286, 8, hole=True),
     D(193, 239, 3.5, 3.5), D(224, 248, 5, 5.5), D(253, 267, 7, 10), D(249, 288, 6, 5), D(202, 299, 3.5, 3.5), D(233, 295, 3, 2)],
    # 23  (336) a splat swells on the bar's right end
    [RR(73.6, 239, 131.4, 301, 5), RR(86, 252.7, 119, 287, 8, hole=True),
     D(254, 266, 8, 13), D(260, 262, 6, 6), D(193, 241, 3, 3), D(229, 245, 3.5, 3.5), D(256, 286, 3.5, 4), D(202, 300, 3, 2)],
    # 24  (338)
    [RR(71.4, 239, 129, 300.5, 5), RR(83.6, 252.7, 117.7, 287.7, 8, hole=True),
     D(149, 243, 7, 5.5), D(239, 249, 8, 6), D(258, 271, 10, 14), D(263, 262, 5, 6), D(195, 241.5, 2.5, 2.5), D(260, 289, 3.5, 3),
     D(205, 300, 2.5, 2.5)],
    # 25  (341) splats burst on the top, right end and foot of the bar
    [RR(66.8, 238, 129, 302, 5), RR(80.5, 250.4, 115.5, 286.8, 8, hole=True),
     D(149, 241, 7, 6.5), D(237, 244, 13, 7), D(262, 266, 9, 15), D(266, 270, 7, 8), D(160, 300, 8, 5), D(236, 300, 6, 5),
     D(257, 285, 4, 5)],
    # 26  (344) the splats break into drops
    [RR(66.8, 236, 128, 302, 5), RR(79, 251.4, 115.5, 286.4, 8, hole=True),
     D(144, 240, 3, 3), D(215.5, 236, 3.5, 3.5), D(238, 235, 4.5, 4.5), D(263, 249, 3.5, 4.5), D(270, 265, 3.5, 3.5),
     D(165, 300, 4.5, 5), D(237, 304, 3.5, 3.5)],
    # 27  (347)
    [RR(66.8, 237, 129, 302.7, 5), RR(80.5, 252, 115.5, 288, 8, hole=True),
     D(222, 242, 8, 5.5), D(247, 243, 6, 5.5), D(257, 277, 3.5, 7), D(157, 299, 7, 4.5)],
    # 28  (350)
    [RR(66.8, 238, 129, 302, 5), RR(80.5, 252.3, 115.5, 288, 8, hole=True),
     D(160, 245, 9, 7), D(217, 240, 7, 6), D(227, 236, 6, 5), D(256, 234, 4, 4.5), D(258, 281, 3, 4), D(150, 303, 4.5, 4.5),
     D(181, 297, 6, 4.5)],
    # 29  (360) the splats keep cycling round the bar: read drawing by drawing
    [RR(66.8, 238, 129, 302, 5), RR(80.5, 252.3, 115.5, 288, 8, hole=True),
     D(152, 240, 5, 4), D(163, 240, 6, 4.5), D(239.6, 230.4, 2.5, 2), D(259, 268, 5, 9), D(160.4, 297, 4, 3),
     D(164.6, 307.5, 2.5, 2.5)],
    # 30  (370)
    [RR(66.8, 238, 129, 302, 5), RR(80.5, 252.3, 115.5, 288, 8, hole=True),
     D(222, 242, 7, 6.5), D(232, 240, 5, 5), D(193.7, 245, 2.5, 2), D(141.7, 227.5, 1.5, 1.5), D(264.6, 245.8, 1.5, 1.5),
     D(256, 274, 4, 6), D(161, 298, 6, 4)],
    # 31  (380)
    [RR(66.8, 238, 129, 302, 5), RR(80.5, 252.3, 115.5, 288, 8, hole=True),
     D(168, 245, 6, 4), D(196, 246, 4, 3), D(233, 230, 4, 3.5), D(237.5, 243, 3, 2.5), D(263.7, 258, 2, 2.5),
     D(171, 305, 4, 4)],
    # 32  (389)
    [RR(66, 236, 129, 302.5, 5), RR(79, 251, 115, 289, 8, hole=True)],
    # 33  (391)
    [RR(64, 235, 128.5, 304, 5), RR(77.5, 251, 114, 289, 8, hole=True)],
    # 34  (392)
    [RR(59, 232.5, 127.5, 306, 5), RR(72.5, 249.5, 112.5, 291, 8, hole=True)],
    # 35  (394)
    [RR(52.5, 231, 126, 308, 5), RR(69, 249.5, 110, 292, 8, hole=True)],
    # 36  (397)
    [RR(55, 231, 126, 307.5, 5), RR(70, 248.5, 111, 291, 8, hole=True)],
    # 37  (398)
    [RQ([(61, 232), (127.5, 233.5), (126, 304.5), (60, 302)], 5), RR(75, 249.5, 114, 291, 8, hole=True)],
    # 38  (399)
    [RQ([(74, 234.5), (132.5, 236.5), (130, 299.5), (71, 298)], 5), RQ([(85, 250), (120, 252), (119, 287), (84, 285)], 7, hole=True)],
    # 39  (400)
    [RQ([(109.5, 244.5), (143.6, 248), (138, 285.5), (105, 281)], 4), RQ([(114, 253), (134, 256), (132, 277), (112, 274)], 5, hole=True)],
    # 40  (401)
    [RQ([(141, 260), (154.5, 262), (154, 275), (140.5, 273)], 2), RR(144, 264, 151, 271, 2, hole=True)],
    # 41  (402) a sliver
    [S([(152, 266), (169, 271)], [2.5, 2])],
    # 42  (403) a dash
    [S([(156, 268), (163, 270.5)], [1.2, 1])],
    # 43  (404) gone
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
    # 19  (330)
    [],
    # 20  (331)
    [],
    # 21  (332)
    [],
    # 22  (334)
    [],
    # 23  (336)
    [],
    # 24  (338)
    [],
    # 25  (341)
    [],
    # 26  (344) a thin white bracket round the bar's right end
    [S([(258, 240), (258, 270), (258, 300), (240, 300), (220, 300)], [0.8, 0.8, 0.8, 0.8, 0.8])],
    # 27  (347) a white dash under the bar
    [S([(183, 299.5), (201, 299.5)], [0.7, 0.7])],
    # 28  (350)
    [],
    # 29  (360)
    [],
    # 30  (370)
    [],
    # 31  (380)
    [],
    # 32  (389)
    [],
    # 33  (391)
    [],
    # 34  (392)
    [],
    # 35  (394)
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


# --- The bright white edges (DRAWINGS_edge, white, in front, with the blue halo as its glow) ----------------------
# The drips of the entrance have dark blue edges, not white; once the square is set and blue (from 323) it has a
# glowing white rim all round: a stroke along our own square (the shape right before the glyph hole).
def _outline(d, hw=1.5):
    out = []
    for k, it in enumerate(d):
        if it[0] == "p" and k + 1 < len(d) and d[k + 1][0] == "hp":
            pts = list(it[1]) + [it[1][0]]
            out.append(("s", pts, [hw] * len(pts)))
    return out


DRAWINGS_edge = [_outline(d) if FRAMES[i] >= 323 else [] for i, d in enumerate(DRAWINGS)]
GLOW_edge = ("#9ec4ff", 9, 0.6)   # the soft blue glow round the square

ORDER = ["DRAWINGS_bar", "DRAWINGS", "DRAWINGS_white", "DRAWINGS_edge"]   # back to front
COLOURS = {"DRAWINGS_bar": "#d4e2fc", "DRAWINGS": "#6898f2", "DRAWINGS_white": "#ffffff", "DRAWINGS_edge": "#ffffff"}
assert len(DRAWINGS_edge) == len(DRAWINGS) == len(DRAWINGS_bar) == len(DRAWINGS_white) == len(TIMES)
STYLE = "flat"
TITLES = [
    {"text": "@YOURNAME", "cx": 192.5, "cy": 262, "size_px": 15, "colour": "#5c8ff0", "t_in": 13.792,
     "t_out": 16.75, "front": True},
    {"text": "suscríbete", "cx": 192, "cy": 280, "size_px": 10.2, "colour": "#7d8ba8", "t_in": 13.792,
     "t_out": 16.75, "front": True},
]

# The «Tu logo» slot over the Facebook glyph hole in the blue square during the hold (ref_pack.logo): centre and side in sim px, times in s.
LOGOS = [{"cx": 98.5, "cy": 270.5, "size": 31, "t_in": 14.2083, "t_out": 16.2083}]
