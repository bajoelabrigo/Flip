"""52589536 E01 (Redes: escudo lavanda con barra, over the sofa footage -- the footage is not drawn), drawing by drawing,
read by eye off the grid and written by hand. Sim px. 24 fps, on ones. --box 140,160,520,360.
STATUS: done -- 37 drawings: the flame entrance 121-127 on ones, the badge sliding left and swaying 128-134 on ones
then 137, 139, 141 (held between), the bar flipping out 141-145 on ones, the hold 147-201 (one body, read at 147, 160,
200; the slight sway ignored; drawings at 162/174/186/198 only for the drifting specks), the swell 202-208 (205 held), the shrink 209-212 on ones, empty from 213.
Read at 1.1-2.8x grid crops; checked with the red outline on the reference at least twice; accepted at about +-5 px
(the badge corners while it tumbles 129-141 at about +-6).
What happens: two lavender flame tongues with white inner edges rise at x ~290-357 from the frame bottom (121), grow
into tall curling licks (122-123), widen into a ragged ring of licks (124) and pop into the top half of the badge with
flames hanging under it (125); the pentagon closes (126) with drips under its lower edges (127): a lavender rounded
PENTAGON pointing down with a thick white rim (counted as body), corners TL 270,187 / TR 350,185 / R 366,254 /
B 312,291 / L 253,258 (128). It slides fast to the left tilting (129-132), overshoots to x ~150-260 (133-141), a
tilted slab flips out from behind its right side (141-142), straightens into the bar (143-145) and the badge eases
back right. Hold: badge TL 193,188 / TR 266,188 / R 289,252 / B 232,296 / L 175,253, top bar x 262-470, y 193-239
(behind the badge), lower bar x 266-393, y 252-289. Exit: everything swells (202-207: bar to x ~490, y 180-251),
shrinks (208-209) to a small tilted pill (210), a sliver (211), a speck (212), gone at 213 (8.875 s).
The LIST is about right on the timing, but: the bar is higher (y 193-239 sim = 579-717 in 1080p, not 640-755), the
badge settles at x ~175-289 sim (525-867, about right) after overshooting further left (x ~150 at 133-141); the exit
pill is at ~(320,243) sim, gone at frame 213 (8.875 s, not 8.79).
List: DRAWINGS (#8c94f0, the lavender badge and both bars; the white rim counted as body).
Logo: the white «your logo» flame-drop mark is a HOLE (drop + small curl) inside the badge, placed from the corners.
Text (TITLES, front): «FRIENDS VISIT» white brush caps (dark slate drop shadow not modelled), x ~294-451, caps
y ~214-235 (cap height ~21 sim px), letters pop in one by one 6.0-6.2; «our vlog» dark slate-grey rounded lowercase,
x ~296-371, y ~264-282; both shrink out with the bar (t_out 8.75).
Not captured: the soft white glow round the badge rim and the bar, the slight see-through of the lower bar (drawn
opaque), the white specks drifting during the hold, the white inner edges of the flame licks (counted as body), the
finer dark gaps between the licks (only the main ones are holes), the hold's slight sway and bob.
Second pass (2026-12-01): the entrance bodies 122-126 re-read as outlines round the whole flame (left licks, the
S-curl, the dark footage gaps as holes, the badge's top half at 125-126 narrower: x 252-368).
TITLE AUDIT (2026-12-03): the source promo's own English sample text («FRIENDS VISIT / our vlog») is not copied: the
titles say «VISITA DE AMIGOS / nuestro vlog» (Spanish sample text the user edits) at the same place; sizes and letter
positions refitted to the old line widths (measured with PIL on the same font). Everything above about the text
describes the reference."""
import math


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


def RPOLY(c, r, hole=False):
    """A rounded polygon: its corners as read (in order round the edge), each rounded with radius r (three points per
    corner) and the straight edges filled with points r apart."""
    pts = []
    n = len(c)
    for i in range(n):
        (px, py), (cx, cy), (nx, ny) = c[i - 1], c[i], c[(i + 1) % n]
        k1 = min(r, math.hypot(px - cx, py - cy) / 2.5) / math.hypot(px - cx, py - cy)
        k2 = min(r, math.hypot(nx - cx, ny - cy) / 2.5) / math.hypot(nx - cx, ny - cy)
        ax, ay = cx + (px - cx) * k1, cy + (py - cy) * k1
        bx, by = cx + (nx - cx) * k2, cy + (ny - cy) * k2
        mx, my = cx + (ax + bx - 2 * cx) * 0.293, cy + (ay + by - 2 * cy) * 0.293
        pts += [(ax, ay), (mx, my), (bx, by)]
        ex, ey = nx - (nx - cx) * k2, ny - (ny - cy) * k2
        k = int(math.hypot(ex - bx, ey - by) / max(1.0, r))
        pts += [(bx + (ex - bx) * j / (k + 1), by + (ey - by) * j / (k + 1)) for j in range(1, k + 1)]
    return ("hp" if hole else "p", [(round(x, 1), round(y, 1)) for x, y in pts])


def RR(x0, y0, x1, y1, r):
    return RPOLY([(x0, y0), (x1, y0), (x1, y1), (x0, y1)], r)


def RQ(c, r):
    return RPOLY(c, r)


# the «your logo» mark (a hole for the Flip logo), read on the hold (160) as offsets from the badge's corner centroid
_DROP = [(20, -29), (12, -22), (0, -12), (-10, 0), (-14, 12), (-10, 22), (0, 28), (12, 29), (24, 24), (31, 12),
         (31, -2), (27, -16)]
_CURL = [(-8, -14), (-15, -8), (-16, 0), (-12, 6)]


def BADGE(c, r=5):
    """The pentagon badge (white rim counted as body) from its five corners TL, TR, R, B, L, with the logo hole set
    at the corners' centroid, turned with the top edge and scaled with the L-R width (114 on the hold)."""
    gx = sum(p[0] for p in c) / 5.0
    gy = sum(p[1] for p in c) / 5.0
    a = math.atan2(c[1][1] - c[0][1], c[1][0] - c[0][0])
    s = math.hypot(c[2][0] - c[4][0], c[2][1] - c[4][1]) / 114.0
    ca, sa = math.cos(a) * s, math.sin(a) * s

    def tr(pts):
        return [(round(gx + x * ca - y * sa, 1), round(gy + x * sa + y * ca, 1)) for x, y in pts]
    return [RPOLY(c, r * max(s, 0.4)), HP(tr(_DROP)), HS(tr(_CURL), [2 * s, 2.5 * s, 2.5 * s, 2 * s])]


HOLD_BADGE = [(193, 188), (266, 188), (289, 252), (232, 296), (175, 253)]

FRAMES = [121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 137, 139, 141, 142, 143, 144, 145, 147,
          162, 174, 186, 198, 202, 203, 204, 206, 207, 208, 209, 210, 211, 212, 213]
TIMES = [round(f / 24.0, 4) for f in FRAMES]

DRAWINGS = [
    # 0  (121) two lavender flame tongues rise from the bottom
    [P([(291, 344), (289, 330), (291, 318), (296, 309), (302, 306), (306, 300), (310, 306), (314, 312), (318, 318),
        (318, 330), (314, 340), (306, 346), (298, 348)]),
     S([(309, 272), (312, 280), (316, 288), (318, 296), (318, 304)], [0.8, 1.5, 2.2, 2.6, 3]),
     P([(320, 352), (322, 330), (326, 315), (330, 300), (333, 296), (338, 302), (345, 300), (350, 310), (355, 322),
        (356, 335), (350, 346), (340, 354), (328, 356)]),
     S([(330, 276), (331, 285), (332, 294)], [0.8, 1.6, 2.4]),
     HD(306, 333, 2.5, 5), HD(336, 333, 2.5, 6)],
    # 1  (122) they grow: two big licks curl up from a wide base, a third lick on the right, a small one at left
    [P([(299, 344), (292, 336), (290, 324), (290, 312), (292, 302), (296, 297), (302, 296), (306, 299), (310, 296),
        (307, 285), (303, 274), (303, 263), (307, 253), (312, 246), (317, 244), (316, 251), (312, 260), (312, 270),
        (316, 278), (321, 284), (325, 286), (326, 278), (328, 268), (328, 258), (331, 249), (337, 241), (342, 245),
        (346, 256), (344, 268), (341, 279), (342, 289), (344, 281), (347, 272), (353, 280), (356, 292), (358, 306),
        (358, 324), (354, 336), (348, 344), (340, 349), (329, 350), (318, 347), (308, 346)]),
     HP([(313, 297), (318, 293), (324, 296), (325, 303), (322, 309), (316, 309), (312, 303)]),
     S([(276, 309), (273, 318), (270, 326), (269, 334), (272, 338)], [0.8, 2, 2.6, 2.6, 1.5])],
    # 2  (123) a tall flame: the left lick curls into an S, the right lick rises to y ~191, a separate lick at left
    [P([(287, 340), (285, 328), (285, 315), (286, 302), (290, 292), (294, 282), (297, 268), (296, 258), (299, 250),
        (306, 246), (315, 243), (321, 238), (322, 230), (318, 222), (312, 215), (307, 209), (311, 208), (319, 214),
        (327, 224), (330, 236), (331, 242), (334, 228), (338, 215), (341, 203), (345, 191), (352, 193), (357, 200),
        (355, 212), (348, 224), (344, 236), (346, 248), (351, 260), (357, 272), (360, 286), (357, 300), (356, 312),
        (356, 322), (350, 335), (342, 342), (335, 349), (325, 351), (312, 350), (298, 348), (290, 344)]),
     HP([(289, 296), (294, 294), (296, 310), (295, 328), (291, 329), (288, 314)]),
     HP([(305, 253), (312, 250), (316, 256), (313, 265), (306, 266), (303, 259)]),
     HD(328, 318, 3.5, 9),
     P([(269, 277), (271, 282), (277, 290), (282, 300), (284, 315), (281, 330), (275, 340), (269, 342), (265, 330),
        (264, 310), (265, 290), (266, 280)])],
    # 3  (124) the licks join into a ragged box: white top rim at y ~187, a tall lick at right, licks hanging at the
    #    bottom, a separate lick at left; dark footage through the middle
    [P([(294, 188), (320, 187), (345, 186), (354, 187), (360, 194), (362, 208), (363, 225), (362, 240), (361, 258),
        (359, 275), (357, 288), (352, 298), (350, 310), (349, 325), (348, 338), (344, 341), (339, 338), (336, 320),
        (333, 330), (327, 336), (320, 332), (317, 318), (315, 333), (308, 334), (303, 330), (300, 318), (298, 330),
        (293, 332), (287, 331), (284, 325), (284, 305), (284, 290), (286, 282), (292, 278), (296, 270), (293, 258),
        (293, 245), (296, 232), (303, 222), (298, 212), (296, 200)]),
     HP([(338, 228), (344, 226), (348, 236), (347, 250), (341, 254), (337, 244)]),
     HP([(320, 254), (330, 250), (337, 256), (336, 268), (328, 272), (321, 266)]),
     HP([(306, 222), (315, 218), (323, 222), (322, 232), (313, 236), (306, 231)]),
     P([(270, 239), (272, 245), (271, 255), (276, 265), (279, 275), (279, 290), (279, 305), (276, 320), (270, 331),
        (264, 330), (262, 320), (262, 305), (264, 290), (266, 270), (266, 255), (268, 245)])],
    # 4  (125) it pops into the top half of the badge (top rim y ~187, x 278-358) with flames hanging under it
    [P([(278, 188), (300, 187), (330, 187), (358, 187), (362, 200), (365, 220), (368, 240), (368, 252), (364, 262),
        (357, 270), (352, 278), (350, 290), (349, 305), (347, 318), (343, 330), (339, 318), (336, 300), (332, 312),
        (326, 324), (319, 332), (315, 310), (312, 290), (308, 300), (305, 314), (300, 316), (295, 302), (289, 290),
        (284, 300), (279, 318), (272, 330), (265, 334), (258, 328), (252, 318), (252, 300), (253, 280), (256, 262),
        (262, 247), (272, 220)]),
     HP([(280, 197), (289, 195), (292, 203), (288, 211), (281, 210)]),
     HP([(272, 218), (282, 215), (290, 220), (288, 230), (278, 232), (272, 228)]),
     HP([(277, 262), (285, 258), (289, 268), (286, 278), (279, 276)]),
     HP([(333, 250), (342, 248), (345, 258), (341, 266), (334, 262)])],
    # 5  (126) the pentagon closes, flames still under its lower edges; the logo shows
    [P([(278, 185), (318, 185), (357, 185), (362, 200), (365, 220), (368, 240), (368, 252), (362, 262), (356, 272),
        (350, 285), (345, 300), (341, 312), (337, 324), (334, 312), (332, 295), (330, 285), (326, 280), (322, 286),
        (318, 305), (315, 290), (312, 296), (310, 308), (306, 298), (304, 288), (299, 283), (292, 287), (286, 290),
        (280, 293), (274, 300), (268, 312), (262, 325), (258, 318), (256, 300), (257, 282), (258, 264), (262, 248),
        (272, 220)]),
     HP([(276, 222), (284, 218), (290, 224), (288, 234), (280, 236), (276, 230)]),
     HD(316, 236, 23, 30)],
    # 6  (127) the badge with drips under it
    BADGE([(273, 187), (347, 185), (367, 253), (310, 290), (253, 253)]) +
    [S([(285, 268), (287, 278), (288, 285)], [2.5, 2, 1]), S([(338, 268), (337, 278), (336, 284)], [2.5, 2, 1])],
    # 7  (128) the badge
    BADGE([(270, 187), (350, 185), (366, 254), (312, 291), (253, 258)]),
    # 8  (129) it starts to slide left
    BADGE([(250, 189), (328, 189), (348, 250), (290, 297), (236, 262)]),
    # 9  (130) tilting
    BADGE([(205, 197), (278, 185), (305, 243), (258, 297), (195, 273)]),
    # 10  (131)
    BADGE([(173, 188), (260, 183), (277, 241), (240, 291), (170, 271)]),
    # 11  (132)
    BADGE([(161, 198), (248, 183), (265, 241), (218, 295), (158, 268)]),
    # 12  (133) overshoots left
    BADGE([(153, 185), (225, 179), (260, 239), (223, 297), (153, 273)]),
    # 13  (134)
    BADGE([(151, 186), (228, 179), (256, 239), (211, 293), (151, 273)]),
    # 14  (137) eases there, swaying
    BADGE([(170, 190), (230, 184), (256, 242), (214, 296), (150, 266)]),
    # 15  (139)
    BADGE([(160, 192), (236, 184), (258, 246), (210, 297), (150, 269)]),
    # 16  (141) a bit of the bar peeks out on its right
    [RQ([(245, 245), (266, 243), (266, 270), (245, 283)], 3)] +
    BADGE([(158, 191), (238, 183), (259, 244), (208, 297), (150, 270)]),
    # 17  (142) a tilted slab flips out behind it
    [RQ([(240, 186), (353, 183), (352, 245), (270, 272)], 4)] +
    BADGE([(173, 195), (243, 186), (273, 248), (230, 291), (165, 265)]),
    # 18  (143) the bar straightens, the lower bar shows
    [RQ([(255, 190), (417, 185), (418, 242), (255, 258)], 4), RQ([(270, 255), (362, 252), (362, 287), (270, 287)], 4)] +
    BADGE([(188, 187), (260, 185), (281, 253), (227, 294), (170, 258)]),
    # 19  (144)
    [RR(260, 191, 450, 245, 5), RR(270, 250, 377, 289, 5)] +
    BADGE([(192, 187), (263, 187), (285, 245), (230, 297), (173, 257)]),
    # 20  (145)
    [RR(262, 193, 459, 249, 5), RR(270, 255, 387, 288, 5)] +
    BADGE([(193, 188), (267, 188), (288, 252), (232, 296), (175, 254)]),
    # 21  (147) the hold (to 203): badge, bar and the smaller lower bar (slight sway ignored)
    [RR(262, 193, 470, 239, 5), RR(266, 252, 393, 289, 5)] + BADGE(HOLD_BADGE),
    # 22-25  (162, 174, 186, 198) the same hold: new drawings only for the white specks drifting round it (DRAWINGS_rim)
    [RR(262, 193, 470, 239, 5), RR(266, 252, 393, 289, 5)] + BADGE(HOLD_BADGE),
    [RR(262, 193, 470, 239, 5), RR(266, 252, 393, 289, 5)] + BADGE(HOLD_BADGE),
    [RR(262, 193, 470, 239, 5), RR(266, 252, 393, 289, 5)] + BADGE(HOLD_BADGE),
    [RR(262, 193, 470, 239, 5), RR(266, 252, 393, 289, 5)] + BADGE(HOLD_BADGE),
    # 26  (202) the swell begins
    [RR(262, 192, 463, 243, 5), RR(266, 252, 394, 293, 5)] +
    BADGE([(194, 185), (263, 185), (286, 251), (228, 301), (167, 251)]),
    # 27  (203)
    [RR(260, 188, 490, 243, 6), RR(267, 247, 394, 293, 5)] +
    BADGE([(186, 185), (267, 185), (282, 251), (217, 301), (159, 255)]),
    # 28  (204) the swell
    [RR(255, 180, 490, 250, 6), RR(275, 258, 400, 298, 5)] +
    BADGE([(177, 180), (260, 178), (283, 250), (213, 300), (157, 253)]),
    # 29  (206)
    [RR(255, 180, 490, 251, 6), RR(275, 261, 400, 301, 5)] +
    BADGE([(170, 180), (260, 178), (285, 251), (220, 301), (153, 255)]),
    # 30  (207)
    [RR(255, 185, 490, 251, 6), RR(275, 259, 397, 293, 5)] +
    BADGE([(180, 179), (260, 179), (285, 253), (223, 299), (163, 253)]),
    # 31  (208) it starts to shrink
    [RR(265, 190, 459, 252, 6), RR(275, 259, 398, 295, 5)] +
    BADGE([(190, 182), (267, 181), (290, 252), (228, 298), (169, 250)]),
    # 32  (209)
    [RR(280, 200, 444, 245, 5), RR(285, 255, 378, 282, 4)] +
    BADGE([(217, 197), (282, 197), (298, 239), (248, 278), (205, 235)]),
    # 33  (210) a small tilted pill
    [RQ([(306, 230), (359, 237), (358, 251), (306, 256)], 4)] +
    BADGE([(286, 225), (305, 228), (313, 241), (298, 256), (282, 245)], 3),
    # 34  (211) a sliver
    [S([(307, 240), (320, 243), (333, 247)], [3.5, 3, 2.5])],
    # 35  (212) a speck
    [D(317, 247, 2, 1)],
    # 36  (213)
    [],
] # end DRAWINGS

ORDER = ["DRAWINGS", "DRAWINGS_rim"]   # back to front
COLOURS = {"DRAWINGS": "#8c94f0", "DRAWINGS_rim": "#ffffff"}
STYLE = "flat"
GLOW_rim = ("#ffffff", 9, 0.55)


def _rim(d):
    """The white hand-drawn edge round the badge (the reference's glowing rim): a stroke along the badge's outline
    (the rounded polygon right before its logo hole)."""
    out = []
    for k, it in enumerate(d):
        if it[0] == "p" and k + 1 < len(d) and d[k + 1][0] == "hp":
            pts = list(it[1]) + [it[1][0]]
            out.append(("s", pts, [1.7] * len(pts)))
    return out


DRAWINGS_rim = [_rim(d) for d in DRAWINGS]
# The white specks floating round the badge on the hold, read drawing by drawing (they drift and blink).
_SPECKS = {147: ((234, 202), (208, 224), (215, 267), (296, 246), (362, 249), (395, 286), (358, 292)),
           162: ((217, 229), (215, 265), (404, 294), (252, 294), (259, 294), (336, 266)),
           174: ((236, 205), (413, 199), (212, 299), (412, 276)),
           186: ((238, 208), (231, 285), (290, 238)),
           198: ((235, 203), (360, 247), (360, 285), (288, 273), (407, 285))}
for _f, _ps in _SPECKS.items():
    DRAWINGS_rim[FRAMES.index(_f)] += [("d", x, y, 2.2, 2.2, 0.0) for x, y in _ps]

# The white inner edges of the flame licks in the entrance (121-126), read off each drawing: the lit left side of
# every lick and its tip, and the white top rim forming at 124-126.
_FLAME_EDGES = [
    # 0  (121) the two tongues: the left one's left side and its curled tip, the right one's base and tip
    [S([(309, 274), (311, 284), (312, 296), (308, 304)], [0.6, 1.4, 1.8, 1.2]),
     S([(306, 306), (298, 314), (293, 326), (294, 338), (300, 345)], [1.2, 2.2, 2.6, 2.2, 1.2]),
     S([(330, 277), (331, 288), (331, 298)], [0.6, 1.4, 1.2]),
     S([(323, 338), (328, 348), (338, 352), (348, 346)], [1.2, 2.2, 2.2, 1.2]),
     S([(350, 312), (355, 324), (355, 336)], [1, 2, 1.5]),
     S([(305, 322), (310, 330), (309, 338)], [0.8, 1.6, 1])],
    # 1  (122) the licks grow: white along their left sides
    [S([(300, 258), (304, 268), (303, 280), (305, 292)], [0.6, 1.6, 2, 1.4]),
     S([(337, 242), (340, 254), (337, 266), (334, 278)], [0.6, 1.8, 2.2, 1.6]),
     S([(318, 266), (320, 278), (318, 288)], [0.6, 1.6, 1.2]),
     S([(292, 300), (288, 316), (288, 334), (292, 350)], [1.2, 2.6, 2.6, 1.4]),
     S([(312, 300), (310, 318), (312, 338), (316, 352)], [1, 2.2, 2.2, 1.2]),
     S([(338, 296), (334, 316), (336, 336), (340, 350)], [1, 2.2, 2.2, 1.2])],
    # 2  (123) the tall flame: the big S of the left lick, the right lick's inner side, the white bands below
    [S([(312, 208), (316, 218), (310, 230), (304, 242), (308, 254), (318, 262)], [0.6, 2, 2.6, 2.6, 2.2, 1.2]),
     S([(354, 202), (348, 214), (347, 228), (352, 242), (349, 256), (342, 268)], [0.6, 2, 2.6, 2.6, 2.2, 1.2]),
     S([(266, 292), (264, 304), (268, 316)], [1, 2, 1.2]),
     S([(290, 290), (286, 306), (288, 324), (294, 340)], [1, 2.4, 2.4, 1.2]),
     S([(306, 286), (304, 304), (306, 322), (310, 340)], [1, 2.4, 2.4, 1.2]),
     S([(326, 288), (324, 306), (326, 324), (330, 342)], [1, 2.4, 2.4, 1.2]),
     S([(350, 286), (352, 304), (350, 324), (346, 342)], [1, 2, 2, 1])],
    # 3  (124) the ring of licks with the top rim forming
    [S([(290, 190), (310, 188), (330, 188), (348, 190), (362, 193)], [1.2, 2.2, 2.4, 2.2, 1.2]),
     S([(300, 200), (310, 207), (303, 220), (296, 234), (297, 250), (306, 264)], [1, 2.4, 2.8, 2.8, 2.4, 1.2]),
     S([(336, 200), (344, 214), (338, 230), (344, 248)], [1, 2.4, 2.4, 1.2]),
     S([(366, 202), (369, 228), (366, 256)], [1, 2.2, 1.2]),
     S([(270, 240), (266, 262), (268, 290), (274, 318), (282, 334)], [1, 2.4, 2.6, 2.4, 1.2]),
     S([(290, 290), (290, 306), (292, 322)], [1, 2.2, 1]),
     S([(306, 286), (305, 302), (306, 318)], [1, 2.2, 1]),
     S([(330, 290), (334, 306), (338, 320)], [1, 2.2, 1]),
     S([(356, 298), (352, 314), (350, 330)], [1, 2, 1])],
    # 4  (125) the badge's top half: white frame round it and the hanging licks' edges
    [S([(276, 192), (300, 191), (330, 191), (352, 192)], [1.2, 2.6, 2.6, 1.2]),
     S([(276, 192), (270, 220), (264, 250), (262, 272), (268, 296), (276, 312)], [1.2, 2.6, 2.8, 2.8, 2.4, 1.2]),
     S([(352, 192), (358, 222), (362, 250), (354, 272), (346, 294), (340, 312)], [1.2, 2.6, 2.6, 2.4, 2.2, 1]),
     S([(290, 284), (292, 300), (294, 314)], [1, 2, 1]),
     S([(312, 286), (314, 302), (312, 318)], [1, 2, 1]),
     S([(326, 286), (330, 300), (334, 316)], [1, 2, 1])],
    # 5  (126) the pentagon closes: its white frame and the white drips under it
    [S([(278, 192), (310, 190), (346, 190), (352, 194), (360, 225), (364, 252), (350, 270), (330, 285)],
       [1.2, 2.6, 2.6, 2.6, 2.8, 2.8, 2.4, 1.2]),
     S([(278, 192), (270, 222), (262, 250), (264, 268), (272, 285), (276, 306)], [1.2, 2.8, 2.8, 2.4, 2.2, 1]),
     S([(298, 280), (300, 294), (302, 304)], [1, 2, 1]),
     S([(326, 284), (330, 296), (330, 306)], [1, 2, 1])],
]
for _i, _e in enumerate(_FLAME_EDGES):
    DRAWINGS_rim[_i] += _e
assert len(DRAWINGS_rim) == len(DRAWINGS) == len(TIMES)

TITLES = [
    # The reference's soft lavender shadow down-right, then the white marker-style letters (Chewy, the closest face).
    {"text": "VISITA DE AMIGOS", "cx": 373.5, "cy": 225.5, "size_px": 20, "colour": "#c9ccfa", "t_in": 6.0, "t_out": 8.75,
     "front": True, "font": "Chewy", "weight": 400},
    {"text": "VISITA DE AMIGOS", "cx": 372, "cy": 224, "size_px": 20, "colour": "#ffffff", "t_in": 6.0, "t_out": 8.75,
     "front": True, "font": "Chewy", "weight": 400},
    {"text": "nuestro vlog", "cx": 334, "cy": 273, "size_px": 12.4, "colour": "#4a4e6a", "font": "Fredoka", "weight": 700, "t_in": 6.0, "t_out": 8.75,
     "front": True},
]

# The «Tu logo» slot over the «your logo» drop + curl hole in the badge during the hold (ref_pack.logo): centre and side in sim px, times in s.
LOGOS = [{"cx": 240.5, "cy": 236, "size": 44, "t_in": 6.0417, "t_out": 8.4167}]
