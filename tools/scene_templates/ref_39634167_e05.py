"""39634167 E05 (Título: cúpula que sube y cae en corona, cuarto), drawing by drawing, read by eye off the grid and
written by hand. Sim px. --box 100,100,500,256. 30 fps, on twos: 14 entries (FRAMES 452-464 every 2, 470-480 every 2,
gone at 482); the full dome is held 464-469.
STATUS: done -- read at 1.3-2.5x grid crops (the smooth domes at 1.3x), each drawing checked with the red outline on its
frame (g.py OUT=1); accepted at about +-5 px.
What happens: a flat pale-cyan sliver on the floor (452, (322,231) 29x6), 454-462 it swells into a DOME (DOME():
left/right x, top y, where the sides stop being upright, base y; 454 x 272-378 top 172 -> 462 x 230-418 top 117), held
464-469 (x 228-417, top 116, base 243); 470 footage holes open in its top round «KID» with teal patches round them;
472 it has collapsed into a flat CROWN RING on the floor (x 212-437, y 214-250) with upright spikes; 474-476 the ring
spreads outward (x ~173-480) and breaks into dashes; 478-480 specks; gone at 482.
Lists (back to front): DRAWINGS (#b4fcf8, the pale cyan), DRAWINGS_dark (#3ec8c8, the teal patches). The footage hole
at 470 is cut from both lists.
Text (TITLES, behind the liquid): «KIDS» pale cyan #c8f4f8 and «ZONE» pale yellow #ffe08a, Amatic SC 700 (size_px = cap
height x 1.46, the rule checked on E01 in the window), centres (320,158.5) and (320,207.5), caps ~43 sim px; each with a
dark #221a14 shadow 2.5 px down-right drawn first. t_in 15.6667 / 15.70 (470/471), held to the cut at 17.1333.
Not captured: the thin fragmented top rim of the dome at 470 (one outline with one hole), the exact lumpy teal shapes,
the scatter of dashes at 474-480 (simplified to the main strokes), the tiny specks under ~1 px.
TITLE AUDIT (2026-12-03): the source promo's own English sample text («KIDS / ZONE») is not copied: the titles say
«ZONA / NIÑOS» (Spanish sample text the user edits) at the same place; sizes and letter positions refitted to the old
line widths (measured with PIL on the same font). Everything above about the text describes the reference."""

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





FRAMES = [452, 454, 456, 458, 460, 462, 464, 470, 472, 474, 476, 478, 480, 482]
TIMES = [round(f / 30.0, 4) for f in FRAMES]


def DOME(x0, x1, top, side, base):
    """A dome as read: left and right x, top y, the y where the sides stop being upright, the base (lowest) y."""
    cx, w = (x0 + x1) / 2.0, (x1 - x0) / 2.0
    pts = []
    for k in range(0, 13):          # the cap, left side round over the top to the right side
        a = math.pi * (1 - k / 12.0)
        pts.append((cx + w * math.cos(a), side - (side - top) * math.sin(a) ** 0.85))
    pts += [(x1 - 1, side + (base - side) * 0.6), (x1 - w * 0.2, base - 1), (cx, base), (x0 + w * 0.2, base - 1),
            (x0 + 1, side + (base - side) * 0.6)]
    return P([(round(x, 1), round(y, 1)) for x, y in pts])


_D = {
    # (452) a flat pale-cyan sliver on the floor
    452: [D(322, 231.5, 29, 6)],
    # (454) it has swollen into a small dome
    454: [DOME(272, 378, 172, 226, 241)],
    # (456)
    456: [DOME(239, 403, 133, 223, 240)],
    # (458)
    458: [DOME(232, 410, 122, 224, 242)],
    # (460)
    460: [DOME(232, 416, 121, 223, 241)],
    # (462)
    462: [DOME(230, 418, 117, 223, 242)],
    # (464) the full dome, held to 469
    464: [DOME(228, 417, 116, 223, 243)],
    # (470) holes open in the top, «KID» shows through, teal patches round them
    470: [P([(222, 176), (224, 196), (228, 220), (244, 232), (280, 242), (340, 246), (388, 242), (408, 228),
             (416, 204), (416, 180), (408, 156), (400, 140), (388, 132), (372, 122), (360, 116), (340, 110),
             (316, 108), (300, 112), (280, 116), (264, 120), (250, 128), (244, 140), (232, 154)])],
    # (472) collapsed into a flat crown ring on the floor, spikes up
    472: [P([(212, 222), (225, 216), (250, 214), (280, 215), (320, 216), (360, 215), (400, 214), (425, 214),
             (437, 220), (430, 232), (405, 241), (367, 248), (319, 250), (271, 246), (229, 239), (215, 231)]),
          HP([(250, 226), (270, 222), (320, 222), (370, 222), (400, 225), (392, 234), (360, 240), (320, 242),
              (280, 240), (258, 234)]),
          S([(343, 238), (343, 232), (343, 227)], [3, 2.5, 1.5]),
          S([(243, 216), (243, 205), (243, 197)], [3, 2.5, 2.5]), S([(290, 216), (290, 205)], [2, 1.5]),
          S([(405, 216), (405, 205)], [2.5, 1.5]), S([(436, 214), (434, 205), (433, 198)], [3, 2.5, 1.5])],
    # (474) the ring spreads outward and breaks into dashes
    474: [S([(173, 232), (192, 225), (215, 221)], [1.5, 3, 1.5]),
          S([(177, 236), (208, 244), (254, 248), (285, 252)], [1.5, 2.5, 2.5, 1]),
          S([(215, 232), (235, 234), (254, 235)], [1, 2, 1]),
          S([(438, 209), (470, 215), (480, 225), (470, 235)], [1.5, 3, 3, 1.5]),
          S([(369, 225), (415, 221), (438, 217)], [1, 2.5, 1.5]),
          S([(331, 248), (392, 240), (438, 232)], [1, 2, 1])],
    # (476)
    476: [S([(185, 222), (175, 230), (178, 238)], [1, 2, 1]), S([(215, 218), (203, 224), (205, 230)], [1, 2, 1]),
          S([(223, 248), (254, 246)], [1, 1.5]), S([(285, 249), (308, 249)], [1, 1.5]),
          S([(423, 230), (446, 238)], [1.5, 1]), S([(454, 218), (457, 228), (452, 238)], [1, 2, 1])],
    # (478) only specks round the ring
    478: [S([(175, 230), (172, 236)], [1.5, 1]), D(196, 228, 2, 1.5), D(215, 243, 2.5, 1.2), D(446, 239, 2.5, 1.2),
          S([(462, 225), (463, 232)], [1.5, 1])],
    # (480) the last specks
    480: [D(173, 233, 1.5, 2), D(200, 237, 2, 1), D(235, 245, 1.5, 1), D(412, 237, 2, 1), D(450, 229, 1.2, 2)],
    # (482) gone
}
_HOLE470 = HP([(244, 160), (252, 148), (262, 136), (276, 126), (292, 120), (312, 118), (334, 120), (352, 125),
               (366, 132), (372, 142), (364, 154), (356, 170), (346, 184), (326, 190), (300, 190), (284, 186),
               (266, 180), (252, 176)])
_D[470].append(_HOLE470)
_K = {
    470: [P([(345, 118), (370, 120), (390, 132), (402, 150), (408, 175), (400, 195), (380, 205), (355, 205),
             (340, 212), (310, 212), (290, 205), (275, 195), (258, 195), (244, 190), (238, 178), (250, 175),
             (270, 182), (290, 190), (330, 190), (350, 178), (362, 150)]), _HOLE470],
    472: [S([(286, 220), (305, 219), (324, 220)], [1.5, 3, 1.5]), S([(352, 220), (376, 219), (400, 220)], [1.5, 3, 1.5]),
          S([(234, 217), (232, 210), (230, 205)], [2.5, 2, 1.5]), S([(369, 215), (369, 205)], [2.5, 1.5])],
    474: [S([(231, 223), (250, 221), (269, 224)], [1, 2, 1]), S([(354, 220), (380, 219), (408, 220)], [1, 2, 1])],
    476: [S([(231, 222), (254, 222)], [1, 1.5]), S([(354, 230), (392, 230)], [1, 1.5])],
    478: [D(404, 220, 2, 1)],
}
DRAWINGS = [_D.get(f, []) for f in FRAMES]
DRAWINGS_dark = [_K.get(f, []) for f in FRAMES]

ORDER = ["DRAWINGS", "DRAWINGS_dark"]   # back to front
COLOURS = {"DRAWINGS": "#b4fcf8", "DRAWINGS_dark": "#3ec8c8"}
STYLE = "flat"


# The two lines sit behind the liquid (seen through the opening dome). Shadow first, then the letters. Amatic SC 700,
# size_px = cap height x 1.46 (checked in the window on E01).
_T = [("ZONA", 320, 158.5, 59.8, 15.6667, "#c8f4f8"), ("NIÑOS", 320, 207.5, 47.2, 15.70, "#ffe08a")]
TITLES = []
for _txt, _cx, _cy, _sz, _tin, _col in _T:
    TITLES.append({"text": _txt, "cx": _cx + 2.5, "cy": _cy + 2.5, "size_px": _sz, "colour": "#221a14", "t_in": _tin,
                   "t_out": 17.1333, "font": "Amatic SC", "weight": 700})
    TITLES.append({"text": _txt, "cx": _cx, "cy": _cy, "size_px": _sz, "colour": _col, "t_in": _tin,
                   "t_out": 17.1333, "font": "Amatic SC", "weight": 700})

# Weight (second pass 2026-12-02): the reference letters' strokes are ~0.10 em thick (stems measured on 3.5-4x crops of
# E01 and E04), Amatic SC 700's are 0.052 em, so it read too thin: every TITLE (letters and shadow) gets an outside
# stroke in its own colour of 0.026 x the old size (sim px) and the size drops to 0.93x, which keeps the cap height.
for _t in TITLES:
    _s0 = _t["size_px"]
    _t["size_px"] = round(_s0 * 0.93, 2)
    _t["stroke"] = (round(_s0 * 0.0773, 2), _t["colour"])
