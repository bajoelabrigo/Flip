"""52589536 E03 (Redes: triángulo naranja Instagram, split screen LEFT pane, bottom left), drawing by drawing, read by
eye off the grid and written by hand. Sim px. --box 0,230,220,350. 24 fps, a new drawing every frame; video 9.0-12.83 s.
STATUS: done -- 44 entries: the flame entrance 216-230 on ones, 232 and 234 (231, 233 held), the set triangle held
234-240 (one drawing, the slight sway ignored), the bar coming out 241-254 on ones, the hold 255-295 (one body,
checked at 260 and 290; 262 and 272 only for the drifting white dash), the exit 296-307 (297, 299, 301 held), empty from 308.
Read at 1.9-2.5x grid crops; checked with the red outline on the reference; accepted at about +-5 px.
What happens: one orange flame lick rises at x ~100, y ~345 (216), a second and a third join (217-219) and grow tall
(220-221), lean together into a flaming pointed cluster (222) that sets into a rounded TRIANGLE with drips under its
base (223-225) and the Instagram glyph; it slides and tips down-left (226-229), the drips go (230) and it sets at
apex (34,252), base (19,320)-(79,302) (234). At 241 it turns upright (apex ~(58,252), base y ~311, x 28-89) while a
peach slab flips out from behind it tilted (241-243) and straightens into the bar x ~68-180, y ~271-303 (244-249);
a white crescent swoosh flies over the top (241-244), breaks into a drop and a teardrop that splashes into a white
bowl over the bar's right half (245-248), curls up at the bar's end (249-250) and breaks into drops (250-254).
Exit: the triangle swells and leans left, the bar stretches to the pane edge (296-302), both shrink and tilt up to
the right (303-304), a tilted sliver (305), a dash (306), a speck (307); gone at 308.
The LIST is right on the pane (left pane, not the middle one: the middle pane holds E02) and roughly on the places,
but the entrance starts at 216 (9.0 s), the triangle only sets at 234 (9.75) and turns upright at 241-244 (it is not
straight "by 10.0"), the bar comes out at 241 (10.04), and the exit swell is 296-302 (12.33-12.58) with the shrink
303-307, gone at 308 (12.83).
Lists (back to front): DRAWINGS_bar (#fcd29a, the peach bar), DRAWINGS (#fabe6e, the light-orange flames and
triangle, the glyph a hole for the Flip logo), DRAWINGS_white (#ffffff, the swoosh and its drops).
Text (TITLES, front): «JANET WILLIAMS» coral-red brush caps, x ~86-173, cap y ~280-291 (cap height ~10.5 at 3.5x),
centre (129,285); «yoga teacher» grey-taupe lowercase, x ~89-141, centre (115,297), x-height ~6; both pop in at 243
(10.125 s) and squash out with the bar to 304 (gone 12.708 s).
Not captured: the white inner edges of the flames and the thick white rim of the triangle (body), the soft glow
round the flames, the slight see-through of the bar, the thin orange/white accent dashes and the drifting white
specks of the hold, the slight sway of the hold (one drawing), the tiny white blob under the bar at 249.
Second pass (2026-12-01): the drips under the triangle at 224-225 re-read (the big round right drip, the dark crack
beside the glyph, the thin middle drip), and the dark inner tongue at 223.
TITLE AUDIT (2026-12-03): the source promo's own English sample text («yoga teacher») is not copied: the titles say
«profe de yoga» (Spanish sample text the user edits) at the same place; sizes and letter positions refitted to the old
line widths (measured with PIL on the same font). Everything above about the text describes the reference. The name is
kept. The line is aligned on the left under the name: its left edge is kept."""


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


FRAMES = [216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226, 227, 228, 229, 230, 232, 234, 241, 242, 243, 244, 245, 246, 247, 248, 249, 250, 251, 252, 253, 254, 255, 262, 272, 296, 298, 300, 302, 303, 304, 305, 306, 307, 308]
TIMES = [round(f / 24.0, 4) for f in FRAMES]

DRAWINGS_bar = [
    # 0  (216)
    [],
    # 1  (217)
    [],
    # 2  (218)
    [],
    # 3  (219)
    [],
    # 4  (220)
    [],
    # 5  (221)
    [],
    # 6  (222)
    [],
    # 7  (223)
    [],
    # 8  (224)
    [],
    # 9  (225)
    [],
    # 10  (226)
    [],
    # 11  (227)
    [],
    # 12  (228)
    [],
    # 13  (229)
    [],
    # 14  (230)
    [],
    # 15  (232)
    [],
    # 16  (234)
    [],
    # 17  (241) the peach slab peeks out behind the triangle
    [RQ([(50, 266), (70, 267), (73, 301), (56, 301)], 2)],
    # 18  (242) the slab flies right, tilted
    [RQ([(64, 263), (102, 266), (109, 290), (66, 302)], 3)],
    # 19  (243) a long tilted bar
    [RQ([(66, 274), (140, 266), (143, 292), (68, 304)], 3)],
    # 20  (244) the bar straightens
    [RR(68, 269, 159, 298, 3)],
    # 21  (245)
    [RR(68, 271, 167, 300, 3)],
    # 22  (246)
    [RR(68, 271, 173, 300, 3)],
    # 23  (247)
    [RR(68, 272, 177, 303, 3)],
    # 24  (248)
    [RR(68, 271, 179, 302, 3)],
    # 25  (249) full length
    [RR(68, 271, 179, 303, 3)],
    # 26  (250)
    [RR(68, 271, 180, 303, 3)],
    # 27  (251)
    [RR(68, 271, 180, 303, 3)],
    # 28  (252)
    [RR(68, 271, 180, 303, 3)],
    # 29  (253)
    [RR(68, 271, 180, 303, 3)],
    # 30  (254)
    [RR(68, 271, 180, 303, 3)],
    # 31  (255) the hold
    [RR(68, 271, 180, 303, 3)],
    # 32-33  (262, 272) the same hold: new drawings only for the drifting white dash and specks (DRAWINGS_edge)
    [RR(68, 271, 180, 303, 3)],
    [RR(68, 271, 180, 303, 3)],
    # 34  (296)
    [RR(64, 268, 190, 310, 3)],
    # 35  (298)
    [RR(60, 264, 191, 309, 3)],
    # 36  (300) it reaches the pane edge
    [RR(55, 265, 210, 307, 3)],
    # 37  (302)
    [RQ([(62, 273), (195, 267), (198, 300), (64, 315)], 3)],
    # 38  (303)
    [RQ([(62, 279), (185, 266), (188, 289), (70, 316)], 3)],
    # 39  (304)
    [RQ([(85, 280), (155, 269), (160, 283), (92, 307)], 3)],
    # 40  (305)
    [],
    # 41  (306)
    [],
    # 42  (307)
    [],
    # 43  (308)
    [],
] # end DRAWINGS_bar

DRAWINGS = [
    # 0  (216) a small orange flame lick rises
    [P([(100, 323), (102, 330), (104, 338), (103, 345), (98, 346), (96, 339), (98, 331)])],
    # 1  (217) it grows; a second small lick at the right
    [P([(100, 309), (102, 316), (101, 322), (104, 328), (106, 336), (105, 345), (97, 346), (96, 337), (99, 328), (98, 318)]),
     P([(129, 331), (132, 338), (133, 346), (126, 346), (125, 339)])],
    # 2  (218) two licks, wavy
    [P([(100, 296), (103, 304), (101, 312), (105, 318), (103, 326), (107, 333), (106, 346), (96, 347), (95, 336), (98, 326), (96, 318), (99, 310), (98, 302)]),
     P([(131, 318), (134, 326), (132, 333), (136, 340), (134, 347), (124, 347), (123, 338), (127, 330), (128, 322)])],
    # 3  (219) three licks: a thin one at the left
    [P([(101, 283), (105, 292), (103, 302), (108, 310), (105, 318), (110, 330), (108, 347), (94, 347), (92, 334), (97, 322), (94, 312), (99, 302), (98, 292)]),
     P([(132, 307), (135, 316), (133, 324), (137, 334), (135, 347), (121, 347), (120, 335), (124, 326), (125, 316)]),
     P([(85, 321), (86, 328), (81, 337), (80, 346), (75, 346), (75, 336), (80, 328)])],
    # 4  (220) the three licks taller
    [P([(100, 270), (104, 280), (101, 290), (108, 300), (106, 312), (111, 324), (108, 336), (110, 346), (92, 346), (93, 334), (91, 322), (97, 310), (95, 298), (99, 288), (97, 278)]),
     P([(130, 296), (136, 306), (134, 316), (138, 328), (135, 346), (120, 346), (121, 332), (125, 318), (124, 306)]),
     P([(83, 308), (86, 318), (84, 330), (86, 346), (77, 346), (76, 332), (79, 320)])],
    # 5  (221) taller still, the left lick leaning right
    [P([(100, 261), (104, 272), (102, 284), (109, 296), (107, 310), (112, 324), (110, 346), (90, 346), (91, 330), (92, 316), (96, 302), (95, 288), (98, 276)]),
     P([(124, 280), (132, 290), (134, 302), (137, 316), (136, 346), (118, 346), (119, 328), (122, 310), (121, 294)]),
     P([(88, 286), (88, 300), (84, 316), (86, 346), (76, 346), (74, 328), (79, 310), (84, 296)])],
    # 6  (222) the licks lean together into a pointed cluster
    [P([(104, 248), (108, 256), (113, 262), (118, 275), (124, 285), (132, 295), (138, 305), (140, 315), (137, 328), (136, 340), (127, 342), (122, 338), (118, 342), (110, 342), (104, 338), (98, 342), (88, 342), (82, 336), (76, 342), (73, 330), (74, 315), (80, 300), (86, 288), (92, 275), (97, 262), (100, 253)]),
     HS([(117, 282), (118, 300), (117, 320)], [1.2, 1.5, 1.2]), HS([(91, 292), (92, 310), (90, 328)], [1, 1.3, 1])],
    # 7  (223) a flaming triangle; the logo shows
    [P([(104, 249), (112, 262), (120, 276), (128, 290), (135, 303), (139, 312), (136, 322), (137, 336), (134, 344), (128, 340), (122, 338), (118, 344), (112, 340), (106, 344), (98, 339), (92, 344), (86, 338), (80, 334), (74, 328), (73, 318), (80, 305), (88, 290), (96, 272), (100, 260)]),
     HS([(113, 310), (114, 322), (113, 334)], [1, 1.2, 1]), HS([(105, 264), (104, 272), (103, 282)], [0.5, 1.5, 2]),
     RR(90, 283, 114, 307, 6, True)],
    # 8  (224) the triangle sets: a big round drip under its right base, a dark crack from the glyph down to the
    #    bay beside it, a thin drip in the middle and a white lick at the left corner
    [P([(98, 249), (104, 258), (112, 270), (120, 282), (128, 295), (134, 306), (137, 314), (137, 322), (136, 330),
        (132, 337), (126, 341), (119, 343), (114, 340), (112, 336), (108, 335), (106, 334), (103, 338), (98, 341),
        (96, 338), (93, 330), (90, 323), (84, 322), (80, 330), (75, 336), (71, 328), (70, 318), (72, 310), (80, 296),
        (88, 280), (94, 262)]),
     HS([(109, 292), (108, 305), (109, 318), (110, 330), (111, 337)], [0.6, 1, 1.2, 1.5, 1.5]),
     RR(88, 283, 112, 307, 6, True)],
    # 9  (225) it tilts left: drips hang under the base (the right one longest), the dark crack beside the glyph
    [P([(95, 248), (104, 262), (114, 278), (124, 294), (131, 306), (135, 314), (138, 324), (141, 333), (140, 339),
        (136, 338), (133, 334), (127, 335), (122, 333), (119, 326), (117, 320), (116, 330), (114, 338), (113, 342), (110, 334), (108, 326),
        (104, 322), (100, 326), (96, 334), (92, 337), (88, 330), (84, 324), (78, 322), (72, 326), (69, 330),
        (66, 322), (64, 314), (72, 300), (82, 282), (90, 262)]),
     HS([(109, 291), (108, 302), (109, 314), (111, 324)], [0.6, 1, 1.2, 1]),
     RR(81, 283, 103, 306, 6, True)],
    # 10  (226) the triangle slides down-left, drips under its right base
    [P([(82, 250), (92, 266), (102, 282), (112, 298), (121, 311), (120, 320), (117, 330), (113, 322), (108, 316), (103, 322), (98, 316), (92, 318), (89, 326), (85, 330), (83, 320), (78, 318), (68, 318), (57, 318), (64, 300), (72, 280), (78, 262)]),
     RR(74, 283, 97, 306, 6, True)],
    # 11  (227)
    [P([(58, 251), (70, 268), (82, 284), (94, 300), (103, 309), (102, 318), (100, 327), (96, 320), (92, 316), (88, 322), (84, 318), (78, 322), (74, 316), (62, 316), (50, 317), (40, 318), (46, 300), (52, 280), (55, 262)]),
     RR(53, 281, 76, 305, 6, True)],
    # 12  (228) it tips, the base sloping up to the right
    [P([(46, 252), (58, 266), (70, 280), (82, 294), (92, 304), (90, 310), (86, 316), (82, 312), (76, 318), (72, 314), (66, 318), (62, 323), (58, 316), (46, 316), (32, 318), (36, 300), (40, 280), (43, 264)]),
     RR(43, 279, 66, 303, 6, True)],
    # 13  (229)
    [P([(40, 252), (52, 266), (64, 280), (76, 292), (87, 303), (84, 308), (80, 312), (76, 318), (72, 314), (64, 316), (52, 318), (40, 319), (25, 320), (29, 300), (33, 280), (37, 264)]),
     RR(36, 280, 59, 304, 6, True)],
    # 14  (230) the drips are gone: a clean rounded triangle, still sliding
    [RT([(36, 252), (83, 304), (22, 317)], 4), RR(34, 281, 58, 305, 6, True)],
    # 15  (232) (231 held)
    [RT([(33, 252), (80, 305), (21, 319)], 4), RR(31, 280, 55, 304, 6, True)],
    # 16  (234) set at the bottom left (233 held); held to 240 (the slight sway ignored)
    [RT([(34, 252), (79, 302), (19, 320)], 4), RR(30, 281, 54, 305, 6, True)],
    # 17  (241) the triangle starts to turn upright; a white swoosh and a peach slab flick out at its right edge
    [RT([(38, 253), (81, 305), (21, 318)], 4), RR(36, 281, 60, 305, 6, True)],
    # 18  (242) more upright
    [RT([(52, 251), (84, 304), (24, 316)], 4), RR(37, 282, 61, 306, 6, True)],
    # 19  (243)
    [RT([(53, 252), (86, 305), (26, 317)], 4), RR(38, 283, 62, 307, 6, True)],
    # 20  (244) upright isosceles triangle
    [RT([(56, 251), (88, 310), (27, 311)], 4), RR(44, 279, 68, 303, 6, True)],
    # 21  (245)
    [RT([(56, 251), (90, 312), (28, 312)], 4), RR(45, 280, 69, 304, 6, True)],
    # 22  (246)
    [RT([(56, 251), (90, 311), (28, 311)], 4), RR(45, 282, 69, 306, 6, True)],
    # 23  (247)
    [RT([(58, 251), (89, 310), (28, 311)], 4), RR(46, 279, 70, 303, 6, True)],
    # 24  (248)
    [RT([(58, 252), (90, 311), (28, 311)], 4), RR(46, 280, 70, 304, 6, True)],
    # 25  (249)
    [RT([(58, 252), (89, 311), (28, 311)], 4), RR(46, 280, 70, 304, 6, True)],
    # 26  (250) as read, unchanged
    [RT([(58, 252), (89, 311), (28, 311)], 4), RR(46, 280, 70, 304, 6, True)],
    # 27  (251) as read, unchanged
    [RT([(58, 252), (89, 311), (28, 311)], 4), RR(46, 280, 70, 304, 6, True)],
    # 28  (252) as read, unchanged
    [RT([(58, 252), (89, 311), (28, 311)], 4), RR(46, 280, 70, 304, 6, True)],
    # 29  (253) as read, unchanged
    [RT([(58, 252), (89, 311), (28, 311)], 4), RR(46, 280, 70, 304, 6, True)],
    # 30  (254) as read, unchanged
    [RT([(58, 252), (89, 311), (28, 311)], 4), RR(46, 280, 70, 304, 6, True)],
    # 31  (255) the hold, 255-295 (the slight bob ignored)
    [RT([(58, 252), (89, 311), (28, 311)], 4), RR(46, 280, 70, 304, 6, True)],
    # 32-33  (262, 272) the same hold (new drawings only for the drifting white specks)
    [RT([(58, 252), (89, 311), (28, 311)], 4), RR(46, 280, 70, 304, 6, True)],
    [RT([(58, 252), (89, 311), (28, 311)], 4), RR(46, 280, 70, 304, 6, True)],
    # 34  (296) exit: the triangle swells and leans left (297 held)
    [RT([(50, 244), (86, 316), (14, 316)], 4), RR(34, 280, 62, 308, 7, True)],
    # 35  (298) (299 held)
    [RT([(43, 240), (82, 317), (2, 317)], 4), RR(28, 283, 57, 311, 7, True)],
    # 36  (300) biggest (301 held)
    [RT([(39, 240), (81, 318), (-2, 318)], 4), RR(22, 281, 51, 310, 7, True)],
    # 37  (302) shrinking back
    [RT([(45, 245), (85, 318), (10, 319)], 4), RR(31, 279, 59, 307, 7, True)],
    # 38  (303) smaller, the bar tilts up to the right
    [RT([(50, 255), (80, 321), (25, 321)], 3), RR(40, 288, 60, 309, 5, True)],
    # 39  (304) small and tipped right
    [RT([(74, 276), (103, 317), (63, 320)], 3), RR(70, 293, 85, 307, 4, True)],
    # 40  (305) all of it squeezed into a tilted sliver
    [S([(98, 297), (110, 291), (120, 285), (129, 280)], [5, 4, 3, 2])],
    # 41  (306) a short dash
    [S([(109, 291), (115, 288), (121, 284)], [2, 1.8, 1.2])],
    # 42  (307) a speck; gone at 308
    [D(115, 287, 2, 1, -30)],
    # 43  (308)
    [],
] # end DRAWINGS

DRAWINGS_white = [
    # 0  (216)
    [],
    # 1  (217)
    [],
    # 2  (218)
    [],
    # 3  (219)
    [],
    # 4  (220)
    [],
    # 5  (221)
    [],
    # 6  (222)
    [],
    # 7  (223)
    [],
    # 8  (224)
    [],
    # 9  (225)
    [],
    # 10  (226)
    [],
    # 11  (227)
    [],
    # 12  (228)
    [],
    # 13  (229)
    [],
    # 14  (230)
    [],
    # 15  (232)
    [],
    # 16  (234)
    [],
    # 17  (241) a white crescent swoosh over the triangle's top
    [P([(44, 266), (50, 255), (58, 249), (70, 246), (88, 246), (84, 250), (72, 254), (64, 261), (59, 272), (52, 272)])],
    # 18  (242)
    [P([(44, 274), (50, 262), (60, 254), (74, 249), (92, 248), (88, 252), (76, 255), (64, 261), (54, 270)])],
    # 19  (243) thinner, lifting off
    [P([(58, 254), (66, 248), (78, 245), (90, 248), (100, 255), (90, 252), (78, 250), (66, 253)])],
    # 20  (244) the swoosh shrinks to a small arc
    [P([(71, 249), (78, 246), (88, 246), (96, 250), (100, 257), (94, 253), (86, 251), (76, 251)])],
    # 21  (245) it breaks: a drop and a falling teardrop
    [D(79, 252.5, 5, 2.5), S([(88, 251), (96, 255), (103, 261), (106, 266)], [1.5, 3, 4.5, 4])],
    # 22  (246)
    [D(83, 252, 3.5, 2), S([(98, 257), (104, 262), (110, 268), (115, 276), (116, 283)], [1.5, 3, 4.5, 6, 5])],
    # 23  (247) the teardrop splashes into a white bowl over the bar's right half, two drops behind
    [P([(106, 268), (113, 270), (116, 282), (122, 292), (135, 295), (150, 292), (165, 289), (175, 292), (172, 305), (160, 314), (140, 318), (120, 316), (110, 306), (106, 290)]),
     D(87, 255, 2, 2), D(102, 262, 2.5, 2.5)],
    # 24  (248) the bowl slides right, its right tip curling up
    [P([(119, 293), (126, 298), (140, 301), (155, 298), (168, 292), (179, 284), (180, 296), (172, 308), (158, 316), (140, 320), (125, 318), (118, 308)]),
     D(87, 255, 2, 2), D(102, 265, 2, 2)],
    # 25  (249) a crescent curling up at the bar's right end
    [P([(176, 264), (182, 272), (184, 284), (180, 296), (170, 306), (158, 310), (145, 311), (135, 308), (140, 303), (155, 302), (166, 296), (174, 284), (175, 274)]),
     D(90, 262, 1.5, 1.5), D(102, 268, 2, 2)],
    # 26  (250) the crescent thins into an arc at the bar's end, two blobs drop under the bar
    [S([(176, 262), (181, 270), (182, 280), (180, 292), (176, 300)], [3, 5, 6, 5, 3]), D(152, 307, 10, 6), D(123, 302, 5, 4)],
    # 27  (251)
    [S([(177, 258), (182, 266), (184, 275), (182, 282)], [2.5, 4, 4, 3]), D(165, 302, 6, 5), D(131, 311, 4, 3)],
    # 28  (252) drops
    [D(173, 262, 3, 5), D(167, 302, 3, 4), D(131, 311, 4, 3)],
    # 29  (253)
    [D(171, 259, 4, 2.5), D(177, 268, 2, 3), D(136, 313, 3, 3)],
    # 30  (254) last specks and a thin dash
    [D(166, 260, 2.5, 2), D(173, 262, 1.5, 2), S([(115, 267), (125, 267)], [0.8, 0.8]), D(140, 311, 2.5, 2)],
    # 31  (255)
    [],
    # 32  (262)
    [],
    # 33  (272)
    [],
    # 34  (296)
    [],
    # 35  (298)
    [],
    # 36  (300)
    [],
    # 37  (302)
    [],
    # 38  (303)
    [],
    # 39  (304)
    [],
    # 40  (305)
    [],
    # 41  (306)
    [],
    # 42  (307)
    [],
    # 43  (308)
    [],
] # end DRAWINGS_white


# --- The bright white edges (DRAWINGS_edge, white, in front, with the warm halo as its glow) ----------------------
# The triangle's thin white rim runs all round it (drips included while it sets), so it is a stroke along our own
# triangle outline (the shape right before the glyph hole). The flame licks of the entrance have white cores and lit
# sides, read drawing by drawing; the hold's leftover white dash and specks drift, read at 255, 262 and 272.
def _outline(d, hw=1.1):
    out = []
    for k, it in enumerate(d):
        if it[0] == "p" and k + 1 < len(d) and d[k + 1][0] == "hp":
            pts = list(it[1]) + [it[1][0]]
            out.append(("s", pts, [hw] * len(pts)))
    return out


_LICKS = [
    # 0  (216)
    [S([(100, 326), (98, 335), (100, 344)], [0.5, 1.2, 1])],
    # 1  (217)
    [S([(100, 314), (98, 325), (101, 336), (99, 344)], [0.5, 1.5, 1.8, 1.2]), S([(127, 337), (126, 344)], [0.8, 1.2])],
    # 2  (218)
    [S([(98, 300), (96, 315), (97, 330), (99, 344)], [0.5, 1.5, 1.8, 1.2]), S([(106, 318), (107, 332)], [1, 1.2]),
     S([(125, 322), (124, 335), (126, 344)], [0.6, 1.5, 1.2])],
    # 3  (219)
    [S([(83, 326), (78, 335), (77, 343)], [0.5, 1.4, 1.2]),
     S([(102, 284), (100, 300), (96, 315), (98, 330), (101, 340)], [0.5, 1.5, 2, 2, 1.2]),
     S([(106, 300), (108, 315), (105, 330)], [0.6, 1.4, 1]), S([(130, 309), (126, 322), (127, 335)], [0.5, 1.5, 1.2])],
    # 4  (220)
    [S([(81, 308), (79, 320), (80, 333), (82, 342)], [0.5, 1.4, 1.6, 1]),
     S([(100, 272), (102, 285), (99, 298), (103, 312), (100, 328), (104, 342)], [0.5, 1.5, 2, 2.2, 2.2, 1.2]),
     S([(124, 298), (126, 312), (124, 326), (128, 340)], [0.5, 1.5, 1.8, 1.2]), S([(133, 305), (134, 320), (132, 335)], [0.5, 1.2, 1])],
    # 5  (221)
    [S([(84, 290), (80, 305), (77, 320), (78, 335)], [0.5, 1.6, 1.8, 1.2]),
     S([(104, 258), (100, 275), (98, 295), (95, 315), (98, 332)], [0.5, 1.6, 2, 2, 1.2]),
     S([(107, 275), (108, 295), (105, 315)], [0.5, 1.4, 1]),
     S([(122, 285), (125, 300), (128, 315), (133, 330)], [0.5, 1.6, 1.8, 1.2]), S([(131, 298), (134, 315)], [0.6, 1.2])],
    # 6  (222) the pointed cluster: both outer sides lit, two inner strands
    [S([(103, 252), (95, 270), (86, 290), (80, 310), (77, 330), (78, 342)], [0.5, 1.6, 2, 2, 1.8, 1]),
     S([(106, 252), (115, 275), (125, 295), (133, 315), (136, 335)], [0.5, 1.2, 1.4, 1.4, 1]),
     S([(98, 280), (96, 300), (98, 320)], [0.5, 1.4, 1]), S([(112, 290), (114, 310), (112, 330)], [0.5, 1.4, 1])],
]
_SPECKS = {31: [S([(122, 268), (131, 268)], [0.8, 0.8]), D(173, 261, 1.6, 1.6), D(141, 311, 1.6, 1.6)],   # 255
           32: [S([(110, 308), (123, 308)], [0.8, 0.8])]}                                                   # 262
DRAWINGS_edge = [(_LICKS[i] if i < len(_LICKS) else []) + _outline(d) + _SPECKS.get(i, []) for i, d in enumerate(DRAWINGS)]
GLOW_edge = ("#ffd9a0", 8, 0.55)   # the warm glow round the flames and the triangle

ORDER = ["DRAWINGS_bar", "DRAWINGS", "DRAWINGS_white", "DRAWINGS_edge"]   # back to front
COLOURS = {"DRAWINGS_bar": "#fcd29a", "DRAWINGS": "#fabe6e", "DRAWINGS_white": "#ffffff", "DRAWINGS_edge": "#ffffff"}
assert len(DRAWINGS_edge) == len(DRAWINGS) == len(DRAWINGS_bar) == len(DRAWINGS_white) == len(TIMES)
STYLE = "flat"
TITLES = [
    {"text": "JANET WILLIAMS", "cx": 129, "cy": 285, "size_px": 9.5, "colour": "#e84a5f", "t_in": 10.125,
     "t_out": 12.708, "front": True},
    {"text": "profe de yoga", "cx": 121.4, "cy": 297, "size_px": 8.5, "colour": "#9a8a80", "t_in": 10.125,
     "t_out": 12.708, "front": True},
]

# The «Tu logo» slot over the Instagram glyph hole in the triangle during the hold (ref_pack.logo): centre and side in sim px, times in s.
LOGOS = [{"cx": 58.5, "cy": 292.5, "size": 21, "t_in": 10.3333, "t_out": 12.3333}]
