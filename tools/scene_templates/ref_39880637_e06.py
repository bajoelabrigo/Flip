"""39880637 E06 (Tercio inferior: remolino morado, left half of the two-pane split, over the book), drawing by drawing,
read by eye off the grid and written by hand. Sim px. --box 0,180,260,310. 30 fps, video 24.07-29.47 s.
STATUS: done -- 32 drawings between the empty start and end: the shot cuts in at 722 (empty), the entry 724-768 on twos (even
frames, each held two), the hold 770-869 (one drawing), the exit 870-877 on twos (872 held to 877), 878-883 on ones,
empty from 884. Read at 2-3x crops; side-by-side checks of 728-760, 770, 850, 872, 880-882; accepted at about +-6 px.
What happens: a purple dab slides in at the bottom left (724), stretches into a stroke (726-728), swings up into a
slanted tongue with white streaks splashing up (730), rears into a banana (732), curls over into a big loop (734) and
an S (736) with a thin white ring at the left; the purple sags into a bowl round a white blob (738), pools along the
bottom (740-746) while the white balls into a big blob with purple specks and a purple C raining over it (740-746),
the pool squares into the bottom bar and the white spreads into the top bar with purple ribbons across it (748-752),
the white lump left over drops into the purple bar as a comma, a smile, a hook and a dab (754-766). Hold: white bar
85-247 x 224-256 over the purple bar 102-227 x 261-296. Exit: both bars stretch a little (870-876), the purple bar
squeezes to the centre (878-882), then the white (880-883).
Lists, back to front: DRAWINGS_purple (#853af7, the bottom bar and pools; its gradient is too faint to see, read at
five points of the hold, so one flat colour), DRAWINGS (#ffffff), DRAWINGS_pfront (#853af7, the purple specks,
ribbons and the C that lie over the white at 740-768).
RR() is a rounded bar from its corners (x0, y0, x1, y1) and radius as read.
Text (TITLES, front): MICHAEL LUCAS (purple on the white bar, x 102-235, caps y 232-247) and TEACHER (white on the
purple bar, x 127-202, caps y 270-285), read on 868. They write on letter by letter (MICHAEL LUCAS about 748-766,
TEACHER about 756-768): t_in about halfway. They squeeze out with the bars (t_out 29.4 / 29.35).
Gloss (2026-12-01): DRAWINGS_gloss (#d0a0ff, see-through), the purple bar's lilac light read frame by frame:
it washes over the bar from the left and leaves to the right or draws back to the left, five times (779-797,
800-812, 821-833, 836-850). Its soft, blotchy edges are drawn as straight hard edges.
Not captured: the milky see-through middle of the white blob at 740-746 is drawn solid white; the thin purple threads
at 744-752 are simplified to a few ribbons; the dark letters showing through the white at 748-754 are not holes;
specks under ~1 px dropped.
TITLE AUDIT (2026-12-03): the source promo's own English sample text («TEACHER») is not copied: the titles say
«PROFESOR» (Spanish sample text the user edits) at the same place; sizes and letter positions refitted to the old line
widths (measured with PIL on the same font). Everything above about the text describes the reference. The name
(MICHAEL LUCAS) is kept."""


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


FRAMES = [722, 724, 726, 728, 730, 732, 734, 736, 738, 740, 742, 744, 746, 748, 750, 752, 754, 756, 758, 760, 762, 764, 766, 768, 770, 870, 872, 878, 879, 880, 881, 882, 883, 884]
TIMES = [round(f / 30.0, 4) for f in FRAMES]


DRAWINGS_purple = [
    # 0  (722-723) the shot cuts in: nothing yet
    [],
    # 1  (724-725) a purple dab slides in at the bottom left
    [P([(30, 290), (36, 289), (42, 291), (47, 294), (46, 297), (40, 297), (33, 295), (30, 294)])],
    # 2  (726-727) the dab stretches into a stroke to the right, fat at its head
    [S([(33, 290), (42, 293), (52, 297), (61, 300), (67, 302)], [1, 2, 3, 3.5, 2.5])],
    # 3  (728-729) a long purple stroke along the bottom
    [S([(43, 291), (50, 293), (60, 296), (72, 298), (88, 299), (102, 301), (114, 303), (121, 305)],
       [2, 2.5, 2.5, 2.5, 3, 3.5, 3.5, 2])],
    # 4  (730-731) the stroke swings up to the right into a slanted tongue
    [P([(63, 300), (83, 295), (110, 287), (130, 280), (150, 272), (170, 263), (183, 258), (193, 257), (198, 260),
        (197, 265), (183, 273), (163, 283), (147, 293), (130, 302), (110, 307), (90, 308), (77, 305), (67, 303)])],
    # 5  (732-733) the tongue rears up on the right into a banana; drops trail at the left
    [P([(203, 213), (213, 217), (217, 227), (215, 243), (207, 263), (193, 277), (173, 288), (150, 297), (127, 302),
        (115, 300), (113, 295), (123, 290), (143, 283), (163, 272), (180, 257), (192, 237), (197, 222)]),
     D(100, 300, 5, 3), D(78, 303, 3, 2)],
    # 6  (734-735) the purple curls over into a big loop; drops trail at the bottom left
    [S([(103, 257), (110, 237), (123, 222), (143, 210), (163, 205), (183, 207), (200, 215), (210, 228), (215, 243),
        (212, 257), (200, 267), (183, 273), (167, 280), (150, 285), (140, 288)],
       [10, 8, 7.5, 7, 6, 6, 6, 6, 5, 5, 6, 7, 6, 3, 3]),
     D(125, 295, 5, 2.5, -15), D(107, 298, 4, 3), D(93, 301, 4, 2), D(80, 303, 3, 1.5)],
    # 7  (736-737) the loop twists into an S: from a blob at the right, over the top, round the left and along the bottom
    [S([(187, 250), (197, 238), (200, 222), (193, 208), (178, 200), (160, 200), (143, 203), (128, 210), (113, 220),
        (103, 235), (100, 250), (103, 265), (113, 277), (130, 284), (150, 287), (165, 285), (175, 280)],
       [5, 5, 5, 6, 7, 7, 7, 8, 8, 7, 7, 7, 7, 7, 7, 6, 4])],
    # 8  (738-739) the purple sags into a bowl round a white blob, a lump at its right end
    [S([(150, 207), (130, 212), (115, 222), (103, 240), (102, 262), (120, 278), (150, 286), (190, 284), (218, 272),
        (233, 260)], [4, 5, 6, 7, 7, 7, 7, 7, 7, 6]),
     S([(195, 207), (200, 222), (200, 237)], [3, 4, 3])],
    # 9  (740-741) the purple pools along the bottom; purple specks inside the white ring
    [P([(95, 248), (103, 250), (108, 262), (115, 272), (125, 278), (140, 280), (160, 277), (180, 274), (200, 270),
        (220, 262), (240, 255), (240, 298), (150, 298), (115, 298), (105, 290), (98, 275), (94, 262)])],
    # 10  (742-743) purple bits inside the white, a slanted purple bar at its right, the pool at the bottom
    [P([(100, 262), (130, 270), (160, 272), (200, 270), (230, 262), (240, 258), (240, 298), (100, 298)])],
    # 11  (744-745) purple streaks rain down over the white; the pool under it; a slanted purple bar at the right
    [P([(120, 280), (140, 275), (160, 272), (175, 265), (185, 260), (200, 257), (215, 252), (230, 250), (240, 248),
        (240, 295), (200, 297), (180, 295), (165, 290), (150, 295), (135, 292), (122, 290)])],
    # 12  (746-747) a thick purple C inside the white, specks, the pool along the bottom
    [P([(102, 267), (120, 272), (140, 280), (160, 285), (185, 280), (205, 272), (225, 265), (240, 262), (240, 298),
        (102, 298)])],
    # 13  (748-749) the purple pool squares into the bottom bar
    [P([(102, 265), (110, 260), (135, 260), (185, 255), (225, 252), (237, 258), (240, 270), (238, 285), (230, 293),
        (200, 295), (150, 296), (108, 296), (102, 290)])],
    # 14  (750-751) the purple bottom bar
    [P([(103, 263), (110, 258), (150, 257), (190, 257), (215, 258), (230, 262), (233, 275), (232, 290), (225, 297),
        (110, 297), (103, 292)])],
    # 15  (752-753) the purple bottom bar
    [RR(102, 261, 230, 297, 6)],
    # 16  (754-755) the purple bottom bar
    [RR(102, 260, 230, 295, 6)],
    # 17  (756-757) the purple bottom bar
    [RR(102, 262, 228, 297, 6)],
    # 18  (758-759) the purple bottom bar
    [RR(102, 260, 227, 295, 6)],
    # 19  (760-761) the purple bottom bar
    [RR(102, 261, 227, 296, 6)],
    # 20  (762-763) the purple bottom bar
    [RR(102, 261, 227, 296, 6)],
    # 21  (764-765) the purple bottom bar
    [RR(102, 261, 227, 296, 6)],
    # 22  (766-767) the purple bottom bar
    [RR(102, 261, 227, 296, 6)],
    # 23  (768-769) the purple bottom bar
    [RR(102, 261, 227, 296, 6)],
    # 24  (770-) the hold: a purple bar under a white bar
    [RR(102, 261, 227, 296, 6)],
    # (870) the exit: the white bar stretches a little
    [RR(100, 263, 231, 295, 6)],
    # (872) both bars at their widest
    [RR(100, 262, 231, 294, 6)],
    # (878) the purple bar starts to pull in
    [RR(105, 262, 227, 290, 6)],
    # (879) the purple bar shrinks
    [RR(112, 263, 220, 288, 6)],
    # (880) the purple bar is half size; the white pulls in
    [RR(132, 261, 199, 277, 4)],
    # (881) the purple is a sliver; the white bar shrinks
    [RR(153, 260, 177, 266, 2)],
    # (882) the white bar is small; a purple speck
    [RR(161, 260, 170, 262, 1)],
    # (883) a small white slip
    [],
    # (884) gone
    [],
] # end DRAWINGS_purple

DRAWINGS = [
    # 0  (722)
    [],
    # 1  (724)
    [],
    # 2  (726)
    [],
    # 3  (728)
    [],
    # 4  (730-731) white streaks splash up from the tongue: a long lobe and a curl
    [S([(115, 236), (120, 248), (126, 262), (130, 275), (132, 285)], [3.5, 4.5, 5, 5, 3]),
     S([(138, 282), (140, 270), (145, 258), (152, 248), (160, 244), (168, 243)], [5, 5, 4.5, 3.5, 3, 2]),
     D(138, 272, 6, 8)],
    # 5  (732-733) long white streaks fly up to the left; a white hook over the purple
    [S([(67, 207), (78, 217), (85, 225), (93, 237), (103, 248), (113, 260)], [1, 4, 4, 4, 3, 1.5]),
     S([(98, 192), (102, 203), (110, 223), (117, 237), (123, 253), (128, 265)], [3, 4, 3.5, 3, 2.5, 1]),
     S([(120, 192), (124, 205)], [1, 0.6]),
     S([(145, 272), (147, 258), (153, 250), (163, 243), (173, 241), (183, 245), (188, 252)], [1, 4, 5, 5, 5, 4, 2])],
    # 6  (734-735) the white streaks thin; a white wave across the loop's right
    [S([(67, 200), (77, 217), (87, 228), (93, 235)], [1, 4, 3, 1]),
     S([(95, 192), (100, 203), (108, 220), (115, 230), (118, 240)], [3, 4, 3.5, 3, 1]),
     S([(122, 248), (126, 260)], [1.5, 1]),
     S([(145, 263), (148, 252), (157, 245), (167, 241), (177, 241), (185, 245), (192, 252), (200, 255), (208, 252),
        (214, 245)], [1, 3, 4, 4, 4, 4, 4, 4, 3, 1.5])],
    # 7  (736-737) a thin white ring at the left, a thin arc at the right and a white tear at the bottom right
    [S([(50, 260), (38, 248), (33, 232), (33, 215), (38, 203), (48, 196), (60, 195), (70, 200), (75, 210), (72, 220)],
       [2.5, 3, 3, 3, 3, 3, 2.5, 2, 1.5, 1]),
     S([(190, 180), (205, 190), (212, 210), (210, 240), (200, 255), (188, 257)], [1.5, 2, 2, 2, 2, 1]),
     S([(211, 268), (218, 278), (225, 290)], [2.5, 3.5, 2]), S([(105, 186), (118, 183)], [1.5, 1])],
    # 8  (738-739) a white blob fills the bowl; the thin white ring and arcs
    [P([(150, 205), (165, 200), (178, 203), (190, 212), (200, 222), (203, 235), (200, 250), (205, 262), (210, 272),
        (205, 278), (195, 275), (185, 265), (175, 255), (165, 248), (158, 240), (150, 232), (145, 220)]),
     S([(55, 203), (40, 212), (32, 227), (32, 243), (40, 256), (52, 264), (70, 268), (90, 268)],
       [1.5, 2, 2, 2.5, 3, 3, 2.5, 1.5]),
     S([(185, 188), (200, 185), (212, 190), (218, 200)], [1.5, 1.5, 1.5, 1]), D(112, 187, 5, 2)],
    # 9  (740-741) a white ring curls over the top and hooks at the right; a white wave along the bottom
    [S([(90, 218), (95, 203), (110, 193), (128, 189), (150, 189), (168, 193), (176, 203), (175, 218), (178, 232),
        (186, 243), (198, 243), (205, 233)], [3, 3, 3.5, 3.5, 3.5, 3, 3, 3, 3, 3, 3, 2]),
     S([(48, 262), (70, 262), (90, 262), (105, 260), (120, 255), (130, 258), (140, 268), (147, 280), (152, 292),
        (156, 298)], [1, 2, 3, 3, 3, 3, 3.5, 3.5, 3, 2])],
    # 10  (742-743) the white balls into a big blob, a tail down to the bottom; a little curl and threads at the right
    [P([(87, 207), (95, 199), (105, 195), (125, 190), (150, 192), (165, 202), (170, 215), (168, 232), (160, 250),
        (150, 262), (140, 267), (115, 267), (95, 262), (85, 247), (83, 228)]),
     S([(145, 265), (152, 280), (155, 290), (160, 297)], [3, 3, 2.5, 2]),
     S([(185, 250), (192, 256), (200, 255), (205, 248)], [1.5, 2, 2, 1]),
     S([(215, 240), (222, 225), (230, 212)], [1, 1.5, 1])],
    # 11  (744-745) the white blob, a curl at its bottom right and a thread down
    [P([(85, 215), (90, 200), (100, 190), (115, 185), (135, 183), (155, 186), (170, 195), (177, 210), (175, 230),
        (168, 245), (160, 255), (145, 262), (125, 268), (110, 268), (95, 262), (87, 248), (83, 232)]),
     S([(178, 265), (185, 258), (195, 257), (202, 263), (203, 275)], [2, 3, 3, 3, 2]),
     S([(128, 272), (140, 282), (150, 292)], [2.5, 2.5, 1.5]), S([(210, 215), (225, 205)], [1, 1])],
    # 12  (746-747) the white blob widens; a thread down at its right
    [P([(85, 225), (92, 205), (105, 195), (125, 190), (150, 190), (175, 195), (192, 205), (200, 220), (198, 240),
        (190, 255), (175, 262), (160, 267), (140, 272), (115, 272), (95, 265), (85, 250)]),
     S([(200, 257), (205, 277), (210, 297)], [2.5, 2.5, 2])],
    # 13  (748-749) the white spreads to the right into the top bar's blob
    [P([(85, 240), (85, 222), (95, 202), (110, 192), (130, 212), (160, 217), (185, 222), (205, 228), (225, 232),
        (240, 235), (245, 250), (240, 260), (220, 265), (195, 266), (150, 268), (110, 268), (90, 262)])],
    # 14  (750-751) the white top blob, round at both ends
    [P([(85, 245), (86, 222), (92, 205), (105, 195), (125, 192), (150, 203), (175, 210), (200, 217), (225, 225),
        (240, 230), (247, 245), (243, 262), (225, 272), (200, 276), (160, 277), (120, 277), (95, 272), (87, 262)])],
    # 15  (752-753) the white flattens into the top bar, a lump hanging over the purple bar's middle
    [P([(87, 228), (92, 220), (110, 219), (140, 219), (165, 222), (190, 220), (215, 218), (240, 218), (250, 222),
        (253, 235), (250, 250), (240, 257), (200, 258), (180, 262), (172, 272), (160, 278), (145, 275), (140, 265),
        (130, 258), (95, 257), (87, 250)])],
    # 16  (754-755) the white top bar, its lump dripping down over the purple bar
    [P([(87, 232), (92, 223), (140, 222), (180, 222), (205, 222), (215, 213), (240, 212), (250, 218), (253, 232),
        (250, 245), (240, 250), (200, 250), (170, 250), (168, 265), (170, 280), (162, 290), (150, 292), (143, 282),
        (145, 265), (140, 252), (95, 251), (87, 246)])],
    # 17  (756-757) the white top bar; its lump has dropped into the purple bar as a white comma
    [RR(85, 225, 247, 257, 6),
     P([(145, 258), (150, 262), (160, 272), (172, 280), (185, 280), (192, 283), (188, 290), (178, 295), (165, 295),
        (155, 290), (150, 282), (147, 272)])],
    # 18  (758-759) the white top bar; the comma thins into a smile in the purple bar
    [RR(85, 224, 247, 257, 6),
     S([(150, 275), (155, 287), (165, 293), (178, 293), (188, 287)], [1, 3, 4, 4, 2])],
    # 19  (760-761) the white top bar; a white crescent in the purple bar
    [RR(85, 224, 247, 256, 6),
     S([(155, 278), (162, 288), (175, 292), (188, 288), (195, 280)], [1, 3, 4, 3, 1])],
    # 20  (762-763) the white top bar; the smile has balled into a white hook at the purple bar's right
    [RR(85, 224, 247, 256, 6),
     P([(188, 268), (195, 265), (200, 270), (199, 278), (194, 284), (188, 290), (184, 292), (186, 285), (188, 278),
        (186, 272)])],
    # 21  (764-765) the white hook thins into a drop with a tail
    [RR(85, 224, 247, 256, 6), D(195, 268, 5, 5), S([(195, 272), (192, 282), (193, 290)], [3, 2, 1.5])],
    # 22  (766-767) a last white dab in the purple bar
    [RR(85, 224, 247, 256, 6), D(193, 264, 3, 4), S([(193, 268), (194, 276)], [1.5, 0.8])],
    # 23  (768-769) the white top bar
    [RR(85, 224, 247, 256, 6)],
    # 24  (770-) the hold
    [RR(85, 224, 247, 256, 6)],
    # (870)
    [RR(80, 220, 250, 257, 6)],
    # (872)
    [RR(77, 221, 252, 256, 6)],
    # (878)
    [RR(80, 222, 251, 257, 6)],
    # (879)
    [RR(80, 221, 250, 257, 6)],
    # (880)
    [RR(85, 223, 246, 257, 6)],
    # (881)
    [RR(94, 228, 236, 258, 6)],
    # (882)
    [RR(121, 239, 209, 258, 4)],
    # (883)
    [RR(150, 237, 181, 245, 2)],
    # (884)
    [],
] # end DRAWINGS

DRAWINGS_pfront = [
    # 0
    [],
    # 1
    [],
    # 2
    [],
    # 3
    [],
    # 4
    [],
    # 5
    [],
    # 6
    [],
    # 7
    [],
    # 8
    [],
    # 9
    [D(113, 232, 10, 5, -20), D(132, 212, 3, 2), D(152, 205, 4, 2), D(185, 215, 3, 3), D(195, 227, 2, 4)],
    # 10
    [P([(125, 225), (140, 222), (155, 225), (165, 235), (162, 248), (152, 257), (140, 255), (130, 245), (124, 235)]),
     S([(190, 197), (180, 215), (172, 235), (165, 255)], [2, 4, 4, 3]),
     D(112, 222, 6, 3), D(95, 230, 2, 1.5)],
    # 11
    [S([(142, 180), (147, 205), (145, 225)], [3, 3, 2]), S([(175, 180), (172, 210), (165, 228)], [3.5, 3, 2]),
     S([(180, 185), (183, 210)], [2, 1]), S([(160, 228), (170, 240), (180, 252), (188, 262)], [3, 4, 4, 3]),
     D(132, 214, 3, 1.5), D(155, 197, 3, 1.5), D(105, 232, 2, 3)],
    # 12
    [S([(160, 235), (145, 245), (135, 258), (140, 272), (155, 280), (170, 278)], [3, 5, 6, 6, 5, 3]),
     S([(177, 180), (180, 202)], [2, 1]),
     D(130, 225, 3, 2), D(150, 213, 3, 2), D(173, 207, 2, 2), D(105, 235, 2, 3)],
    # 13  (748-749) purple ribbons fall over the white: a hanging ribbon, a diagonal, a curl at the right
    [S([(93, 183), (95, 200), (98, 220)], [3, 4, 3]),
     S([(120, 180), (125, 200), (135, 220), (145, 235), (150, 250)], [4, 4, 4, 4, 3]),
     S([(135, 265), (155, 240), (170, 222), (180, 210), (190, 200)], [5, 5, 5, 4, 3]),
     S([(205, 250), (212, 237), (222, 228), (228, 232)], [3, 4, 4, 2])],
    # 14  (750-751) the ribbons thin: one hanging, the diagonal, the curl at the right, a speck
    [S([(125, 192), (128, 210), (135, 225), (140, 240)], [2, 3, 3, 2]),
     S([(135, 262), (150, 240), (165, 220), (180, 200), (185, 190)], [4, 4, 4, 4, 3]),
     S([(212, 250), (220, 235), (230, 222), (235, 218)], [3, 4, 3, 2]), D(95, 207, 2, 4)],
    # 15  (752-753) the ribbons break up into bits above the white bar
    [D(96, 188, 3, 4), S([(123, 193), (128, 210), (130, 225)], [3, 3, 2]),
     S([(150, 238), (160, 222), (170, 205), (180, 192), (190, 186)], [2, 3, 4, 4, 3]),
     S([(202, 250), (212, 235), (222, 222), (235, 213), (245, 210)], [3, 5, 5, 4, 2])],
    # 16  (754-755) thin purple bits and a curl over the white bar's right
    [D(97, 190, 1.5, 3), S([(125, 190), (127, 205), (130, 218)], [1.5, 2, 1.5]),
     S([(180, 200), (190, 192), (205, 190), (215, 198)], [2, 3, 3, 2]),
     S([(212, 222), (225, 212), (240, 208), (250, 212)], [2, 4, 3, 2]), D(160, 217, 1.5, 1.5)],
    # 17  (756-757) purple specks left above the white bar
    [D(126, 205, 2, 3), D(173, 206, 2, 2), D(200, 203, 1.5, 2), D(213, 237, 2, 3)],
    # 18  (758-759) a thin purple slash across the white bar's right
    [S([(222, 220), (218, 235), (213, 250), (211, 262)], [1, 2, 2, 1]), D(162, 201, 1.5, 1.5)],
    # 19  (760-761) the purple slash across the white bar
    [S([(222, 214), (218, 230), (214, 245), (212, 256)], [1, 2, 2, 1]), D(170, 207, 1.5, 2)],
    # 20  (762-763) a purple flick over the white bar's top right
    [S([(229, 208), (225, 218), (220, 228)], [1, 2.5, 1]), D(127, 205, 1, 1)],
    # 21  (764-765) a small purple arc above the white bar
    [S([(222, 220), (228, 215), (235, 213)], [1, 2, 1])],
    # 22  (766-767) a purple speck
    [D(230, 213, 3, 1.5)],
    # 23  (768-769) the last purple speck
    [D(242, 214, 1.5, 1)],
    # 24  (770)
    [],
    # 25  (870)
    [],
    # 26  (872)
    [],
    # 27  (878)
    [],
    # 28  (879)
    [],
    # 29  (880)
    [],
    # 30  (881)
    [],
    # 31  (882)
    [],
    # 32  (883)
    [],
    # 33  (884)
    [],
] # end DRAWINGS_pfront

ORDER = ["DRAWINGS_purple", "DRAWINGS", "DRAWINGS_pfront", "DRAWINGS_gloss"]   # back to front
COLOURS = {"DRAWINGS_purple": "#853af7", "DRAWINGS": "#ffffff", "DRAWINGS_pfront": "#853af7", "DRAWINGS_gloss": "#d0a0ff"}
OPACITY_gloss = 0.7   # the lilac light is see-through
STYLE = "flat"
TITLES = [{"text": "MICHAEL LUCAS", "cx": 168, "cy": 240, "size_px": 15, "colour": "#853af7", "t_in": 25.23,
           "t_out": 29.4, "front": True},
          {"text": "PROFESOR", "cx": 165, "cy": 277.5, "size_px": 12.9, "colour": "#ffffff", "t_in": 25.4,
           "t_out": 29.35, "front": True}]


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


H = (102, 261, 227, 296, 6)   # the purple bar in the hold
_gloss({"DRAWINGS_gloss": {
    779: GB(H, None, 130), 780: GB(H, None, 150), 781: GB(H, None, 165), 782: GB(H, None, 200), 783: GB(H, None, None),
    785: GB(H, None, 190), 787: GB(H, None, 200), 788: GB(H, None, 150), 789: GB(H, 110, 200), 790: GB(H, 150, None),
    791: GB(H, 140, None), 792: GB(H, 165, None), 793: GB(H, 180, None), 794: GB(H, 190, None), 795: GB(H, 200, None),
    796: GB(H, 205, None), 797: [],
    800: GB(H, None, 140), 801: GB(H, None, 170), 802: GB(H, 120, 200), 803: GB(H, 125, None), 804: GB(H, None, None),
    809: GB(H, None, 170), 810: GB(H, None, 160), 811: GB(H, None, 140), 812: [],
    821: GB(H, None, 150), 822: GB(H, None, 200), 823: GB(H, None, None), 828: GB(H, None, 195), 829: GB(H, None, 180),
    830: GB(H, None, 170), 831: GB(H, None, 160), 832: GB(H, None, 135), 833: [],
    836: GB(H, 165, None), 837: GB(H, 125, None), 838: GB(H, None, None), 839: GB(H, 140, None), 840: GB(H, None, None),
    844: GB(H, None, 195), 845: GB(H, None, 175), 846: GB(H, None, 155), 847: GB(H, None, 135), 848: GB(H, None, 175),
    849: GB(H, None, 155), 850: [],
}})

# soft edges: each gloss band fades out at both sides, as the reference's light does
GRADIENT_gloss = ([(0.0, "#d0a0ff", 0.0), (0.5, "#d0a0ff", 1.0), (1.0, "#d0a0ff", 0.0)], 0.0)
