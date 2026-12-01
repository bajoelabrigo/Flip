"""22809113 E06 (Energía: cuerdas brillantes -- over the guitar neck footage, five pulses of cyan light run along the
strings: each starts as one or two bright white wedges at the nut (right), shoots left along the strings as long white
beams in a cyan haze, lights a small crackle of zigzags where it reaches the fingers, then leaves only a fading blue
haze over the fingers and goes out; 20.23-21.73. The footage loops and the same 40 drawings run again from 21.83 to
23.13 (a repeat: the same numbers, not redrawn), then the cut to the next shot), drawing by drawing: 89 drawings
(20.2333 s on, every frame of the original). Read by eye off the grid and written by hand. White core list (wedges and
beams) in front of a cyan rim list (the core widened by 2 px); behind them a see-through cyan haze list
(DRAWINGS_haze, OPACITY_haze); cyan halo = GLOW. --box 0,100,400,260. The footage is not drawn. Sim px.

STATUS: drawn, overlay-checked (red outline) on every drawing of the first pass; the repeat reuses them.
Frames: 20.2333-21.8000 (48 drawings, gaps as empty entries), 21.8333-23.1333 (the same 40 again), 23.1667 empty.
What happens: pulse 1 at 20.23 (one wedge, one beam), pulses 2-5 at 20.50, 20.83, 21.20, 21.50 (two wedges, two
beams, crackle at the fingers), each about 6 frames, with 3-5 empty frames between.
How drawn: wedges are filled outlines P (a sharp tip pointing left, the base on the nut); beams are tapered strokes,
thick at the nut and thin at the fingers; the crackle is short B zigzags; the haze is one soft outline P per drawing.
What is checked: each drawing's outline against its own frame (ref_overlay, --box 0,100,400,260, scale 1.28).
Not captured: the haze is a flat see-through tint, not the real soft falloff; the faint hair-thin cyan lines left on
the other strings while the haze fades are not drawn; the wedges follow the camera move only per drawing."""


def S(pts, hws):
    return ("s", pts, hws)


def D(cx, cy, rx, ry, ang=0.0):
    return ("d", cx, cy, rx, ry, ang)


def P(outline):
    return ("p", outline)


def B(pts, w=0.6, a=0.3, b=0.3):
    """a thin arc: centre line, half-width w, tapered ends"""
    return S(pts, [a] + [w] * (len(pts) - 2) + [b])


def WEDGE(tip, top, bot):
    """a bright wedge on the nut: sharp tip at the left, base (top..bot) on the right"""
    mx = (tip[0] + top[0]) / 2
    return P([tip, (mx, (tip[1] + top[1]) / 2 + 1), top, bot, (mx, (tip[1] + bot[1]) / 2 - 1)])


def BEAM(p0, p1, w0=0.6, w1=3.0):
    """a beam along a string: thin at the left end p0, thick at the nut p1"""
    xm, ym = (p0[0] + p1[0]) / 2, (p0[1] + p1[1]) / 2
    return S([p0, (xm, ym), p1], [w0, (w0 + w1) / 2, w1])


def ZZ(x, y):
    """the crackle where a beam reaches the fingers: three short zigzags round (x, y)"""
    return [B([(x - 10, y - 25), (x - 2, y - 12), (x - 10, y), (x - 2, y + 12)], 0.6),
            B([(x + 12, y - 22), (x + 20, y - 8), (x + 12, y + 6)], 0.6),
            B([(x - 5, y + 18), (x + 5, y + 28), (x - 3, y + 38)], 0.5)]


TIMES = [round(20.0 + f / 30.0, 4) for f in range(7, 55)] + [round(21.0 + f / 30.0, 4) for f in range(25, 66)]

# first pass, read off the frames: (core, haze) per drawing
_PASS = [
    # 0 20.23 pulse 1: a wedge on the nut
    ([WEDGE((232, 158), (300, 138), (300, 172))],
     [P([(215, 160), (250, 140), (310, 128), (312, 195), (260, 185)])]),
    # 1 20.27
    ([WEDGE((235, 152), (300, 138), (300, 165))],
     [P([(220, 150), (300, 120), (310, 120), (310, 255), (240, 255), (225, 200)])]),
    # 2 20.30 it shoots left as a beam
    ([BEAM((150, 178), (300, 160), 0.3, 3.5)],
     [P([(140, 175), (180, 150), (240, 125), (310, 118), (312, 260), (200, 260), (150, 220)])]),
    # 3 20.33 it reaches the fingers
    ([S([(100, 182), (150, 178), (200, 174), (250, 170), (310, 165)], [1, 2.2, 2, 1.8, 1.5]), D(105, 182, 4, 3),
      B([(120, 200), (200, 193), (300, 185)], 0.4)],
     [P([(85, 185), (110, 150), (160, 130), (240, 118), (310, 115), (312, 255), (180, 262), (110, 240)])]),
    # 4 20.37
    ([S([(100, 172), (150, 168), (200, 165), (250, 162), (285, 160)], [0.8, 1.8, 1.6, 1.2, 0.4])],
     [P([(90, 170), (110, 120), (160, 105), (230, 110), (240, 200), (160, 215), (100, 205)])]),
    # 5 20.40 only the haze over the fingers
    ([B([(100, 180), (160, 175)], 0.4)],
     [P([(95, 165), (110, 115), (150, 110), (165, 160), (155, 225), (110, 220)])]),
    # 6 20.43
    ([],
     [P([(100, 160), (112, 122), (145, 120), (152, 160), (145, 200), (108, 200)])]),
    # 7 20.47 out
    ([], []),
    # 8 20.50 pulse 2: a wedge on the nut
    ([WEDGE((222, 180), (300, 162), (300, 192))],
     [P([(215, 175), (260, 135), (310, 118), (312, 260), (250, 255), (225, 215)])]),
    # 9 20.53 two beams
    ([BEAM((160, 162), (300, 140), 0.5, 3), BEAM((165, 195), (300, 190), 0.5, 3)],
     [P([(150, 170), (200, 135), (310, 118), (312, 260), (200, 260), (155, 215)])]),
    # 10 20.57 they reach the fingers: crackle
    ([BEAM((105, 188), (282, 140), 1, 1.8), BEAM((100, 210), (285, 206), 1, 1.8)] + ZZ(105, 195),
     [P([(80, 190), (100, 145), (160, 125), (240, 118), (300, 118), (302, 255), (180, 262), (90, 245)])]),
    # 11 20.60
    ([BEAM((108, 186), (280, 140), 1, 1.8), BEAM((100, 200), (280, 198), 1, 1.8)] + ZZ(108, 192),
     [P([(80, 190), (100, 140), (160, 120), (240, 118), (300, 118), (302, 255), (180, 262), (90, 245)])]),
    # 12 20.63
    ([BEAM((110, 180), (270, 140), 0.8, 1.5), BEAM((95, 197), (285, 195), 0.8, 1.5)] + ZZ(110, 190),
     [P([(78, 190), (95, 130), (150, 110), (200, 115), (205, 200), (180, 262), (95, 255)])]),
    # 13 20.67 haze over the fingers
    ([B([(100, 185), (220, 180)], 0.4)],
     [P([(88, 190), (100, 125), (150, 110), (205, 120), (210, 200), (170, 258), (100, 255)])]),
    # 14 20.70 out
    ([], []),
    # 15 20.73
    ([], []),
    # 16 20.77
    ([], []),
    # 17 20.80
    ([], []),
    # 18 20.83 pulse 3: two wedges
    ([WEDGE((225, 160), (285, 140), (285, 175)), WEDGE((225, 218), (285, 190), (285, 235))],
     [P([(215, 165), (250, 135), (300, 118), (302, 255), (250, 250), (220, 220)])]),
    # 19 20.87 two beams
    ([BEAM((140, 175), (280, 155), 0.6, 4), BEAM((140, 195), (280, 215), 0.6, 4)],
     [P([(130, 185), (170, 140), (240, 122), (295, 118), (297, 258), (200, 260), (135, 225)])]),
    # 20 20.90 crackle at the fingers
    ([BEAM((95, 183), (282, 160), 1, 3), BEAM((100, 198), (282, 212), 1, 3)] + ZZ(105, 195),
     [P([(75, 195), (95, 140), (160, 120), (240, 118), (295, 118), (297, 258), (180, 262), (85, 250)])]),
    # 21 20.93
    ([BEAM((95, 190), (282, 166), 1, 2.5), BEAM((95, 200), (282, 216), 1, 2.5)] + ZZ(100, 200),
     [P([(75, 200), (95, 140), (160, 122), (240, 120), (295, 120), (297, 258), (180, 262), (85, 250)])]),
    # 22 20.97
    ([BEAM((90, 190), (280, 160), 0.8, 1.6), BEAM((95, 205), (280, 230), 0.8, 1.6)] + ZZ(105, 195),
     [P([(70, 195), (85, 135), (140, 120), (165, 140), (165, 230), (140, 260), (80, 255)])]),
    # 23 21.00 haze over the fingers
    ([B([(95, 195), (190, 190)], 0.4)],
     [P([(80, 195), (90, 135), (140, 120), (152, 160), (150, 240), (130, 260), (85, 255)])]),
    # 24 21.03 out
    ([], []),
    # 25 21.07
    ([], []),
    # 26 21.10
    ([], []),
    # 27 21.13
    ([], []),
    # 28 21.17
    ([], []),
    # 29 21.20 pulse 4: a wedge low on the nut
    ([WEDGE((235, 205), (295, 195), (295, 215))],
     [P([(228, 200), (260, 182), (300, 178), (302, 260), (240, 260)])]),
    # 30 21.23 two beams
    ([BEAM((150, 198), (295, 208), 0.6, 3), BEAM((155, 225), (290, 250), 0.6, 3)],
     [P([(145, 200), (190, 182), (300, 178), (302, 260), (160, 260)])]),
    # 31 21.27
    ([BEAM((150, 200), (295, 210), 0.6, 3), BEAM((150, 230), (295, 255), 0.6, 3)],
     [P([(145, 205), (190, 182), (300, 178), (302, 260), (160, 260)])]),
    # 32 21.30 crackle at the fingers
    ([BEAM((100, 196), (295, 196), 1, 2.5), BEAM((105, 210), (285, 240), 1, 2.5)] + ZZ(115, 215),
     [P([(80, 210), (100, 175), (180, 170), (300, 172), (302, 260), (90, 260)])]),
    # 33 21.33
    ([BEAM((110, 186), (290, 186), 0.8, 1.6), BEAM((110, 205), (270, 250), 0.8, 1.6)] + ZZ(120, 195),
     [P([(80, 195), (95, 125), (150, 118), (185, 150), (180, 240), (150, 260), (85, 258)])]),
    # 34 21.37 haze over the fingers
    ([],
     [P([(90, 195), (100, 135), (150, 128), (162, 170), (158, 245), (130, 260), (92, 255)])]),
    # 35 21.40 out
    ([], []),
    # 36 21.43
    ([], []),
    # 37 21.47
    ([], []),
    # 38 21.50 pulse 5: two wedges
    ([WEDGE((230, 163), (295, 150), (295, 172)), WEDGE((230, 195), (295, 182), (295, 208))],
     [P([(222, 175), (260, 145), (300, 130), (302, 250), (250, 240), (225, 205)])]),
    # 39 21.53 two beams
    ([BEAM((150, 175), (295, 165), 0.6, 3), BEAM((150, 190), (295, 205), 0.6, 3)],
     [P([(140, 180), (180, 145), (300, 128), (302, 255), (200, 255), (145, 215)])]),
    # 40 21.57 crackle at the fingers
    ([BEAM((100, 185), (290, 160), 1, 3), BEAM((100, 192), (290, 195), 1, 3)] + ZZ(110, 185),
     [P([(80, 190), (95, 140), (160, 120), (240, 118), (300, 118), (302, 250), (180, 258), (90, 245)])]),
    # 41 21.60
    ([BEAM((100, 190), (295, 163), 1, 3), BEAM((100, 200), (290, 190), 1, 3)] + ZZ(110, 190),
     [P([(80, 195), (95, 140), (160, 120), (240, 118), (300, 118), (302, 250), (180, 258), (90, 245)])]),
    # 42 21.63
    ([BEAM((110, 175), (295, 155), 0.8, 1.8), BEAM((110, 187), (275, 185), 0.8, 1.8)] + ZZ(120, 180),
     [P([(85, 180), (95, 115), (150, 108), (175, 140), (170, 225), (100, 232)])]),
    # 43 21.67 haze over the fingers
    ([B([(110, 180), (200, 178)], 0.4)],
     [P([(88, 185), (95, 115), (150, 108), (172, 150), (168, 255), (100, 258)])]),
    # 44 21.70 out
    ([], []),
    # 45 21.73
    ([], []),
    # 46 21.77
    ([], []),
    # 47 21.80
    ([], []),
]

# the footage loops at 21.83: the same 40 drawings again (a repeat, not redrawn), then the cut at 23.17
_ALL = _PASS + _PASS[:40] + [([], [])]

DRAWINGS_core = [c for c, _ in _ALL]
DRAWINGS_haze = [h for _, h in _ALL]


def _rim(items, by=2.0):
    out = []
    for it in items:
        if it[0] == "s":
            out.append(("s", it[1], [w + by for w in it[2]]))
        elif it[0] == "d":
            out.append(("d", it[1], it[2], it[3] + by, it[4] + by, it[5]))
        else:
            out.append(it)
    return out


DRAWINGS = [_rim(d) for d in DRAWINGS_core]

COLOURS = {"DRAWINGS_haze": "#3fd2ee", "DRAWINGS": "#2ad8e8", "DRAWINGS_core": "#f6ffff"}
OPACITY_haze = 0.4
GLOW_haze = ("#18c8e0", 14, 0.35)
STYLE = "flat"
GLOW = ("#18c8e0", 10, 0.55)
