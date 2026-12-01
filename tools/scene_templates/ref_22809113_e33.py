"""22809113 E33 (Electricidad: descarga vertical -- a white wedge with a cyan edge drops in at the top (55.23), stretches
into a long thin spike down to y 222 (55.27, held 55.30), turns into a straight cyan beam with a white core from the top
to the ground with white shards flying off its foot (55.33), the beam thins and the shards spread (55.37), only a
hairline and dim shards are left (55.40), then a wavy cyan bolt with a white core runs down the same line (55.43,
55.47), thins (55.50) and is gone (55.53); then, 0.53 s later, the SAME discharge plays again in plain white with no
cyan and no glow (55.77-56.07)), drawing by drawing: 9 cyan drawings (55.2333 s on, every frame of the original, with
a hold at 55.30) and the white repeat taken by reference from them (see below), read by eye off the grid and written
by hand. Sim px.
Lists (back to front): DRAWINGS_edge pale grey edge of the white repeat; DRAWINGS cyan rim of the cyan discharge
(carries the cyan GLOW, so the white repeat has none); DRAWINGS_core the white of both, in front.
--box 260,50,380,280 at 2.3 (the wedge at 290,60,340,140 x5, the foot at 280,200,370,300 x5). The dark background and
its watermark are not drawn.

STATUS: drawn, overlay-checked (red outline) on every drawing, cyan and white.
White repeat frames: 55.7667 (cyan #0, held 55.80), 55.8333 (#1), 55.8667 (#3), 55.90 (#4), 55.9333 (#5, held 55.9667),
56.00 (#6), 56.0333 (#8), 56.0667 gone.
Frames (cyan): 55.2333, 55.2667 (held 55.30), 55.3333, 55.3667, 55.40, 55.4333, 55.4667, 55.50, 55.5333 gone;
55.5667-55.7333 blank. White repeat: see _WMAP and the note below it.
How drawn: the wedge and the spike are filled outlines (P), the core inside the cyan one; the beam and the wavy bolts
are strokes (cyan half-width read at each point, white core on the same line); the shards are tapered strokes that
widen towards the beam.
What is checked: each drawing's outline against its own frame (ref_overlay).
Not captured: the soft cyan bloom (GLOW); the faint hairline of 55.40 is kept at half-width 0.4; small barbs under
~2 px on the wavy bolts.
"""


def S(pts, hws):
    return ("s", pts, hws)


def P(outline):
    return ("p", outline)


def _taper(n, w, a, b):
    ws = list(w) if isinstance(w, (list, tuple)) else [w] * (n - 2)
    return [a] + ws + [b]


def Z(pts, w, core, a=0.5, b=0.4):
    """cyan stroke of half-width w (one number or one per inner point) + white core on the same line"""
    rim = _taper(len(pts), w, a, b)
    k = core / max(rim)
    return [("rim", S(pts, rim)), ("core", S(pts, [max(0.3, v * k) for v in rim]))]


def SH(tip, base, w=1.5):
    """a shard: thin at its outer tip, widest where it meets the beam"""
    (x0, y0), (x1, y1) = tip, base
    mid = ((x0 + x1) / 2, (y0 + y1) / 2)
    return [("rim", S([tip, mid, base], [0.4, w * 0.7 + 0.6, w + 0.6])), ("core", S([tip, mid, base], [0.3, w * 0.7, w]))]


def SHP(pts, w=1.0):
    """a bent shard (several points), white with a thin cyan edge"""
    return Z(pts, w + 0.6, w, 0.4, 0.4)


def J(*parts):
    out = []
    for p in parts:
        out += p
    return out


def _spike(x0, x1, xt, yt, grow):
    """the falling spike: a long thin wedge from the top edge (y 73) down to its tip"""
    pts = [(x0 - grow, 73 - grow), ((x0 + x1) / 2, 73 - grow), (x1 + grow, 73 - grow)]
    for f in (0.25, 0.5, 0.75):
        pts.append((x1 + grow + (xt - x1) * f, 73 + (yt - 73) * f))
    pts.append((xt, yt + grow))
    for f in (0.75, 0.5, 0.25):
        pts.append((x0 - grow + (xt - x0) * f, 73 + (yt - 73) * f))
    return pts


_SPIKE = [("rim", P(_spike(310, 326, 319.5, 217, 1.6))), ("core", P(_spike(311.5, 324.5, 319.5, 214, 0.0)))]

_WAVY_A = [(318, 72), (309, 83), (316, 91), (320, 102), (318, 111), (316, 122), (314, 128), (317, 137), (318, 150),
           (323, 159), (327, 170), (330, 176), (327, 183), (323, 194), (318, 202), (314, 211), (316, 220), (320, 230),
           (323, 241), (327, 250), (325, 265)]
_WAVY_B = [(318, 73), (309, 83), (320, 97), (319, 102), (315, 115), (314, 126), (318, 137), (320, 154), (324, 167),
           (327, 178), (322, 189), (318, 200), (312, 211), (316, 222), (322, 233), (327, 250), (324, 265)]
_DIM = J(SH((270, 228), (276, 229), 0.5), SH((286, 230), (295, 233), 0.6), SH((350, 233), (351, 231), 0.5),
         SH((363, 246), (361, 248), 0.5))

_D = [
    # 0 55.23 a white wedge with a cyan edge drops in at the top
    [("rim", P([(301.5, 72), (317, 72), (333, 72), (328.8, 88), (324.6, 104), (322.3, 120), (320, 136.5), (315.5, 120),
                (311, 104), (306, 88)])),
     ("core", P([(304, 73.5), (317, 73.5), (331, 73.5), (327.3, 88.6), (323.6, 103.8), (321.8, 119), (320, 134),
                 (316, 119), (312, 103.8), (308, 88.6)]))],
    # 1 55.27 it stretches into a long thin spike
    list(_SPIKE),
    # 2 55.30 (held)
    list(_SPIKE),
    # 3 55.33 a straight beam to the ground, white shards fly off its foot
    J(Z([(319.8, 75), (319.8, 120), (319.8, 170), (319.8, 220), (319.8, 268)], [4.0, 4.0, 4.0], 1.9, 3.6, 3.0),
      SH((291, 216), (313, 226), 1.2), SH((298, 239), (313, 248), 1.4), SH((349, 255), (323, 269), 2.0),
      SH((305, 267), (319, 274), 1.0), SH((328, 236), (322, 243), 1.2), SH((330, 246), (323, 257), 1.2),
      SH((334, 216), (323, 219), 1.0), SH((313, 251), (314, 254), 0.8), SH((331, 266), (326, 262), 0.8),
      SHP([(327, 219), (328, 223), (325, 226), (330, 228), (326, 231)], 0.9)),
    # 4 55.37 the beam thins, the shards spread
    J(Z([(320, 75), (320, 120), (320, 170), (320, 220), (320, 267)], [3.0, 3.0, 3.0], 1.2, 2.6, 2.4),
      SH((290, 216), (310, 222), 0.8), SH((311, 216), (312, 219), 0.6), SH((281, 233), (304, 241), 1.4),
      SHP([(306, 228), (313, 231), (319, 233), (321, 226)], 0.8), SH((330, 215), (325, 217), 0.6),
      SH((349, 235), (334, 241), 1.2), SH((360, 249), (338, 261), 1.4), SH((295, 262), (310, 266), 0.9),
      SHP([(313, 233), (316, 243), (316, 250)], 0.8), SH((327, 251), (325, 254), 0.6)),
    # 5 55.40 only a hairline and dim shards are left
    J(Z([(319.6, 74), (319.6, 170), (319.6, 269)], [0.9], 0.4, 0.6, 0.6),
      SH((288, 214), (297, 219), 0.7), SH((295, 221), (298, 222), 0.5), SH((272, 231), (290, 236), 0.6),
      SH((287, 232), (297, 239), 0.8), SH((296, 233), (313, 240), 0.8), SH((311, 214), (311, 217), 0.6),
      SH((321, 216), (319, 221), 0.6), SH((330, 215), (330, 218), 0.5), SH((320, 224), (323, 232), 0.6),
      SH((351, 232), (342, 240), 0.8), SH((332, 251), (327, 256), 0.7), SH((324, 247), (323, 249), 0.4),
      SH((361, 247), (351, 254), 0.8), SH((290, 259), (296, 261), 0.6), SH((306, 261), (307, 263), 0.5)),
    # 6 55.43 a wavy bolt runs down the same line
    J(Z(_WAVY_A, 2.4, 1.0, 0.5, 0.6), _DIM),
    # 7 55.47 (the wavy bolt again, slightly shifted)
    J(Z(_WAVY_B, 2.4, 1.0, 0.5, 0.6), _DIM),
    # 8 55.50 it thins
    Z([(320, 73), (319, 85), (318, 98), (319, 107), (317, 115), (323, 124), (325, 128), (323, 137), (322, 150),
       (321, 163), (319, 170), (312, 176), (314, 185), (319, 194), (320, 207), (321, 220), (324, 228), (321, 241),
       (319, 252), (319, 267)], 1.7, 0.7, 0.4, 0.5),
    # 9 55.53 gone
    [],
]

TIMES = [round(55.2333 + f / 30.0, 4) for f in range(len(_D))]

_cyan_rim = [[it for tag, it in d if tag == "rim"] for d in _D]
_cyan_core = [[it for tag, it in d if tag == "core"] for d in _D]

DRAWINGS = [list(d) for d in _cyan_rim]
DRAWINGS_core = [list(d) for d in _cyan_core]
DRAWINGS_edge = [[] for _ in _D]

# The white repeat (55.7667 on): white drawing -> cyan drawing (None = nothing on screen). The white uses the whole
# cyan shape as its white (the rim strokes less 0.5 px, the core outline of the wedge and spike), since nothing of it is
# cyan there. 55.80 holds the wedge, 55.9667 holds the dim shards, and 56.0333 skips the second wavy bolt (cyan #7).
_WMAP = [0, 0, 1, 3, 4, 5, 5, 6, 8, None]
_WT0 = 55.7667


def _grow(items, by):
    out = []
    for it in items:
        if it[0] == "s":
            out.append(("s", it[1], [w + by for w in it[2]]))
        else:
            out.append(it)
    return out


if _WMAP:
    _n0 = len(TIMES)
    while round(55.2333 + len(TIMES) / 30.0, 4) < _WT0 - 0.001:
        TIMES.append(round(55.2333 + len(TIMES) / 30.0, 4))
        DRAWINGS.append([]), DRAWINGS_core.append([]), DRAWINGS_edge.append([])
    for k in _WMAP:
        TIMES.append(round(55.2333 + len(TIMES) / 30.0, 4))
        white = [] if k is None else ([it for tag, it in _D[k] if tag == "rim" and it[0] == "s"] and _grow(
            [it for tag, it in _D[k] if tag == "rim" and it[0] == "s"], -0.5)) + [it for tag, it in _D[k] if tag == "core" and it[0] == "p"]
        DRAWINGS.append([])
        DRAWINGS_core.append(white)
        DRAWINGS_edge.append(_grow(white, 0.5))

COLOURS = {"DRAWINGS_edge": "#c8d0d0", "DRAWINGS": "#2ad8e8", "DRAWINGS_core": "#f6ffff"}
STYLE = "flat"
GLOW = ("#18c8e0", 10, 0.55)
