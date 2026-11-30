"""52589536 E08 (Redes: circulo naranja TikTok con mecha, black, BOTTOM RIGHT quadrant), drawing by drawing, read by
eye off the grid and written by hand. Sim px. --box 340,180,600,320. 24 fps, a new drawing every frame; video
13.04-16.83 s.
STATUS: done -- 33 entries: the spark and the flying circle 313-323 on ones (323 held to 329, checked at 325 and 327),
the bar sliding out with splashes 330-336 on ones, 338 (held to 340), 341 (held to 344), the hold 345-388 (one
drawing, read at 345 and checked at 360 and 386), the exit 389-404 (389 held to 391, 392 to 394, 395 to 396; 397-404
on ones), empty from 405.
Read at 1.8-2.5x grid crops; checked with the red outline on the reference; accepted at about +-5 px.
What happens: an orange spark at the quadrant's right (563,270) (313) flies left, growing into a ball (314-316) and an
orange circle holding the TikTok glyph (317-322) that stops at centre (393,268), r ~35 (323-329). The cream bar
slides out to the right from behind it (330-336, to x ~565) while orange splashes run over the bar's top and foot
and drops spit up from the circle's top (332-338); the drops gather into a blob «fuse» on the circle's top with a
couple of drops above it (338-345). Hold: circle centre (409,269) r ~36, fuse blob x ~402-421, y ~211-236, bar x ~420
(behind the circle) to 580, y ~242-292. Exit: it swells (389-397, biggest circle r ~40.5 at 395, bar to x ~590), the
fuse stretches up (398), it shrinks toward the right (399-400), a dot and a thin bar (401), a dash (402), specks
(403-404); gone at 405 (16.875 s).
The LIST is wrong on several points: there is no flickering spark in place -- one spark flies in from the right and
grows into the circle (313-322, 13.04-13.42); the circle settles at 1080p ~(1178,805) r ~105 (sim (393,268)) at 323
and drifts right to ~(1228,807) by 341; the fuse blob forms only at 338-345 (14.08-14.38), not at 13.29; the bar
slides out 330-336 (13.75-14.0) to x ~1260-1740, y ~727-877; the exit is 389-404 (16.21-16.83), gone at 405.
Lists (back to front): DRAWINGS_bar (#ecdcc8, the cream bar), DRAWINGS (#f9b46e, the spark, the orange circle, the
fuse blob, the drops and the splashes; the TikTok glyph a hole of its rough note outline (TK) for the Flip logo),
DRAWINGS_white unused.
Text (TITLES, front): «GORDON DUNN» pink (#e8508a) brush caps with a soft darker shadow, x ~451-569, cap y ~249-268,
centre (510,258), from 333 (13.875 s); «new video» grey-brown rounded lowercase, x ~451-532, y ~271-289, centre
(491,280), from 333; both pop in letter by letter to ~336 (not captured: one t_in each) and shrink out with the bar
to 400 (gone 16.708 s).
Not captured: the white rim and soft orange glow round the circle and the bar's soft white edge (light); the paler
cream inside the circle with orange streaks at 334-338 (one flat orange); the fuse blob's flicker and the drops that
come and go above it all through the hold (one drawing, the 345 fuse); the small specks drifting off; the slight
bob of the hold."""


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


def TK(x0, y0, x1, y1):
    """A hole of the TikTok glyph's rough outline (a note: stem with a flag at the top right, ball at the bottom left)
    in the box it fills, read by eye."""
    rel = [(0.45, 0), (0.65, 0), (0.7, 0.1), (0.85, 0.2), (1, 0.25), (1, 0.42), (0.85, 0.4), (0.68, 0.33), (0.68, 0.75),
           (0.6, 0.92), (0.45, 1), (0.25, 1), (0.08, 0.9), (0, 0.75), (0.08, 0.58), (0.25, 0.5), (0.45, 0.52)]
    return ("hp", [(round(x0 + u * (x1 - x0), 1), round(y0 + v * (y1 - y0), 1)) for u, v in rel])


FRAMES = [313, 314, 315, 316, 317, 318, 319, 320, 321, 322, 323, 330, 331, 332, 333, 334, 335, 336, 338, 341, 345, 389, 392, 395, 397, 398, 399, 400, 401, 402, 403, 404, 405]
TIMES = [round(f / 24.0, 4) for f in FRAMES]

DRAWINGS_bar = [
    # 0  (313)
    [],
    # 1  (314)
    [],
    # 2  (315)
    [],
    # 3  (316)
    [],
    # 4  (317)
    [],
    # 5  (318)
    [],
    # 6  (319)
    [],
    # 7  (320)
    [],
    # 8  (321)
    [],
    # 9  (322)
    [],
    # 10  (323)
    [],
    # 11  (330) the cream bar slides out from behind the circle
    [RR(410, 243.5, 429, 292.5, 2)],
    # 12  (331)
    [RR(415, 243.5, 438.5, 292.5, 2)],
    # 13  (332)
    [RR(418, 243, 457.5, 293, 2)],
    # 14  (333)
    [RR(420, 243, 497.5, 293, 2)],
    # 15  (334) the bar grows on; orange splashes run over its top and foot, drops spit from the circle's top
    [RR(420, 242.5, 536.5, 293.5, 2)],
    # 16  (335)
    [RR(420, 243.5, 555, 292.5, 2)],
    # 17  (336)
    [RR(420, 243, 565, 292, 2)],
    # 18  (338) (held to 340)
    [RR(420, 243, 575, 293, 2)],
    # 19  (341) (held to 344)
    [RR(420, 242.8, 580, 292.8, 2)],
    # 20  (345) the hold, to 388 (read at 345, checked at 360 and 386; the flickering fuse and drops ignored)
    [RR(420, 242.2, 580, 292.2, 2)],
    # 21  (389) exit (held to 391)
    [RR(420, 242.8, 581.7, 293.9, 2)],
    # 22  (392) the swell (held to 394)
    [RR(420, 241, 587, 295, 2)],
    # 23  (395) biggest (held to 396)
    [RR(420, 241.7, 590, 296, 2)],
    # 24  (397)
    [RR(420, 241, 587, 295, 2)],
    # 25  (398) the fuse stretches up as it starts to shrink
    [RR(420, 242.8, 581.7, 291.7, 2)],
    # 26  (399) it shrinks toward the right
    [RR(430, 246, 569, 289.4, 2)],
    # 27  (400)
    [RR(445, 255, 534.4, 281.7, 2)],
    # 28  (401) a small dot and a thin bar
    [RR(466, 265.5, 500, 273, 1.5)],
    # 29  (402)
    [],
    # 30  (403)
    [],
    # 31  (404)
    [],
    # 32  (405)
    [],
] # end DRAWINGS_bar

DRAWINGS = [
    # 0  (313) an orange spark at the quadrant's right
    [D(563, 269.5, 1.5, 1.5)],
    # 1  (314)
    [D(556, 270, 2, 2)],
    # 2  (315) it flies left and grows into a small ball
    [D(550.5, 269.5, 4, 4)],
    # 3  (316)
    [D(536.4, 269.5, 7, 7), TK(533, 264, 539, 275)],
    # 4  (317) an orange circle with the TikTok glyph (hole)
    [D(506.4, 269.5, 12.7, 12.7), TK(502, 261.4, 511, 276.4)],
    # 5  (318)
    [D(453, 268.6, 23.6, 23.6), TK(444, 261, 461, 285)],
    # 6  (319)
    [D(423.6, 268.6, 29.5, 29.5), TK(412, 253.6, 433, 285.5)],
    # 7  (320)
    [D(409, 267, 32, 32), TK(398.6, 251, 419, 285)],
    # 8  (321)
    [D(401.6, 268.4, 34, 34), TK(390, 251.6, 411, 285.8)],
    # 9  (322)
    [D(395.8, 268.4, 34.7, 34.7), TK(383.7, 251.6, 406.3, 285.8)],
    # 10  (323) the circle stops (held to 329, checked at 325 and 327)
    [D(392.6, 268.4, 35, 35), TK(381, 252.6, 403, 286.8)],
    # 11  (330)
    [D(392.5, 267.5, 36.5, 36.5), TK(380, 251, 402.5, 287.5)],
    # 12  (331)
    [D(394, 268.5, 36.5, 36.5), TK(382.5, 251, 404, 287.5)],
    # 13  (332) drops fly off the bar
    [D(396, 268.5, 36.5, 36.5), TK(384, 251, 405, 287), D(443, 239, 6, 4), D(475, 301, 6, 4)],
    # 14  (333)
    [D(400, 268, 36.5, 36.5), TK(387.5, 250.5, 410, 288), D(447.5, 240, 6, 5), D(479, 301, 8, 4.5)],
    # 15  (334)
    [D(405, 267.5, 36.5, 36.5), TK(393, 250.5, 415, 286.5),
     P([(444, 246), (450, 236), (462, 235), (472, 236), (480, 240), (478, 246), (465, 247)]),
     P([(475, 298), (480, 291), (495, 290), (510, 288), (512, 293), (500, 298), (490, 302), (478, 302)]),
     D(402.5, 220, 2, 2), D(414, 229, 4, 3), S([(402, 213), (402, 223)], [1.5, 2])],
    # 16  (335)
    [D(406, 267.5, 36, 36), TK(394, 250.5, 416, 286.5),
     P([(447, 246), (452, 238), (465, 234), (485, 235), (500, 238), (505, 243), (495, 247), (470, 248)]),
     P([(479, 298), (485, 292), (500, 290), (515, 287), (525, 283), (530, 288), (522, 296), (505, 300), (490, 302)]),
     D(404, 213.5, 3, 3), D(416, 225, 4, 4), D(405, 205, 2, 2)],
    # 17  (336) the splashes break into blobs
    [D(407.5, 268, 36, 36), TK(395.5, 251, 417.5, 287),
     D(474, 236, 11, 4.5), D(504, 240, 13, 7), D(531, 297, 11, 7), D(491, 307, 6, 5), D(417, 221, 4, 4), D(405, 214.5, 2.5, 2.5),
     D(404, 203, 1.5, 1.5)],
    # 18  (338) a blob gathers on the circle's top: the fuse
    [D(409, 266.5, 36, 36), TK(397, 249.5, 419, 285.5),
     D(480, 237, 7, 5), D(517, 242, 9, 7), D(540, 295, 10, 8), D(495, 303, 5, 5), D(421, 218, 4, 5), D(407, 203, 3, 3),
     D(405, 222, 4, 3)],
    # 19  (341)
    [D(409.4, 268.9, 36, 36), TK(393, 249.4, 418, 288),
     P([(400, 234), (403, 226), (408, 220), (414, 219), (418, 224), (416, 232)]),
     D(408, 202, 2.5, 2.5), D(420, 213, 2.5, 3), D(423, 219, 2, 2), D(490, 237, 4, 4), D(529, 240, 6, 4.5), D(543, 297, 4, 3),
     D(503, 302, 4, 3)],
    # 20  (345) the circle with its fuse blob on top
    [D(409.4, 268.9, 36, 36), TK(393, 249.4, 418, 288),
     P([(402, 235), (404, 228), (410, 222), (412, 215), (416, 211), (419, 216), (418, 224), (421, 231), (420, 236)]),
     D(408, 199, 2, 2), D(420.6, 211.7, 2, 2), D(496, 237, 3.5, 3), D(537, 239, 4, 3.5), D(512, 303, 4, 3)],
    # 21  (389)
    [D(407.8, 268.9, 36.7, 36.7), TK(391, 247.8, 418, 285.6),
     P([(405, 232), (410, 226), (418, 222), (422, 216), (424, 222), (421, 228), (418, 233)]), D(408, 205, 3, 3), D(412, 195.6, 2, 2)],
    # 22  (392)
    [D(404, 268.9, 40, 40), TK(387, 248, 415, 287),
     P([(398, 236), (402, 230), (408, 228), (412, 222), (416, 219), (420, 223), (418, 229), (422, 234), (415, 236)]),
     D(401, 196.7, 3, 3), D(397, 205, 2, 2), D(415, 212, 3, 3)],
    # 23  (395)
    [D(402, 268.9, 40.5, 40.5), TK(384.4, 247.8, 415, 286.7),
     P([(393, 240), (395, 232), (400, 227), (406, 224), (412, 226), (415, 231), (414, 238)]), D(400, 195, 2.5, 3), D(415, 206.7, 2.5, 2.5)],
    # 24  (397)
    [D(404, 268.9, 39.5, 39.5), TK(387, 246.7, 415, 285.6),
     P([(395, 240), (398, 232), (402, 228), (408, 225), (412, 230), (415, 235), (413, 240)]), D(402, 195.6, 2.5, 2.5), D(417, 207.8, 2, 2)],
    # 25  (398)
    [D(407.8, 267.8, 36.7, 36.7), TK(391, 252.8, 418, 286),
     P([(405, 234), (407, 226), (403, 218), (404, 211), (410, 209), (414, 214), (412, 222), (416, 228), (418, 234)]), D(420.6, 210, 2, 2)],
    # 26  (399)
    [D(416.7, 268.3, 32, 32), TK(402, 250.5, 429, 283.9),
     P([(414, 240), (416, 232), (413, 225), (416, 216), (420, 218), (422, 226), (424, 234), (424, 240)]), D(415, 205, 2, 2), D(427, 217.8, 1.5, 1.5)],
    # 27  (400)
    [D(441, 268.9, 19.4, 19.4), TK(433, 259, 448, 280), P([(437, 251), (439, 246), (441, 241), (444, 243), (445, 249), (446, 252)])],
    # 28  (401)
    [D(464.8, 268.8, 6.8, 6.8), D(466, 256.8, 1.5, 1.5)],
    # 29  (402) a dash
    [D(474, 270, 3.6, 3.6), S([(474, 270), (488, 270)], [2, 1.5])],
    # 30  (403) a speck
    [D(478, 270, 2, 1)],
    # 31  (404)
    [D(480, 270, 1.2, 0.8)],
    # 32  (405) gone
    [],
] # end DRAWINGS

DRAWINGS_white = [
    # 0  (313)
    [],
    # 1  (314)
    [],
    # 2  (315)
    [],
    # 3  (316)
    [],
    # 4  (317)
    [],
    # 5  (318)
    [],
    # 6  (319)
    [],
    # 7  (320)
    [],
    # 8  (321)
    [],
    # 9  (322)
    [],
    # 10  (323)
    [],
    # 11  (330)
    [],
    # 12  (331)
    [],
    # 13  (332)
    [],
    # 14  (333)
    [],
    # 15  (334)
    [],
    # 16  (335)
    [],
    # 17  (336)
    [],
    # 18  (338)
    [],
    # 19  (341)
    [],
    # 20  (345)
    [],
    # 21  (389)
    [],
    # 22  (392)
    [],
    # 23  (395)
    [],
    # 24  (397)
    [],
    # 25  (398)
    [],
    # 26  (399)
    [],
    # 27  (400)
    [],
    # 28  (401)
    [],
    # 29  (402)
    [],
    # 30  (403)
    [],
    # 31  (404)
    [],
    # 32  (405)
    [],
] # end DRAWINGS_white


ORDER = ["DRAWINGS_bar", "DRAWINGS", "DRAWINGS_white"]   # back to front
COLOURS = {"DRAWINGS_bar": "#ecdcc8", "DRAWINGS": "#f9b46e", "DRAWINGS_white": "#ffffff"}
STYLE = "flat"
TITLES = [
    {"text": "GORDON DUNN", "cx": 510, "cy": 258, "size_px": 22, "colour": "#e8508a", "t_in": 13.875,
     "t_out": 16.708, "front": True},
    {"text": "new video", "cx": 491, "cy": 280, "size_px": 17, "colour": "#8a7f74", "t_in": 13.875,
     "t_out": 16.708, "front": True},
]

# The «Tu logo» slot over the TikTok note hole (TK) in the orange circle during the hold (ref_pack.logo): centre and side in sim px, times in s.
LOGOS = [{"cx": 405.5, "cy": 268.5, "size": 40, "t_in": 14.2083, "t_out": 16.2083}]
