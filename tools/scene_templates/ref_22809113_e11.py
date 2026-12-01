"""22809113 E11 (Energía: estallido de rayos -- over the moving wall footage a small white spark of spiky blades
lights at the centre, grows into a big star of thick white blades round a cyan heart, the blades stretch out to the
edges of the frame, then thin into long straight rays across the frame and vanish (the white dot after it is the
start of E12)), drawing by drawing: 8 drawings (31.0333 s on, every frame of the original; drawn on twos at the start
and the end, so two drawings are holds), read by eye off the grid and written by hand. White core list in front of a
cyan rim list (the core widened; the cyan heart is a hole in the core only); cyan halo = GLOW.
--box 0,0,640,360 (half-frame crops 40,0,320,360 and 300,0,580,360). The footage is not drawn. Sim px.

STATUS: drawn and checked by overlay (two passes, every drawing).
Frames: 31.0333 (held 31.0667), 31.1, 31.1333, 31.1667, 31.2 (held 31.2333), 31.2667 gone.
How drawn: each blade / ray is one tapered stroke from the centre out to its tip (BL); the heart a disc.
Checked: red outline over every frame with ref_overlay (full frame at 0.85, half frames at 1.5, the small stars at
2.4-3).
Not captured: the soft cyan bloom round the star (left to GLOW), the slight bend of the blades, the faint motion
smear of the rays at 31.2.
"""


def S(pts, hws):
    return ("s", pts, hws)


def D(cx, cy, rx, ry, ang=0.0):
    return ("d", cx, cy, rx, ry, ang)


def HD(cx, cy, rx, ry, ang=0.0):
    return ("hd", cx, cy, rx, ry, ang)


def B(pts, w=0.9, a=0.4, b=0.4):
    """a thin stroke: centre line, half-width w, tapered ends"""
    return S(pts, [a] + [w] * (len(pts) - 2) + [b])


def BL(cx, cy, ex, ey, w=2.5, k=0.35):
    """one blade of the star: widest a third of the way out, sharp at the tip"""
    mx, my = cx + (ex - cx) * k, cy + (ey - cy) * k
    return S([(cx, cy), (mx, my), (ex, ey)], [w * 0.7, w, 0.4])


def STAR(cx, cy, tips, w=2.5, k=0.35):
    return [BL(cx, cy, ex, ey, w, k) for ex, ey in tips]


def RAY(cx, cy, ex, ey, r0=6, w=1.4):
    """a long thin ray from just off the centre to its tip"""
    dx, dy = ex - cx, ey - cy
    n = (dx * dx + dy * dy) ** 0.5
    x0, y0 = cx + dx / n * r0, cy + dy / n * r0
    return S([(x0, y0), ((x0 + ex) / 2, (y0 + ey) / 2), (ex, ey)], [w, w * 0.8, 0.3])


TIMES = [31.0333, 31.0667, 31.1, 31.1333, 31.1667, 31.2, 31.2333, 31.2667]

_S0 = ([D(319, 187, 7, 5)]
       + STAR(319, 187, [(364, 170), (327, 165), (298, 172), (285, 181), (271, 204), (308, 209), (337, 203),
                         (350, 193), (340, 174)], 2.3))

_S5 = ([D(316, 184, 4, 4)]
       + [RAY(316, 184, ex, ey) for ex, ey in [(213, 0), (143, 79), (139, 171), (80, 211), (105, 313), (212, 357),
                                               (317, 360), (319, 20), (423, 22), (530, 59), (555, 162), (495, 203),
                                               (493, 298)]]
       + [S([(320, 190), (345, 250), (378, 300), (413, 356)], [1.4, 1.2, 1.0, 0.3])])

DRAWINGS_core = [
    # 0 31.03 a small white spark of spiky blades at the centre
    list(_S0),
    # 1 31.07 (held)
    list(_S0),
    # 2 31.10 a star of thick blades round a cyan heart
    [D(313, 187, 22, 17)]
    + STAR(313, 187, [(306, 131), (275, 150), (241, 169), (258, 192), (225, 212), (262, 242), (291, 248),
                      (332, 266), (360, 227), (392, 205), (392, 170), (360, 151), (335, 153)], 4.2)
    + [HD(313, 186, 14, 8)],
    # 3 31.13 the blades shoot out, a big white heart, a few dashes fly off
    [D(316, 190, 30, 26)]
    + STAR(316, 190, [(273, 13), (253, 117), (180, 152), (159, 225), (223, 288), (263, 303), (372, 68),
                      (410, 85), (477, 148), (455, 222), (381, 257), (363, 360), (233, 190)], 5.0)
    + [HD(312, 188, 13, 10),
       B([(212, 65), (219, 72)], 1.0), B([(228, 85), (235, 93)], 1.0), B([(208, 197), (214, 197)], 0.8),
       B([(400, 280), (408, 291)], 1.0), B([(417, 301), (424, 310)], 1.0), B([(417, 177), (427, 178)], 0.8)],
    # 4 31.17 long blades out towards the edges
    [D(318, 183, 10, 9)]
    + STAR(318, 183, [(219, 41), (300, 13), (150, 120), (157, 157), (120, 215), (177, 318), (250, 317),
                      (388, 60), (481, 69), (501, 161), (462, 258), (425, 335), (335, 360)], 4.0, 0.3),
    # 5 31.20 long thin straight rays across the frame
    list(_S5),
    # 6 31.23 (held)
    list(_S5),
    # 7 31.27 gone
    [],
]


def _rim(items, by=1.5):
    out = []
    for it in items:
        if it[0] == "s":
            out.append(("s", it[1], [w + by for w in it[2]]))
        elif it[0] == "d":
            out.append(("d", it[1], it[2], it[3] + by, it[4] + by, it[5]))
        # holes stay out of the rim: the cyan shows through the white
    return out


DRAWINGS = [_rim(d) for d in DRAWINGS_core]

COLOURS = {"DRAWINGS": "#2ad8e8", "DRAWINGS_core": "#f6ffff"}
STYLE = "flat"
GLOW = ("#18c8e0", 10, 0.55)
