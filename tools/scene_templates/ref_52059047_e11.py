"""52059047 E11 (Tercio inferior: barra azul, «DRAG AND / DROP», lower left over the purple smoke), drawing by
drawing, read by eye off the grid and written by hand. Sim px. --box 60,230,270,310. 25 fps, video 19.84-24.64 s.
STATUS: done -- 25 entries: the entry 496-506 on ones, 508-514 every 2 frames, the hold 516-604 (one drawing, read at
540 and 600), the exit 605-611 every 2 frames and 612-615 on ones, empty from 616. Read at 2.2-4x grid crops; checked
with the red outline on the reference; accepted at about +-5 px.
What happens: a thin blue drop shoots in low at the right (496), stretches into a streak running left (497-498) whose
head hooks down (499) and swells into a lobe (500); the lobe gathers into a blob with the tail as a second blob at the
right (501), they join into one wide slab with white blobs in it (502) that squares off into a bar with a drip under
its right end (503-505), tilts (506-510) while the white blobs break into drops and strokes round the first letters,
then pulls in from the right and levels (512-514) into the rounded bar (x 88-234, y 244-292, radius 11). Hold: the
plain blue bar. Exit: it swells (605-607, x 80-247), then shrinks to the centre (609-614) and ends as a speck (615).
The LIST is right about the place; its «blue-to-light-blue gradient» is NOT a gradient: during the hold the bar is
one flat blue (540, 600); the lighter areas are soft gloss sweeps moving across it (right end 503-512, right half 514,
left 518, right end 530, left 560) -- skipped, so no _bands().
Lists, back to front: DRAWINGS_blue (#5a8cf0, the bar), DRAWINGS (#ffffff, the white blobs and drops of the entry).
Text (TITLES, front): «DRAG AND» (cap height about 8 px, centre 160,255.5) over «DROP» (cap height about 17 px, centre
161.5,276), white with a dark blue drop shadow, the pack's heavy rounded caps. The letters pop in one by one with
white splatter (510-520): approximated by t_in (DROP 20.40, DRAG AND 20.48). In the exit the text swells and shrinks
with the bar (a TITLE cannot scale): it stays put and leaves at 24.5.
Not captured: the gloss sweeps; the white splatter round the letters 516-524 (the hold starts at 516 with none) and
the letters forming out of white blobs (510-514: only the drops round them are drawn); 507, 509, 511, 513 are held
from the drawing before; the exit's slight squash of the text; the smoke background is never drawn.
Gloss (2026-12-01): DRAWINGS_gloss, a see-through pale list in front of the bar (OPACITY_gloss), bands of the bar
shape read off the grid frame by frame (hold frames put in by _gloss): the light on the right end as the bar forms and
settles (503-518) and two sweeps in the hold, right to left (528-534, 553-561). Their soft edges are drawn hard.
TITLE AUDIT (2026-12-03): the source promo's own English sample text («DRAG AND / DROP») is not copied: the titles say
«ARRASTRA Y / SUELTA» (Spanish sample text the user edits) at the same place; sizes and letter positions refitted to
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


FRAMES = [496, 497, 498, 499, 500, 501, 502, 503, 504, 505, 506, 508, 510, 512, 514, 516, 605, 607, 609, 611, 612, 613, 614, 615, 616]
TIMES = [round(f / 25.0, 4) for f in FRAMES]

DRAWINGS_blue = [
    # 0  (496) a thin blue drop shoots in low at the right
    [D(227, 255.5, 11, 4)],
    # 1  (497) it stretches into a streak
    [P([(190, 256), (195, 251), (210, 249), (222, 248), (232, 249), (237, 253), (234, 258), (222, 262), (205, 263),
        (193, 262)])],
    # 2  (498) the streak runs left, a thin bit above it
    [P([(122, 254), (130, 250), (145, 249), (165, 248), (190, 247), (210, 247), (228, 248), (234, 251), (235, 256),
        (230, 259), (210, 261), (190, 263), (170, 266), (150, 267), (132, 265), (122, 260)]), D(134, 244, 6, 2.5)],
    # 3  (499) its head hooks down at the left
    [P([(82, 258), (88, 252), (100, 249), (120, 247), (150, 246), (180, 245), (205, 245), (222, 247), (232, 250),
        (233, 254), (222, 256), (205, 257), (185, 260), (160, 263), (135, 265), (110, 266), (98, 268), (95, 274),
        (88, 277), (81, 274), (79, 266)]), S([(104, 241), (118, 239), (134, 239)], [1.5, 2.5, 2])],
    # 4  (500) the head swells into a lobe, the tail thins at the right
    [P([(80, 255), (88, 247), (100, 243), (120, 242), (140, 242), (160, 244), (178, 248), (190, 244), (200, 241),
        (212, 242), (222, 245), (226, 248), (220, 251), (205, 253), (190, 252), (178, 253), (160, 259), (135, 265),
        (115, 270), (108, 276), (108, 283), (100, 287), (88, 287), (80, 282), (77, 270)]),
     S([(78, 247), (85, 242), (95, 239), (101, 238)], [2.5, 2.5, 2, 1])],
    # 5  (501) the lobe gathers into a blob at the left, the tail a blob at the right
    [P([(84, 250), (90, 243), (105, 240), (130, 239), (150, 240), (162, 243), (165, 250), (160, 257), (150, 258),
        (145, 262), (150, 270), (150, 278), (143, 283), (130, 287), (115, 292), (100, 294), (88, 290), (82, 280),
        (82, 265)]), D(80, 243, 4.5, 5), D(99, 238, 1.5, 1.5),
     P([(198, 245), (205, 240), (215, 240), (222, 244), (229, 243), (229, 247), (222, 249), (215, 253), (205, 253),
        (198, 250)])],
    # 6  (502) one wide slab
    [P([(84, 255), (88, 245), (100, 240), (120, 238), (140, 238), (155, 240), (165, 243), (180, 244), (195, 240),
        (207, 238), (215, 242), (222, 250), (225, 262), (225, 273), (218, 280), (200, 283), (180, 286), (160, 291),
        (140, 295), (115, 296), (97, 293), (86, 285), (83, 270)]), D(75.5, 242.5, 4.5, 5.5), D(227, 243, 4, 3),
     D(186, 235, 1.5, 1.5)],
    # 7  (503) the slab squares off into a bar, a drip under its right end
    [P([(87, 250), (92, 242), (105, 239), (130, 238), (160, 238), (185, 239), (205, 239), (215, 242), (235, 245),
        (250, 247), (257, 252), (259, 265), (259, 280), (258, 293), (254, 300), (248, 300), (244, 293), (230, 291),
        (200, 292), (170, 294), (140, 295), (110, 297), (97, 295), (92, 285), (88, 270)]), D(73.5, 243.5, 5, 5)],
    # 8  (504)
    [P([(93, 250), (96, 242), (108, 238), (130, 237), (160, 237), (190, 238), (210, 239), (225, 242), (245, 245),
        (255, 248), (259, 255), (260, 280), (259, 295), (255, 302), (248, 300), (245, 292), (230, 290), (200, 291),
        (170, 294), (140, 296), (110, 298), (98, 296), (93, 285), (92, 265)]), D(71.5, 244.5, 4, 4.5)],
    # 9  (505) the bar
    [P([(97, 250), (100, 242), (110, 238), (130, 237), (160, 237), (190, 239), (210, 240), (230, 242), (250, 245),
        (258, 250), (261, 265), (261, 295), (257, 302), (248, 302), (230, 298), (200, 298), (170, 298), (130, 298),
        (105, 298), (98, 293), (96, 275)]), D(73.5, 246, 3.5, 4)],
    # 10  (506) the bar tilts, its right end lower
    [P([(98, 252), (102, 243), (112, 240), (130, 240), (160, 240), (190, 242), (210, 243), (230, 245), (250, 247),
        (258, 252), (261, 265), (261, 295), (259, 303), (250, 305), (230, 303), (200, 300), (170, 298), (140, 296),
        (115, 295), (102, 292), (97, 282)]), D(75.5, 247, 3.5, 3.5)],
    # 11  (508) a tilted rounded bar
    [RQ([(99, 241), (266, 248), (265, 299), (98, 293)], 8)],
    # 12  (510)
    [RQ([(98, 241), (263, 247), (262, 300), (97, 292)], 8)],
    # 13  (512) it pulls in from the right and levels
    [RQ([(93, 244), (245, 246), (247, 291), (93, 292)], 9)],
    # 14  (514) the bar settles
    [RR(88, 245, 236, 293, 11)],
    # 15  (516) hold (read at 540 and 600): the blue bar under «DRAG AND / DROP»
    [RR(88, 244, 234, 292, 11)],
    # 16  (605) exit: the bar swells
    [RR(85, 243, 237, 293, 11)],
    # 17  (607)
    [RR(80.5, 240.5, 247, 296, 12)],
    # 18  (609)
    [RR(83, 242, 245.5, 294.5, 12)],
    # 19  (611) and shrinks
    [RR(100, 247, 227, 289.5, 10)],
    # 20  (612)
    [RR(132, 257.5, 195, 278, 7)],
    # 21  (613)
    [RR(151, 262.5, 177, 272, 4)],
    # 22  (614) a sliver
    [RR(158, 265, 169, 269, 2)],
    # 23  (615) a speck
    [D(164, 267, 2, 1)],
    # 24  (616)
    [],
] # end DRAWINGS_blue

DRAWINGS = [
    # 0  (496)
    [],
    # 1  (497)
    [],
    # 2  (498)
    [],
    # 3  (499)
    [],
    # 4  (500)
    [],
    # 5  (501) white drops
    [D(114, 274, 5, 5), D(145, 284, 5.5, 4.5), D(192, 258.5, 5, 4)],
    # 6  (502) white blobs on the slab
    [D(123, 253.5, 7, 4.5), D(118, 273, 8, 7), D(151, 280, 10, 6.5), D(202, 258, 14, 6.5)],
    # 7  (503) white blobs
    [D(145.5, 249, 12.5, 9), D(127, 273.5, 8, 6.5), D(163.5, 280, 12.5, 8), D(213, 256.5, 16, 7.5),
     D(234.5, 249, 4.5, 2.5), D(188, 235.5, 1.5, 1.5)],
    # 8  (504)
    [D(148.5, 248, 11.5, 9), D(109.5, 266, 2, 2), D(130, 273, 7, 6), D(160, 277, 4.5, 5), D(167, 281, 8, 5.5),
     D(210, 252, 7, 5.5), D(225, 256, 10, 7), D(189, 234.5, 1.5, 1.5)],
    # 9  (505)
    [D(154.5, 247, 11.5, 8), D(111, 264.5, 4, 4), D(134.5, 272.5, 7.5, 6), D(107.5, 282, 2, 2),
     D(161.5, 283.5, 4.5, 4.5), D(171.5, 278.5, 5, 5), D(226, 253, 16, 6), D(212, 261.5, 3.5, 4),
     D(191, 234.5, 1.5, 1.5)],
    # 10  (506) the blobs start to break into strokes
    [D(161, 246.5, 11.5, 7.5), D(113.5, 262.5, 7, 5.5, -20), D(138, 271, 8.5, 5.5, -15), D(133, 276, 3, 2.5),
     D(111.5, 282.5, 3.5, 3.5), D(174.5, 279.5, 4.5, 4.5), S([(161, 283), (162, 290)], [2.5, 3]),
     S([(206, 268), (209, 260), (213, 252), (218, 249)], [3, 3.5, 3, 2]), D(233, 254.5, 12.5, 5.5),
     D(193, 235, 1.2, 1.2)],
    # 11  (508) drops and a white stroke
    [D(176, 244.5, 10, 7.5), D(125.5, 257, 6.5, 4.5), D(173, 257, 4, 4), D(218.5, 251, 4.5, 4), D(236, 252, 4.5, 4.5),
     D(246, 254, 4.5, 5), D(225, 255, 2, 2), S([(182, 288), (192, 286), (200, 281), (206, 274), (208, 266)],
     [2.5, 4, 4, 3.5, 2]), D(150, 271, 3, 3), D(140, 279, 3, 3), D(124, 279, 4.5, 3.5), D(128, 284, 3.5, 3),
     D(159, 287, 2, 2), D(114, 296, 3, 2.5), D(96, 290, 4, 2), D(164, 294, 2, 2), D(198, 234, 1.2, 1.2)],
    # 12  (510) the white breaks into drops round the first letters
    [D(172, 242, 3.5, 3.5), D(183, 247, 5, 4.5), D(131, 253, 5, 3.5), D(125, 260.5, 3, 3), D(104, 270, 3, 3),
     D(154, 265.5, 3, 2.5), D(131, 278, 3, 3), S([(107, 289), (115, 287), (122, 283), (125, 279)], [2.5, 3, 3, 2]),
     D(123.5, 296, 5.5, 4), D(146, 281, 2.5, 2.5), D(206, 270, 3, 2),
     S([(176, 290), (186, 291), (196, 288), (203, 281), (205, 277)], [3, 4, 4, 3, 1.5]), D(218, 247, 2.5, 2),
     D(222, 251, 2, 2), D(241, 251, 3.5, 3), D(247, 259, 3, 3), D(95, 250, 2.5, 2), D(165, 297, 2, 2)],
    # 13  (512)
    [D(130, 239, 2, 2), D(176, 241, 2.5, 2.5), D(198, 239, 2, 2), D(188, 249, 4, 3.5), D(247, 252, 3, 2.5),
     D(225, 250, 2, 2), D(114, 267, 7, 6), S([(124, 280), (128, 271), (132, 262)], [2.5, 3.5, 2.5]),
     D(180, 286, 13, 5), D(190, 282, 5, 5), D(130, 293, 4, 4.5), D(107, 288, 3, 3), D(196, 304, 1.5, 1.5)],
    # 14  (514) drops round the letters
    [D(130, 237, 2, 2), D(183, 239, 3, 3), D(199, 241, 2, 2), D(253, 253, 2.5, 2.5), D(248, 270, 2, 2),
     D(86, 292, 2, 2), D(136, 299, 3, 3), D(195, 303, 1.5, 1.5), D(118, 285, 6, 4), D(116, 274, 3, 3),
     D(107, 287, 2, 2), D(101, 274, 2, 2)],
    # 15  (516)
    [],
    # 16  (605)
    [],
    # 17  (607)
    [],
    # 18  (609)
    [],
    # 19  (611)
    [],
    # 20  (612)
    [],
    # 21  (613)
    [],
    # 22  (614)
    [],
    # 23  (615)
    [],
    # 24  (616)
    [],
] # end DRAWINGS

ORDER = ["DRAWINGS_blue", "DRAWINGS_gloss", "DRAWINGS"]   # back to front
COLOURS = {"DRAWINGS_blue": "#5a8cf0", "DRAWINGS": "#ffffff", "DRAWINGS_gloss": "#c4e0ff"}
OPACITY_gloss = 0.65   # the pale blue light is see-through
STYLE = "flat"
TITLES = [
    {"text": "SUELTA", "cx": 161.5, "cy": 276, "size_px": 18.2, "colour": "#ffffff", "t_in": 20.40, "t_out": 24.5,
     "front": True},
    {"text": "ARRASTRA Y", "cx": 160, "cy": 255.5, "size_px": 9.7, "colour": "#ffffff", "t_in": 20.48, "t_out": 24.5,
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
H = _at(_B, 516)   # the hold bar
DRAWINGS_gloss = _gloss({
    # light on the right end as the bar forms (503-511), then a sweep over it as it settles (512-518)
    503: GB(_at(_B, 503), 220, None), 504: GB(_at(_B, 504), 235, None), 505: GB(_at(_B, 505), 230, None),
    506: GB(_at(_B, 506), 235, None), 507: GB(_at(_B, 507), 240, None), 508: GB(_at(_B, 508), 235, None),
    509: GB(_at(_B, 509), 225, None), 510: GB(_at(_B, 510), 225, None), 511: GB(_at(_B, 511), 200, None),
    512: GB(_at(_B, 512), 165, None), 513: GB(_at(_B, 513), 150, None), 514: GB(_at(_B, 514), 120, None),
    515: GB(_at(_B, 515), None, None), 516: GB(H, 160, None), 517: GB(H, 200, None), 518: GB(H, 215, None),
    519: [],
    # two sweeps in the hold, in at the right end and out at the left (528-534, 553-561)
    528: GB(H, 210, None), 529: GB(H, 195, None), 530: GB(H, 180, None), 531: GB(H, 120, None),
    532: GB(H, None, None), 533: GB(H, None, 150), 534: GB(H, None, 120), 535: [],
    553: GB(H, 225, None), 554: GB(H, 210, None), 555: GB(H, 205, None), 556: GB(H, 165, None),
    557: GB(H, None, None), 558: GB(H, None, 155), 559: GB(H, None, 150), 560: GB(H, None, 130),
    561: GB(H, None, 110), 562: [],
})

# soft edges: each gloss band fades out at both sides, as the reference's light does
GRADIENT_gloss = ([(0.0, "#c4e0ff", 0.0), (0.5, "#c4e0ff", 1.0), (1.0, "#c4e0ff", 0.0)], 0.0)
