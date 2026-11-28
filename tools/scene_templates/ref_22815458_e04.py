"""22815458 E04 (Explosión: estallidos que revelan el texto -- each letter of «BOOMBOX» lands with a small cyan crown of
spikes bursting up from its foot; the crowns break into flying teardrop flecks that drift up and fade while the camera
pans left), drawing by drawing: 24 drawings, one per frame (the camera moves every frame), 18.6 s on, read by eye off
the grid and written by hand. Cyan crowns and flecks, a small white splat at the foot of each crown, cyan glow.
--box 0,40,640,230. Sim px.
TEXT (not drawn, a text clip): «BOOMBOX», heavy white rounded letters, slanted (rising to the right), with a long black
extruded shadow down-right; letters drop in one by one from 18.53 s (M, B, O, O, X, then the first B at 19.07 s) and
the word settles at about x 150-600, y 95-200 (cap height ~70 sim px) by 19.3 s."""
import math


def S(pts, hws):
    return ("s", pts, hws)


def D(cx, cy, rx, ry, ang=0.0):
    return ("d", cx, cy, rx, ry, ang)


def CR(cx, cy, rx, tips, hw=4.0):
    """A crown: a flat base at (cx, cy) and spikes from the base out to each tip."""
    out = [D(cx, cy - rx * 0.3, rx, rx * 0.55)]
    for tx, ty in tips:
        rt = (cx + (tx - cx) * 0.3, cy - rx * 0.45)
        mid = ((rt[0] + tx) / 2, (rt[1] + ty) / 2)
        out.append(S([rt, mid, (tx, ty)], [hw * 1.5, hw * 0.8, 0.6]))
    return out


def F(x, y, ang=-70.0, ln=7.0, hw=2.0):
    """A teardrop fleck: round head at (x, y), tail pointing at ang degrees."""
    a = math.radians(ang)
    return S([(x, y), (x + ln * math.cos(a), y + ln * math.sin(a))], [hw, 0.6])


def FL(pts, ang=-70.0, ln=7.0, hw=2.0):
    return [F(x, y, ang, ln, hw) for x, y in pts]


FR = list(range(558, 582))
TIMES = [round(f / 30.0, 4) for f in FR]

DRAWINGS = [
    # 0  a little crown at the foot of the M
    CR(465, 163, 20, [(445, 130), (460, 120), (476, 128), (490, 146)], 3),
    # 1  the crown grows, spikes up past the top of the M
    CR(490, 168, 28, [(450, 148), (458, 112), (472, 95), (490, 116), (506, 92), (522, 106), (536, 134), (542, 152)], 4),
    # 2  tall spikes over M and B
    CR(470, 172, 28, [(440, 140), (450, 105), (463, 72), (480, 108), (500, 86), (507, 120), (522, 150)], 4.5),
    # 3  the crown at its tallest
    CR(472, 175, 30, [(430, 130), (455, 100), (478, 65), (495, 95), (515, 118), (527, 150)], 5),
    # 4  the O lands with its own crown; the M crown splits in two
    CR(350, 172, 24, [(325, 140), (345, 110), (358, 93), (375, 118), (388, 142)], 4)
    + CR(440, 170, 22, [(420, 125), (436, 95), (452, 68), (466, 100)], 4)
    + CR(505, 172, 26, [(480, 100), (492, 70), (510, 95), (528, 125), (536, 150)], 4),
    # 5  two big crowns
    CR(385, 150, 32, [(348, 105), (365, 80), (385, 60), (400, 80), (415, 95), (427, 117)], 6)
    + CR(505, 170, 30, [(475, 95), (482, 62), (500, 80), (520, 95), (540, 130)], 5)
    + FL([(450, 110), (460, 95)]),
    # 6  left crown at its top, the right one breaks into flecks
    CR(365, 122, 35, [(325, 92), (340, 62), (360, 47), (380, 54), (400, 67), (412, 97)], 6)
    + FL([(470, 110), (480, 90), (490, 125), (500, 100), (515, 110), (520, 140), (530, 120), (540, 150), (500, 150),
          (485, 160)], ln=9, hw=2.5),
    # 7  the left crown breaks into shards
    [D(390, 110, 30, 10), S([(362, 100), (350, 70)], [4, 0.6]), S([(380, 92), (390, 45)], [4, 0.6]),
     S([(402, 95), (414, 50)], [4, 0.6]), S([(422, 100), (440, 70)], [3.5, 0.6])]
    + FL([(505, 100), (515, 125), (525, 110), (535, 140), (545, 120), (510, 145), (550, 150)], ln=8, hw=2.2),
    # 8  only flecks, drifting up
    FL([(340, 70), (355, 55), (370, 80), (385, 50), (400, 65), (415, 75), (430, 55), (445, 85), (360, 100), (395, 95)],
       ln=8, hw=2.5)
    + FL([(475, 100), (490, 120), (500, 90), (515, 135), (530, 105), (545, 150), (555, 125), (480, 160)], ln=7, hw=2),
    # 9  the second O lands: a new crown; a small crown at the far O
    CR(300, 158, 25, [(265, 130), (275, 105), (286, 75), (305, 100), (320, 115), (335, 135)], 4.5)
    + CR(565, 180, 18, [(545, 150), (560, 140), (575, 148), (590, 160)], 3)
    + FL([(335, 62), (355, 55), (375, 70), (395, 58), (415, 65), (435, 75), (450, 60)], ln=6, hw=2)
    + FL([(480, 95), (500, 115), (520, 100), (540, 125), (555, 110)], ln=5, hw=1.6),
    # 10 the crown fills the O
    CR(275, 140, 35, [(240, 92), (258, 67), (272, 44), (290, 57), (308, 77), (322, 102)], 5)
    + CR(545, 172, 24, [(515, 132), (530, 117), (550, 122), (568, 132)], 4)
    + FL([(340, 50), (360, 45), (385, 60), (410, 50), (430, 65), (450, 55)], ln=6, hw=1.8),
    # 11
    CR(280, 140, 36, [(245, 97), (260, 62), (275, 40), (295, 54), (310, 74), (320, 97)], 5.5)
    + CR(555, 180, 26, [(525, 135), (540, 110), (560, 115), (575, 105), (582, 130)], 4.5)
    + FL([(345, 48), (370, 45), (395, 55), (420, 50), (445, 60)], ln=6, hw=1.6),
    # 12 the left crown at its top; the X crown grows
    CR(285, 125, 40, [(240, 85), (255, 60), (275, 45), (290, 40), (310, 55), (328, 85)], 6)
    + CR(570, 180, 28, [(540, 130), (548, 95), (565, 110), (585, 100), (600, 125), (610, 150)], 5)
    + FL([(345, 50), (380, 48), (410, 58), (440, 62)], ln=5, hw=1.5),
    # 13 the left crown breaks; the right crown slides with the X
    [D(285, 132, 28, 9)]
    + FL([(240, 75), (252, 62), (268, 90), (282, 70), (296, 60), (310, 85), (325, 70), (340, 95), (260, 105),
          (300, 105)], ln=9, hw=2.5)
    + CR(590, 170, 30, [(550, 120), (560, 95), (580, 85), (600, 100), (620, 90), (636, 120)], 5),
    # 14 flecks on both sides
    FL([(228, 70), (240, 62), (255, 85), (270, 66), (285, 78), (300, 64), (315, 90), (330, 72), (250, 105)], ln=8,
       hw=2.2)
    + FL([(530, 100), (545, 120), (560, 95), (575, 135), (590, 110), (605, 150), (620, 125), (635, 165), (550, 160)],
         ln=8, hw=2.2),
    # 15 the B lands with a small crown
    CR(175, 175, 20, [(160, 140), (175, 125), (190, 135), (200, 150)], 3.5)
    + FL([(225, 70), (245, 62), (265, 80), (290, 68), (315, 85)], ln=6, hw=1.8)
    + CR(615, 175, 22, [(595, 135), (610, 110), (625, 120), (640, 140)], 4),
    # 16 the B crown grows
    CR(165, 172, 40, [(125, 125), (140, 108), (158, 92), (175, 68), (195, 100), (210, 130)], 6)
    + FL([(232, 60), (255, 52), (280, 70), (305, 58), (328, 80)], ln=6, hw=1.6)
    + CR(620, 175, 22, [(595, 125), (605, 100), (625, 110), (640, 130)], 4),
    # 17 the B crown at its tallest
    CR(170, 170, 42, [(130, 130), (148, 110), (164, 55), (185, 95), (205, 105), (215, 130)], 6.5)
    + FL([(580, 100), (595, 120), (610, 95), (625, 130), (638, 110), (590, 150)], ln=8, hw=2.2),
    # 18 a wide crown on the B
    CR(150, 155, 45, [(105, 100), (120, 80), (148, 55), (165, 65), (185, 70), (202, 90)], 7)
    + FL([(565, 100), (580, 125), (595, 95), (610, 140), (625, 110), (638, 150)], ln=8, hw=2.2),
    # 19 the B crown breaks into shards
    [D(150, 140, 40, 18), S([(130, 125), (112, 100)], [5, 0.6]), S([(150, 120), (138, 92)], [5, 0.6]),
     S([(170, 110), (165, 60)], [5, 0.6]), S([(185, 112), (186, 75)], [4.5, 0.6]),
     S([(198, 118), (206, 85)], [4.5, 0.6]), S([(212, 125), (226, 95)], [4, 0.6])]
    + FL([(570, 95), (585, 120), (600, 100), (615, 140), (630, 115), (625, 165)], ln=7, hw=2),
    # 20 the B shards fly off as flecks
    [D(140, 160, 12, 22)]
    + FL([(105, 85), (120, 95), (138, 75), (155, 60), (170, 90), (185, 70), (200, 95), (215, 75), (230, 100),
          (125, 120), (190, 125), (215, 130)], ln=8, hw=2.5)
    + FL([(585, 125), (600, 150), (615, 130), (630, 170), (590, 175)], ln=6, hw=1.8),
    # 21 flecks thin out
    FL([(105, 90), (125, 100), (150, 82), (170, 98), (195, 85), (220, 95), (240, 110), (130, 125), (165, 140)], ln=7,
       hw=2)
    + FL([(590, 125), (610, 140), (630, 135), (600, 160)], ln=5, hw=1.5),
    # 22
    FL([(105, 82), (130, 92), (165, 72), (200, 80), (230, 70), (120, 125), (175, 135)], ln=6, hw=1.8),
    # 23 a few last flecks
    FL([(110, 75), (130, 80), (165, 60), (230, 65), (130, 120)], ln=5, hw=1.5),
]


def _white(items):
    """The white splat at the foot of each crown: the base ellipse, smaller."""
    return [("d", it[1], it[2] + it[3] * 0.1, it[3] * 0.45, it[4] * 0.6, it[5]) for it in items
            if it[0] == "d" and it[3] >= 18]


DRAWINGS_white = [_white(d) for d in DRAWINGS]

COLOURS = {"DRAWINGS": "#3fe2f2", "DRAWINGS_white": "#ffffff"}
STYLE = "flat"
GLOW = ("#14c4d8", 10, 0.6)
