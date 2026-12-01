"""22815458 E08 (Explosión: escombros -- a game of asteroids in space: thin white outlined rock shards drift and spin
across the frame while a small white arrowhead ship tumbles and drifts below them and shoots each one: a ball and a
fast dash hit the small pentagon on the left, which pops in a white ring with a cyan rim that grows, breaks into
dashes and fades (24.10 s); a slow dash hits the big shard, cyan crackles run inside it and it bursts into a
four-point white/cyan star that scatters into dashes (24.93 s); a wavy cyan bolt reaches the small top shard, which
bursts into a spiky star and a ring of dashes (26.60 s); a fourth shard drifts in from the top right edge), drawing by
drawing: 92 drawings at 24 drawings/s (23.2 s on; the footage stars twinkle every frame, so the held frames were taken
as every fifth frame, as in E07), read by eye off the grid and written by hand. The shards and the ship move slowly
and smoothly: their outlines (vertices) were read every 2-10 frames (more where the ship tumbles) and the drawings in
between are the readings eased linearly; the bursts, bullets and the bolt were read drawing by drawing. Shard
outlines: their own white list of thin strokes; ship, bullets and the white cores of the bursts: the white list;
the cyan rims, crackles and the bolt's glow: the cyan list (cyan glow). --box 0,0,640,360. Sim px. The twinkling
star field, the «mister FLASH» logo and the blurred UI text at the bottom left are not drawn."""
import math


def S(pts, hws):
    return ("s", pts, hws)


def D(cx, cy, rx, ry, ang=0.0):
    return ("d", cx, cy, rx, ry, ang)


def HD(cx, cy, rx, ry, ang=0.0):
    return ("hd", cx, cy, rx, ry, ang)


def P(outline):
    return ("p", outline)


FR = [f for f in range(696, 810) if f % 5]
TIMES = [round(f / 30.0, 4) for f in FR]


def _lerp(keys, f):
    """Vertices at frame f, eased linearly between the frames where they were read (None outside)."""
    ks = sorted(keys)
    if f < ks[0] or f > ks[-1]:
        return None
    for a, b in zip(ks, ks[1:]):
        if a <= f <= b:
            u = (f - a) / float(b - a)
            return [(x0 + (x1 - x0) * u, y0 + (y1 - y0) * u) for (x0, y0), (x1, y1) in zip(keys[a], keys[b])]
    return list(keys[ks[-1]])


def _outline(pts, hw):
    """A closed outline drawn as straight strokes edge by edge (sharp corners)."""
    n = len(pts)
    return [S([pts[i], pts[(i + 1) % n]], [hw, hw]) for i in range(n)]


def _solid(pts):
    """A filled polygon with nearly sharp corners (two close points beside each corner)."""
    n = len(pts)
    out = []
    for i in range(n):
        (px, py), (x, y), (nx, ny) = pts[i - 1], pts[i], pts[(i + 1) % n]
        for (ax, ay), k in (((px, py), 0.08), ((x, y), 0.0), ((nx, ny), 0.08)):
            out.append((x + (ax - x) * k, y + (ay - y) * k))
    return P(out)


def _ring(cx, cy, r, hw, a0=0.0, a1=360.0, n=None):
    n = n or max(6, int(abs(a1 - a0) / 8) + 1)
    pts = [(cx + r * math.cos(math.radians(a0 + (a1 - a0) * k / (n - 1))),
            cy + r * math.sin(math.radians(a0 + (a1 - a0) * k / (n - 1)))) for k in range(n)]
    return S(pts, [hw] * n)


def _ray(cx, cy, ang, r0, r1, w0, w1):
    a = math.radians(ang)
    return S([(cx + r0 * math.cos(a), cy + r0 * math.sin(a)), (cx + r1 * math.cos(a), cy + r1 * math.sin(a))],
             [w0, w1])


def _dash(cx, cy, dx, dy, ln, hw):
    m = math.hypot(dx, dy)
    ux, uy = dx / m * ln / 2, dy / m * ln / 2
    return S([(cx - ux, cy - uy), (cx + ux, cy + uy)], [hw, hw])


# ---- big shard A (top, then left), read every 10 frames: top, right, bottom, left, upper-left vertex
A_KEYS = {
    696: [(301, 8), (317, 41), (300, 65), (283, 40), (288, 19)],
    706: [(287, 19), (293, 55), (271, 74), (261, 46), (270, 28)],
    716: [(272, 33), (269, 69), (242, 81), (240, 51), (253, 37)],
    726: [(256, 47), (243, 81), (214, 87), (220, 56), (236, 46)],
    731: [(247.5, 55), (230, 87.5), (201, 89), (210, 59), (229, 51)],
    736: [(239, 63), (218, 93), (188, 90), (201, 63), (220, 57)],
    746: [(220, 80), (191, 103), (164, 92), (184, 69), (203, 69)],
    748: [(216, 83), (186, 105), (159, 93), (181, 71), (200, 71)],
    750: [(212, 85), (183, 107), (155, 95), (172, 73), (197, 73)],
}

# ---- small pentagon B (left), read every 2-3 frames (cw from the vertex that turns with it)
B_KEYS = {
    696: [(19, 81.7), (29.3, 90), (26, 99.3), (16.7, 99), (11.3, 88.7)],
    699: [(23.3, 84.3), (32.5, 93.8), (28.3, 102.5), (19.3, 100.8), (14.5, 90)],
    701: [(25.75, 85.75), (34.5, 95.5), (30, 105), (20.5, 102.5), (16.25, 91.75)],
    703: [(28.25, 87.5), (36.75, 98), (31.25, 107), (22, 104), (18.75, 92.5)],
    706: [(31.7, 90.3), (39.3, 100), (33.3, 110), (23.7, 106.7), (22, 96)],
    709: [(35, 93), (42, 104.5), (35.75, 112.5), (27, 108.25), (25.5, 97)],
    711: [(38, 95), (44.25, 107), (37, 115), (28.75, 109.5), (27.5, 98.75)],
    713: [(40.5, 97), (46.25, 109.25), (38.75, 116.75), (30.5, 110.75), (30, 100)],
    716: [(45.7, 100.3), (49, 110.7), (40.3, 119.3), (33, 114), (33.3, 102.3)],
    718: [(46.75, 102), (50.5, 115), (42, 121.25), (34.5, 115.5), (35.5, 103.75)],
    721: [(50, 105.3), (52.7, 118.7), (45.7, 124.3), (39.7, 119.3), (37.7, 106)],
    723: [(51.7, 107.7), (54.3, 117.3), (45, 126), (39, 118.3), (42, 107.7)],
}

# ---- shard C (comes in over the top right edge): one rigid pentagon turning 1.4 deg a frame, centre read off the
# frames where it shows whole (776-809); before, the centre that puts the turned outline on the edges that show
C_LOCAL = [(-19.4, -2.5), (-4.2, -12.5), (16.6, -9.7), (13, 9.1), (-6.2, 15.5)]
C_CENTRE = {706: [(567, -16)], 711: [(565, -14)], 716: [(561.6, -12.2)], 721: [(558, -10.6)],
            726: [(554.2, -9)], 736: [(545.5, -5.5)], 746: [(538, -1.2)], 756: [(531.8, 1.3)],
            776: [(519.4, 8.3)], 786: [(513.4, 12.2)], 796: [(507.4, 16.3)], 806: [(502.2, 21.7)],
            809: [(500.5, 23.3)]}


def _c(f):
    c = _lerp(C_CENTRE, f)
    if c is None:
        return None
    (cx, cy), a = c[0], math.radians((f - 806) * 1.4)
    ca, sa = math.cos(a), math.sin(a)
    return [(cx + x * ca - y * sa, cy + x * sa + y * ca) for x, y in C_LOCAL]


# ---- small shard D (from the top, down to the right), cw from the start of its long edge
D_KEYS = {
    729: [(187, -14), (205, -20), (207, -11), (201, -2), (189.5, -3)],
    736: [(195, -2), (213, -8), (215, 1), (209, 10), (197.5, 9)],
    746: [(212.5, 12.5), (231.5, 11), (229, 21), (221, 27.5), (211, 23.5)],
    756: [(230, 28.5), (249, 31), (243, 42.5), (234, 45), (225, 37.5)],
    766: [(246, 45), (264, 51), (259, 61), (247.5, 62.5), (240, 56)],
    776: [(264, 63.5), (279, 75), (269, 82.5), (259, 80), (255, 70)],
    786: [(280, 82.5), (292.5, 96), (280, 102.5), (274, 98.5), (271, 85)],
    791: [(290, 92.5), (299, 107.5), (287.5, 111), (279, 105), (279, 94)],
    792: [(291, 94), (300, 111), (287.5, 113.5), (281, 107.5), (281, 97.5)],
    793: [(294, 96), (301, 113.5), (290, 115), (282.5, 110), (282.5, 98.5)],
    794: [(294, 97.5), (302.5, 116), (291, 117.5), (284, 111), (284, 100)],
    796: [(297.5, 101.5), (305, 120), (292.5, 121), (286, 112.5), (286, 104)],
    797: [(297.5, 104), (306, 122.5), (294, 122.5), (287.5, 115), (287.5, 105)],
    798: [(299, 106), (307.5, 124), (295, 125), (289, 115), (290, 106.5)],
    799: [(301, 108.5), (308.5, 126), (296.5, 127), (290, 119), (291, 109)],
    801: [(303, 110), (310, 128), (298, 131), (291, 123), (292, 112)],
    802: [(304, 111), (311, 129), (299, 132), (292, 124), (293, 113)],
}

# ---- the ship: nose, then the other three corners clockwise (it tumbles at first: read every frame there)
SHIP = {
    696: [(338.8, 210), (319.6, 199.2), (319.6, 192), (326.8, 190)],
    697: [(344, 202.8), (324.8, 206.8), (318, 198.8), (323.2, 193.2)],
    698: [(344, 194.8), (328.8, 210), (320, 205.2), (322, 197.2)],
    699: [(338, 189.2), (335.2, 210), (327.2, 213.2), (323.2, 206)],
    701: [(330.8, 190), (342.8, 208.8), (337.2, 215.2), (329.2, 212)],
    702: [(330.4, 190.8), (344, 208), (339.2, 216), (332, 214)],
    703: [(331.2, 192), (345.6, 208), (340.8, 217.2), (333.6, 213.2)],
    704: [(331.2, 192.8), (347.2, 208.8), (340.8, 218), (333.6, 214.8)],
    706: [(332, 196), (349.2, 208.8), (345.2, 218.4), (337.2, 216.8)],
    711: [(334.8, 203.2), (354.8, 210.4), (354, 220), (347.2, 221.6)],
    716: [(338.8, 211.2), (362, 216), (357.2, 226), (350.8, 221.2)],
    721: [(344.4, 215.2), (366, 217.2), (361.2, 229.2), (354.8, 224.8)],
    726: [(350.8, 218), (372, 222), (374, 231.2), (365.2, 234.4)],
    736: [(364, 224.8), (382.8, 230), (385.2, 239.2), (377.2, 243.2)],
    746: [(374.8, 233.2), (394.8, 240), (397.2, 248.8), (392, 252)],
    756: [(376, 236), (396.4, 240.8), (398, 250), (394, 253.2)],
    766: [(376.4, 239.2), (396.4, 242), (400, 250), (395.2, 254)],
    776: [(378, 242), (400, 242), (402.8, 252), (395.2, 256)],
    786: [(379.2, 244), (400.8, 243.2), (404.8, 252), (398, 256.8)],
    791: [(378.8, 235.2), (400, 236), (401.2, 246), (396, 248.8)],
    794: [(377.2, 226.8), (400, 230), (400.8, 237.2), (394, 241.2)],
    796: [(376.8, 220), (398.8, 227.2), (400, 231.2), (392, 235.2)],
    798: [(376, 214), (398, 219.2), (400, 220.8), (391.2, 230)],
    801: [(375.2, 204), (396, 210), (398, 218.8), (390, 221.2)],
    804: [(375.2, 194.8), (394, 202), (395.2, 210), (387.2, 212.8)],
    806: [(374, 188), (392, 194.8), (394, 202.8), (388, 208)],
    809: [(375.2, 181.2), (392.8, 190), (392, 198.8), (383.2, 200)],
}

# ---- bullets (white dashes) and the ball on B
BULLET_B = {722: (261.5, 187), 723: (175, 157), 724: (89, 126)}
BULLET_A = {741: (347, 212), 742: (331.4, 200.7), 743: (315.7, 189.3), 744: (301.4, 177.9), 746: (269.3, 154.3),
            747: (254.3, 143.6), 748: (239, 132), 749: (224, 121), 751: (193, 98)}

# ---- the ring on B (centre 56.5, 116): (white items, cyan items) per frame
BX, BY = 56, 117


def _ring_burst(f):
    w, c = [], []
    if f == 724:
        w = [D(BX, BY, 16.5, 16.5), HD(BX, BY, 12, 12)] + [_ray(BX, BY, a, 2, 8, 1.2, 0.4) for a in range(0, 360, 45)]
        c = [D(BX, BY, 19, 19), HD(BX, BY, 10, 10)]
    elif f == 726:
        w = [D(BX, BY, 20, 20), HD(BX, BY, 12, 12)] + [_ray(BX, BY, a, 6.5, 9, 0.8, 0.5) for a in range(20, 380, 45)]
        c = [D(BX, BY, 21, 21), HD(BX, BY, 9.5, 9.5)]
    elif f in (727, 728):
        r = 24 if f == 727 else 23.5
        w = [D(BX, BY, r, r), HD(BX, BY, 17, 17), _ring(BX, BY, 12.3, 1.5)]
        c = [D(BX, BY, r + 1.5, r + 1.5), HD(BX, BY, 10, 10)]
    elif f == 729:
        w = [_ring(BX, BY, 25, 1.6), _ring(BX, BY, 10, 0.7)]
        c = [_ring(BX, BY, 25, 3.5), _ring(BX, BY, 10, 1.6)]
    elif f in (731, 732, 733, 734):
        r_out = {731: 34, 732: 33.5, 733: 33, 734: 32}[f]
        hw_out = {731: 1.4, 732: 1.1, 733: 1.0, 734: 0.6}[f]
        for k in range(10):
            a0 = k * 36 + 8
            w.append(_ring(BX, BY, r_out, hw_out, a0, a0 + 20, 4))
        if f == 731:
            w.append(_ring(BX, BY, 16.5, 1.8))
            c.append(_ring(BX, BY, 16.5, 3.5))
        else:
            ri = {732: (15, 12), 733: (17, 13.7), 734: (16, 13)}[f]
            hw = 0.5 if f == 734 else 0.7
            w += [_ring(BX, BY, ri[0], hw), _ring(BX, BY, ri[1], hw)]
            c += [_ring(BX, BY, ri[0], hw + 0.8)]
        if f <= 733:
            for a in (250, 262, 275, 288, 75, 88, 100, 112):
                w.append(D(BX + 39 * math.cos(math.radians(a)), BY + 39 * math.sin(math.radians(a)), 0.8, 0.8))
        c += [_ring(BX, BY, r_out, hw_out + 1.2, k * 36 + 8, k * 36 + 28, 4) for k in range(10)] if f <= 732 else []
    return w, c


# ---- the star on A (centre 180, 88)
AX, AY = 180, 88


def _star_burst(f):
    w, c = [], []
    if f in (750, 751, 752, 753):
        top, bot, left, right, core = {750: (68.6, 106, 155, 203, 6), 751: (64, 112, 158, 204, 10),
                                       752: (61, 115, 154, 206, 13), 753: (71, 117, 152, 208, 9)}[f]
        cy = 87 if f == 750 else (90 if f == 753 else AY)
        arms = [S([(AX, cy), (AX, top)], [3, 0.4]), S([(AX, cy), (AX + 1, bot)], [3, 0.4]),
                S([(AX, cy), (left, cy + 1)], [3, 0.4]), S([(AX, cy), (right, cy)], [3, 0.4])]
        spikes = [_ray(AX, cy, a, 0, core + 5, 2.0, 0.4) for a in range(22, 382, 45)]
        if f == 753:
            spikes = [_ray(AX, cy, a, 5, 24, 1.0, 0.4) for a in range(10, 370, 30)]
            w = arms + spikes
            c = [S(it[1], [h + 2.5 for h in it[2]]) for it in arms] + [D(AX, cy, 14, 14)]
        else:
            w = [D(AX, cy, core * 0.6, core * 0.6)] + arms + spikes
            c = [D(AX, cy, core + 2, core + 2)] + [S(it[1], [h + 2.5 for h in it[2]]) for it in arms + spikes]
    elif f == 754:
        w = [_ray(AX, AY, a, 12, 21, 1.0, 0.5) for a in range(5, 365, 30)]
        c = [D(AX, AY, 18, 18), HD(AX, AY, 9, 9)]
    elif f == 756:
        for x, y in ((170, 67), (187, 67), (200, 78), (203, 95), (194, 110), (178, 115), (162, 109), (154, 95),
                     (156, 78)):
            w.append(_dash(x, y, x - AX, y - AY, 3, 1.0))
    return w, c


def _crackle(f):
    """Cyan crackle running inside A before it bursts."""
    if f == 746:
        return [S([(172, 94), (176, 99), (180, 101), (184, 103)], [0.5, 0.9, 0.9, 0.5])]
    if f == 747:
        return [S([(170, 91.7), (176, 93), (177.3, 96), (181.7, 99), (185, 102.7), (188.3, 101.7)],
                  [0.5, 1.0, 1.0, 1.0, 1.0, 0.5])]
    if f == 748:
        return [S([(168, 76), (172.7, 81.7), (171.7, 87.3), (178, 87.3), (183, 90), (190, 87.3), (195, 93.3),
                   (193, 98.3), (186.7, 100)], [0.5, 0.9, 0.9, 1.0, 1.0, 1.0, 0.9, 0.9, 0.5])]
    if f == 749:
        return [S([(180, 75), (178.3, 89.3)], [0.5, 1.2]), S([(168, 76.7), (178.3, 89.3)], [0.5, 1.0]),
                S([(196.7, 80), (178.3, 89.3)], [0.5, 1.0]), S([(195, 93.3), (178.3, 89.3)], [0.5, 1.0]),
                S([(170, 90), (191.7, 90)], [0.6, 0.6]), D(178.3, 89.3, 2.5, 2.5)]
    return []


# ---- the bolt to D and its burst (white core points nose of the ship -> head at D)
BOLT = {
    797: ([(335, 171), (347.5, 180), (352.5, 187.5), (362.5, 192.5), (368.5, 197.5), (371.5, 206.5)], 1.8),
    798: ([(307.5, 136.5), (315, 142.5), (322.5, 150), (327.5, 160), (335, 170), (345, 175), (352.5, 182.5),
           (360, 190), (367.5, 197.5), (371, 206)], 2.0),
    799: ([(302.5, 131.5), (312.5, 137.5), (320, 147.5), (325, 160), (332.5, 172.5), (342.5, 176), (352.5, 179),
           (360, 185), (367.5, 192.5), (370, 205)], 2.2),
    801: ([(307.5, 127.5), (315, 137.5), (320, 150), (325, 165), (335, 175), (347.5, 174), (355, 177.5),
           (362.5, 185), (367.5, 195), (371, 202.5)], 3.0),
    802: ([(310, 122.5), (317.5, 130), (322.5, 140), (325, 155), (330, 167.5), (340, 172.5), (350, 169),
           (359, 172.5), (365, 182.5), (370, 195), (372.5, 201)], 3.0),
}
BOLT_BITS = {
    803: [[(310, 130), (318, 136), (322.5, 145), (322.5, 160), (330, 169), (342.5, 167.5), (350, 162.5),
           (357.5, 170), (362.5, 180)], [(352, 182), (355, 186)], [(365, 188), (367, 192)]],
    804: [[(322.5, 145), (325, 160)], [(326, 162), (333, 166), (340, 167)], [(343, 160), (350, 159), (357.5, 162),
                                                                                  (360, 170)],
          [(366, 178), (368, 182)]],
    806: [[(327.5, 162.5), (334, 167), (342.5, 170)], [(344, 165), (350, 160), (356, 163), (362, 170)],
          [(366, 175), (368, 179)]],
    807: [[(330, 165), (336, 168), (342, 170)], [(346, 157), (353, 160), (360, 165)], [(366, 174), (368, 176)]],
    808: [[(337, 165), (340, 167)], [(357, 160), (360, 163)]],
}


def _bolt(f):
    w, c = [], []
    if f in BOLT:
        pts, hw = BOLT[f]
        n = len(pts)
        hws = [0.4 + (hw - 0.4) * min(1.0, k / 2.0) for k in range(n)]
        w.append(S(pts, hws))
        c.append(S(pts, [h + 3 for h in hws]))
    for pts in BOLT_BITS.get(f, []):
        hw = 1.6 if f <= 804 else 1.0
        w.append(S(pts, [hw] * len(pts)))
        c.append(S(pts, [hw + 2] * len(pts)))
    # the spark and burst at D
    if f in (799, 801, 802, 803):
        cx, cy, r = {799: (305, 132.5, 5), 801: (307.5, 125, 10), 802: (310, 120, 11), 803: (307.5, 122.5, 13)}[f]
        rays = [_ray(cx, cy, a, 0, r * (1.0 if k % 2 == 0 else 0.6), 2.2, 0.4) for k, a in enumerate(range(0, 360, 30))]
        w += [D(cx, cy, r * 0.3, r * 0.3)] + rays
        c += [D(cx, cy, r * 0.6, r * 0.6)] + [S(it[1], [h + 2 for h in it[2]]) for it in rays]
    elif f in (804, 806, 807, 808, 809):
        cx, cy = (307.5, 129) if f <= 806 else (308, 128)
        r0, r1, hw = {804: (6, 16, 1.4), 806: (8, 18, 1.4), 807: (13, 21, 1.1), 808: (18, 23, 1.0),
                      809: (21, 25, 0.8)}[f]
        for k, a in enumerate(range(0, 360, 24)):
            j = (k % 3) * 1.5
            w.append(_ray(cx, cy, a, r0 + j, r1 + j, hw, hw * 0.6))
        if f <= 806:
            c.append(D(cx, cy, r1 - 2, r1 - 2))
            c.append(HD(cx, cy, 4, 4))
    return w, c


DRAWINGS = []          # cyan: rims, glows, crackles, bolt
DRAWINGS_shards = []   # white outlines of the rock shards
DRAWINGS_white = []    # ship, bullets, white cores
for f in FR:
    sh, wh, cy = [], [], []
    a = _lerp(A_KEYS, f)
    if a is not None:
        sh += _outline(a, 0.9)
    b = _lerp(B_KEYS, f)
    if b is not None:
        sh += _outline(b, 0.6)
    c = _c(f)
    if c is not None:
        sh += _outline(c, 0.9)
    d = _lerp(D_KEYS, f)
    if d is not None:
        sh += _outline(d, 0.4 if f >= 801 else 0.6)
    s = _lerp(SHIP, f)
    if s is not None:
        wh.append(_solid(s))
    if f in BULLET_B:
        wh.append(_dash(*BULLET_B[f], -87, -30, 7, 0.9))
    if f in (721, 722, 723):
        wh.append(D(56, 116, 1.8, 1.8))
    if f in BULLET_A:
        wh.append(_dash(*BULLET_A[f], -16, -11.5, 7, 0.9))
    w2, c2 = _ring_burst(f)
    w3, c3 = _star_burst(f)
    w4, c4 = _bolt(f)
    wh += w2 + w3 + w4
    cy += c2 + c3 + c4 + _crackle(f)
    DRAWINGS.append(cy)
    DRAWINGS_shards.append(sh)
    DRAWINGS_white.append(wh)

COLOURS = {"DRAWINGS": "#22d6e2", "DRAWINGS_shards": "#ffffff", "DRAWINGS_white": "#ffffff"}
STYLE = "flat"
GLOW = ("#14c4d8", 10, 0.7)
