"""52059047 E07 (Redes: círculo azul Threads, «@YOURACCOUNT», lower left over the purple smoke), drawing by drawing,
read by eye off the grid and written by hand. Sim px. --box 90,190,240,340. 25 fps, video 14.84-19.04 s.
STATUS: done -- 32 entries: the entry 371-380 on ones, 382-392 every 2-3 frames, the hold 394-435 (one drawing, read at
420), the white flood 436-446 every 2 frames, the light-blue hold 448-461 (one drawing), the exit 462-466 on ones,
then 468, 470, 473 held 2-3 frames each, empty from 476. Read at 2.6-3x grid crops; checked with the red outline on
the reference; accepted at about +-5 px.
What happens: a small blue drop (371) swells into a long drop (372) and a crescent (373) whose lobe sweeps up into a C
(374), runs on round the right and down as a spiral arm (375-376), the arm curling round the bottom into a blob with
white liquid in it (376-377); the spiral closes into a big blob (378-380) while the white winds into the Threads mark,
and rounds into the circle (382-392, centre 160.5,276, 43.5 x 43) with a white band round the mark breaking into
drops on the rim. Hold: the blue circle with the Threads mark (a HOLE of its rough outline: the Flip logo goes there).
436-446: white liquid floods the circle and draws back (blue streaks, a crescent at the right, a white swirl where the
mark was); from 448 the circle is light blue and the mark has faded. Exit: a thick white C wraps the circle from the
left (462), swallowing the letters, lifts off (463-465) while the circle breaks up, the white flies apart into two
arcs (466-468) and bits (470-475).
Lists, back to front: DRAWINGS_blue (#5598f0), DRAWINGS_lblue (#8db9f7, the faded circle from 448), DRAWINGS
(#ffffff, the white liquid).
Text (TITLES, front): «@YOURACCOUNT», white with a blue drop shadow, set on an arc over the circle (from @ at 114,244
over the top at about 161,224 down to T at 200,237; cap height about 8 px). A TITLE cannot bend, so it is split into
five pieces placed along the arc («@Y», «OUR», «ACC», «OUN», «T»), each upright: the arc is approximate (the letters
should tilt along it). They write on with the entry (372-379) and are swallowed one piece after another by the white
C in the exit (462-466).
Not captured: the soft gloss sweeps over the circle (about 395, 410, 434 and 448-452), the fading of the mark at
448-452 (the hole just ends at 448), the blue curl's darker shading, the finest white specks on the rim (384-392) and
the last specks at 476-477; 381, 383, 385, 387-388, 390-391, 393, 467, 469 are held from the drawing before; the
white swirl inside the blob 376-382 and at 444-446 is simplified to a few strokes; the smoke background is never
drawn.
Gloss (2026-12-01): DRAWINGS_gloss, a see-through pale list in front of the bar (OPACITY_gloss), bands of the bar
shape read off the grid frame by frame (hold frames put in by _gloss): pale cyan light as the circle settles
(392-396), a diagonal sweep (409-413), the light before the white flood (432-435) and over the light-blue circle
(448-451). Their soft edges are drawn hard.
"""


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


FRAMES = [371, 372, 373, 374, 375, 376, 377, 378, 379, 380, 382, 384, 386, 389, 392, 394, 436, 438, 440, 442, 444, 446, 448, 462, 463, 464, 465, 466, 468, 470, 473, 476]
TIMES = [round(f / 25.0, 4) for f in FRAMES]

DRAWINGS_blue = [
    # 0  (371) a small slanted blue drop
    [P([(152, 251), (156, 248), (165, 246), (172, 243), (176, 240), (179, 240), (178, 245), (173, 252), (165, 255),
        (156, 256), (152, 254)])],
    # 1  (372) it swells into a long drop, its tip up at the right
    [P([(135, 252), (145, 250), (160, 250), (170, 248), (176, 244), (182, 242), (184, 244), (182, 252), (172, 260),
        (160, 264), (145, 266), (137, 264), (133, 258)])],
    # 2  (373) a crescent: a lobe rises at the left
    [P([(103, 232), (108, 226), (114, 227), (117, 233), (116, 242), (122, 248), (135, 252), (150, 253), (165, 251),
        (176, 247), (180, 248), (178, 255), (170, 263), (158, 270), (140, 275), (122, 276), (108, 274), (100, 267),
        (98, 255), (100, 242)])],
    # 3  (374) the lobe sweeps up and over into a C open to the right
    [P([(181, 205), (181, 214), (176, 219), (165, 218), (152, 216), (138, 219), (125, 225), (116, 233), (112, 243),
        (115, 252), (124, 256), (138, 256), (150, 256), (157, 259), (155, 269), (140, 274), (130, 277), (118, 277),
        (105, 272), (96, 262), (92, 250), (93, 240), (100, 228), (110, 218), (122, 210), (135, 202), (150, 199),
        (165, 199), (175, 201)])],
    # 4  (375) the top of the C runs on round the right and down: a spiral arm
    [P([(150, 264), (145, 273), (130, 275), (112, 272), (98, 265), (90, 252), (91, 238), (98, 226), (110, 217),
        (125, 212), (140, 206), (155, 200), (170, 196), (185, 195), (197, 198), (210, 208), (219, 225), (226, 245),
        (230, 272), (225, 292), (217, 305), (205, 318), (195, 328), (180, 330), (175, 322), (190, 305), (200, 290),
        (205, 270), (202, 252), (196, 236), (190, 225), (173, 217), (153, 219), (128, 225), (115, 235), (110, 249),
        (115, 257), (130, 258), (140, 258), (148, 259)])],
    # 5  (376) the arm curls round the bottom into a blob; the upper arm hangs at the left
    [P([(137, 262), (128, 257), (116, 254), (110, 246), (112, 236), (120, 226), (135, 219), (150, 216), (170, 216),
        (185, 220), (195, 230), (198, 247), (198, 270), (194, 288), (188, 302), (180, 310), (167, 310), (157, 300),
        (150, 292), (140, 291), (130, 297), (127, 310), (135, 322), (150, 333), (170, 337), (190, 334), (205, 326),
        (217, 313), (225, 293), (229, 270), (226, 243), (218, 220), (201, 203), (180, 196), (157, 197), (132, 206),
        (110, 218), (98, 235), (96, 250), (103, 262), (115, 269), (130, 270)])],
    # 6  (377) the blob swells up into the spiral, a dark notch in it
    [P([(110, 260), (113, 245), (118, 232), (127, 222), (147, 216), (170, 214), (187, 218), (200, 228), (204, 240),
        (200, 250), (190, 247), (177, 240), (157, 239), (137, 248), (126, 262), (123, 290), (133, 315), (150, 332),
        (177, 336), (203, 329), (220, 309), (228, 285), (230, 262), (225, 232), (213, 212), (197, 202), (170, 198),
        (147, 202), (120, 212), (103, 225), (97, 240), (100, 252), (105, 260)]),
     HP([(173, 266), (185, 262), (195, 262), (197, 272), (190, 283), (178, 292), (167, 296), (166, 285)])],
    # 7  (378) the spiral closes into a big blob, the arm still arching over it behind the letters
    [P([(95, 255), (92, 243), (97, 230), (105, 218), (117, 210), (135, 205), (160, 204), (180, 207), (200, 211),
        (213, 222), (227, 240), (233, 263), (235, 280), (230, 303), (220, 320), (197, 332), (170, 334), (147, 332),
        (127, 320), (117, 300), (117, 277), (123, 260), (140, 250), (160, 245), (180, 245), (190, 249), (196, 240),
        (190, 228), (175, 222), (155, 221), (135, 225), (120, 233), (112, 245), (105, 256)])],
    # 8  (379) the arm breaks off: a round blob, a strip rising at its top right, a drop at the left
    [P([(113, 285), (118, 268), (130, 256), (147, 249), (165, 243), (180, 240), (195, 241), (200, 232), (205, 222),
        (212, 225), (212, 240), (222, 252), (230, 268), (234, 285), (231, 305), (222, 320), (203, 331), (170, 335),
        (140, 327), (120, 312), (113, 297)]), D(98, 240, 8, 10), D(113, 210, 4, 3.5)],
    # 9  (380) a round blue blob, a drop flying off at the left
    [P([(110, 283), (118, 262), (140, 247), (173, 242), (200, 248), (223, 263), (227, 287), (222, 310), (200, 328),
        (173, 333), (147, 332), (123, 323), (112, 307)]), D(98, 237, 5, 8)],
    # 10  (382) the blob rounds up into the circle
    [P([(112, 275), (122, 255), (140, 241), (163, 234), (185, 238), (207, 247), (222, 259), (227, 285), (222, 312),
        (207, 326), (190, 332), (157, 332), (130, 322), (113, 302)]), D(95, 231, 5, 7), D(115, 206, 3, 3)],
    # 11  (384) the circle, a little lumpy; the Threads mark has formed (hole)
    [P([(110, 287), (113, 265), (122, 250), (135, 240), (150, 234), (170, 233), (190, 237), (205, 247), (212, 265),
        (213, 290), (208, 310), (195, 322), (175, 328), (150, 328), (130, 322), (117, 308)]),
     HP([(142, 278), (146, 265), (156, 259), (168, 258), (180, 263), (189, 275), (189, 292), (183, 304), (168, 310),
         (152, 308), (143, 298)])],
    # 12  (386)
    [P([(110, 285), (113, 262), (122, 247), (135, 236), (150, 229), (172, 228), (192, 234), (207, 247), (214, 268),
        (215, 292), (208, 312), (192, 325), (167, 330), (140, 327), (122, 318), (113, 305)]),
     HP([(143, 270), (147, 258), (157, 251), (170, 250), (182, 256), (189, 268), (190, 285), (185, 298), (172, 305),
         (157, 304), (146, 296), (142, 284)])],
    # 13  (389)
    [D(160, 277, 48, 46),
     HP([(138, 272), (143, 260), (153, 254), (165, 254), (175, 260), (180, 272), (180, 290), (174, 302), (160, 307),
         (147, 304), (139, 294), (137, 283)])],
    # 14  (392) the clean circle, white drops left on its rim
    [D(161, 276.5, 44, 43.5),
     HP([(140, 268), (146, 256), (158, 250), (170, 251), (180, 258), (183, 272), (183, 288), (178, 298), (166, 303),
         (152, 302), (142, 294), (139, 282)])],
    # 15  (394) hold to 433: the blue circle with the Threads mark (hole); read at 420
    [D(160.5, 276, 43.5, 43),
     HP([(140, 268), (146, 256), (158, 250), (170, 251), (180, 258), (183, 272), (183, 288), (178, 298), (166, 303),
         (152, 302), (142, 294), (139, 282)])],
    # 16  (436) white liquid floods the circle (the mark is under it)
    [D(160.5, 276, 43.5, 43)],
    # 17  (438)
    [D(160.5, 276, 43.5, 43)],
    # 18  (440)
    [D(160.5, 276, 43.5, 43)],
    # 19  (442)
    [D(160.5, 276, 43.5, 43)],
    # 20  (444)
    [D(160.5, 276, 43.5, 43)],
    # 21  (446)
    [D(160.5, 276, 43.5, 43)],
    # 22  (448) the circle turns light blue and the mark fades (soft sweep not drawn); held to 461
    [],
    # 23  (462)
    [],
    # 24  (463)
    [],
    # 25  (464)
    [],
    # 26  (465)
    [],
    # 27  (466)
    [],
    # 28  (468)
    [],
    # 29  (470)
    [],
    # 30  (473)
    [],
    # 31  (476) gone (the last specks not drawn)
    [],
] # end DRAWINGS_blue

DRAWINGS = [
    # 0  (371)
    [],
    # 1  (372)
    [],
    # 2  (373)
    [],
    # 3  (374)
    [],
    # 4  (375) a white streak down the inside of the arm
    [S([(207, 286), (200, 298), (190, 310), (183, 318)], [1, 2.5, 3, 2])],
    # 5  (376) white liquid in the blob
    [P([(145, 293), (150, 292), (155, 305), (165, 313), (180, 314), (192, 308), (200, 300), (205, 295), (203, 305),
        (196, 318), (185, 326), (165, 328), (152, 322), (146, 310)])],
    # 6  (377)
    [P([(147, 272), (158, 268), (160, 280), (152, 295), (155, 308), (170, 313), (185, 310), (195, 305), (200, 303),
        (198, 315), (188, 325), (170, 328), (150, 327), (138, 320), (135, 300), (140, 282)])],
    # 7  (378) the white swirl in the blob
    [P([(122, 295), (132, 293), (140, 300), (148, 292), (150, 278), (160, 270), (175, 267), (185, 272), (178, 277),
        (165, 278), (160, 290), (170, 293), (185, 286), (195, 290), (205, 300), (214, 293), (217, 300), (213, 313),
        (200, 322), (180, 326), (160, 327), (143, 327), (130, 318), (122, 305)]),
     HP([(168, 300), (180, 297), (190, 302), (183, 310), (170, 309)])],
    # 8  (379)
    [P([(110, 290), (120, 283), (135, 288), (145, 282), (150, 270), (163, 263), (180, 263), (188, 270), (178, 274),
        (165, 275), (160, 290), (172, 295), (188, 288), (200, 292), (208, 302), (215, 298), (213, 312), (200, 323),
        (180, 330), (155, 330), (135, 325), (120, 315), (112, 302)]),
     HP([(168, 302), (182, 298), (192, 305), (185, 312), (170, 311)])],
    # 9  (380) the white swirl winds into a spiral (the Threads mark forming)
    [P([(108, 268), (122, 262), (140, 262), (150, 263), (145, 270), (135, 272), (130, 285), (133, 300), (140, 310),
        (150, 316), (158, 322), (150, 328), (135, 328), (122, 322), (113, 310), (108, 290)]),
     S([(150, 268), (160, 262), (172, 261), (182, 265), (185, 272)], [3, 4, 4, 4, 3]),
     S([(165, 285), (175, 282), (183, 288), (185, 298), (180, 308), (168, 312), (158, 306), (156, 296), (162, 289),
        (172, 290), (176, 297)], [3.5] * 11),
     S([(140, 318), (155, 322), (170, 322), (185, 316)], [3, 3.5, 3.5, 2.5])],
    # 10  (382) white up the left with a tongue to the top; the spiral
    [P([(110, 260), (118, 248), (132, 240), (148, 232), (158, 228), (160, 235), (150, 245), (140, 255), (132, 265),
        (128, 280), (130, 300), (135, 315), (140, 322), (130, 325), (118, 318), (110, 300), (108, 280)]),
     S([(140, 262), (150, 253), (165, 248), (180, 248), (190, 256)], [3.5, 4.5, 4.5, 4.5, 3.5]),
     S([(160, 275), (175, 275), (185, 285), (186, 300), (178, 312), (163, 315), (152, 306), (150, 293), (158, 284),
        (170, 285), (176, 295)], [4] * 11),
     S([(135, 318), (150, 323), (168, 323), (185, 316)], [3, 4, 4, 3])],
    # 11  (384) a thick white band round the top left
    [S([(122, 318), (114, 300), (112, 280), (116, 262), (126, 250), (145, 243), (170, 241), (190, 244), (200, 250)],
       [3, 5, 6, 6, 6, 6, 6, 5, 3])],
    # 12  (386) the white band runs nearly all round the mark
    [S([(150, 325), (128, 318), (117, 300), (113, 280), (118, 258), (132, 243), (150, 236), (172, 235), (190, 240),
        (200, 252), (203, 270), (202, 295), (197, 310)], [3, 5, 6, 6, 6, 6, 6, 6, 6, 6, 5, 4, 2.5])],
    # 13  (389) the band breaks into pieces round the rim
    [S([(122, 302), (116, 285), (117, 268), (125, 255)], [2.5, 4, 4, 3]),
     S([(135, 247), (150, 240), (165, 238), (182, 241), (195, 250)], [3, 4.5, 4.5, 4, 3]),
     S([(200, 262), (203, 280), (200, 295), (192, 305)], [2.5, 3.5, 3.5, 2]),
     S([(170, 312), (185, 310), (195, 303)], [3, 4, 2.5])],
    # 14  (392)
    [D(153, 236, 4, 1.5, -15), D(200, 260, 2, 2.5), D(190, 290, 1.5, 2), D(181, 309, 3, 2), D(170, 317, 5, 2, -10),
     D(190, 305, 2, 1.5)],
    # 15  (394)
    [],
    # 16  (436) the white circle, blue showing in a crescent at the left and an arc at the top
    [D(161, 276.5, 43, 42.5),
     HP([(117, 262), (122, 247), (132, 238), (148, 233), (155, 235), (140, 242), (128, 252), (120, 265)]),
     HS([(125, 300), (121, 285), (122, 268), (128, 255), (136, 248)], [1, 2.5, 3, 3, 1.5]),
     HS([(138, 272), (142, 258), (152, 250), (165, 247)], [1.5, 4, 4, 1.5]),
     HS([(147, 270), (155, 266), (162, 266)], [1, 2, 1])],
    # 17  (438) all white but a few blue streaks
    [D(161, 276, 43.5, 43),
     HS([(133, 248), (145, 244), (158, 245)], [1, 2, 1]), HS([(152, 258), (158, 256)], [1.5, 1]),
     HS([(190, 250), (196, 262), (198, 275)], [1, 2, 1])],
    # 18  (440) blue comes back as a crescent down the right
    [D(161, 276, 43.5, 43),
     HS([(178, 240), (190, 250), (197, 265), (198, 285), (193, 305), (182, 317)], [1.5, 3, 4, 4, 3, 1]),
     HS([(178, 278), (175, 292), (172, 305)], [1, 1.5, 1])],
    # 19  (442) the crescent widens, blue in the middle and along the bottom
    [D(161, 276, 43.5, 43),
     HS([(185, 240), (195, 252), (201, 270), (200, 290), (193, 308), (183, 318)], [1, 3, 4.5, 4.5, 3, 1]),
     HP([(135, 272), (145, 264), (158, 262), (168, 265), (172, 275), (166, 286), (155, 290), (143, 287), (136, 281)]),
     HS([(133, 296), (150, 303), (168, 303), (185, 296)], [1, 3, 3, 1])],
    # 20  (444) the white draws back to a band at the left and a swirl in the middle
    [S([(128, 318), (118, 300), (114, 280), (118, 260), (128, 245), (145, 236), (160, 234)], [3, 7, 7, 7, 6, 5, 2]),
     S([(160, 240), (170, 255), (172, 270), (165, 285), (155, 290), (150, 280), (158, 272), (170, 278), (175, 292),
        (168, 305), (155, 310)], [2, 4, 4, 4, 4, 4, 4, 4, 4, 3, 2]),
     S([(145, 318), (165, 322), (185, 315)], [2, 3, 1.5])],
    # 21  (446) a thinner band at the left and a thin white swirl where the mark was
    [S([(132, 322), (120, 305), (115, 285), (118, 262), (126, 248), (140, 238)], [2, 5, 5, 5, 4, 2]),
     S([(148, 262), (160, 252), (172, 258), (176, 272), (172, 288), (162, 296), (152, 290), (152, 280), (162, 276),
        (170, 284)], [2, 3, 3, 3, 3, 3, 3, 3, 3, 2]),
     S([(140, 300), (155, 310), (170, 310)], [1.5, 2.5, 1.5])],
    # 22  (448)
    [],
    # 23  (462) a thick white C wraps the left and top of the circle, swallowing the first letters
    [P([(110, 302), (103, 290), (99, 272), (101, 258), (110, 246), (122, 236), (135, 230), (150, 228), (162, 229),
        (167, 234), (160, 240), (145, 240), (132, 244), (122, 252), (116, 265), (114, 280), (115, 295), (113, 303)]),
     HS([(108, 262), (107, 278), (108, 290)], [1, 1.2, 1])],
    # 24  (463) the C lifts off the circle; a thin strip at the left
    [S([(105, 256), (101, 270), (101, 285), (104, 298), (108, 307)], [1.5, 3.5, 4, 3, 1]),
     P([(107, 236), (117, 238), (125, 228), (136, 219), (152, 214), (167, 213), (182, 219), (192, 231), (178, 233),
        (155, 231), (136, 242), (124, 261), (122, 284), (128, 304), (132, 308), (119, 288), (115, 261), (113, 246),
        (106, 243)])],
    # 25  (464) the white C opens out over the top; the strip at the left
    [S([(105, 234), (101, 250), (100, 268), (103, 285), (107, 293)], [2, 3.5, 4, 3, 1]),
     P([(123, 294), (115, 286), (117, 259), (124, 240), (132, 228), (151, 213), (175, 213), (190, 223), (200, 244),
        (201, 255), (198, 263), (190, 259), (182, 240), (167, 232), (148, 234), (132, 244), (121, 263), (119, 282)])],
    # 26  (465) the strip swells into an arc; the C swings round to the right
    [P([(110, 212), (118, 213), (118, 222), (112, 238), (107, 258), (106, 275), (105, 288), (100, 280), (97, 262),
        (98, 245), (103, 226)]),
     P([(121, 270), (120, 255), (124, 240), (133, 226), (145, 216), (160, 210), (186, 209), (201, 219), (209, 238),
        (211, 269), (207, 285), (202, 285), (198, 255), (190, 236), (175, 229), (155, 229), (140, 236), (130, 248),
        (124, 262)])],
    # 27  (466) two white arcs fly apart (left and right), a streak at the top; held for 467
    [S([(138, 200), (125, 208), (112, 220), (104, 235), (100, 250), (98, 258)], [4, 6, 6, 5, 3, 1]),
     S([(152, 217), (165, 215), (178, 216)], [1.5, 2.5, 1.5]),
     P([(178, 226), (205, 237), (222, 261), (225, 288), (217, 311), (198, 323), (178, 325), (170, 318), (171, 311),
        (190, 304), (203, 285), (205, 265), (198, 246), (186, 239), (176, 234)])],
    # 28  (468) a white hook at the bottom right, a thin arc beside it, streaks flying off
    [P([(194, 252), (203, 268), (205, 295), (194, 315), (167, 326), (144, 323), (137, 312), (148, 307), (167, 307),
        (186, 296), (194, 273)]),
     S([(214, 240), (222, 255), (225, 270), (222, 285)], [2, 4, 4, 2]),
     S([(122, 206), (140, 202), (155, 200)], [2, 3, 2]), S([(110, 221), (106, 233)], [2, 1]),
     D(134, 244, 3, 1.5, -40), S([(181, 216), (193, 218)], [1.5, 1]), S([(173, 233), (186, 240)], [1, 2.5]),
     D(203.5, 309, 3, 4)],
    # 29  (470) a white slug at the bottom and two arcs at the right; held to 472
    [P([(121, 300), (128, 293), (140, 296), (155, 303), (170, 309), (185, 306), (192, 303), (185, 312), (170, 320),
        (160, 327), (145, 326), (130, 320), (122, 311)]),
     S([(204, 266), (203, 280), (200, 292)], [1.5, 2.5, 1.5]),
     S([(223, 272), (220, 290), (212, 308), (203, 320), (197, 324)], [2, 4.5, 5, 4, 2]), D(189, 244, 2, 3, -30)],
    # 30  (473) bits: a hook at the left, a blob at the bottom right, specks; held to 475
    [P([(112, 295), (115, 285), (123, 282), (130, 288), (126, 292), (121, 295), (122, 305), (128, 312), (134, 318),
        (127, 317), (117, 308)]),
     S([(138, 309), (152, 315)], [1.5, 2]), D(139, 306, 2, 1.2), D(176, 317, 3, 1.2),
     P([(186, 328), (195, 321), (207, 320), (200, 327), (190, 331)]),
     D(194, 250, 1.5, 2), D(198, 296, 1.5, 3, 30), D(217, 306, 1.5, 3, 20)],
    # 31  (476)
    [],
] # end DRAWINGS

DRAWINGS_lblue = [
    # 0  (x)
    [],
    # 1  (x)
    [],
    # 2  (x)
    [],
    # 3  (x)
    [],
    # 4  (x)
    [],
    # 5  (x)
    [],
    # 6  (x)
    [],
    # 7  (x)
    [],
    # 8  (x)
    [],
    # 9  (x)
    [],
    # 10  (x)
    [],
    # 11  (x)
    [],
    # 12  (x)
    [],
    # 13  (x)
    [],
    # 14  (x)
    [],
    # 15  (x)
    [],
    # 16  (x)
    [],
    # 17  (x)
    [],
    # 18  (x)
    [],
    # 19  (x)
    [],
    # 20  (x)
    [],
    # 21  (x)
    [],
    # 22  (448)
    [D(160.5, 276, 43.5, 43)],
    # 23  (462) a dark gap cuts up into it from below
    [D(160.5, 276, 43.5, 43), HS([(142, 272), (146, 285), (150, 298), (148, 310)], [1.5, 3.5, 3, 1.5])],
    # 24  (463) the circle is eaten from its left
    [P([(128, 290), (130, 270), (134, 255), (148, 247), (165, 244), (185, 250), (200, 265), (205, 285), (200, 305),
       (185, 317), (165, 321), (150, 320), (146, 305), (140, 300), (130, 300)]),
     HS([(150, 262), (155, 272), (160, 282), (162, 290)], [1.5, 2.5, 2.5, 1.5]), HD(177, 276, 2.5, 4, 30)],
    # 25  (464) the circle breaking up, dark inside
    [P([(117, 276), (122, 262), (132, 252), (148, 243), (165, 240), (183, 247), (196, 258), (203, 275), (198, 300),
        (180, 317), (152, 320), (144, 305), (147, 288), (138, 283), (128, 283), (119, 284)]),
     HP([(148, 252), (160, 248), (170, 252), (175, 262), (180, 272), (176, 282), (170, 275), (160, 275), (152, 268),
         (147, 260)])],
    # 26  (465)
    [P([(126, 262), (132, 250), (144, 242), (167, 239), (185, 248), (196, 268), (190, 300), (175, 315), (159, 319),
        (144, 308), (147, 292), (140, 278), (130, 272)]),
     HP([(155, 258), (168, 253), (178, 262), (182, 280), (178, 295), (170, 292), (165, 280), (158, 272)])],
    # 27  (466) what is left of the circle: a thin arc and a blob at the bottom left
    [S([(124, 248), (135, 238), (150, 234), (165, 236), (180, 244)], [1, 2, 2, 2, 1]), D(177, 248, 4, 7),
     P([(140, 300), (145, 290), (155, 287), (160, 295), (167, 305), (165, 313), (155, 317), (140, 315), (137, 307)])],
    # 28  (468)
    [P([(135, 300), (140, 292), (150, 290), (152, 300), (148, 310), (138, 313), (134, 307)]), D(186, 247, 2.5, 3)],
    # 29  (470)
    [D(184, 253, 1.5, 3), D(136, 294, 3, 2, -30), D(148, 285, 1.5, 1.5), D(190, 245, 1.5, 2)],
    # 30  (473)
    [D(132, 293, 1.5, 2)],
    # 31  (476)
    [],
] # end DRAWINGS_lblue

ORDER = ["DRAWINGS_blue", "DRAWINGS_lblue", "DRAWINGS_gloss", "DRAWINGS"]   # back to front
COLOURS = {"DRAWINGS_blue": "#5598f0", "DRAWINGS_lblue": "#8db9f7", "DRAWINGS": "#ffffff", "DRAWINGS_gloss": "#c8f2ff"}
OPACITY_gloss = 0.75   # the pale cyan light is see-through
STYLE = "flat"
TITLES = [
    {"text": "@Y", "cx": 118.5, "cy": 241.5, "size_px": 11, "colour": "#ffffff", "t_in": 14.88, "t_out": 18.48,
     "front": True},
    {"text": "OUR", "cx": 137, "cy": 230, "size_px": 11, "colour": "#ffffff", "t_in": 14.96, "t_out": 18.52,
     "front": True},
    {"text": "ACC", "cx": 161, "cy": 224.5, "size_px": 11, "colour": "#ffffff", "t_in": 15.02, "t_out": 18.56,
     "front": True},
    {"text": "OUN", "cx": 185, "cy": 228, "size_px": 11, "colour": "#ffffff", "t_in": 15.08, "t_out": 18.62,
     "front": True},
    {"text": "T", "cx": 200, "cy": 237, "size_px": 11, "colour": "#ffffff", "t_in": 15.14, "t_out": 18.64,
     "front": True},
]

# The «Tu logo» slot over the Threads mark hole in the blue circle, until the white flood (ref_pack.logo): centre and side in sim px, times in s.
LOGOS = [{"cx": 162, "cy": 277, "size": 41, "t_in": 15.68, "t_out": 17.44}]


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
H = _at(_B, 394)                      # the hold circle (with the mark's hole)
L = _at(DRAWINGS_lblue, 448)          # the light-blue circle
DRAWINGS_gloss = _gloss({
    # pale light floods the circle as it settles, then draws back to the bottom left (392-396)
    392: GB(_at(_B, 392), None, 130), 393: GB(_at(_B, 393), None, None), 394: GB(H, None, None),
    395: GD(H, None, 470), 396: GB(H, None, 145), 397: [],
    # a sweep on the diagonal from the top left (409-413)
    409: GD(H, None, 410), 410: GD(H, None, 470), 411: GD(H, None, None), 412: GD(H, 430, None),
    413: GD(H, 470, None), 414: [],
    # the light that comes in from the left before the white flood (432-435)
    432: GB(H, None, 150), 433: GB(H, None, None), 434: GB(H, None, None), 435: GB(H, None, None),
    # the pale light over the light-blue circle as it fades in (448-451)
    448: GD(L, None, 420), 449: GD(L, None, 480), 450: GD(L, None, None), 451: GB(L, None, 140), 452: [],
})

# soft edges: each gloss band fades out at both sides, as the reference's light does
GRADIENT_gloss = ([(0.0, "#c8f2ff", 0.0), (0.5, "#c8f2ff", 1.0), (1.0, "#c8f2ff", 0.0)], 0.0)
