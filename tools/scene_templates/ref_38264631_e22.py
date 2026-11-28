"""38264631 E22 (Energía: marco de esquina blanco y cian, catálogo arriba a la derecha -- in the corner tile (497-567,
24-94) a white wedge grows from the bottom-right corner along the bottom and the right side, fills a white square
with a dark round bite at its top-left corner and a second one at its bottom-right; the bottom-right bite swells
until only a thin white "Γ" frame is left along the top and the left side, cyan swirl arcs and white streaks
flashing inside the dark bite; the frame then breaks into small white corner pieces and cyan flecks and is gone),
drawing by drawing: a 36-frame loop of 24 drawings on ones (loop frames 775-798, empty 799-810), read by eye off
1.5x-2.2x grids and written by hand; the loop runs from 739 every 36 frames (739, 775, 811, 847) and its fourth
pass is cut at 864 after 17 drawings. The dark bites are holes (HD) cut in the white square.
Two lists: DRAWINGS = the white square and streaks, DRAWINGS_cyan = the cyan swirl arcs and flecks (front). Cyan
halo = GLOW. --box 470,15,600,118. Sim px.

Not captured: the cyan rim glow along the edge of each bite is left to GLOW, the fine cyan hair-lines inside the
dark bite and the smallest flecks."""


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


_SQ = P([(497, 25), (565, 25), (565, 93), (497, 93)])

# the 24 loop drawings: (white, cyan)
_LOOP = [
    # 0  775  a tiny white wedge in the bottom-right corner
    ([P([(560, 92), (566, 85), (567, 92)])], []),
    # 1  776
    ([P([(557, 92), (566, 82), (567, 92)])], []),
    # 2  777
    ([P([(553, 92), (560, 85), (566, 75), (567, 92)])], []),
    # 3  778
    ([P([(549, 92), (557, 84), (563, 76), (566, 68), (567, 92)])], []),
    # 4  779  the wedge runs up the right side, its long edge bows in
    ([P([(537, 92), (550, 86), (558, 76), (562, 64), (564, 52), (565, 93)])], []),
    # 5  780  the wedge reaches along the bottom (to x 493) and up the right side (to y 38)
    ([P([(493, 90), (512, 88), (532, 84), (547, 78), (556, 66), (561, 52), (564, 38), (565, 94), (493, 94)])], []),
    # 6  781  the full square, a dark round bite at the top left and a small one at the bottom right
    ([_SQ, HD(498, 23, 38, 37), HD(568, 96, 24, 24)], []),
    # 7  782
    ([_SQ, HD(497, 27, 30, 30), HD(572, 100, 38, 36)], [S([(552, 86), (557, 83), (562, 79)], [0.4, 1.2, 0.4])]),
    # 8  783  the bottom-right bite swells, white/cyan streak inside it
    ([_SQ, HD(497, 23, 20, 16), HD(575, 100, 48, 52), S([(551, 84), (557, 80), (563, 75)], [0.3, 1, 0.3])],
     [S([(549, 85), (556, 80), (563, 74)], [0.4, 1.6, 0.4])]),
    # 9  784
    ([_SQ, HD(495, 25, 14, 13), HD(578, 103, 58, 57), S([(536, 80), (545, 74), (553, 70)], [0.3, 1.2, 0.3])],
     [S([(527, 78), (532, 68), (540, 62), (552, 60)], [0.4, 1.4, 1.2, 0.3]),
      S([(538, 88), (546, 82), (554, 78)], [0.3, 1, 0.3])]),
    # 10 785  only a thick white "Γ" is left; swirl arcs and white streaks in the bite
    ([_SQ, HD(497, 24, 9, 8), HD(575, 100, 62, 60), S([(536, 77), (545, 70), (555, 65), (563, 62)], [0.4, 1.8, 1.5, 0.4])],
     [S([(534, 68), (540, 57), (550, 50), (562, 48)], [0.4, 1.5, 1.5, 0.4]),
      S([(522, 86), (526, 76), (532, 68)], [0.3, 1.2, 0.3])]),
    # 11 786
    ([_SQ, HD(576, 102, 67, 64), S([(533, 72), (542, 64), (551, 59), (560, 57)], [0.4, 1.6, 1.4, 0.4])],
     [S([(527, 60), (535, 50), (547, 44), (561, 43)], [0.4, 1.5, 1.5, 0.4]),
      S([(516, 88), (518, 76), (524, 66)], [0.3, 1.2, 0.3])]),
    # 12 787
    ([_SQ, HD(577, 103, 72, 68), S([(531, 68), (538, 61), (545, 57), (549, 55)], [0.4, 1.5, 1.2, 0.3])],
     [S([(525, 52), (535, 44), (548, 40), (563, 40)], [0.4, 1.5, 1.5, 0.4]),
      S([(512, 90), (513, 78), (517, 66)], [0.3, 1.2, 0.3])]),
    # 13 788
    ([_SQ, HD(579, 106, 77, 76), S([(536, 50), (542, 45), (547, 42)], [0.3, 1.2, 0.3])],
     [S([(516, 52), (526, 42), (540, 36), (556, 34)], [0.4, 1.5, 1.3, 0.3]),
      S([(506, 88), (508, 74), (512, 62)], [0.3, 1.2, 0.3])]),
    # 14 789  the "Γ" is thin (x 497-504, y 25-32); a cyan arc runs down the left inside it
    ([_SQ, HD(580, 108, 80, 80), S([(540, 45), (545, 40), (549, 36)], [0.3, 1.2, 0.3])],
     [S([(517, 45), (509, 55), (503, 68), (501, 80), (503, 91)], [0.4, 1.5, 1.6, 1.2, 0.3])]),
    # 15 790
    ([_SQ, HD(580, 110, 84, 83)],
     [S([(522, 34), (512, 42), (505, 54), (502, 68)], [0.4, 1.4, 1.4, 0.3])]),
    # 16 791  only thin white lines along the top and the left are left
    ([S([(497.5, 25.5), (520, 25.5), (545, 25.5), (562, 26)], [2, 2, 1.8, 0.5]),
      S([(497.5, 25.5), (497.5, 50), (497.5, 75), (498, 92)], [2, 1.8, 1.5, 0.5])],
     [S([(508, 45), (515, 36), (525, 31), (535, 29)], [0.4, 1.2, 1.2, 0.3])]),
    # 17 792
    ([S([(497.5, 25.5), (520, 25.5), (540, 26)], [1.8, 1.6, 0.4]), S([(497.5, 25.5), (497.5, 50), (498, 72)], [1.8, 1.5, 0.4]),
      P([(557, 24), (567, 24), (567, 31), (562, 27)])],
     [S([(505, 40), (512, 33), (520, 30)], [0.4, 1, 0.3])]),
    # 18 793  small white corner pieces: a crescent at the top left, a sliver at the top right, a wedge at the bottom left
    ([P([(497, 24), (517, 24), (510, 28), (503, 33), (499, 38), (497, 38)]), P([(557, 24), (567, 24), (567, 31), (561, 27)]),
      P([(497, 78), (500, 84), (503, 88), (497, 88)])],
     [S([(505, 40), (511, 34)], [0.8, 0.3])]),
    # 19 794
    ([P([(497, 24), (512, 24), (505, 28), (500, 32), (497, 34)]), P([(497, 78), (500, 85), (503, 92), (497, 92)])],
     [S([(504, 38), (509, 33)], [0.7, 0.3])]),
    # 20 795
    ([P([(497, 24), (513, 24), (505, 27), (499, 31), (497, 31)]), P([(497, 82), (499, 86), (502, 90), (497, 90)])], []),
    # 21 796
    ([P([(497, 24), (507, 24), (501, 27), (497, 31)]), P([(497, 85), (500, 90), (497, 90)])], []),
    # 22 797  cyan flecks at the top left
    ([], [S([(494, 40), (497, 33), (503, 27), (510, 24)], [0.3, 1, 1, 0.3]), S([(502, 36), (506, 31)], [0.6, 0.3])]),
    # 23 798
    ([], [S([(496, 27), (502, 25), (507, 25)], [0.3, 0.8, 0.3])]),
]

_STARTS = [739, 775, 811, 847]
_END = 864
_SEQ = []
for _s in _STARTS:
    for _i in range(24):
        if _s + _i < _END:
            _SEQ.append((_s + _i, _i))
    if _s + 24 < _END:
        _SEQ.append((_s + 24, None))
_SEQ.append((_END, None))
FRAMES = [f for f, _ in _SEQ]
TIMES = [round(f / 30.0, 4) for f in FRAMES]

DRAWINGS = [([] if i is None else _LOOP[i][0]) for _, i in _SEQ]
DRAWINGS_cyan = [([] if i is None else _LOOP[i][1]) for _, i in _SEQ]

COLOURS = {"DRAWINGS": "#ffffff", "DRAWINGS_cyan": "#3fd8f2"}
STYLE = "flat"
GLOW = ("#28c8f0", 10, 0.75)
