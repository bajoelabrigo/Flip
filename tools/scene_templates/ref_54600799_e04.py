"""54600799 E04 (Redes: Twitch «GAME STREAM» magenta lower third over the gamers -- the footage is not drawn),
drawing by drawing, read by eye off the grid and written by hand. Sim px. 30 fps, on ones.
--box 80,180,560,340. Video 19.10-24.97 s (frames 573-748, empty from 749).
STATUS: done -- see FRAMES: the strand entrance 573-600 on ones (587/588 and 595/596 held empty), the capsule bursts
out 601-602, the glyph slides to its place 603-605 while the wings start, the hold 606-733 (ONE capsule drawing,
HOLD(), with the side wings), the exit 734-748, empty from 749. Read at 1.25-2.5x grid crops; accepted at about +-5 px
(the entrance strands at about +-6).
What happens: magenta strands with white-hot cores (drawn as magenta body) crackle over the man's shirt from 573: a Z
(573-575), a big loop x 207-375 (576-578), thinner strands and a loop right of the glyph (579-582), a wash of pink
light over the shirt 583-586 (light, not drawn: only its edge strands), strands left of the shirt and long runs right
of the glyph to x ~440 (589-593), sparks (594), a short strand by the glyph (597-599). The white Twitch glyph shows
from 579 at ~320,255 and grows (by 591 a white mark x ~300-340, y 238-282, no plate: not drawn), slides left (600:
~257,256). At 601 the magenta capsule bursts out in one frame (x 148-492, y 222-295, glyph at 245,258); the glyph
slides left to its place by 605. Hold: capsule x 149-490, y 223-293, the glyph x 178-222, y 236-282 (LOGO 200,259
r 23). Side wings: they come in identical bursts of ~26 frames every 53 frames -- 603-629, 656-681, 709-733 -- each
growing out of a thin streak (G0-G2: 603-605, 656-658, 709-711), then jagged magenta zigzags (x ~82-155 and
~484-558, y ~232-294); between the bursts (630-655, 682-708) only a few white sparks (light) -> the capsule alone. The
wings are drawn as a LOOP of 4 drawings read from the real consecutive frames 659-662 (WL), repeated through each
burst (606-629, 659-681, 712-733); the overlay on 606/659/712 lines up (the bursts repeat exactly). Exit: the capsule
swells a touch (732-733: x 147-492, y 219-297), pulls in to a fat capsule (734: x 159-481; 735: x 194-445, y 205-313),
an oval (736) and a circle round the glyph (737-743: r ~68, centre ~320,258) that shrinks to a dot (744-748: r 63 ->
21.5); gone at 749 (a 2 px speck).
The LIST is wrong on: the start (the strands start at 573, 19.10 s, ok) but they cross the man's shirt (x ~165-455,
not lower left-centre); there is no magenta plate under the glyph during the entrance (a white glyph, its white plate at
590 is light); the capsule is set in one frame at 601 (20.03 s), not 20.20; the wings do not crackle the whole hold:
they come in three bursts (603-629, 656-681, 709-733) with ~25 empty frames between; the words erase RIGHT to left
(724 «GAME STREAM», 727 «GAME STRE», 730 «GAME», 733 «G»), 725-733, not left to right 24.20-24.45; the exit is a
circle that shrinks in place at x ~320 (734-748), gone at 749 (24.97 s).
Lists: DRAWINGS (#bd36a0 magenta: strands, wings and capsule). No flash list: the white streaks at 601-603 are thin
streaks, never a solid white area.
Logo: the Twitch glyph is a round HOLE (LOGO) in the capsule and in the exit circle, scaled with it.
Text (TITLES, front): «GAME STREAM» white bold rounded caps in the capsule, x ~267-424, cap height ~15 sim px (2.5x
crop), centre 346,259; types on left to right from 604 (20.13 s, «G») to ~618, erases right to left 725-733 (gone at
734, 24.47 s).
Not captured: the white-hot cores and magenta glow of all strands (drawn as thin magenta body), the pink light wash over
the shirt (583-586), the glyph's white plate (590), the white streaks of the burst (601-603), the white crescents and
cores of the wings (light, skipped) -- in the bursts' white-hot phase (610-629, 663-681, 716-733) the wings are mostly
white-hot strands of other shapes, drawn with the same 4-drawing magenta loop; the white sparks between bursts; the
lighter magenta swirl inside the capsule (faint, moving; visible at 2.5x under the words but not clearly at grid
scale, so not drawn).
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


def LOGO(cx, cy, r=14):
    """The Twitch glyph: a round hole for the Flip logo."""
    return HD(cx, cy, r, r)


def PILL(x0, x1, cy, hw):
    """A capsule from x0 to x1 (its round ends included), half-height hw."""
    return S([(x0 + hw, cy), (x1 - hw, cy)], [hw, hw])


def W(pts, hw=2.0):
    """A strand: centre-line points, tapered ends."""
    n = len(pts)
    return S(pts, [0.6] + [hw] * (n - 2) + [0.6])


FRAMES = [573, 574, 575, 576, 577, 578, 579, 580, 581, 582, 583, 584, 585, 586, 587, 589, 590, 591, 592, 593, 594, 595, 597, 598, 599, 600]

DRAWINGS = [
    # 0  (573) a Z-shaped strand over the shirt, x 218-327, tail down to 335
    [W([(327, 224), (305, 238), (270, 255), (232, 264), (220, 286), (248, 282), (272, 280), (270, 305), (265, 335)])],
    # 1  (574) the Z grows a top at 314,201 and a branch right to 343,280
    [W([(314, 201), (304, 237), (279, 251), (229, 262), (218, 291), (268, 280), (266, 305), (266, 337)]),
     W([(300, 282), (322, 278), (343, 280)], 1.5)],
    # 2  (575) the same, top a touch higher, the right branch out to 371
    [W([(314, 198), (307, 222), (285, 245), (250, 262), (225, 273), (218, 300), (214, 318), (250, 300), (268, 290),
        (271, 330)]),
     W([(289, 280), (330, 280), (371, 276)], 1.5)],
    # 3  (576) a loop at the top (289-318, y 191-244), the left lobe down to 309, a hook at the right x 321-371
    [W([(271, 244), (280, 214), (289, 194), (314, 191), (318, 230), (290, 255), (250, 268), (225, 280), (218, 298),
        (243, 309), (264, 298), (257, 334)]),
     W([(321, 273), (345, 278), (361, 280), (371, 262), (371, 248)], 1.6)],
    # 4  (577) a big loop: left lobe to 207,323, right lobe to 375,266
    [W([(254, 334), (262, 305), (240, 300), (207, 322), (243, 280), (261, 244), (254, 201), (293, 184), (329, 209),
        (336, 230), (371, 244), (375, 266), (364, 276), (340, 300), (310, 308), (300, 335)])],
    # 5  (578) the same loop, wider
    [W([(279, 334), (271, 309), (229, 323), (207, 326), (218, 301), (254, 251), (261, 230), (271, 201), (289, 184),
        (314, 187), (329, 216), (350, 234), (371, 244), (368, 269), (371, 276), (343, 301), (314, 305), (307, 330)])],
    # 6  (579) thinner strands: a loop at the right round the glyph (glyph appears, ~320,255), runs low at the left
    [W([(314, 180), (336, 223), (354, 244), (375, 244), (379, 273), (368, 287), (343, 284)], 1.5),
     W([(204, 319), (207, 294), (225, 284), (257, 280), (289, 269)], 1.5),
     W([(207, 326), (243, 323), (271, 312), (314, 298)], 1.5),
     W([(268, 216), (279, 187)], 1.3)],
    # 7  (580) the right loop x 325-382, a bit at the left and under the controller
    [W([(346, 207), (329, 223), (325, 248), (350, 251), (357, 259), (382, 259), (382, 276), (375, 287), (350, 287)],
       1.5),
     W([(193, 309), (214, 284)], 1.3), W([(279, 298), (307, 294)], 1.3)],
    # 8  (581) the same, a touch lower
    [W([(346, 212), (329, 230), (325, 250), (354, 252), (382, 259), (382, 280), (364, 287), (350, 286)], 1.5),
     W([(193, 316), (214, 287)], 1.3), W([(268, 287), (286, 287)], 1.3)],
    # 9  (582) a run low at the left, one down the middle, a loop at the right out to 396
    [W([(207, 298), (243, 287), (279, 280), (290, 262)], 1.6),
     W([(271, 201), (268, 251), (282, 287), (271, 330)], 1.6),
     W([(314, 187), (336, 209), (332, 244), (340, 262), (393, 259), (396, 280), (389, 294), (336, 298)], 1.6)],
    # 10  (583) a wash of pink light over the shirt (light, not drawn); its edge strands and a run out right to 407
    [W([(200, 334), (214, 300), (235, 280), (240, 240), (250, 200), (268, 180)], 1.8),
     W([(336, 209), (346, 251), (350, 284), (393, 291)], 1.6),
     W([(393, 259), (400, 285), (407, 305)], 1.4)],
    # 11  (584) the same
    [W([(200, 336), (212, 302), (232, 282), (238, 240), (248, 200), (266, 180)], 1.8),
     W([(336, 212), (346, 253), (352, 286), (393, 291)], 1.6),
     W([(392, 262), (400, 287), (408, 308)], 1.4)],
    # 12  (585) the wash (light) fades; edge strands left and middle, runs out right to 438
    [W([(192, 330), (192, 300), (200, 272), (235, 249), (260, 225)], 1.6),
     W([(292, 211), (296, 265)], 1.5), W([(331, 288), (361, 315)], 1.4),
     W([(354, 311), (400, 311), (438, 322)], 1.5), W([(400, 261), (415, 280), (431, 303)], 1.4)],
    # 13  (586) a bigger wash (light, x 190-345); its edges and a run out to 454
    [W([(185, 334), (188, 288), (208, 257), (246, 226), (269, 195)], 1.8),
     W([(338, 195), (346, 242), (350, 280), (354, 330)], 1.8),
     W([(423, 249), (438, 280), (454, 322)], 1.5), W([(377, 334), (423, 326)], 1.4)],
    # 14  (587) gone: only the white glyph (not drawn) (588 the same)
    [],
    # 15  (589) jagged strands at the left (x 165-223), long runs right of the glyph to 415
    [W([(185, 238), (169, 265), (165, 288), (177, 311), (173, 334)], 1.6),
     W([(215, 234), (208, 265), (223, 288)], 1.4),
     W([(308, 280), (346, 292), (415, 292)], 1.6),
     W([(238, 330), (300, 318), (354, 307), (392, 303)], 1.6), W([(423, 326), (446, 334)], 1.3)],
    # 16  (590) the same, the glyph on a white plate (light, not drawn)
    [W([(177, 238), (165, 272), (162, 288), (177, 311), (173, 334)], 1.6),
     W([(215, 242), (204, 272)], 1.4),
     W([(331, 284), (354, 288), (415, 288)], 1.6),
     W([(254, 326), (315, 315), (385, 303)], 1.6), W([(400, 326), (423, 333)], 1.3)],
    # 17  (591) the glyph is a big white mark now (x ~300-340, y 238-282, not drawn); branches at the top left, runs
    #     right to 431 and low under the hands
    [W([(185, 242), (192, 238), (215, 226), (242, 203), (254, 184)], 1.6),
     W([(177, 280), (169, 295), (177, 318)], 1.4),
     W([(323, 291), (392, 295), (431, 292)], 1.5),
     W([(246, 326), (300, 315), (346, 307)], 1.5)],
    # 18  (592) the same, the top branch a touch right
    [W([(192, 245), (223, 226), (254, 203), (262, 188)], 1.6),
     W([(173, 288), (169, 311), (185, 326)], 1.4),
     W([(346, 288), (408, 288), (438, 284)], 1.5),
     W([(238, 330), (300, 318)], 1.5)],
    # 19  (593) fewer and shorter
    [W([(185, 238), (215, 222), (254, 199)], 1.4), W([(173, 295), (177, 318)], 1.3),
     W([(392, 295), (423, 295)], 1.3), W([(361, 318), (392, 315)], 1.3)],
    # 20  (594) small sparks only
    [W([(185, 234), (196, 238)], 1.0), W([(215, 230), (227, 226)], 1.0), W([(238, 322), (246, 330)], 1.0)],
    # 21  (595) only the white glyph (not drawn) (596 the same)
    [],
    # 22  (597) a short strand left of the glyph and sparks at the right
    [W([(284, 216), (296, 232)], 1.2), W([(436, 292), (456, 294)], 1.0), W([(396, 296), (408, 297)], 1.0)],
    # 23  (598) a jagged strand down the glyph's left, x 276-288
    [W([(288, 224), (280, 248), (288, 268), (276, 288)], 1.4), W([(188, 208), (208, 212)], 1.1)],
    # 24  (599) the same strand a little lower
    [W([(288, 232), (280, 256), (284, 280), (272, 292)], 1.4), W([(188, 212), (204, 208)], 1.1)],
    # 25  (600) only the glyph, slid left to ~257,256 (not drawn)
    [],
    # 26  (601) the magenta capsule bursts out in one frame, x 148-492, y 222-295, the glyph at 245,258; thin white
    #     streaks inside and out to the right (light, not drawn)
    [PILL(148, 492, 258.5, 36.5), LOGO(245, 258, 20)],
    # 27  (602) x 150-492, y 222-292, the glyph slides left (230,254)
    [PILL(150, 492, 257, 35), LOGO(230, 254, 21)],
] # end DRAWINGS

# The side wings (read at 2.5x on 656-662): G0-G2 grow (656-658), L0-L3 the loop (659-662, real consecutive frames).
WG0 = [S([(105, 254), (125, 251), (150, 249)], [0.5, 2.5, 1.0]), S([(490, 257), (510, 252), (534, 254)], [1.0, 2.5, 0.5])]
WG1 = [W([(98, 254), (108, 258), (124, 259), (138, 262), (150, 270)], 2.5),
       W([(489, 262), (504, 258), (520, 258), (530, 256), (541, 252)], 2.5)]
WG2 = [W([(94, 252), (112, 250), (116, 262), (108, 272), (122, 276), (140, 270), (155, 256)], 2.8),
       W([(490, 258), (508, 266), (516, 278), (524, 262), (530, 251), (546, 251)], 2.8)]
WL = [
    # L0 (659) an M-shaped zigzag each side
    [W([(88, 244), (104, 234), (108, 250), (100, 258), (104, 270), (108, 285), (120, 286), (126, 262), (128, 240),
        (138, 232), (150, 246)], 3.5),
     W([(484, 248), (504, 232), (508, 244), (510, 264), (516, 286), (526, 288), (528, 264), (526, 240), (532, 232),
        (540, 244), (550, 252)], 3.5)],
    # L1 (660) (a white streak across each wing: light, not drawn)
    [W([(90, 252), (108, 235), (112, 252), (118, 278), (122, 262), (136, 236), (146, 246), (154, 262)], 3.5),
     W([(488, 252), (502, 234), (508, 250), (514, 276), (522, 262), (528, 246), (536, 240), (546, 252)], 3.5)],
    # L2 (661)
    [W([(84, 250), (96, 248), (106, 232), (116, 236), (116, 262), (120, 274), (130, 262), (140, 244), (150, 236)], 3.5),
     W([(486, 244), (496, 258), (506, 274), (518, 286), (522, 262), (526, 238), (534, 232), (538, 252), (550, 248)],
       3.5)],
    # L3 (662) an arch with a branch down each side
    [W([(82, 250), (96, 258), (110, 250), (120, 240), (132, 238), (142, 246), (148, 256)], 3.2),
     W([(120, 250), (128, 268), (122, 282), (136, 294)], 2.8),
     W([(490, 278), (494, 260), (504, 248), (516, 238), (528, 248), (534, 262), (552, 264)], 3.2),
     W([(498, 254), (496, 272), (500, 292)], 2.8), W([(512, 256), (514, 274), (522, 290)], 2.8),
     W([(540, 250), (558, 252)], 2.2)],
]


def HOLD():
    """THE HOLD capsule (read at 2.5x on 650 and 700): x 149-490, y 223-293, the glyph (x 178-222, y 236-282)."""
    return [PILL(149, 490, 258, 35), LOGO(200, 259, 23)]


# 603 the glyph at 220,254 with the first wing streaks; 604 glyph 210,256; 605 204,258
DRAWINGS += [[PILL(150, 492, 257, 35), LOGO(220, 254, 22)] + WG0,
             [PILL(150, 491, 257.5, 35), LOGO(210, 256, 23)] + WG1,
             [PILL(149, 490, 258, 35), LOGO(204, 258, 23)] + WG2]
FRAMES += [601, 602, 603, 604, 605]
for a, b in ((606, 629), (659, 681), (712, 733)):
    for k, f in enumerate(range(a, b + 1)):
        FRAMES.append(f)
        DRAWINGS.append(HOLD() + WL[k % 4])
    if b < 700:
        FRAMES.append(b + 1)          # wings gone (white sparks only, light): the capsule alone
        DRAWINGS.append(HOLD())
        g = 656 if a < 650 else 709
        for k, w in enumerate((WG0, WG1, WG2)):
            FRAMES.append(g + k)
            DRAWINGS.append(HOLD() + w)

# 732-733 the capsule swells a touch as the exit begins (x 147-492, y 219-297); the wings still on
for f in (732, 733):
    i = FRAMES.index(f)
    DRAWINGS[i] = [PILL(147, 492, 258, 39), LOGO(198, 257, 25)] + DRAWINGS[i][2:]

# THE EXIT (read at 2x and 0.85-1x): the capsule pulls into a magenta circle round the glyph, which shrinks to a dot
FRAMES += list(range(734, 750))
DRAWINGS += [
    # (734) a fat capsule x 159-481, y 214-302, no wings
    [PILL(159, 481, 258, 44), LOGO(205, 253, 28)],
    # (735) x 194-445, y 205-313
    [PILL(194, 445, 259, 53), LOGO(252, 259, 30)],
    # (736) an oval x 232-408, y 195-319
    [D(320, 257, 88, 62), LOGO(296, 254, 30)],
    # (737) x 245-398, y 192-321
    [D(321, 257, 77, 65), LOGO(309, 254, 30)],
    # (738) round: x 249-388, y 189-327
    [D(318, 258, 70, 69), LOGO(310, 252, 30)],
    # (739) x 253-389
    [D(321, 258, 68, 69), LOGO(314, 253, 30)],
    # (740) x 249-391
    [D(320, 258, 70, 68), LOGO(312, 252, 30)],
    # (741) x 252-388, y 190-328, the glyph at its centre
    [D(320, 259, 68, 69), LOGO(320, 258, 30)],
    # (742) x 252-387
    [D(320, 258, 68, 68), LOGO(321, 256, 29)],
    # (743) x 254-385, y 192-325
    [D(320, 258, 66, 67), LOGO(320, 256, 28)],
    # (744) shrinking: x 257-383, y 197-322
    [D(320, 260, 63, 63), LOGO(320, 257, 25)],
    # (745) x 260-379
    [D(320, 260, 60, 60), LOGO(320, 257, 22)],
    # (746) x 267-372
    [D(320, 260, 53, 53), LOGO(319, 258, 18)],
    # (747) x 278-362
    [D(320, 259, 42, 42), LOGO(320, 258, 13)],
    # (748) a small dot x 299-342
    [D(320, 258, 21.5, 21.5), LOGO(320, 258, 6)],
    # (749) gone (a 2 px speck)
    [],
]
TIMES = [round(f / 30.0, 4) for f in FRAMES]
assert len(TIMES) == len(DRAWINGS) and FRAMES == sorted(set(FRAMES))

ORDER = ["DRAWINGS"]
COLOURS = {"DRAWINGS": "#bd36a0"}
STYLE = "flat"
TITLES = [
    {"text": "GAME STREAM", "cx": 346, "cy": 259, "size_px": 21, "colour": "#ffffff", "t_in": 20.13, "t_out": 24.47,
     "front": True},
]

# The «Tu logo» slot over the Twitch hole in the capsule during the hold (ref_pack.logo): centre and side in sim px, times in s.
LOGOS = [{"cx": 200.5, "cy": 259.5, "size": 40, "t_in": 20.2, "t_out": 24.4}]


# --- Second pass: the white-hot cores of the strands (DRAWINGS_core, white, in front of the coloured body) ---------
# Each strand is a white-hot line with a coloured glow round it; the coloured body is the inner glow. The core runs
# along the strand's own centre-line (the same points read for the body) at a fraction k of its half-width, tapered
# to 0.4 at both ends; k (and where the white stops) read by eye on each drawing at 2-4x grid crops.


def _core(st, k, a=0, b=None, cap=1.6):
    pts, hws = st[1][a:b], st[2][a:b]
    h = [round(min(cap, max(0.4, w * k)), 2) for w in hws]
    h[0] = h[-1] = 0.4
    return S(pts, h)


def _cores(items, spec, cap=1.6):
    """spec: one k for every strand of the drawing, or a list per strand (0 = no core, (k, a, b) = points a..b)."""
    strands = [it for it in items if it[0] == "s" and max(it[2]) <= 4]
    if not isinstance(spec, list):
        spec = [spec] * len(strands)
    out = []
    for st, sp in zip(strands, spec):
        k, a, b = sp if isinstance(sp, tuple) else (sp, 0, None)
        if k and len(st[1][a:b]) >= 2:
            out.append(_core(st, k, a, b, cap))
    return out

# The entrance strands: k 0.6. The wings (read at 4x on 606-609 and 610-615): the growing streaks (603-605, 656-658,
# 709-711) k 0.5; in each burst the first two frames are magenta with only a thin white crescent across each wing
# (CRESC), the next two get a white line (k 0.5), and from the 5th frame on the wings are white-hot (k 0.75).
CRESC = [S([(108, 262), (118, 266), (128, 268), (138, 267), (148, 264)], [0.4, 1.5, 2.0, 1.6, 0.5]),
         S([(490, 259), (502, 264), (514, 267), (526, 266), (539, 263)], [0.5, 1.8, 2.2, 1.6, 0.4])]


def _wing(f):
    """(k, crescents) for a drawing of frame f."""
    for a, b in ((606, 629), (659, 681), (712, 733)):
        if a <= f <= b:
            n = f - a
            return (0, True) if n < 2 else (0.5, True) if n < 4 else (0.75, False)
    return 0.5, False


DRAWINGS_core = []
for _i, (_f, _d) in enumerate(zip(FRAMES, DRAWINGS)):
    if _i < 26:
        DRAWINGS_core.append(_cores(_d, 0.6))
        continue
    _k, _c = _wing(_f)
    DRAWINGS_core.append(_cores(_d, _k, cap=2.6) + (list(CRESC) if _c else []))
ORDER = ["DRAWINGS", "DRAWINGS_core"]
COLOURS["DRAWINGS_core"] = "#fff4fd"
GLOW_core = ("#e83cc8", 22, 0.8)     # the magenta glow round the strands and wings (the capsule has none)
