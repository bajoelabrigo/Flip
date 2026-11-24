"""53434525 E08 (Elemento: trazo magenta en las zapatillas), drawing by drawing, read by eye off the grid and written by hand.
Sim px. --box 280,120,430,280 (read on 1.9-3x crops 220-500 x 80-300).
STATUS: DONE -- 7 drawings, frames 332-338 on ones (TIMES = frame/24), over the sneakers (footage, camera turning). Each
read off a grid and checked with an outline overlay; 334, 335 and 338 corrected, second pass on all seven.
- 332-334: a small magenta blob appears on the side of the front sneaker and stretches up into a crescent.
- 335-336: the crescent curls over the heel into an arc and swings round to the right.
- 337-338: the arc turns into a hook down the toe that drops a wide foot; it sheds dashes and blobs at the top left
  and a thin outer arc at the right.
The magenta carries on in E09 (from frame 339, where the yellow ring comes in) as E09's DRAWINGS_magenta.
Not captured: specks under ~1 px."""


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


FRAMES = list(range(332, 339))
TIMES = [round(f / 24.0, 4) for f in FRAMES]

DRAWINGS = [
    # 0  (332) a small magenta blob appears on the side of the front sneaker
    [P([(298, 181), (303, 182), (308, 190), (311, 202), (310, 212), (307, 218), (302, 215), (297, 206), (294, 194), (295, 186)])],
    # 1  (333) it stretches up into a thin crescent
    [P([(322, 152), (310, 156), (300, 165), (295, 178), (294, 192), (297, 205), (303, 212), (307, 210), (310, 198), (313, 182), (318, 168), (324, 156)])],
    # 2  (334) the crescent grows up and right over the sneaker, a small hole near its left edge
    [P([(345, 132), (330, 134), (315, 140), (303, 152), (296, 165), (292, 180), (293, 193), (303, 207), (310, 198), (312, 188), (315, 177), (320, 168), (325, 158), (338, 143)]), HD(298, 172, 2.5, 3)],
    # 3  (335) it curls into an arc over the heel, a hole near its top left
    [P([(301, 197), (299, 182), (302, 168), (310, 156), (322, 145), (338, 136), (354, 130), (364, 130), (374, 129), (390, 134), (397, 144), (397, 156), (392, 162), (382, 160), (370, 156), (354, 155), (338, 158), (324, 164), (314, 174), (306, 186)]), HD(317, 158, 3, 2)],
    # 4  (336) the arc swings round to the right and thickens, a thin slit along its top left
    [P([(306, 178), (309, 164), (317, 152), (325, 145), (333, 138), (343, 134), (353, 129), (363, 128), (373, 127), (383, 132), (393, 136), (400, 144), (407, 152), (415, 170), (413, 184), (405, 186), (401, 172), (391, 160), (382, 155), (373, 150), (363, 148), (353, 147), (343, 149), (333, 151), (317, 160), (309, 172)]), HS([(312, 156), (322, 148), (335, 141)], [0.8, 1.2, 0.8])],
    # 5  (337) the arc turns into a hook down the toe; it sheds dashes and blobs at the top left and a thin outer arc
    [S([(330, 136), (340, 131), (352, 129), (362, 129)], [1, 2.5, 2.5, 1]), S([(314, 146), (320, 142), (327, 138)], [1, 3, 1]), S([(311, 169), (318, 161), (325, 155), (331, 152)], [1, 4, 4, 1.5]), S([(376, 134), (388, 138), (398, 146), (405, 157), (409, 170)], [2, 5, 5, 4, 3]), P([(347, 150), (360, 145), (377, 147), (390, 152), (400, 160), (410, 170), (417, 180), (419, 190), (418, 203), (413, 220), (407, 233), (397, 243), (383, 248), (375, 247), (373, 238), (375, 227), (382, 218), (390, 208), (397, 197), (400, 182), (397, 170), (388, 162), (377, 156), (363, 154), (350, 155)])],
    # 6  (338) the hook drops its tail into a wide foot under the toe; the outer arc and the top dashes drift apart
    [S([(342, 133), (350, 130), (360, 129), (370, 130)], [1, 2.5, 2.5, 1]), S([(324, 139), (328, 137), (332, 136)], [1, 1.8, 1]), S([(317, 163), (323, 158), (330, 154), (336, 152)], [1.5, 4, 3.5, 1.5]), S([(388, 139), (395, 142), (401, 147)], [1.5, 3, 1.5]), S([(410, 161), (415, 172), (418, 188), (417, 205), (411, 218), (404, 226)], [1.5, 3.5, 4, 4, 3, 1]), P([(357, 148), (367, 147), (380, 152), (390, 162), (401, 178), (405, 195), (405, 212), (400, 228), (393, 240), (383, 252), (373, 265), (360, 273), (347, 277), (337, 273), (333, 263), (337, 248), (347, 235), (360, 225), (373, 215), (382, 202), (385, 188), (383, 175), (377, 163), (367, 157), (358, 155)])],
]

COLOURS = {"DRAWINGS": "#f266f2"}
STYLE = "flat"
