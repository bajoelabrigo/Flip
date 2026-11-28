"""32067681 E07 (Acción: remolino amarillo -- on the chest of the dancer in the middle a yellow blob and a pink one
pop, open into a flower of petals: yellow-rimmed petals filled orange or lime, red and pink petals; the petals fly
out and stretch into long curls past the head and the arms, turn red and thin, and the last red specks drop away),
drawing by drawing: 17 drawings every 1/30 s (9.9667 s on, on twos at 60 fps), read by eye off 0.7x and 1.5x grids
and written by hand: each petal a (rotated) ellipse; a yellow-rimmed petal is the yellow ellipse with its fill drawn
inside it by the rim width (PET). Five lists back to front: DRAWINGS = yellow, DRAWINGS_orange, DRAWINGS_lime,
DRAWINGS_red, DRAWINGS_pink. --box 160,40,520,360 (all), 240,160,420,320 (start). Sim px.

Text: none.

Not captured: the curl and taper of the long petals (ellipses), the small pink and red dots round the petals
(under ~2 px), the uneven width of the yellow rims."""
import math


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


TIMES = [round(9.9667 + k / 30.0, 4) for k in range(17)]

# petals (cx, cy, rx, ry, angle in degrees, kind): yy yellow, yo yellow rim + orange, yl yellow rim + lime,
# r red, p pink, rp red rim + pink, l lime
_PETALS = [
    # 0  a yellow blob and a pink one pop on the chest
    [(360, 297, 20, 20, 0, "yy"), (372, 266, 16, 13, 0, "r")],
    # 1  pink flower with orange heart over two yellow blobs
    [(345, 292, 22, 22, 0, "yy"), (385, 288, 14, 15, 0, "yy"), (370, 262, 14, 12, 0, "p"), (390, 268, 10, 12, 0, "p"),
     (372, 280, 12, 9, 0, "yo")],
    # 2  four petals: lime left, orange top and bottom, pink right
    [(305, 277, 20, 32, -10, "yl"), (350, 242, 24, 18, 0, "yo"), (362, 292, 26, 22, 0, "yo"),
     (383, 253, 14, 23, 0, "rp"), (355, 233, 12, 10, 0, "r")],
    # 3  the petals grow: an S of lime at the left
    [(272, 240, 18, 28, -20, "yl"), (285, 290, 28, 18, 10, "yl"), (350, 228, 25, 30, 30, "yo"),
     (360, 278, 30, 30, 40, "yo"), (378, 234, 24, 15, 15, "p"), (360, 210, 12, 16, 0, "r"), (392, 235, 12, 10, 0, "r")],
    # 4  petals fly apart
    [(274, 163, 13, 47, -10, "yl"), (340, 190, 18, 30, 35, "yo"), (250, 238, 32, 16, 15, "yl"),
     (287, 280, 22, 38, 25, "yo"), (356, 259, 35, 26, 30, "yo"), (380, 229, 28, 10, 5, "p"),
     (352, 180, 10, 20, 35, "r"), (316, 253, 10, 8, 0, "r")],
    # 5
    [(320, 176, 22, 14, 0, "yo"), (258, 206, 14, 8, 0, "yy"), (245, 272, 45, 16, -38, "yo"), (205, 195, 38, 16, 35, "yo"),
     (290, 165, 8, 25, -20, "r"),
     (352, 270, 30, 45, -30, "yo"), (345, 170, 12, 9, 0, "r"), (275, 237, 18, 10, 0, "r"),
     (392, 224, 26, 14, 15, "rp"), (352, 215, 10, 6, 0, "p"),
     (268, 112, 16, 48, -5, "yo"), (388, 138, 32, 16, -15, "yl"), (356, 140, 15, 18, 0, "r")],
    # 6  long curls past the head and the arms
    [(272, 75, 16, 36, -10, "yo"), (274, 135, 10, 35, -15, "r"), (253, 215, 10, 12, 0, "yy"),
     (180, 160, 12, 18, 0, "yy"), (420, 128, 50, 18, 15, "yl"), (217, 243, 40, 22, -30, "yo"),
     (337, 275, 25, 70, -15, "yo"), (362, 120, 30, 15, -40, "r"), (245, 225, 22, 14, 20, "r"),
     (398, 218, 30, 18, 30, "r"), (306, 282, 12, 22, 0, "r"), (312, 150, 8, 8, 0, "yy"),
     (225, 177, 5, 5, 0, "l")],
    # 7
    [(428, 153, 80, 30, 25, "yl"), (304, 296, 22, 55, 0, "yo"), (246, 93, 15, 45, 0, "r"),
     (214, 215, 40, 15, -10, "r"), (425, 222, 22, 35, -30, "r"),
     (372, 88, 42, 16, -35, "r"), (262, 298, 15, 25, 30, "r")],
    # 8  the petals turn red
    [(440, 200, 70, 35, 40, "yl"), (262, 310, 20, 46, 0, "yo"), (377, 78, 55, 20, -20, "r"),
     (222, 88, 14, 44, 0, "r"), (388, 243, 45, 20, 40, "r"), (210, 318, 40, 25, -30, "r"),
     (185, 215, 10, 8, 0, "r")],
    # 9
    [(450, 250, 45, 65, -30, "yl"), (205, 307, 30, 50, 20, "yo"), (380, 68, 45, 15, -15, "r"),
     (190, 68, 20, 25, 0, "r"), (397, 254, 35, 25, 40, "r"), (195, 320, 22, 25, 0, "r"),
     (367, 162, 15, 10, 0, "yy")],
    # 10 thinning
    [(406, 286, 40, 60, -35, "yo"), (178, 268, 12, 18, 0, "yy"), (360, 189, 12, 15, 0, "yo"),
     (377, 60, 43, 10, -5, "r"), (395, 282, 6, 6, 0, "r")],
    # 11
    [(331, 210, 12, 20, 0, "yy"), (374, 60, 43, 12, 0, "r"), (371, 278, 15, 25, -20, "r"), (381, 304, 20, 12, 0, "l")],
    # 12
    [(312, 221, 10, 25, 0, "yy"), (480, 70, 25, 18, 30, "yl"), (369, 58, 25, 9, 0, "r"), (369, 285, 16, 22, -20, "r")],
    # 13
    [(286, 224, 6, 10, 0, "yy"), (378, 56, 20, 7, 0, "r"), (364, 292, 14, 11, 0, "r"), (468, 121, 10, 25, 0, "l"),
     (490, 132, 10, 10, 0, "yo")],
    # 14 last specks
    [(263, 246, 4, 6, 0, "yy"), (356, 296, 8, 8, 0, "r"), (470, 167, 6, 10, 0, "l"), (372, 55, 12, 6, 0, "r")],
    # 15 the specks drop away (E08 starts at the right)
    [(372, 50, 12, 5, 0, "r"), (348, 310, 8, 8, 0, "r"), (465, 220, 8, 10, 0, "yl"), (392, 118, 4, 4, 0, "yy"),
     (238, 255, 3, 3, 0, "yy"), (238, 75, 2, 2, 0, "r")],
    # 16 the last specks
    [(369, 50, 7, 4, 0, "r"), (445, 260, 8, 10, 0, "l"), (229, 71, 2, 2, 0, "r"), (307, 87, 2, 2, 0, "yy")],
]

_RIM = 4.0


def _layer(i, name):
    out = []
    for cx, cy, rx, ry, deg, kind in _PETALS[i]:
        a = deg   # cv2 degrees (clockwise on screen)
        r = min(_RIM, 0.3 * min(rx, ry))
        inner = D(cx, cy, max(0.5, rx - r), max(0.5, ry - r), a)
        whole = D(cx, cy, rx, ry, a)
        if name == "yellow" and kind in ("yy", "yo", "yl"):
            out.append(whole)
        elif name == "orange" and kind == "yo":
            out.append(inner)
        elif name == "lime" and kind == "yl":
            out.append(inner)
        elif name == "lime" and kind == "l":
            out.append(whole)
        elif name == "red" and kind in ("r", "rp"):
            out.append(whole)
        elif name == "pink" and kind == "p":
            out.append(whole)
        elif name == "pink" and kind == "rp":
            out.append(inner)
    return out


DRAWINGS = [_layer(i, "yellow") for i in range(17)]
DRAWINGS_orange = [_layer(i, "orange") for i in range(17)]
DRAWINGS_lime = [_layer(i, "lime") for i in range(17)]
DRAWINGS_red = [_layer(i, "red") for i in range(17)]
DRAWINGS_pink = [_layer(i, "pink") for i in range(17)]

COLOURS = {"DRAWINGS": "#fff200", "DRAWINGS_orange": "#f7941d", "DRAWINGS_lime": "#a6e22e",
           "DRAWINGS_red": "#e3161b", "DRAWINGS_pink": "#f2557f"}
STYLE = "flat"
GLOW = None
