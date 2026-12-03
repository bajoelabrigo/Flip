"""52923002 E02 (Titulo liquido: relleno turquesa «VIBE», middle pane of the split screen), drawing by drawing, read by
eye off the grid and written by hand. Sim px. --box 250,10,390,100. 30 fps; video 16.60-21.67 s (frames 498-650).
STATUS: done -- 39 entries: the entrance 498-554 (498-512 every 2-3 frames while the dash and the ellipse are tiny,
514-554 on twos), empty 555-617 (the teal letters hold alone), the exit 618-648 on twos/threes, empty at 650. Read at
2-4x grid crops (scratch ti-52923002/e01), checked with the red outline on the reference at 512, 516, 524, 534, 620,
628; accepted at about +-4 px.
What happens: 498 a tiny white dash at (318-322, 73); 501-512 it opens into a thin outlined ellipse (x 286-352) with
small curls at both ends; 514 the outline stretches into the outlined letters VIBE (a tail off the V, a point off the
E); 516-521 the outlined letters settle, rings flicked off on the left; 522-527 they fill white from the bottom with
a splashy surface; 528 white letters, white drops sprayed up; 530-539 the teal rises from the bottom of the letters,
white and teal drops thrown up to y ~35; 540-554 the drops float and shrink. Exit: 618-625 white comes up from the
bottom of the letters, pushing the teal up and off them in drops; 626 white letters; 628-631 the letters break from
below (only their tops left); 632-648 white and teal drops float up and shrink; gone 650.
Corrections to the LIST: the outline does not fill «in horizontal strips»: it fills white from the bottom (522-527);
on exit the teal does not drain down: white rises from the bottom and the teal goes up (618-625); the drops are gone
by 555 (not 558).
Lists: DRAWINGS (white #ffffff: dash, outline, white fill, white drops, the letters' white remains), DRAWINGS_teal
(#44e8dc: the teal fill and teal drops; in front). STYLE flat. The letter shapes (_V _I _B _E, read at 3.5x on frame
580) are typed once; each frame's fill is that shape cut at the level read by eye on that frame (_fill), and the
outline frames use them scaled by the amount read on that frame (_outline).
Text (TITLES): «VIBE», Montserrat Black (900) 42 px (cap height 29-30 sim, caps y 58-88, cy 73), one TITLE per
letter and phase (12): white 528-540, teal 540-618 (the reference's word-wide mint #5cffd3 -> cyan #36e3f5
left-to-right gradient: each letter its own piece of it, the teal liquid GRADIENT_teal), white 618-628. Centres V 284, I 311.5, B 335, E 362 (the word fits x 265-373).
Not captured: the outline's exact shapes while it grows (504-514 drawn as a ring and stretched letters);
the splashy, wavy fill surfaces (a straight level per letter); the letters' jagged break-up edges (628-631); odd
frames (held on twos); specks under ~1 px.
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


# The letters' shapes, read by eye at 3.5x on the hold frame 580 (caps y 58-88): V, I, B (with its two counters), E.
_V = [(265.5, 58), (277, 58), (283.5, 76), (290, 58), (301.5, 58), (289.5, 88), (277.5, 88)]
_I = [(304, 58), (318.5, 58), (318.5, 88), (304, 88)]
_B = [(321, 58), (337, 58), (343, 60), (346, 65), (345.5, 70), (342, 72.5), (346.5, 76), (347.5, 82), (344, 86.5),
      (337, 88), (321, 88)]
_BH = [[(331, 64), (336, 64), (337.5, 67), (336, 69.5), (331, 69.5)],
       [(331, 76), (337, 76), (338.5, 79), (337, 82), (331, 82)]]
_E = [(350, 58), (372, 58), (372, 65), (360.5, 65), (360.5, 69.5), (370, 69.5), (370, 76), (360.5, 76), (360.5, 81),
      (373, 81), (373, 88), (350, 88)]
_LET = {"V": _V, "I": _I, "B": _B, "E": _E}


def _clip(poly, lv, below):
    """The part of a letter below (or above) the level lv (a straight surface; Sutherland-Hodgman on our own numbers)."""
    ins = (lambda p: p[1] >= lv) if below else (lambda p: p[1] <= lv)
    out = []
    for k in range(len(poly)):
        a, b = poly[k - 1], poly[k]
        if ins(b):
            if not ins(a):
                t = (lv - a[1]) / (b[1] - a[1])
                out.append((a[0] + t * (b[0] - a[0]), lv))
            out.append(b)
        elif ins(a):
            t = (lv - a[1]) / (b[1] - a[1])
            out.append((a[0] + t * (b[0] - a[0]), lv))
    return out


def _fill(levels, below=True):
    """Liquid filling each letter below (or, below=False, above) its level: {letter: level}."""
    r = []
    for c, lv in levels.items():
        q = _clip(_LET[c], lv, below)
        if len(q) >= 3:
            r.append(P(q))
        if c == "B":
            for h in _BH:
                q = _clip(h, lv, below)
                if len(q) >= 3:
                    r.append(HP(q))
    return r


def _outline(s=1.0, dx=0.0, hw=0.6, sx=None):
    """The thin white outline of the four letters, scaled about (319, 73) (sx: horizontal scale) and moved dx."""
    sx = s if sx is None else sx
    r = []
    for poly in [_V, _I, _B, _E] + _BH:
        q = [(round(319 + (x - 319) * sx + dx, 1), round(73 + (y - 73) * s, 1)) for x, y in poly]
        r.append(S(q + [q[0]], [hw] * (len(q) + 1)))
    return r


_W = {   # white: the dash, the outline, the white fill, the white drops and the letters' white remains
    # 498 a tiny white dash
    498: [S([(318, 73), (322, 73)], [0.7, 0.7])],
    501: [S([(316.5, 74), (326, 74)], [0.9, 0.9])],
    # 504-512 it opens into a flat outlined ellipse (the squashed outline of the word)
    504: [S([(315, 75), (319, 73.5), (327, 73.5), (331, 75), (327, 76.5), (319, 76.5), (315, 75)], [0.6] * 7)],
    507: [S([(309, 76), (316, 72.5), (330, 72), (339, 75), (332, 79), (316, 79.5), (309, 76)], [0.6] * 7),
          S([(318, 73), (318, 79)], [0.5, 0.5]), S([(328, 72.5), (328, 79)], [0.5, 0.5])],
    510: [S([(300, 76), (310, 71), (325, 70), (340, 72), (344, 76), (335, 81), (318, 82), (304, 80), (300, 76)],
            [0.6] * 9), S([(314, 71.5), (314, 81)], [0.5, 0.5]), S([(330, 71), (330, 81)], [0.5, 0.5])],
    512: [S([(286, 73), (300, 66), (318, 62), (336, 64), (352, 72), (336, 81), (318, 84), (300, 81), (286, 73)],
            [0.6] * 9),
          S([(290, 71), (285, 70), (283, 73), (285, 76), (290, 75)], [0.5] * 5),
          S([(350, 70), (356, 70), (358, 73), (355, 76), (350, 75)], [0.5] * 5)],
    # 514 the outline stretches into the letters (V with a tail to the left, the E with a pointed end)
    514: _outline(1.05, -2, sx=1.18) + [S([(262, 70), (256, 72), (251, 74), (254, 78), (262, 77)], [0.5] * 5),
                                        S([(374, 66), (384, 73), (374, 81)], [0.5] * 3)],
    # 516-521 the outlined letters, a little larger than the filled ones, a few rings flicked off on the left
    516: _outline(1.08, -3),
    518: _outline(1.05, -2) + [S([(258, 63), (261, 61), (263, 64), (260, 66), (258, 63)], [0.5] * 5),
                               S([(256, 74), (259, 72), (261, 75), (258, 77), (256, 74)], [0.5] * 5)],
    520: _outline(1.03, -1) + [D(258, 68, 1, 1), D(257, 78, 1, 1)],
    # 522-527 the letters fill white from the bottom (splashy surface, drops thrown up)
    522: _outline(1.02) + _fill({"V": 81, "B": 83, "E": 83}),
    524: _outline(1.02) + _fill({"V": 72, "I": 80, "B": 70, "E": 75}) + [D(311, 60, 2, 2), D(343, 62, 1.5, 1.5)],
    526: _outline(1.01) + _fill({"V": 61, "I": 62, "B": 60, "E": 62}) + [D(312, 55, 2, 2.5), D(335, 55, 2, 2),
                                                                          D(366, 57, 1.5, 1.5)],
    # 528-539 the letters are white (TITLES); white drops sprayed up over them, the teal rises (other list)
    528: [D(312.5, 52.5, 2.5, 2.5), D(333.5, 53.5, 2, 2), D(360, 57.5, 2, 2), D(370, 54.5, 2, 2)],
    530: [D(311, 52.5, 2.5, 2.5), D(327.5, 51, 2, 2), D(368.5, 53.5, 2, 2), D(338.5, 48.5, 1.5, 1.5)],
    532: [D(270, 56, 2.5, 2.5), D(309, 48, 3.5, 3.5), D(335, 56, 2, 2), D(366, 48, 2, 2)],
    534: [D(268.5, 51, 2, 2), D(309.5, 42, 3, 3), D(328.5, 52, 2, 2), D(369.5, 48, 2, 2)],
    536: [D(312, 43, 3.5, 3.5), D(366, 47, 2.5, 2.5), D(268, 49, 2, 2), D(342, 57, 2.5, 2.5), D(309, 52, 1.5, 1.5)],
    538: [D(313.5, 42, 3, 3), D(267, 46, 1.5, 1.5), D(343.5, 47, 2.5, 2.5), D(367.5, 45, 2, 2),
          S([(352, 59), (362, 58), (370, 59)], [1.5, 1.5, 1])],
    540: [D(313.5, 40, 3, 3), D(345, 52.5, 2.5, 2.5), D(266, 44.5, 1.5, 1.5)],
    542: [D(266, 45, 1.5, 1.5), D(315, 36.5, 1.5, 1.5), D(349.5, 47.5, 3, 3.5), D(366, 43.5, 1.5, 1.5)],
    546: [D(313.5, 33.5, 1, 1), D(351, 43.5, 2, 2), D(346.5, 49.5, 1.5, 1.5)],
    550: [D(351, 39.5, 1, 1)],
    554: [],
    # 555-617 hold: the teal letters alone
    # 618-627 exit: white comes up from the bottom of the letters (TITLES), the teal is left on top (other list)
    # 628-631 the white letters break up from below: only their tops are left, dripping bits
    628: _fill({"V": 70, "I": 66, "B": 72, "E": 86}, below=False) + [D(310, 54, 2.5, 2.5)],
    630: _fill({"V": 65, "I": 64, "B": 66, "E": 65}, below=False) + [D(311, 49, 3, 3), D(337.5, 55, 2.5, 2.5),
                                                                     D(328.5, 80, 2.5, 2.5), D(268.5, 56.5, 2, 2)],
    # 632-648 white and teal drops float up and shrink
    632: [D(311.5, 46, 3.5, 3.5), D(269, 52.5, 2, 2), D(334, 53.5, 3, 3), D(367.5, 48.5, 2.5, 2.5), D(342.5, 60, 2, 2),
          S([(354, 58.5), (361, 58.5)], [1, 1]), D(309, 54.5, 1.5, 1.5)],
    634: [D(313.5, 43.5, 3, 3), D(268.5, 48.5, 2, 2), D(341, 57, 3, 3), D(333.5, 52.5, 2, 2), D(367.5, 46.5, 2, 2)],
    637: [D(267.5, 46.5, 2, 2), D(314, 40, 2.5, 2.5), D(345, 54, 3.5, 3.5), D(366, 46, 2, 2), D(335, 52.5, 1, 1),
          D(332.5, 49, 1, 1)],
    640: [D(267, 46, 1.5, 1.5), D(313.5, 38.5, 2, 2), D(349.5, 49, 3, 3), D(366, 44, 1.5, 1.5), D(345, 54, 1.5, 1.5),
          D(333.5, 47.5, 1, 1)],
    643: [D(266.5, 43.5, 1.2, 1.2), D(314, 36, 1.5, 1.5), D(351.5, 45, 2.5, 2.5), D(366, 42, 1.2, 1.2),
          D(346.5, 52, 1, 1)],
    646: [D(352.5, 42.5, 1.5, 1.5), D(347.5, 52, 1, 1), D(266.5, 41.5, 1, 1)],
    648: [D(353, 41, 1, 1)],
    # 650 gone
    650: [],
}

_T = {   # teal: the fill that rises in the white letters, the teal drops, the teal tops left at the exit
    530: _fill({"V": 86, "I": 88, "B": 85, "E": 86}),
    532: _fill({"V": 83, "I": 86, "B": 81, "E": 84}) + [D(371.5, 62, 1.5, 1.5)],
    534: _fill({"V": 79, "I": 82, "B": 77, "E": 80}) + [D(276, 59.5, 1.5, 1.5)],
    536: _fill({"V": 67, "I": 74, "B": 66, "E": 67}) + [D(275, 55, 2, 2), D(335, 52, 2.5, 2.5), D(375, 57, 1.5, 1.5)],
    538: _fill({"V": 61, "I": 61, "B": 61, "E": 62}) + [D(276, 54, 2, 2), D(305, 55, 2, 2), D(339, 54, 2, 2),
                                                        D(371, 57, 2, 2)],
    540: [D(276, 47.5, 2, 2), D(307, 53.5, 2.5, 2.5), D(332.5, 46, 3, 3), D(374, 53.5, 2.5, 2.5), D(347, 48, 1, 1)],
    542: [D(277.5, 47.5, 2.5, 2.5), D(331, 43.5, 3, 3), D(311, 52.5, 2, 2), D(343.5, 53.5, 2, 2), D(373.5, 52.5, 2, 2)],
    546: [D(278.5, 44.5, 1.5, 1.5), D(330, 39.5, 2.5, 2.5), D(299, 52, 3, 3), D(370, 54.5, 2, 2),
          D(335, 54.5, 1.5, 1.5)],
    550: [D(293.5, 47, 2, 2), D(304.5, 53.5, 1.5, 1.5), D(320, 43, 1, 1), D(330, 53, 1.5, 1.5), D(311, 52, 1, 1),
          D(344, 51, 1, 1)],
    554: [D(296, 45, 1, 1), D(331, 51, 1, 1)],
    618: _fill({"V": 84, "I": 88, "B": 86, "E": 86}, below=False),
    620: _fill({"V": 78, "I": 80, "B": 76, "E": 79}, below=False) + [D(267.5, 56, 2, 2), D(335, 56, 3, 3)],
    622: _fill({"V": 72, "I": 74, "B": 70, "E": 72}, below=False) + [D(268.5, 57.5, 1.5, 1.5),
                                                                    D(333.5, 52.5, 2.5, 3.5), D(371, 58.5, 1.5, 1.5)],
    624: _fill({"V": 64, "I": 66, "B": 61, "E": 64}, below=False) + [D(276.5, 52, 2, 2), D(305, 57, 1.5, 1.5),
                                                                    D(332.5, 48, 2.5, 2.5), D(374, 53, 2, 2)],
    626: [D(273.5, 51, 1.5, 1.5), D(296, 51, 1.5, 1.5), D(332.5, 46, 2.5, 2.5), D(313.5, 53, 1.5, 1.5),
          D(371, 57, 1.5, 1.5), D(341, 54.5, 1.5, 1.5)],
    628: [D(277.5, 47.5, 2, 2), D(331.5, 43.5, 3, 3), D(304, 56, 3, 3), D(375, 48.5, 2, 2), D(335, 52.5, 1.5, 1.5)],
    630: [D(278.5, 46, 2, 2), D(330, 42.5, 2.5, 2.5), D(299.5, 54, 3, 3), D(368.5, 50, 1.5, 1.5)],
    632: [D(297.5, 51, 3, 3), D(330, 40, 2.5, 2.5), D(277.5, 45, 1.5, 1.5), D(377.5, 46, 2, 2), D(302.5, 55, 2, 2)],
    634: [D(295, 48.5, 3, 3), D(330, 37.5, 1.5, 1.5), D(278.5, 43.5, 1.5, 1.5), D(378.5, 45, 2, 2),
          D(333, 85, 1.5, 1.5)],
    637: [D(292.5, 45, 2, 2), D(331, 35, 1, 1), D(377.5, 44, 1, 1)],
    640: [D(292.5, 42.5, 1.5, 1.5)],
    643: [],
}

FRAMES = sorted(set(_W) | set(_T))
TIMES = [round(f / 30.0, 4) for f in FRAMES]
DRAWINGS = [_W.get(f, []) for f in FRAMES]
DRAWINGS_teal = [_T.get(f, []) for f in FRAMES]
ORDER = ["DRAWINGS", "DRAWINGS_teal"]
COLOURS = {"DRAWINGS": "#ffffff", "DRAWINGS_teal": "#44e8dc"}
STYLE = "flat"
GRADIENT_teal = ([(0.0, "#5cffd3"), (1.0, "#36e3f5")], 0.0)   # mint at the left of the word to cyan at the right

# One TITLE per letter and phase (Montserrat Black 42: cap height 29-30 sim, caps y 58-88, cy 73; ink centres read at
# 3.5x on frame 580 and checked with the glyph outlines on the frame; the word's width fits, x 265-373):
# white 528-540 (the white fill done; the teal rises over it), teal 540-618 (the hold; the reference is a mint ->
# cyan gradient, one main colour here), white again 618-628 (the teal drains up and off it), then the letters break
# (their tops drawn as white liquid).
TITLES = []


def _mint(x):   # the word's left-to-right mint -> cyan gradient (x 265 -> 373) at x
    k = min(1.0, max(0.0, (x - 265) / 108.0))
    return "#%02x%02x%02x" % tuple(round(a + (b - a) * k) for a, b in ((0x5c, 0x36), (0xff, 0xe3), (0xd3, 0xf5)))


for _c, _x in (("V", 284), ("I", 311.5), ("B", 335), ("E", 362)):
    for _t0, _t1, _col in ((528, 540, "#ffffff"), (540, 618, "#44e8dc"), (618, 628, "#ffffff")):
        TITLES.append({"text": _c, "cx": _x, "cy": 73, "size_px": 42, "colour": _col, "t_in": round(_t0 / 30.0, 3),
                       "t_out": round(_t1 / 30.0, 3), "font": "Montserrat", "weight": 900})
        if _col != "#ffffff":   # each letter carries its own piece of the word's gradient
            TITLES[-1]["gradient"] = ([(0.0, _mint(_x - 12)), (1.0, _mint(_x + 12))], 0.0)
