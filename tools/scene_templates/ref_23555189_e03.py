"""23555189 E03 (Transicion: mancha blanca, beach to the dark catalogue), drawing by drawing, read by eye off the grid
and written by hand. Sim px. --box 0,0,640,360. 30 fps, ON ONES (every frame a new drawing: 182, 183, 185, 186 all
differ; 184 barely differs from 183 and holds it).
STATUS: NOT DONE -- drawn 180-186 (7 frames, 184 held from 183); RESUME AT FRAME 187 (6.2333 s), then every frame to
the last white drops (~212, 7.07 s) and an empty last drawing. Read at 0.85-2.5x grid crops (187 needs 1.0x crops in
two halves: the white S band, the peach top band with a drip at x 110-178, the peach blob over the beach and the
right peach region are hard to separate at 0.85x); outline checks on 180-186 once (second pass still to do).
What happens so far: 180 a white band at the bottom-left corner (y ~300-346, to x ~110); 181 it curls up into a
hook (75-128, 224-306); 182 a wavy strand up to (227,146) on a wide base; 183-184 a wide wavy band from the bottom
left, over a peach bay and tapering to a tip at (464,58); 185 thicker, the tip to (518,26); 186 the white is the
whole page (PAGE) with holes: the peach top-left under the arch, the peach right + beach, the footage at the bottom
left, round peach drops.
From the overview still to draw: 187-189 the white grows over the top and right leaving wavy peach holes and drops;
190-196 the next shot (dark grey) cuts in from the bottom left as a wavy dark tongue (a HOLE, like the peach ones)
with a thin curling dark strand to the top (192-196); 197-204 the dark spreads, the white recedes to the right and
the bottom right as wavy sheets; 205-212 white drops along a diagonal to the bottom right.
The LIST: the tongue shows at frame 180 (6.00) as listed; the flood is on ones, not twos.
List: DRAWINGS (#ffffff, flat). Every footage that shows through (beach peach and the dark catalogue) is a hole.
Not captured yet: everything from 187 on.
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


PAGE = [(-14, -14), (654, -14), (654, 374), (-14, 374)]   # the whole frame (the flood's white page)

FRAMES = []
DRAWINGS = []


def _add(f, d):
    FRAMES.append(f)
    DRAWINGS.append(d)


# 180 a white tongue at the bottom-left corner: a band y ~300-346 from the left edge to x ~110
_add(180, [P([(-14, 308), (10, 312), (22, 316), (34, 319), (44, 316), (54, 308), (64, 302), (72, 300), (78, 303), (73, 310),
              (71, 320), (76, 330), (88, 337), (100, 340), (110, 343), (100, 346), (80, 343), (60, 344), (40, 346),
              (22, 347), (18, 355), (16, 374), (-14, 374)])])
# 181 the tongue curls up into a hook at (75-128, 224-306), the band reaches x ~158
_add(181, [P([(-14, 287), (19, 290), (37.5, 293), (56, 299), (72, 306), (74, 290), (73, 268), (75, 250), (80, 236), (88, 228),
              (106, 224), (125, 225.5), (128, 231), (112, 234), (98, 241), (94, 256), (97, 274), (103, 293), (112, 312),
              (125, 324), (144, 331), (158, 334), (140, 337), (112, 336), (75, 334), (50, 331), (38, 336), (33, 349),
              (34, 374), (-14, 374)])])

# 182 the hook rises into a wavy strand up to (227,146) with a wide base over the bottom-left
_add(182, [P([(-14, 272), (11.5, 271), (31, 273), (54, 273), (77, 273), (92, 265), (100, 254), (106, 236), (115, 215),
              (138, 200), (161.5, 192), (177, 177), (185, 161.5), (196, 150), (211.5, 144.5), (227, 146), (215, 150),
              (208, 161.5), (206, 184.5), (200, 208), (188.5, 223), (169, 231), (158, 238.5), (154, 254), (158, 277),
              (161.5, 300), (158, 323), (146, 334.5), (131, 342), (100, 331), (77, 327), (54, 331), (42, 346),
              (40, 374), (-14, 374)])])

# 183 the strand becomes a wide wavy band: up from the bottom left, over a peach bay (167-300, 117-200) and tapering
#     off to a tip at (464,58)
_add(183, [P([(-14, 222), (16.5, 218), (41.5, 222.5), (66.5, 231), (91.5, 239), (116.5, 247.5), (137.5, 247.5),
              (141.5, 231), (137.5, 206), (129, 185), (125, 160), (133, 135), (154, 120), (179, 117), (204, 118),
              (225, 131), (250, 147.5), (275, 157.5), (304, 156), (329, 141), (350, 125), (383, 92), (408, 71),
              (433, 60), (458, 56), (464, 58), (440, 70), (420, 86), (400, 104), (385, 125), (367, 157), (333, 181),
              (300, 193), (267, 197.5), (242, 193), (217, 172.5), (196, 160), (175, 168), (167, 189), (171, 218),
              (187.5, 239), (200, 252), (200, 268), (204, 302), (200, 327), (187.5, 347.5), (167, 356), (133, 339),
              (100, 327), (75, 327), (58, 339), (50, 356), (50, 374), (-14, 374)]),
           D(437.5, 82, 4, 3)])

# 184 held (183 barely changes)
_add(184, DRAWINGS[-1])
# 185 the band thickens: the left mass to y ~174, the arch over (153-265, 92-135), the tip out to (518,26)
_add(185, [P([(-14, 174), (23.5, 174), (53, 182), (82, 200), (112, 223.5), (129, 229), (147, 212), (147, 182), (135, 153),
              (135, 123.5), (153, 100), (188, 92), (229, 94), (253, 112), (265, 135), (294, 147), (335, 141), (365, 118),
              (388, 88), (412, 65), (447, 47), (488, 29), (518, 25), (494, 41), (459, 59), (429, 88), (406, 118),
              (388, 153), (365, 182), (335, 194), (306, 198), (276, 188), (247, 171), (218, 162), (194, 171), (188, 194),
              (200, 224), (218, 247), (224, 282), (218, 318), (200, 341), (176, 353), (141, 335), (106, 329), (76, 335),
              (65, 353), (61, 374), (-14, 374)])])

# 186 the white floods: the whole page minus the peach top-left (under the arch), the peach right and the beach,
#     the footage at the bottom left, and round peach drops
_add(186, [P(PAGE),
           HP([(-14, -14), (-14, 118), (35, 123.5), (65, 141), (82, 165), (106, 188), (135, 194), (153, 176), (159, 141),
               (171, 112), (200, 88), (235, 80), (270.5, 92), (306, 112), (341, 123.5), (376, 118), (406, 100),
               (429, 70.5), (447, 41), (470.5, 17.5), (494, -14)]),
           HP([(654, 35), (588, 29), (529, 47), (482, 70.5), (459, 100), (447, 129), (435, 165), (412, 188), (376, 206),
               (341, 212), (294, 212), (253, 200), (223.5, 182), (218, 200), (229, 229), (241, 253), (253, 282),
               (253, 312), (241, 335), (229, 374), (654, 374)]),
           HP([(76, 374), (78, 345), (94, 333), (118, 329), (141, 335), (165, 345), (185, 360), (195, 374)]),
           HD(265, 127, 8, 6), HD(200, 179, 7, 8), HD(118, 223.5, 6, 7), HD(433, 100, 5, 7)])

TIMES = [round(f / 30.0, 4) for f in FRAMES]
COLOURS = {"DRAWINGS": "#ffffff"}
STYLE = "flat"
