"""54600799 E02 (Redes: Instagram hot-pink lower third, left pane of the split screen -- the footage is not drawn),
drawing by drawing, read by eye off the grid and written by hand. Sim px. 30 fps, on ones.
--box 20,220,300,330. Video 12.77-18.97 s (frames 383-569, empty from 570).
STATUS: done -- see FRAMES: the strand entrance 383-421 on ones (390 held), the small glyph alone 422-424, the pill out
at 425, the white flash 426-430, ONE hold drawing 431-562 (read at 433, 440, 470, 500), the exit 563-569, empty from 570.
Read at 1.4-2.5x grid crops; accepted at about +-5 px (the strands at about +-6).
What happens: thin hot-pink strands (white-hot cores, mostly light) crackle in just above the jeans round the small
white Instagram glyph that sits at ~160,280 from 386 (r ~8, growing to ~12 by 412-421): a jagged run (383-388), a loop
right of the glyph (392-401), a tall leaf loop up to y ~228 (402-403), long horizontal arcs out to x ~234 (408-414),
short crackles (415-421). 422-424 only the glyph, which slides left (424: at 118). At 425 the hot-pink capsule is set in
one frame (x 41-279, y 263-299) with the glyph at 103; 426-430 a solid white burst covers its left end (x ~25-137); from
431 the glyph sits at the left end (69,279). Hold: capsule x 41-278, y 261-297. Exit: the words erase 558-566; the pill
swells a touch (563: x 34-287, y 261-300) and then pulls in to its middle while the glyph follows it (564-569: right
end 282 -> 219, left end 38 -> 102, half-height 19 -> 9.5); gone at 570.
The LIST is wrong on: the start (the strands start at 383, 12.77 s, not 12.93); the glyph sits at ~480,840 in 1080p
during the entrance (not ~200,835) and has no pink plate (a white glyph with a pink glow: nothing to draw); there is no
flash streak shooting right -- the capsule appears whole at 425 (14.17 s) and the white burst is at its left end
426-430; the caption starts at ~432 (14.4 s), not 14.70; the caption goes at ~558 and the pill is gone at 570 (19.0 s).
Lists: DRAWINGS (#ea4280 hot pink: strands and capsule), DRAWINGS_flash (#ffffff, the solid white burst 426-430 only).
Logo: the Instagram glyph is a round HOLE (LOGO, r ~14) in the capsule, scaled with it in the exit.
Text (TITLES, front): «댄스 동영상 확인» white bold rounded Hangul in the pill, x ~100-227, glyph height ~14 sim px
(2x crop), centre 164,281; wipes in from the right end leftwards 14.2-14.6, erases left to right 18.6-18.87.
«우리의 계정» white bold Hangul under the pill, x ~125-193, glyph height ~12, centre 159,315; in from ~14.4, gone
~18.55.
Not captured: the white-hot cores and pink glow of the strands (drawn as thin pink body), the pink glow round the
glyph, the white streak remnants (425) and the pink-white smoke after the burst (431-433), the white lightning strand
that crawls round the caption all hold (light, skipped), the darker pink swirl inside the pill (faint at 431-433 behind
the words and near the right end later; not clearly visible at grid scale, so not drawn).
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
    """The Instagram glyph (white rounded square, read on the hold at 500): a round hole for the Flip logo."""
    return HD(cx, cy, r, r)


def PILL(x0, x1, cy, hw):
    """A capsule from x0 to x1 (its round ends included), half-height hw."""
    return S([(x0 + hw, cy), (x1 - hw, cy)], [hw, hw])


FRAMES = [383, 384, 385, 386, 387, 388, 389, 391, 392, 393, 394, 395, 396, 397, 398, 399, 400, 401, 402, 403, 404,
          405, 406, 407, 408, 409, 410, 411, 412, 413, 414, 415, 416, 417, 418, 419, 420, 421, 422, 425, 426, 427, 428,
          429, 430, 431, 563, 564, 565, 566, 567, 568, 569, 570]
TIMES = [round(f / 30.0, 4) for f in FRAMES]

DRAWINGS = [
    # 0  (383) a tiny crackle on the forearm
    [S([(149, 268), (153, 264), (157, 263)], [0.5, 1, 0.5])],
    # 1  (384) a short zigzag x 131-160
    [S([(131, 268), (140, 266), (147, 262), (151, 258), (155, 265), (160, 271)], [0.5, 1, 1.2, 1.2, 1, 0.5])],
    # 2  (385) it runs out left to 122, a spike up at 154
    [S([(122, 263), (135, 265), (147, 262), (154, 254), (157, 263), (163, 270)], [0.5, 1, 1.2, 1.2, 1.1, 0.5])],
    # 3  (386) a jagged run x 128-167 above the glyph (glyph at 160,281)
    [S([(128, 261), (134, 253), (141, 250), (148, 254), (152, 248), (158, 245), (163, 252), (167, 258)],
       [0.5, 1, 1.2, 1.2, 1.2, 1.2, 1, 0.5]),
     S([(146, 255), (150, 262)], [1, 0.5])],
    # 4  (387) it curls up into a loop, top at y ~234
    [S([(134, 262), (136, 248), (142, 237), (152, 234), (160, 238), (164, 247), (158, 255), (164, 262), (168, 266)],
       [0.5, 1, 1.2, 1.2, 1.2, 1.2, 1.1, 1, 0.5])],
    # 5  (388) the loop sinks a little
    [S([(133, 262), (138, 250), (145, 241), (153, 237), (158, 245), (155, 252), (162, 258), (167, 262)],
       [0.5, 1, 1.2, 1.2, 1.2, 1.1, 1, 0.5])],
    # 6  (389) gone: only the glyph (not drawn) (390 the same)
    [],
    # 7  (391) a low arc at the left of the glyph
    [S([(112, 288), (118, 278), (127, 272), (138, 271), (146, 274), (152, 278)], [0.5, 1, 1.2, 1.2, 1, 0.5])],
    # 8  (392) a strand climbs right over the glyph to 178,246, a branch under it
    [S([(122, 268), (132, 262), (144, 253), (152, 250), (160, 244), (166, 243), (172, 245), (178, 246)],
       [0.5, 1, 1.2, 1.2, 1.2, 1.2, 1, 0.5]),
     S([(128, 268), (140, 262), (152, 259), (160, 262)], [0.5, 1, 1, 0.5])],
    # 9  (393) a squared hump over the glyph's right, x 148-196
    [S([(148, 270), (150, 258), (156, 252), (166, 254), (174, 250), (178, 244), (182, 252), (192, 256), (196, 266)],
       [0.5, 1, 1.2, 1.2, 1.2, 1.2, 1.2, 1, 0.5])],
    # 10  (394) a loop round the glyph, x 140-196, top y ~246
    [S([(140, 278), (140, 266), (140, 258), (152, 252), (164, 250), (172, 246), (178, 248), (186, 254), (192, 260),
        (196, 270), (195, 280)], [0.5, 1, 1.2, 1.2, 1.2, 1.2, 1.2, 1.2, 1.2, 1, 0.5])],
    # 11  (395) bits at the right of the glyph and one low at the left
    [S([(159, 264), (165, 262), (171, 260), (175, 256), (181, 264), (187, 268), (191, 276), (195, 280)],
       [0.5, 1, 1.2, 1.2, 1.2, 1.2, 1, 0.5]),
     S([(119, 288), (128, 282), (137, 276)], [0.5, 1, 0.5])],
    # 12  (396) a loop under the glyph, x 140-190, down to y ~293
    [S([(140, 269), (146, 280), (144, 287), (152, 293), (166, 294), (178, 292), (186, 291), (183, 280), (180, 267)],
       [0.5, 1, 1.2, 1.2, 1.2, 1.2, 1.2, 1, 0.5])],
    # 13  (397) a strand down the glyph's right and a bit under it
    [S([(167, 255), (173, 261), (179, 267), (183, 275), (189, 287)], [0.5, 1, 1.2, 1, 0.5]),
     S([(164, 292), (171, 291), (178, 293)], [0.5, 1, 0.5])],
    # 14  (398) a hooked loop from under the glyph's left up over its right
    [S([(140, 296), (144, 282), (156, 272), (166, 262), (170, 254), (178, 249), (186, 254), (194, 262), (197, 272),
        (192, 284)], [0.5, 1, 1.2, 1.2, 1.2, 1.2, 1.2, 1.2, 1, 0.5])],
    # 15  (399) a tall loop up to 163,232, round the glyph's right to 191,284 and back under it
    [S([(147, 296), (150, 286), (155, 270), (158, 252), (160, 238), (164, 232), (170, 245), (178, 258), (186, 268),
        (190, 282), (182, 292), (170, 292)], [0.5, 1, 1.2, 1.2, 1.2, 1.2, 1.2, 1.2, 1.2, 1.2, 1, 0.5])],
    # 16  (400) the same loop, a little wider at the right
    [S([(144, 292), (150, 276), (156, 262), (160, 250), (162, 238), (170, 233), (176, 245), (182, 256), (192, 264),
        (197, 272), (192, 284), (184, 290)], [0.5, 1, 1.2, 1.2, 1.2, 1.2, 1.2, 1.2, 1.2, 1.2, 1, 0.5])],
    # 17  (401) it leans left: top at 137-148,231
    [S([(130, 280), (134, 262), (132, 245), (138, 231), (148, 231), (158, 246), (170, 251), (180, 260), (188, 272),
        (191, 288)], [0.5, 1, 1.2, 1.2, 1.2, 1.2, 1.2, 1.2, 1, 0.5])],
    # 18  (402) a tall leaf loop over the glyph, tip at 152,227
    [S([(150, 276), (142, 268), (138, 258), (140, 244), (146, 234), (152, 227), (158, 236), (168, 250), (178, 260),
        (182, 270), (176, 278)], [0.5, 1, 1.2, 1.2, 1.2, 1.2, 1.2, 1.2, 1.2, 1, 0.5])],
    # 19  (403) the leaf a touch narrower, tip at 149,232
    [S([(135, 282), (131, 266), (139, 252), (149, 232), (158, 244), (167, 260), (171, 276), (163, 284)],
       [0.5, 1, 1.2, 1.2, 1.2, 1.2, 1, 0.5])],
    # 20  (404) a hook down the glyph's right
    [S([(160, 292), (158, 280), (166, 268), (172, 259), (180, 266), (185, 278), (178, 292)],
       [0.5, 1, 1.2, 1.2, 1.2, 1, 0.5])],
    # 21  (405) a small bit at 200,284
    [S([(196, 278), (200, 284), (198, 292)], [0.5, 1, 0.5])],
    # 22  (406) a short zigzag right of the glyph, x 178-200
    [S([(178, 296), (184, 284), (190, 290), (196, 276), (200, 286)], [0.5, 1, 1.1, 1, 0.5])],
    # 23  (407) a low run under and right of the glyph, x 128-202
    [S([(128, 302), (142, 288), (156, 286), (170, 282), (180, 271), (190, 278), (202, 288), (192, 300)],
       [0.5, 1, 1.2, 1.2, 1.2, 1.2, 1, 0.5])],
    # 24  (408) a diagonal up to 194,250 and a low run under it
    [S([(120, 300), (130, 290), (145, 280), (158, 270), (172, 264), (184, 258), (194, 250)],
       [0.5, 1, 1.2, 1.2, 1.2, 1, 0.5]),
     S([(150, 295), (165, 300), (178, 297), (192, 303)], [0.5, 1, 1, 0.5])],
    # 25  (409) the diagonal reaches 214,252
    [S([(128, 305), (145, 295), (160, 286), (181, 274), (203, 257), (214, 252)], [0.5, 1, 1.2, 1.2, 1, 0.5]),
     S([(165, 300), (182, 303), (200, 296)], [0.5, 1, 0.5])],
    # 26  (410) two long arcs right: the upper one to 234,248
    [S([(128, 292), (140, 282), (156, 271), (172, 265), (189, 260), (211, 252), (234, 248)],
       [0.5, 1, 1.2, 1.2, 1.2, 1, 0.5]),
     S([(132, 300), (150, 295), (170, 290), (190, 286), (212, 282)], [0.5, 1, 1, 1, 0.5])],
    # 27  (411) the arcs flatten: x 106-232 at y ~266-277, a low one at the left
    [S([(106, 280), (125, 271), (153, 266), (181, 268), (197, 274), (214, 277), (232, 270)],
       [0.5, 1, 1.2, 1.2, 1.2, 1, 0.5]),
     S([(110, 300), (126, 296), (142, 293), (160, 292)], [0.5, 1, 1, 0.5])],
    # 28  (412) three runs: middle 115-230, low 120-222, a bright one 183-234 (the glyph grows, r ~11)
    [S([(115, 293), (140, 287), (165, 282), (200, 274), (230, 268)], [0.5, 1.1, 1.2, 1.1, 0.5]),
     S([(120, 304), (156, 306), (189, 300), (222, 297)], [0.5, 1, 1, 0.5]),
     S([(183, 263), (205, 258), (234, 253)], [0.5, 1, 0.5])],
    # 29  (413) two runs x 110-232
    [S([(110, 280), (142, 276), (181, 274), (214, 268), (232, 262)], [0.5, 1.1, 1.2, 1.1, 0.5]),
     S([(122, 300), (150, 302), (181, 302), (220, 291)], [0.5, 1, 1, 0.5])],
    # 30  (414) a short run at the glyph's left and a longer one out right to 244,263
    [S([(105, 282), (130, 284), (148, 284)], [0.5, 1, 0.5]),
     S([(175, 280), (190, 276), (216, 270), (244, 263)], [0.5, 1, 1, 0.5])],
    # 31  (415) small crackles each side of the glyph
    [S([(132, 285), (140, 282), (148, 285)], [0.5, 1, 0.5]), S([(178, 272), (186, 268), (195, 272)], [0.5, 1, 0.5])],
    # 32  (416) a crackle low at the left
    [S([(118, 298), (128, 293), (138, 296)], [0.5, 1, 0.5])],
    # 33  (417) a crackle low at the right
    [S([(232, 300), (240, 306), (236, 314)], [0.5, 1, 0.5])],
    # 34  (418) a crackle at the glyph's left
    [S([(126, 290), (132, 286), (136, 292)], [0.5, 1, 0.5])],
    # 35  (419) a crackle at the right
    [S([(236, 308), (242, 312), (246, 318)], [0.5, 1, 0.5])],
    # 36  (420) a crackle at the left
    [S([(126, 296), (132, 290), (136, 296)], [0.5, 1, 0.5])],
    # 37  (421) a crackle at the right
    [S([(237, 302), (241, 306), (240, 312)], [0.5, 1, 0.5])],
    # 38  (422) only the glyph (r ~12) at 161,281, sliding left at 424 (423, 424 held)
    [],
    # 39  (425) the hot-pink capsule set in one frame, x 41-279, y 263-299, the glyph at 103
    [PILL(41, 279, 281, 18), LOGO(103, 281)],
    # 40  (426) the capsule under the white burst at its left end (DRAWINGS_flash)
    [PILL(41, 279, 280, 18), LOGO(69, 280)],
    # 41  (427) the same
    [PILL(41, 279, 280, 18), LOGO(69, 280)],
    # 42  (428) the same
    [PILL(41, 279, 280, 18), LOGO(69, 280)],
    # 43  (429) the same
    [PILL(41, 279, 280, 18), LOGO(69, 280)],
    # 44  (430) the same
    [PILL(41, 279, 280, 18), LOGO(69, 280)],
    # 45  (431) THE HOLD 431-562 (read at 433, 440, 470, 500): capsule x 41-278, y 261-297, the glyph at its left end
    [PILL(41, 278, 279, 18), LOGO(69, 279)],
    # 46  (563) exit: the words erase (558-566); the pill swells a touch, x 34-287, y 261-300
    [PILL(34, 287, 280, 19.5), LOGO(63, 279, 15)],
    # 47  (564) x 38-282
    [PILL(38, 282, 280, 19), LOGO(67, 279, 14)],
    # 48  (565) x 43-278, y 262-298
    [PILL(43, 278, 280, 18), LOGO(70, 279, 14)],
    # 49  (566) it pulls in: x 52-270, y 264-296
    [PILL(52, 270, 280, 16), LOGO(77, 279, 12)],
    # 50  (567) x 63-258, y 267-293
    [PILL(63, 258, 280, 13), LOGO(85, 280, 9)],
    # 51  (568) x 78-242, y 268-292
    [PILL(78, 242, 280, 12), LOGO(97, 280, 7)],
    # 52  (569) x 102-219, y 271-290
    [PILL(102, 219, 280.5, 9.5), LOGO(115, 280, 4)],
    # 53  (570) gone
    [],
] # end DRAWINGS

DRAWINGS_flash = [[] for _ in range(40)] + [
    # 40  (426) a solid white burst over the capsule's left end, down past its bottom
    [P([(42, 268), (55, 262), (80, 262), (100, 262), (120, 264), (132, 270), (130, 282), (124, 292), (118, 305),
        (105, 315), (85, 320), (60, 318), (45, 308), (38, 295), (36, 280)])],
    # 41  (427) bigger, x 25-131
    [P([(30, 262), (60, 256), (90, 258), (110, 262), (125, 265), (130, 275), (128, 290), (122, 305), (110, 318),
        (80, 322), (50, 320), (30, 305), (25, 285)])],
    # 42  (428) it pulls left, x 22-120
    [P([(25, 255), (50, 248), (80, 250), (105, 258), (120, 270), (118, 290), (110, 305), (95, 318), (60, 322),
        (30, 318), (22, 290)])],
    # 43  (429) x 26-103
    [P([(30, 255), (55, 250), (85, 255), (102, 268), (100, 290), (92, 305), (75, 318), (45, 320), (28, 300),
        (26, 275)])],
    # 44  (430) a smaller white puff x 25-90, y 252-302
    [P([(30, 258), (55, 252), (80, 258), (90, 272), (85, 290), (70, 300), (45, 302), (28, 290), (25, 272)])],
] + [[] for _ in range(len(FRAMES) - 45)]  # end DRAWINGS_flash

ORDER = ["DRAWINGS", "DRAWINGS_flash"]
COLOURS = {"DRAWINGS": "#ea4280", "DRAWINGS_flash": "#ffffff"}
STYLE = "flat"
TITLES = [
    {"text": "댄스 동영상 확인", "cx": 164, "cy": 281, "size_px": 17, "colour": "#ffffff", "t_in": 14.2, "t_out": 18.6,
     "front": True},
    {"text": "우리의 계정", "cx": 159, "cy": 315, "size_px": 15, "colour": "#ffffff", "t_in": 14.4, "t_out": 18.55,
     "front": True},
]

# The «Tu logo» slot over the Instagram hole in the capsule during the hold (ref_pack.logo): centre and side in sim px, times in s.
LOGOS = [{"cx": 69.5, "cy": 279.5, "size": 24, "t_in": 14.2, "t_out": 18.7667}]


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

# k per drawing: 0.6 throughout (white lines with a hot-pink glow on the pale skin).
DRAWINGS_core = [_cores(d, 0.6) for d in DRAWINGS]
ORDER = ["DRAWINGS", "DRAWINGS_core", "DRAWINGS_flash"]
COLOURS["DRAWINGS_core"] = "#fff6fb"
GLOW_core = ("#ff4f9a", 18, 0.8)     # the hot-pink glow round the strands (only the strands: the pill has none)
