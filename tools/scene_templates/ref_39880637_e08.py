"""39880637 E08 (Tercio inferior: gota morada con anillo, lower left over the woman with flowers), drawing by drawing,
read by eye off the grid and written by hand. Sim px. --box 40,120,320,360. 30 fps, video 30.00-35.30 s.
STATUS: done -- 30 drawings plus the empty end: entry 900-931 on twos (even frames, each held two), the hold 932-1042
(one drawing), the exit 1043-1045 on ones, 1045-1051 on twos, 1051-1058 on ones, empty from 1059. Read at 2-3x crops
(cmp.py side by side / red outline on the reference for every entry drawing, 916 and 912 also at 2.5-3x); accepted at
about +-5 px.
What happens: a slanted purple drop falls in over the flowers (900), swells into a big head with a tail (902), spreads
into a wide cap (904-906; the flowers in front make a bay in it) and flattens behind a white club that rose from the
bottom left (904-908). The white balls into a round head (910) and spreads into a fat body (912) while purple wraps over
it (a strip, a loop, a band and a swoosh; DRAWINGS_front), with a pink ring arc on its left (910-916). The purple lies
down as a band (914), loops round a white eye (916), squares into the top bar with a thick ring arching round its right
end (918-924) while the white squares into the bottom bar (918-924); flecks fly off (922-930). Hold: purple 90-280 x
190-219 over white 90-280 x 225-254, square corners. Exit: both swell 2-4 px (1043-1049), the purple squeezes down to
its centre (1052-1055), then the white (1054-1058).
Lists, back to front: DRAWINGS_purple (#4b34a0, the dark right end of the bar and all the entry purple), DRAWINGS_mid
(#5c40b0) and DRAWINGS_light (#7558c2) -- the bar's left-to-right gradient as flat x bands, made by _bands() from the
purple bars of entry 11 (922) on, cut at 25% and 55% of each bar's width --, DRAWINGS_pink (#f5a3dc, the ring),
DRAWINGS (#ffffff), DRAWINGS_front (#4b34a0, purple strokes lying over the white).
RR() is a rounded bar from its corners (x0, y0, x1, y1) and radius as read.
Text (TITLES, front): ANITA HAWKINS (white on the purple bar, x 112-260, caps y 197.5-210) and FLORIST (purple #5a40b0
on the white bar, x 150-225, caps y 232.5-246), cap height 12.5-13 px, read at 2x on 930. The letters write on one by
one (ANITA HAWKINS about 912-932, FLORIST about 920-932): t_in about halfway. They go with the squeeze.
Gloss (2026-12-01): DRAWINGS_gloss (#a890f0, see-through), the purple bar's lilac light in the hold read frame
by frame: a flash at its right end (958-959), then it washes in from the left (960-963), dims at the right a moment
(967), covers the bar to 996 and leaves to the right (998-1000). Its soft, blotchy edges are drawn hard.
Not captured: the purple and white over each other at 912-916 are simplified to a few loops and swooshes (the white
streaks inside the purple at 912 are left out); flowers poking in front of the liquid are holes only where large
(906-910 bay); the letters already showing in the liquid at 912-930 are not holes; specks under ~1 px dropped.
TITLE AUDIT (2026-12-03): the source promo's own English sample text («FLORIST») is not copied: the titles say
«FLORISTA» (Spanish sample text the user edits) at the same place; sizes and letter positions refitted to the old line
widths (measured with PIL on the same font). Everything above about the text describes the reference. The name (ANITA
HAWKINS) is kept."""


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


FRAMES = [900, 902, 904, 906, 908, 910, 912, 914, 916, 918, 920, 922, 924, 926, 928, 930, 932, 1043, 1044, 1045, 1047, 1049, 1051, 1052, 1053, 1054, 1055, 1056, 1057, 1058, 1059]
TIMES = [round(f / 30.0, 4) for f in FRAMES]

DRAWINGS_purple = [
    # 0  (900-901) a slanted purple drop falls in over the flowers
    [P([(262, 174), (270, 176), (278, 184), (288, 204), (300, 228), (306, 246), (316, 272), (318, 288), (304, 295),
        (300, 288), (294, 276), (292, 264), (284, 246), (268, 230), (256, 216), (250, 200), (250, 182)])],
    # 1  (902-903) the drop swells into a big head with a tail down to the right and a droplet
    [P([(214, 146), (230, 141), (255, 141), (272, 143), (284, 152), (290, 170), (292, 190), (292, 215), (300, 235),
        (308, 255), (312, 272), (310, 278), (304, 268), (296, 252), (282, 236), (266, 226), (248, 216), (232, 206),
        (220, 194), (213, 180), (211, 162)]), D(320, 288, 3, 4)],
    # 2  (904-905) the head spreads left into a wide cap, a beak at its right, the tail down to the right
    [P([(200, 135), (215, 130), (240, 130), (255, 133), (265, 145), (280, 160), (287, 170), (289, 182), (282, 186),
        (280, 196), (287, 215), (295, 227), (300, 240), (303, 252), (305, 259), (296, 250), (282, 240), (267, 232),
        (250, 227), (230, 225), (218, 228), (205, 222), (192, 207), (185, 190), (182, 170), (187, 150)])],
    # 3  (906-907) a big round purple head with a bay where the flowers come in front, a drop off its beak
    [P([(160, 150), (175, 137), (195, 128), (230, 126), (255, 137), (270, 150), (285, 162), (288, 170), (278, 172),
        (262, 163), (246, 160), (234, 164), (231, 175), (238, 186), (252, 190), (265, 192), (277, 205), (287, 217),
        (297, 230), (301, 245), (292, 240), (275, 232), (255, 227), (235, 222), (220, 222), (200, 225), (180, 225),
        (160, 220), (150, 205), (147, 190), (150, 170)]), D(282, 171, 5, 9)],
    # 4  (908-909) the purple flattens into a wide cap behind the white, flowers in front in a bay; a needle in front
    [P([(150, 158), (160, 148), (175, 142), (195, 138), (210, 139), (214, 150), (214, 165), (222, 180), (238, 186),
        (255, 185), (268, 180), (276, 188), (283, 203), (287, 218), (284, 229), (275, 228), (262, 222), (240, 220),
        (215, 222), (190, 230), (170, 237), (155, 240), (148, 220), (147, 190)]),
     D(238, 140, 15, 5, 10), D(262, 147, 2.5, 2), D(277, 167, 4, 2, 40), D(292, 237, 3, 5), D(317, 282, 1.5, 1.5)],
    # 5  (910-911) the purple cap spreads right behind the white head; flowers in front in the bay; drops
    [P([(118, 165), (130, 152), (150, 145), (170, 142), (182, 155), (190, 167), (200, 175), (212, 181), (225, 186),
        (245, 188), (265, 187), (277, 197), (285, 210), (286, 222), (278, 224), (260, 218), (235, 212), (210, 215),
        (190, 222), (180, 215), (170, 190), (150, 175)]),
     D(227, 138, 15, 5, 8), D(257, 146, 3, 2), D(274, 163, 3, 2, 40), D(290, 234, 3, 4), D(297, 246, 2, 2)],
    # 6  (912-913) the purple slides right of the white into a beak; a strip and drops above
    [P([(165, 172), (190, 168), (215, 170), (245, 178), (270, 187), (280, 200), (285, 213), (286, 222), (275, 220),
        (250, 212), (220, 209), (200, 205), (180, 200), (165, 190)]),
     D(222, 138, 16, 4, 5), D(162, 151, 7, 3, -10), D(255, 145, 2, 2), D(287, 232, 2, 4), D(295, 245, 2, 2)],
    # 7  (914-915) the purple lies down as a wide band across the top of the white; drops above
    [P([(87, 200), (92, 183), (105, 172), (125, 166), (150, 166), (170, 172), (190, 172), (215, 173), (240, 180),
        (260, 186), (280, 192), (286, 202), (284, 215), (275, 222), (262, 218), (248, 214), (230, 212), (210, 215),
        (190, 220), (160, 228), (120, 230), (95, 228), (87, 215)]),
     D(201, 141, 9, 3, -5), D(152, 153, 4, 3, 30), D(282, 228, 2, 3)],
    # 8  (916-917) a purple drop above
    [D(196, 146, 7, 3, -5)],
    # 9  (918-919) the purple squares into the top bar at the left and wraps the white blob at the right
    [P([(90, 190), (130, 189), (170, 189), (190, 186), (205, 180), (220, 176), (240, 175), (260, 176), (278, 175),
        (288, 180), (293, 195), (295, 215), (292, 235), (285, 248), (270, 257), (240, 260), (210, 258), (185, 257),
        (170, 250), (160, 235), (150, 220), (120, 218), (90, 217)]), D(187, 145, 3, 2)],
    # 10  (920-921) the purple top bar, a thick ring arcing round its right end
    [RR(90, 185, 240, 212, 3),
     S([(240, 210), (248, 190), (260, 175), (277, 168), (292, 175), (300, 195), (299, 218), (293, 238), (282, 252),
        (270, 260)], [6, 6.5, 6.5, 6.5, 6.5, 6.5, 6.5, 6, 5, 3])],
    # 11  (922-923) the purple top bar; the ring is an arch over its right end with a tail down
    [RR(90, 190, 280, 218, 2),
     S([(212, 189), (227, 178), (247, 172), (265, 175), (280, 185), (287, 199)], [1.5, 3.5, 4, 4, 3.5, 2]),
     S([(292, 208), (295, 218), (294, 230)], [2, 2.5, 1.5])],
    # 12  (924-925) the purple bar; the arch thins to a crescent, the tail to a tick
    [RR(90, 190, 280, 218, 2),
     S([(222, 184), (235, 176), (250, 172), (265, 174), (278, 180)], [1, 3, 3.5, 3, 1.5]),
     S([(292, 205), (294, 218), (292, 230)], [1.5, 2.5, 1])],
    # 13  (926-927) the two bars stand; purple flecks fly off the top right
    [RR(90, 190, 280, 219, 1.5), D(247, 174, 5, 2, -15), D(275, 182, 2, 3)],
    # 14  (928-929) the bars; purple specks
    [RR(90, 190, 280, 219, 1.5), D(277, 180, 2, 2.5), D(245, 180, 2, 1.5)],
    # 15  (930-931) the bars; a last purple speck
    [RR(90, 190, 280, 219, 1.5), D(290, 180, 1.5, 2)],
    # 16  (932-) the hold: a purple bar over a white bar
    [RR(90, 190, 280, 219, 1.5)],
    # 17  (1043) the exit: both bars swell a little
    [RR(85, 187, 284, 220, 1.5)],
    # 18  (1044) swelling
    [RR(84, 187, 284, 220, 1.5)],
    # 19  (1045) swelling
    [RR(84, 187, 285, 220, 1.5)],
    # 20  (1047) full size
    [RR(81, 186, 287, 221, 1.5)],
    # 21  (1049) full size
    [RR(81, 186, 287, 221, 1.5)],
    # 22  (1051) the purple starts back
    [RR(84, 187, 284, 220, 1.5)],
    # 23  (1052) the purple pulls in
    [RR(89, 189, 281, 219, 1.5)],
    # 24  (1053) the purple squeezes down to its centre
    [RR(103, 195, 267, 222, 1.5)],
    # 25  (1054) the purple is a strip; the white pulls in
    [RR(136, 205, 237, 222, 1.5)],
    # 26  (1055) the purple a sliver; the white squeezes
    [RR(169, 219, 202, 224, 1)],
    # 27  (1056)
    [],
    # 28  (1057)
    [],
    # 29  (1058)
    [],
    # 30  (1059)
    [],
] # end DRAWINGS_purple

DRAWINGS_pink = [
    # 0  (900)
    [],
    # 1  (902)
    [],
    # 2  (904)
    [],
    # 3  (906)
    [],
    # 4  (908)
    [],
    # 5  (910-911) a pink arc hugs the white head's left side
    [S([(86, 190), (81, 200), (81, 212), (86, 222), (92, 228)], [1, 3, 3.5, 3, 1])],
    # 6  (912-913) the pink arc grows into a tall crescent on the white's left
    [P([(90, 142), (84, 148), (74, 163), (69, 180), (68, 195), (71, 207), (78, 217), (90, 224), (98, 228), (90, 217),
        (82, 205), (79, 190), (81, 175), (87, 160)])],
    # 7  (914-915) the pink ring arcs up and over the left end
    [S([(72, 198), (70, 180), (74, 160), (85, 143), (100, 135), (120, 131), (135, 134), (142, 142)],
       [1.5, 4.5, 5.5, 5, 5, 4.5, 3.5, 2])],
    # 8  (916-917) the pink ring is an arch over the top, a stub of it at the left
    [S([(82, 170), (84, 155), (95, 142), (110, 135), (130, 132), (150, 137), (160, 147), (161, 157)],
       [2, 4.5, 5, 5, 5, 4.5, 3.5, 1.5]), S([(74, 195), (73, 188), (76, 180)], [1.5, 3, 1.5])],
    # 9  (918-919) the pink ring breaks into a diagonal streak and flecks
    [S([(132, 143), (145, 155), (158, 168), (168, 182)], [2, 3.5, 3.5, 2]), S([(105, 139), (115, 137), (125, 137)], [1, 2, 1]),
     D(91, 151, 3, 2, -40), D(75, 180, 2.5, 7)],
    # 10  (920-921) the pink streak thins, flecks fly off
    [S([(152, 175), (165, 185), (180, 197), (195, 207), (205, 213)], [1.5, 3, 3.5, 3, 1.5]), D(122, 145, 2.5, 5, 30),
     D(95, 150, 3, 2, -40), D(77, 180, 2, 4)],
    # 11  (922-923) pink flecks
    [S([(160, 177), (163, 182), (165, 187)], [1, 2, 1]), S([(145, 152), (149, 157), (152, 162)], [1, 2, 1]),
     D(126, 142, 4, 2, 30), D(97, 145, 2, 3)],
    # 12  (924-925) pink specks
    [D(130, 143, 3, 1.5, 30), D(150, 163, 1.5, 3), D(77, 165, 1.5, 2)],
    # 13  (926-927) a pink fleck under the purple bar
    [S([(240, 223), (245, 222), (250, 223)], [0.5, 1.2, 0.5])],
    # 14  (928-929)
    [D(242, 222, 3, 1)],
    # 15  (930)
    [],
    # 16  (932)
    [],
    # 17  (1043)
    [],
    # 18  (1044)
    [],
    # 19  (1045)
    [],
    # 20  (1047)
    [],
    # 21  (1049)
    [],
    # 22  (1051)
    [],
    # 23  (1052)
    [],
    # 24  (1053)
    [],
    # 25  (1054)
    [],
    # 26  (1055)
    [],
    # 27  (1056)
    [],
    # 28  (1057)
    [],
    # 29  (1058)
    [],
    # 30  (1059)
    [],
] # end DRAWINGS_pink

DRAWINGS_front = [
    # 0  (900)
    [],
    # 1  (902)
    [],
    # 2  (904)
    [],
    # 3  (906-907) a thin purple needle across the white
    [S([(96, 253), (110, 252), (125, 250), (133, 247)], [0.5, 1.2, 1.6, 1.4])],
    # 4  (908-909) the needle thickens to the right
    [S([(100, 253), (115, 252), (130, 249), (145, 245), (152, 242)], [0.5, 1.5, 2.5, 3.5, 3])],
    # 5  (910-911) the needle curls into a comma across the white head
    [S([(103, 251), (120, 250), (140, 247), (155, 240), (168, 232), (177, 229)], [0.5, 2, 3.5, 4.5, 4.5, 3])],
    # 6  (912-913) purple over the white: a strip at its top, a loop at the left, a band up to the beak and a swoosh
    [S([(105, 170), (125, 164), (150, 161), (170, 163)], [2, 3.5, 3.5, 2]),
     P([(92, 198), (100, 188), (115, 184), (130, 185), (138, 193), (140, 205), (135, 217), (125, 226), (110, 228),
        (98, 222), (91, 210)]),
     S([(136, 200), (150, 195), (165, 190), (178, 186)], [3, 3.5, 3, 2]),
     P([(168, 180), (172, 170), (185, 165), (205, 165), (225, 168), (225, 190), (210, 192), (190, 190), (175, 189)]),
     S([(118, 250), (140, 247), (160, 240), (180, 231), (195, 221), (205, 211), (210, 202)], [0.5, 2, 3.5, 4.5, 5, 4.5, 3])],
    # 7  (914-915) the purple swoosh across the white and a drip under its right end
    [S([(118, 252), (140, 247), (160, 241), (178, 235), (195, 226), (208, 217), (215, 210)], [0.5, 2, 3.5, 4.5, 4.5, 4, 3]),
     S([(230, 268), (245, 262), (255, 258)], [1, 3, 2])],
    # 8  (916-917) the purple wraps the mound's left in a loop with a white eye; a beak at the right, a curl below
    [P([(88, 195), (96, 182), (104, 174), (120, 171), (150, 170), (180, 170), (200, 173), (208, 180), (210, 195),
        (209, 215), (204, 230), (194, 240), (178, 248), (165, 252), (152, 250), (145, 240), (140, 228), (125, 225),
        (105, 222), (93, 218), (88, 207)]), HD(191, 208, 8, 17, 15),
     HS([(124, 176), (135, 172), (148, 172), (155, 176)], [1, 3, 3, 1]),
     P([(245, 196), (265, 193), (280, 195), (284, 205), (282, 218), (270, 220), (255, 214), (245, 206)]),
     S([(212, 265), (235, 262), (255, 258), (275, 250), (288, 240), (292, 228), (290, 222)], [1, 3, 4, 4, 4, 3, 1.5])],
    # 9  (918)
    [],
    # 10  (920-921) a purple swoosh across the white bar
    [S([(150, 250), (170, 245), (195, 243), (215, 242), (235, 238)], [1, 3, 4, 4, 2])],
    # 11  (922-923) the purple swoosh on the white bar's right
    [S([(205, 245), (225, 243), (245, 238), (262, 232), (272, 226)], [1, 3, 4, 3.5, 2])],
    # 12  (924-925) the purple swoosh shortens
    [S([(215, 240), (235, 237), (255, 232), (270, 226)], [1, 3, 3.5, 2])],
    # 13  (926-927) a purple stroke up across the white bar and a small arc at its right
    [S([(168, 252), (180, 243), (195, 232), (205, 224)], [1, 2.5, 3, 2]), S([(248, 231), (257, 228), (266, 230)], [1, 2, 1])],
    # 14  (928-929) a purple dab on the white
    [D(265, 235, 3, 1.5)],
    # 15  (930-931) a purple dash under the white bar's left
    [S([(140, 255), (150, 253), (160, 252)], [0.6, 1.5, 0.6])],
    # 16  (932)
    [],
    # 17  (1043)
    [],
    # 18  (1044)
    [],
    # 19  (1045)
    [],
    # 20  (1047)
    [],
    # 21  (1049)
    [],
    # 22  (1051)
    [],
    # 23  (1052)
    [],
    # 24  (1053)
    [],
    # 25  (1054)
    [],
    # 26  (1055)
    [],
    # 27  (1056)
    [],
    # 28  (1057)
    [],
    # 29  (1058)
    [],
    # 30  (1059)
    [],
] # end DRAWINGS_front

DRAWINGS = [
    # 0  (900)
    [],
    # 1  (902)
    [],
    # 2  (904-905) a white drop rises at the bottom left
    [P([(66, 268), (72, 270), (75, 282), (72, 300), (64, 322), (54, 340), (44, 350), (38, 348), (38, 335), (44, 315),
        (52, 295), (58, 280)])],
    # 3  (906-907) the white drop stretches up into a club leaning right, a droplet under it
    [P([(97, 212), (110, 209), (118, 212), (121, 225), (120, 245), (110, 262), (98, 280), (88, 298), (78, 312),
        (62, 326), (50, 322), (50, 310), (52, 295), (62, 275), (70, 257), (80, 242), (88, 228)]), D(43, 337, 3, 6, 20)],
    # 4  (908-909) the white club swells, its head round in front of the purple; droplets below
    [P([(110, 176), (122, 172), (137, 175), (152, 182), (159, 195), (158, 212), (152, 227), (137, 240), (120, 247),
        (100, 257), (87, 270), (77, 290), (70, 306), (62, 316), (55, 316), (57, 300), (62, 280), (67, 262), (75, 237),
        (87, 210), (100, 187)]), D(50, 327, 2.5, 4, 25)],
    # 5  (910-911) the white balls into a round head with a short tail down to the left; droplets
    [P([(127, 169), (145, 167), (165, 172), (180, 185), (187, 202), (186, 220), (177, 237), (162, 252), (140, 259),
        (115, 260), (100, 262), (87, 270), (78, 280), (72, 285), (74, 272), (80, 250), (87, 217), (95, 200), (110, 180)]),
     D(68, 290, 3, 4), D(50, 308, 2, 3)],
    # 6  (912-913) the white spreads into a fat body over the flowers
    [P([(93, 172), (105, 165), (125, 163), (160, 163), (185, 172), (200, 185), (213, 205), (223, 217), (225, 230),
        (220, 243), (210, 253), (187, 260), (170, 258), (143, 256), (120, 258), (100, 265), (88, 272), (73, 272),
        (77, 250), (80, 233), (83, 213), (83, 195), (88, 180)]), D(68, 290, 2.5, 3)],
    # 7  (914-915) the white body under the band, a streak up into it and two white crescents on its top
    [P([(87, 224), (130, 226), (160, 222), (185, 215), (205, 205), (220, 200), (235, 205), (245, 220), (250, 240),
        (247, 257), (235, 267), (200, 267), (150, 262), (110, 262), (90, 267), (82, 260), (84, 240)]),
     S([(172, 210), (185, 200), (195, 192), (203, 185)], [2, 3, 3, 2]),
     S([(116, 180), (125, 173), (135, 171), (145, 175)], [1, 3, 3, 1]),
     S([(157, 182), (165, 175), (175, 173), (181, 176)], [1, 3, 2.5, 1])],
    # 8  (916-917) the white swells into a wide mound under the purple, a white crescent on top
    [P([(85, 232), (95, 226), (120, 228), (150, 228), (185, 226), (195, 200), (200, 185), (210, 178), (230, 180),
        (255, 186), (270, 192), (280, 200), (283, 215), (280, 235), (270, 248), (255, 256), (230, 260), (200, 262),
        (170, 262), (140, 262), (110, 262), (90, 260), (84, 248)]),
     S([(124, 176), (135, 172), (148, 172), (155, 176)], [1, 3, 3, 1])],
    # 9  (918-919) white: the bottom bar's left end and a round blob at the right
    [P([(85, 228), (100, 226), (130, 226), (150, 226), (152, 240), (148, 252), (120, 254), (90, 257), (82, 250)]),
     P([(170, 212), (180, 200), (200, 195), (215, 192), (240, 193), (260, 198), (275, 208), (280, 222), (276, 240),
        (265, 248), (240, 250), (215, 250), (195, 245), (185, 232), (178, 222)])],
    # 10  (920-921) the white bottom bar with a tail to the right; a white fleck above
    [P([(85, 218), (150, 216), (200, 218), (230, 215), (255, 213), (270, 216), (280, 225), (282, 240), (275, 252),
        (250, 255), (200, 256), (150, 256), (100, 257), (85, 255), (81, 240)]),
     S([(155, 170), (165, 173), (175, 180)], [1, 2.5, 1])],
    # 11  (922-923) the white bottom bar, rising at its right end; a white fleck
    [P([(88, 228), (130, 226), (180, 224), (210, 222), (240, 218), (265, 212), (280, 214), (283, 230), (282, 250),
        (278, 257), (150, 258), (90, 257), (86, 245)]),
     S([(165, 175), (172, 178), (180, 183)], [1, 2.5, 1])],
    # 12  (924-925) the white bar, a white tail curling up at its right; a fleck
    [RR(87, 225, 282, 255, 3), S([(245, 225), (258, 217), (270, 212), (278, 215)], [2, 3, 3, 2]), D(177, 180, 5, 2, 25)],
    # 13  (926-927) the white bottom bar; a white fleck above
    [RR(90, 226, 280, 255, 1.5), D(184, 184, 4, 1.5, 30)],
    # 14  (928-929) the white bar; a white fleck
    [RR(90, 225, 280, 255, 1.5), D(186, 190, 4, 1.5, 30)],
    # 15  (930-931)
    [RR(90, 225, 280, 254, 1.5)],
    # 16  (932-) the hold
    [RR(90, 225, 280, 254, 1.5)],
    # 17  (1043) the exit: both bars swell a little
    [RR(89, 225, 282, 257, 1.5)],
    # 18  (1044) swelling
    [RR(88, 225, 283, 256, 1.5)],
    # 19  (1045) swelling
    [RR(87, 226, 284, 257, 1.5)],
    # 20  (1047) full size
    [RR(84, 225, 286, 258, 1.5)],
    # 21  (1049) full size
    [RR(84, 225, 287, 258, 1.5)],
    # 22  (1051) the purple starts back
    [RR(82, 225, 286, 258, 1.5)],
    # 23  (1052) the purple pulls in
    [RR(84, 225, 284, 257, 1.5)],
    # 24  (1053) the purple squeezes down to its centre
    [RR(87, 226, 284, 257, 1.5)],
    # 25  (1054) the purple is a strip; the white pulls in
    [RR(91, 224, 279, 257, 1.5)],
    # 26  (1055) the purple a sliver; the white squeezes
    [RR(102, 225, 268, 252, 1.5)],
    # 27  (1056) the white shrinks to the centre
    [RR(135, 223, 237, 241, 1.5)],
    # 28  (1057) the white a small tab
    [RR(167, 223, 205, 230, 1)],
    # 29  (1058) the white a sliver
    [RR(177, 223, 193, 226, 0.8)],
    # 30  (1059)
    [],
] # end DRAWINGS

def _bands(lst, a, b, first=12):
    """The purple bar's soft gradient as flat bands: the same bars (from entry `first` on) cut to the x band from a to b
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



DRAWINGS_mid = _bands(DRAWINGS_purple, 0.25, 0.55, first=11)
DRAWINGS_light = _bands(DRAWINGS_purple, 0.0, 0.25, first=11)

ORDER = ["DRAWINGS_purple", "DRAWINGS_mid", "DRAWINGS_light", "DRAWINGS_pink", "DRAWINGS", "DRAWINGS_front",
         "DRAWINGS_gloss"]   # back to front
COLOURS = {"DRAWINGS_purple": "#4b34a0", "DRAWINGS_mid": "#5c40b0", "DRAWINGS_light": "#7558c2",
           "DRAWINGS_pink": "#f5a3dc", "DRAWINGS": "#ffffff", "DRAWINGS_front": "#4b34a0", "DRAWINGS_gloss": "#a890f0"}
OPACITY_gloss = 0.6   # the lilac light on the purple bar is see-through
STYLE = "flat"
TITLES = [{"text": "ANITA HAWKINS", "cx": 186, "cy": 204, "size_px": 17.5, "colour": "#ffffff", "t_in": 30.73,
           "t_out": 35.13, "front": True},
          {"text": "FLORISTA", "cx": 187.5, "cy": 239.5, "size_px": 15.3, "colour": "#5a40b0", "t_in": 30.87,
           "t_out": 35.23, "front": True}]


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


H = (90, 190, 280, 219, 1.5)   # the purple bar in the hold
_gloss({"DRAWINGS_gloss": {
    958: GB(H, 210, None), 960: GB(H, None, 150), 961: GB(H, None, 165), 962: GB(H, None, 185), 963: GB(H, None, None),
    967: GB(H, None, 190), 968: GB(H, None, None),
    996: GB(H, None, 200), 997: GB(H, None, None), 998: GB(H, 150, None), 999: GB(H, 215, None), 1000: [],
}})

# soft edges: each gloss band fades out at both sides, as the reference's light does
GRADIENT_gloss = ([(0.0, "#a890f0", 0.0), (0.5, "#a890f0", 1.0), (1.0, "#a890f0", 0.0)], 0.0)
