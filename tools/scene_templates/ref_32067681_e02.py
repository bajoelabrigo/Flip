"""32067681 E02 (Humo: nube blanca que envuelve el brazo -- a white cartoon puff with a pale grey rim bursts round
the dancer's swinging arm, grows into a cloud with a white streak beside it, opens into crescents round the arm and
goes out), drawing by drawing: 7 drawings every 1/30 s (8.7667 s on, on twos at 60 fps), read by eye off a 1.3x
grid and written by hand as outlines and crescents. Two lists: DRAWINGS = pale grey rim (back), DRAWINGS_core = white
body (front, the same shapes drawn a little smaller). --box 150,150,380,360. Sim px.

Text: none.

Not captured: the arm of the footage passes IN FRONT of the cloud (the cloud is drawn whole; the arm is footage),
the thin orange-white streak of drawing 2 is drawn white, specks under ~1 px."""


def S(pts, hws):
    return ("s", pts, hws)


def D(cx, cy, rx, ry, ang=0.0):
    return ("d", cx, cy, rx, ry, ang)


def HS(pts, hws):
    return ("hs", pts, hws)


def HD(cx, cy, rx, ry, ang=0.0):
    return ("hd", cx, cy, rx, ry, ang)


def P(outline):
    return ("p", outline)


def HP(outline):
    return ("hp", outline)


TIMES = [round(8.7667 + k / 30.0, 4) for k in range(7)]

_C2 = [(252, 278), (255, 258), (270, 250), (282, 236), (300, 226), (318, 223), (335, 230), (345, 243), (360, 253),
       (375, 270), (380, 298), (372, 313), (350, 320), (325, 323), (300, 318), (280, 313), (262, 303), (255, 290)]
_C3 = [(231, 288), (235, 263), (251, 248), (265, 240), (275, 223), (293, 213), (313, 208), (333, 213), (348, 223),
       (363, 236), (375, 253), (381, 273), (381, 308), (373, 328), (353, 343), (328, 350), (303, 348), (278, 341),
       (258, 330), (243, 316), (233, 303)]
_C1 = [(290, 240), (305, 228), (325, 225), (342, 235), (348, 255), (340, 275), (320, 290), (300, 292), (292, 280),
       (310, 272), (322, 258), (315, 245), (300, 248)]

DRAWINGS = [
    # 0  first white flicks
    [S([(310, 252), (318, 238), (330, 228)], [1.0, 4, 1.0]), S([(165, 270), (178, 265)], [1.0, 1.5])],
    # 1  a curled swoosh by the arm
    [P(_C1)],
    # 2  the puff round the arm, a streak beside it
    [P(_C2), S([(332, 283), (346, 224)], [1.5, 1.0])],
    # 3  the biggest
    [P(_C3), S([(358, 236), (372, 176)], [1.5, 1.0])],
    # 4  it opens into crescents
    [S([(250, 222), (225, 228), (208, 250), (203, 275), (210, 300), (225, 318), (250, 327)], [1.0, 6, 9, 10, 9, 6, 1.0]),
     S([(296, 318), (315, 330), (340, 336), (365, 333), (380, 322)], [1.0, 6, 8, 6, 2]),
     S([(360, 228), (375, 250), (380, 280), (372, 304)], [1.0, 6, 7, 1.0])],
    # 5
    [S([(245, 228), (222, 238), (208, 260), (206, 285), (214, 305), (232, 322), (248, 327)], [1.0, 5, 8, 9, 8, 5, 1.0]),
     S([(240, 318), (265, 332), (300, 340), (330, 338), (348, 330)], [1.0, 5, 7, 5, 1.0]),
     S([(345, 220), (365, 232), (378, 255), (375, 273)], [1.0, 5, 6, 1.0])],
    # 6  thin crescents, last
    [S([(215, 214), (202, 235), (198, 258), (205, 280), (218, 299)], [1.0, 4, 5, 4, 1.0]),
     S([(232, 318), (245, 326), (260, 328)], [1.0, 3, 1.0]),
     S([(330, 232), (350, 245), (365, 262), (372, 283)], [1.0, 4, 4, 1.0])],
]


def _shrink(outline, k):
    cx = sum(p[0] for p in outline) / len(outline)
    cy = sum(p[1] for p in outline) / len(outline)
    return [(round(cx + (x - cx) * k, 1), round(cy + (y - cy) * k, 1)) for x, y in outline]


def _core(items):
    out = []
    for it in items:
        if it[0] == "p":
            out.append(P(_shrink(it[1], 0.86)))
        elif it[0] == "s":
            out.append(S(it[1], [max(0.6, h * 0.55) for h in it[2]]))
    return out


DRAWINGS_core = [_core(d) for d in DRAWINGS]

COLOURS = {"DRAWINGS": "#d3d9e3", "DRAWINGS_core": "#ffffff"}
STYLE = "flat"
GLOW = None
