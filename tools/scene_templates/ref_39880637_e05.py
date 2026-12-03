"""39880637 E05 (Tercio inferior: línea azul con globo, Telegram), drawing by drawing, read by eye off the grid and
written by hand. Sim px. --box 0,170,300,320. 30 fps, video 18.2-23.9 s.
STATUS: done -- 29 drawings plus the empty end: entry 546-587 on twos (even frames, each held two), the hold 588-700
(one drawing), the exit 701-716 (701 held to 703, 704 held to 711, then 712-716 on ones), empty from 717. Read at
1.5-2.5x crops, side-by-side checks of every entry drawing and of 650, 706, 713, 714; accepted at about +-6 px.
What happens: a white oval rises at the left edge with a blue streak down its right side (546-548) while a blue drop
appears up at the top right (546); the oval pops into a round ball with a drip (550), stretches into a long slab
sliding down to the right (552) and sinks off the bottom (554-556) while the drop curls into a hook and a blade
swooping down to the left (550-556); the slab rises again (558) and swells into the big white blob (560) as the blade
becomes the blue bar reaching it, its right end flared up (558-564); inside the blob a blue curl, splash, crescent and
feathery swirl (560-576) gather into the icon (578 on); white blobs in the bar shrink (566-576), a white loop and ring
splash over and under the bar (578-580) and break into a crescent and dots (582-586). Hold: white blob 75-155 x
209-258 with the icon's hole, blue pill bar 155-286 x 221-246. Exit: both swell a little (701-711), then the whole
thing pulls into one blue pill with the blob inside (713) and shrinks to a dash (714-716).
Lists, back to front: DRAWINGS_blue (#4697e0, the blue line, swirls and bar), DRAWINGS (#ffffff, the oval, the blob
and the white splashes). Blue seen inside the white blob is a hole in the white over blue drawn below it. RR() is a
rounded bar from its corners (x0, y0, x1, y1) and radius as read (the exit blobs too).
The Telegram paper plane is a brand icon: it is NOT drawn -- from 578 it is only a hole in the white blob of its rough
outline (HP, a rounded triangle about 94-128 x 221-247), where the Flip logo goes later; at 713 the blob is plain.
Text (TITLES, front): JOHN HARRIS (white on the blue bar, x 176-261, caps y 231.5-240.5, cap height 9 px, read at
3.5x on 650). The letters write on one by one (about 574-590): t_in about halfway (19.4). It goes with the pull-in
(t_out 23.77).
Gloss (2026-12-01): DRAWINGS_gloss (#9ad8ff, see-through, behind the white blob), the bar's lighter sky-blue
light read frame by frame: it comes in from the right end (610-615), covers the bar, and goes back out at the right
(623-629); again 642-644 in and 654-659 out. Its soft edges are drawn hard.
Not captured: the bar's colour lifts from a deep blue in the entry to a lighter sky blue in the hold (a colour
change, kept flat); the blue flecks round the icon are one dash; a thin white streak on the bar at 588 is dropped;
the slab below the frame in 552-558 is guessed off the bottom; specks under ~1 px dropped."""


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


FRAMES = [546, 548, 550, 552, 554, 556, 558, 560, 562, 564, 566, 568, 570, 572, 574, 576, 578, 580, 582, 584, 586, 588, 701, 704, 712, 713, 714, 715, 716, 717]
TIMES = [round(f / 30.0, 4) for f in FRAMES]

DRAWINGS_blue = [
    # 0  (546-547) a blue streak up the left edge beside a white oval; a blue drop at the top right
    [S([(38, 244), (35, 262), (32, 282), (28, 302), (26, 308)], [1, 2, 2.5, 2, 0.8]), D(282, 181, 9, 4, -20)],
    # 1  (548-549) the streak lengthens up the oval's right side; the drop stretches down to the left
    [S([(53, 218), (50, 240), (45, 262), (39, 284), (33, 302), (28, 318)], [1, 2, 2.5, 2.5, 2, 0.8]),
     P([(285, 176), (292, 178), (290, 184), (280, 190), (272, 198), (265, 206), (258, 207), (256, 200), (262, 190),
        (272, 182)])],
    # 2  (550-551) a blue drip under the white ball; the drop curls into a hook
    [S([(60, 230), (57, 240), (53, 250)], [4, 2.5, 0.8]),
     P([(280, 180), (268, 180), (256, 187), (248, 196), (246, 204), (252, 206), (257, 206), (254, 212), (250, 218),
        (248, 224), (252, 227), (256, 222), (262, 212), (268, 203), (274, 194), (279, 186)])],
    # 3  (552-553) a blue line down the white's left edge; the hook lengthens down to the left
    [S([(38, 195), (41, 215), (45, 235), (52, 258), (60, 280), (69, 302), (74, 318)], [0.8, 1.5, 2, 2, 2, 2, 1]),
     P([(278, 186), (268, 188), (258, 194), (250, 202), (246, 208), (250, 212), (255, 211), (252, 217), (244, 224),
        (236, 230), (232, 234), (236, 236), (246, 234), (255, 229), (262, 221), (268, 211), (274, 200), (278, 191)])],
    # 4  (554-555) a blue edge on the white's left; the blue hook is a long blade with a slit
    [S([(68, 272), (68, 288), (70, 302)], [1, 1.5, 1.2]),
     P([(278, 186), (266, 184), (254, 188), (246, 194), (240, 202), (236, 210), (232, 220), (226, 228), (220, 235),
        (226, 236), (236, 232), (246, 226), (254, 218), (262, 208), (270, 198), (276, 191)]),
     HS([(240, 220), (246, 212), (252, 204)], [0.8, 1.5, 0.8])],
    # 5  (556-557) the blade swoops down to the left
    [P([(270, 188), (260, 186), (252, 190), (246, 196), (242, 204), (238, 212), (230, 220), (220, 226), (208, 230),
        (198, 236), (194, 242), (206, 244), (222, 242), (234, 238), (246, 232), (254, 222), (262, 210), (268, 198),
        (271, 192)]),
     HS([(230, 227), (238, 222), (246, 216)], [0.8, 1.5, 0.8])],
    # 6  (558-559) a blue arc and hook beside the rising white; the blade flattens into a wave at the top right
    [S([(114, 254), (122, 262), (127, 275), (126, 288), (120, 298)], [1, 2.5, 3, 2.5, 1]),
     S([(135, 250), (140, 256), (137, 263)], [0.8, 1.5, 0.8]),
     P([(173, 233), (177, 227), (191, 227), (202, 224), (213, 216), (224, 205), (238, 197), (252, 191), (258, 192),
        (255, 202), (249, 213), (244, 224), (238, 233), (224, 236), (208, 238), (191, 238), (180, 236)]),
     HS([(220, 229), (232, 222), (243, 215)], [0.8, 1.5, 0.8])],
    # 7  (560-561) the blue reaches the white blob as a bar with a flared right end; a blue curl inside the blob
    [P([(147, 247), (149, 236), (174, 233), (197, 233), (219, 227), (236, 219), (249, 208), (258, 199), (261, 205),
        (257, 219), (252, 230), (255, 241), (252, 247), (241, 246), (219, 244), (197, 244), (174, 244), (155, 246)]),
     HS([(208, 239), (222, 236), (236, 232)], [0.8, 1.5, 0.8]),
     S([(143, 244), (141, 262), (133, 277), (120, 287)], [2.5, 3.5, 3.5, 2.5]),
     S([(121, 261), (130, 271), (137, 264)], [2, 2.5, 2])],
    # 8  (562-563) a blue crescent hangs under the white blob; the bar flares up at its right end, a white slit in it
    [P([(78, 240), (90, 250), (108, 255), (125, 257), (135, 263), (140, 256), (148, 253), (155, 244), (156, 232),
        (150, 225)]),
     S([(124, 254), (130, 259), (135, 261)], [1, 1.5, 0.8]),
     P([(150, 248), (156, 227), (177, 227), (198, 226), (219, 222), (232, 216), (243, 208), (250, 205), (256, 208),
        (253, 222), (256, 232), (264, 240), (272, 245), (261, 248), (240, 245), (208, 245), (177, 245), (156, 248)]),
     HS([(201, 233), (215, 230), (230, 229), (238, 226)], [1, 2, 2, 1])],
    # 9  (564-565) blue waves peek under the blob; the bar reaches right with a raised end, white blobs in it
    [P([(82, 245), (90, 258), (105, 262), (118, 262), (130, 265), (140, 262), (145, 252), (150, 245), (150, 235)]),
     P([(148, 250), (153, 229), (177, 228), (198, 227), (219, 223), (235, 216), (245, 211), (256, 208), (264, 211),
        (272, 219), (279, 224), (282, 232), (277, 240), (266, 245), (240, 247), (208, 247), (177, 248), (153, 250)]),
     HS([(193, 239), (205, 237), (220, 238), (235, 236), (245, 236)], [1, 2.5, 1.5, 2, 1])],
    # 10  (566-567) a spiky blue splash inside the blob's lower left; the bar straightens, white blobs in it
    [P([(88, 248), (94, 240), (100, 232), (106, 236), (112, 226), (116, 236), (122, 232), (120, 246), (132, 250),
        (140, 256), (138, 266), (120, 268), (100, 262), (90, 256)]),
     P([(156, 246), (153, 225), (180, 223), (218, 222), (235, 218), (248, 214), (256, 216), (272, 218), (283, 222),
        (286, 233), (281, 243), (267, 244), (229, 244), (180, 245)]),
     HD(194, 233, 8, 3), HD(240, 233, 8, 3.5), HD(216, 225, 2, 1.5)],
    # 11  (568-569) the splash curls into a blue crescent in the blob; the bar is a straight pill
    [P([(90, 230), (100, 222), (115, 219), (128, 222), (132, 228), (122, 228), (110, 232), (105, 240), (112, 248),
        (130, 247), (138, 252), (132, 262), (115, 266), (98, 262), (90, 252), (87, 240)]),
     P([(155, 247), (152, 222), (180, 220), (240, 219), (270, 219), (280, 222), (285, 232), (281, 243), (270, 246),
        (180, 246)]),
     HD(190, 232, 9, 3.5), HD(244, 234, 9, 3.5), HD(218, 222, 2, 1.5)],
    # 12  (570-571) a feathery blue swirl in the blob; the pill bar, white blobs in it
    [P([(92, 240), (96, 228), (103, 220), (110, 216), (105, 226), (115, 222), (125, 220), (132, 224), (122, 230),
        (130, 234), (118, 238), (108, 246), (112, 256), (120, 262), (126, 268), (112, 264), (100, 258), (94, 250)]),
     RR(152, 220, 286, 245, 8), HD(186, 231, 7, 4), HD(216, 224, 3, 1.5), HD(246, 232, 9, 3.5)],
    # 13  (572-573) the swirl spins; the white blobs in the bar shrink
    [P([(88, 245), (92, 232), (100, 222), (110, 215), (108, 225), (118, 220), (128, 222), (120, 230), (126, 234),
        (114, 240), (106, 248), (110, 258), (118, 266), (108, 266), (96, 258), (90, 252)]),
     RR(152, 220, 286, 245, 8), HD(186, 228, 5, 3.5), HD(215, 232, 4, 2), HD(246, 230, 9, 3.5), HD(200, 240, 1.5, 1.5)],
    # 14  (574-575) the swirl gathers into blue streaks fanning right; white splashes along the bar's top
    [P([(90, 238), (95, 228), (105, 220), (118, 215), (132, 214), (145, 220), (147, 228), (138, 224), (125, 222),
        (130, 230), (120, 232), (118, 245), (115, 252), (110, 240), (100, 236), (94, 242)]),
     RR(152, 220, 286, 245, 8), HD(176, 223, 8, 2.5), HD(208, 224, 9, 3), HD(242, 226, 6, 3)],
    # 15  (576-577) the streaks narrow toward the icon's shape; small white splashes on the bar
    [P([(92, 245), (98, 232), (108, 222), (122, 216), (138, 215), (150, 222), (140, 222), (128, 224), (118, 232),
        (112, 250), (106, 238), (98, 240)]),
     RR(152, 220, 286, 245, 8), HD(170, 222, 6, 2.5), HD(198, 223, 5, 2), HD(246, 224, 5, 3)],
    # 16  (578-579) the pill bar; blue flecks in the blob
    [RR(152, 220, 286, 245, 8), S([(125, 214), (135, 212), (142, 216)], [0.8, 1, 0.6])],
    # 17  (580-581) the pill bar
    [RR(152, 220, 286, 245, 8)],
    # (582) the white ring breaks into a crescent and a drop under the bar
    [RR(155, 221, 286, 246, 8)],
    # (584) a small crescent and dots under the bar
    [RR(155, 221, 286, 246, 8)],
    # (586) two white dots
    [RR(155, 221, 286, 246, 8)],
    # (588) the hold: the white blob (icon hole) and the blue pill bar
    [RR(155, 221, 286, 246, 8)],
    # 22  (701-703) the exit: the bar and the blob swell
    [RR(150, 220, 287, 250, 9)],
    # 23  (704-711) full size, held
    [RR(150, 220, 290, 252, 9)],
    # 24  (712) the bar starts to pull in
    [RR(153, 221, 280, 248, 8)],
    # 25  (713) the whole thing slides into one blue pill, the blob inside it
    [RR(107, 220, 273, 247, 11)],
    # 26  (714) a small pill
    [RR(135, 228, 237, 241, 6)],
    # 27  (715) a sliver
    [RR(165, 230, 201, 237, 3)],
    # 28  (716) a blue dash
    [RR(175, 233, 190, 235, 1)],
    # 29  (717) gone
    [],
] # end DRAWINGS_blue

DRAWINGS = [
    # 0  (546-547) a white oval rising at the left edge
    [P([(13, 310), (12, 280), (14, 260), (19, 249), (26, 247), (31, 254), (33, 272), (32, 290), (28, 305), (20, 313)])],
    # 1  (548-549) the white oval stands up tall and tilted
    [P([(42, 202), (49, 204), (53, 212), (52, 232), (49, 250), (44, 270), (38, 290), (30, 306), (22, 314), (14, 312),
        (11, 300), (12, 280), (16, 258), (22, 236), (30, 214)])],
    # 2  (550-551) the oval pops into a round white ball
    [D(50, 205, 22, 28)],
    # 3  (552-553) the white ball stretches into a long slab sliding down to the right
    [P([(50, 186), (60, 190), (70, 210), (76, 234), (82, 255), (88, 280), (91, 300), (92, 330), (75, 330), (68, 305),
        (60, 285), (52, 262), (46, 242), (42, 220), (40, 198)])],
    # 4  (554-555) the white slab sinks: only its rounded top shows low on the left
    [P([(72, 262), (78, 253), (84, 254), (90, 262), (96, 275), (100, 290), (102, 310), (85, 320), (72, 310), (67, 295),
        (68, 278)])],
    # 5  (556-557) a white dot; the slab's rounded top low at the bottom
    [D(80, 281, 2.5, 3), P([(72, 312), (80, 302), (95, 299), (108, 304), (114, 314), (114, 374), (72, 374)])],
    # 6  (558-559) the white slab rises again, a dot to its left
    [P([(97, 300), (97, 270), (100, 258), (106, 251), (113, 252), (118, 262), (120, 280), (120, 300), (120, 374),
        (97, 374)]),
     D(81, 259, 1.2, 1.2)],
    # 7  (560-561) a big white blob with a drip under it, cut by the blue curl
    [P([(83, 210), (102, 207), (122, 208), (136, 213), (141, 224), (144, 236), (141, 258), (133, 277), (119, 286),
        (111, 291), (108, 299), (102, 291), (94, 280), (86, 269), (81, 252), (79, 236), (79, 219)]),
     HS([(142, 246), (140, 262), (132, 276), (120, 285)], [2, 3, 3, 2]), HS([(122, 262), (130, 270), (136, 264)],
     [1.5, 2, 1.5])],
    # 8  (562-563) the white blob rounds out
    [P([(74, 232), (85, 211), (108, 206), (135, 208), (150, 216), (155, 229), (152, 243), (140, 248), (119, 252),
        (98, 250), (82, 245), (76, 240)])],
    # 9  (564-565) the white blob
    [P([(74, 234), (80, 218), (92, 210), (110, 207), (130, 208), (145, 214), (152, 225), (152, 240), (148, 250),
        (135, 256), (115, 258), (95, 255), (80, 248)])],
    # 10  (566-567) the white blob, the blue splash showing through it
    [P([(75, 235), (80, 220), (92, 211), (110, 208), (130, 209), (148, 215), (155, 228), (156, 243), (150, 252),
        (135, 258), (115, 260), (95, 258), (82, 250)]),
     HP([(88, 248), (94, 240), (100, 232), (106, 236), (112, 226), (116, 236), (122, 232), (120, 246), (132, 250),
         (140, 256), (138, 266), (120, 268), (100, 262), (90, 256)])],
    # 11  (568-569) the white blob, the blue crescent showing through it
    [P([(75, 235), (80, 220), (92, 211), (110, 208), (130, 209), (148, 215), (155, 228), (156, 243), (150, 252),
        (135, 258), (115, 260), (95, 258), (82, 250)]),
     HP([(90, 230), (100, 222), (115, 219), (128, 222), (132, 228), (122, 228), (110, 232), (105, 240), (112, 248),
         (130, 247), (138, 252), (132, 262), (115, 266), (98, 262), (90, 252), (87, 240)])],
    # 12  (570-571) the white blob, the swirl showing through
    [P([(76, 236), (80, 222), (92, 213), (110, 210), (130, 211), (147, 216), (155, 228), (155, 243), (149, 253),
        (130, 258), (110, 258), (92, 255), (80, 248)]),
     HP([(92, 240), (96, 228), (103, 220), (110, 216), (105, 226), (115, 222), (125, 220), (132, 224), (122, 230),
         (130, 234), (118, 238), (108, 246), (112, 256), (120, 262), (126, 268), (112, 264), (100, 258), (94, 250)])],
    # 13  (572-573) the white blob, the swirl showing through
    [P([(76, 236), (80, 222), (92, 213), (110, 210), (130, 211), (147, 216), (155, 228), (155, 243), (149, 253),
        (130, 258), (110, 258), (92, 255), (80, 248)]),
     HP([(88, 245), (92, 232), (100, 222), (110, 215), (108, 225), (118, 220), (128, 222), (120, 230), (126, 234),
         (114, 240), (106, 248), (110, 258), (118, 266), (108, 266), (96, 258), (90, 252)])],
    # 14  (574-575) the white blob, the streaks showing through
    [P([(76, 236), (80, 222), (92, 213), (110, 210), (130, 211), (147, 216), (155, 228), (155, 243), (149, 253),
        (130, 258), (110, 258), (92, 255), (80, 248)]),
     HP([(90, 238), (95, 228), (105, 220), (118, 215), (132, 214), (145, 220), (147, 228), (138, 224), (125, 222),
         (130, 230), (120, 232), (118, 245), (115, 252), (110, 240), (100, 236), (94, 242)])],
    # 15  (576-577) the white blob, the streaks showing through
    [P([(76, 236), (80, 222), (92, 213), (110, 210), (130, 211), (147, 216), (155, 228), (155, 243), (149, 253),
        (130, 258), (110, 258), (92, 255), (80, 248)]),
     HP([(92, 245), (98, 232), (108, 222), (122, 216), (138, 215), (150, 222), (140, 222), (128, 224), (118, 232),
         (112, 250), (106, 238), (98, 240)])],
    # 16  (578-579) the white blob with the icon's hole (brand icon, not drawn); a white loop splashes over the bar
    [P([(76, 236), (80, 222), (92, 213), (110, 210), (130, 211), (147, 216), (155, 228), (155, 243), (149, 253),
        (130, 258), (110, 258), (92, 255), (80, 248)]),
     HP([(94, 231), (128, 221), (111, 247)]), HS([(125, 214), (135, 212), (142, 216)], [0.8, 1, 0.6]),
     P([(190, 232), (196, 224), (206, 220), (216, 222), (214, 228), (204, 228), (198, 236), (198, 248), (196, 256),
        (190, 252), (188, 242)])],
    # 17  (580-581) the blob with the icon hole; a white ring swings under the bar, a dab on its top
    [P([(76, 236), (80, 222), (92, 213), (110, 210), (130, 211), (147, 216), (155, 228), (155, 243), (149, 253),
        (130, 258), (110, 258), (92, 255), (80, 248)]),
     HP([(94, 231), (128, 221), (111, 247)]),
     S([(188, 238), (192, 252), (205, 262), (222, 264), (236, 258), (241, 248)], [1.5, 2, 2.5, 2.5, 2, 1.5]),
     D(210, 225, 8, 3)],
    # (582) the white ring breaks into a crescent and a drop under the bar
    [P([(75, 236), (80, 221), (92, 212), (110, 209), (130, 210), (147, 215), (155, 228), (155, 243), (149, 253),
        (130, 258), (110, 258), (92, 255), (80, 248)]),
     HP([(94, 231), (128, 221), (111, 247)]),
     S([(222, 252), (232, 253), (240, 248), (243, 242)], [0.8, 1.5, 1.5, 0.8]), D(212, 260, 5, 2), D(189, 250, 1.5, 1.5)],
    # (584) a small crescent and dots under the bar
    [P([(75, 236), (80, 221), (92, 212), (110, 209), (130, 210), (147, 215), (155, 228), (155, 243), (149, 253),
        (130, 258), (110, 258), (92, 255), (80, 248)]),
     HP([(94, 231), (128, 221), (111, 247)]),
     S([(236, 251), (242, 248), (244, 243)], [0.8, 1.2, 0.6]), D(213, 250, 1.2, 1.2), D(194, 260, 1.2, 1.2)],
    # (586) two white dots
    [P([(75, 236), (80, 221), (92, 212), (110, 209), (130, 210), (147, 215), (155, 228), (155, 243), (149, 253),
        (130, 258), (110, 258), (92, 255), (80, 248)]),
     HP([(94, 231), (128, 221), (111, 247)]),
     D(234, 250, 1.5, 1.5), D(194, 260, 1.2, 1.2)],
    # (588) the hold: the white blob (icon hole) and the blue pill bar
    [P([(75, 236), (80, 221), (92, 212), (110, 209), (130, 210), (147, 215), (155, 228), (155, 243), (149, 253),
        (130, 258), (110, 258), (92, 255), (80, 248)]),
     HP([(94, 231), (128, 221), (111, 247)])],
    # 22  (701-703) the blob swells, the icon hole with it
    [RR(70, 205, 153, 259, 18), HP([(92, 232), (127, 221), (110, 248)])],
    # 23  (704-711) full size, held
    [RR(67, 203, 153, 260, 19), HP([(86, 234), (124, 220), (106, 250)])],
    # 24  (712) the blob shrinks toward the bar
    [RR(85, 210, 159, 255, 16), HP([(93, 232), (127, 220), (110, 244)])],
    # 25  (713) a plain white blob in the pill
    [RR(127, 219, 170, 248, 12)],
    # 26  (714) a small white blob
    [RR(159, 230, 177, 239, 4)],
    # 27  (715) a white speck
    [RR(173, 231, 181, 236, 2)],
    # 28  (716)
    [],
    # 29  (717)
    [],
] # end DRAWINGS

ORDER = ["DRAWINGS_blue", "DRAWINGS_gloss", "DRAWINGS"]   # back to front (the blob covers the gloss's left end)
COLOURS = {"DRAWINGS_blue": "#4697e0", "DRAWINGS_gloss": "#9ad8ff", "DRAWINGS": "#ffffff"}
OPACITY_gloss = 0.7   # the sky-blue light is see-through
STYLE = "flat"
TITLES = [{"text": "JUAN HERRERA", "cx": 218.5, "cy": 236, "size_px": 12.5, "colour": "#ffffff", "t_in": 19.4,
           "t_out": 23.77, "front": True}]

# The «Tu logo» slot over the Telegram plane hole in the white blob (ref_pack.logo): centre and side in sim px, times in s.
LOGOS = [{"cx": 111.5, "cy": 234.5, "size": 25, "t_in": 19.2667, "t_out": 23.4667}]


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


H = (140, 221, 286, 246, 8)   # the blue bar in the hold (its left end is under the white blob)
_gloss({"DRAWINGS_gloss": {
    610: GB(H, 255, None), 612: GB(H, 248, None), 613: GB(H, 235, None), 614: GB(H, 190, None),
    615: GB(H, None, None),
    623: GB(H, 215, None), 625: GB(H, 225, None), 626: GB(H, 235, None), 627: GB(H, 250, None),
    628: GB(H, 262, None), 629: [],
    642: GB(H, 240, None), 643: GB(H, 215, None), 644: GB(H, None, None),
    655: GB(H, 200, None), 656: GB(H, 215, None), 657: GB(H, 240, None), 658: GB(H, 262, None), 659: [],
}})

# soft edges: each gloss band fades out at both sides, as the reference's light does
GRADIENT_gloss = ([(0.0, "#9ad8ff", 0.0), (0.5, "#9ad8ff", 1.0), (1.0, "#9ad8ff", 0.0)], 0.0)
