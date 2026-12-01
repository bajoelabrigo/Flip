"""54600799 E01 (Redes: YouTube «NEW VIDEO» coral lower third, over the man in the armchair -- the footage is not
drawn), drawing by drawing, read by eye off the grid and written by hand. Sim px. 30 fps, on ones.
--box 150,180,480,310. Video 7.10-12.67 s (frames 213-379, empty from 380).
STATUS: done -- 49 entries: the strand entrance 213-243 on ones (221, 223, 229, 230 held), the flash 244-247, the
pill setting 248-251 (250 held), ONE hold drawing 252-362 (read at 252, 268, 300, 340, 360), the exit 363-379 (369,
371, 372, 374 held), empty from 380.
Read at 1.4-3x grid crops; checked with the red outline on the reference (one full pass, the entrance strands and the
exit looked at again); accepted at about +-5 px (the strands at about +-6).
What happens: a thin coral strand (white-hot core) crackles in low at the right (213, x ~335-445, y ~255-296), thickens
into an S that climbs to y ~192 (215-218), streaks off (219); the small YouTube emblem appears at 320,252 (220) and grows
(r ~13 -> 33, 220-241) while strands loop round it: a loop at the lower left (222-227, out to x ~203), zigzags at both
sides (231-238), legs hanging under the ring (239-241), a jagged star at its left (242), crackles (243). At 244 a solid
white comet flash fills the pill area (x ~218-468, y ~197-304); 245 the coral pill is out under it (big circle at the
left, round right end at 468), 246-247 the white pulls into a comet streak, 248 only white streak remnants; the circle
swells to r ~54 (249-250) and eases back. Hold: circle r ~48 at 208,253, capsule y 223-283 behind it with its round
right end at 461. Exit: the words erase 358-366; it swells (363-364: circle r 55, pill y 216-291), the pill pulls back
into the circle while it slides right (365-367), the circle sits at ~320,253 r ~58 (368-374) and shrinks (375-379:
r 53, 47, 41, 36, 26); gone at 380.
The LIST is wrong on: the entrance strands (they start low, y ~255-296 sim = 765-890 in 1080p, not 620-680); the
icon is a white ring emblem with no coral plate under it during the entrance (nothing to draw); the flash is solid for
4 frames (244-247, 8.13-8.23 s), not 1-2; the hold circle is r ~48 sim (144 px) at 624,759 in 1080p; the exit circle
drifts to x ~960 (sim 320) at 365-368 and is gone at 380 (12.67 s), not 12.70.
Lists: DRAWINGS (#ef5262 coral: strands, circle and pill; the circle's slightly deeper coral is drawn in the pill
colour), DRAWINGS_flash (#ffffff, the solid white flash 244-247 only).
Logo: the YouTube emblem (white ring r ~34 + logo) is a round HOLE (LOGO) in the circle from 245 on, scaled with it.
Text (TITLES, front): «NEW VIDEO» white bold rounded caps, x ~293-408, cap height ~15 sim px (3x crop), centre
350,254; types on 8.3-8.7, erases left to right 11.95-12.2.
Not captured: the white-hot cores and coral glow of the strands (strands drawn as thin coral body), the white glow
round the small emblem in the entrance, the pink streaks inside the flash (244-245) and the white streak remnants
(248-251), the faint lighter blotches on the pill, the circle's deeper coral, the short white crackles rising off the
pill top during the hold (white light, skipped) and the white/pink horizontal crackles at both sides in the exit
(365-374, light, skipped).
"""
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


def LOGO(cx, cy, r=35):
    """The YouTube emblem (white ring r ~34 with the logo, read on the hold at 300): a round hole for the Flip logo."""
    return HD(cx, cy, r, r)


FRAMES = [213, 214, 215, 216, 217, 218, 219, 220, 222, 224, 225, 226, 227, 228, 231, 232, 233, 234, 235, 236, 237, 238, 239, 240, 241, 242, 243, 244, 245, 246, 247, 248, 249, 251, 252, 363, 364, 365, 366, 367, 368, 370, 373, 375, 376, 377, 378, 379, 380]
TIMES = [round(f / 30.0, 4) for f in FRAMES]

DRAWINGS = [
    # 0  (213) one thin coral strand crackles in low at the right, a sagging V
    [S([(335, 264), (350, 271), (353, 280), (362, 289), (378, 296), (390, 293), (398, 283), (403, 280), (408, 272),
        (418, 270), (428, 267)], [0.6, 1.1, 1.2, 1.2, 1.2, 1.2, 1.2, 1.1, 1.1, 1, 0.6])],
    # 1  (214) the V stretches right, a second strand under it
    [S([(335, 265), (350, 267), (360, 284), (378, 293), (388, 292), (400, 277), (410, 273), (423, 266), (437, 258),
        (445, 256)], [0.8, 1.3, 1.4, 1.4, 1.3, 1.3, 1.2, 1.1, 0.9, 0.5]),
     S([(360, 284), (368, 295), (380, 296), (395, 288), (410, 280), (425, 276), (438, 262)],
       [0.8, 1, 1, 1, 1, 0.9, 0.5])],
    # 2  (215) it thickens and climbs: a loop up to a peak at 418,223, a tail right to 458
    [S([(337, 255), (350, 263), (358, 272), (367, 275), (378, 280), (385, 275), (390, 267), (397, 247), (400, 237),
        (410, 230), (418, 223), (417, 237), (415, 248), (433, 247), (447, 247), (458, 246)],
       [2.5, 2.2, 2, 2, 2, 1.8, 1.8, 1.8, 1.8, 1.8, 1.6, 1.6, 1.5, 1.4, 1.2, 0.6]),
     S([(400, 262), (407, 255), (420, 250)], [0.8, 0.8, 0.5])],
    # 3  (216) the loop rises into an S: up to 410,205, tail right to 467,241
    [S([(337, 249), (343, 242), (353, 239), (363, 246), (368, 256), (375, 264), (380, 256), (382, 239), (378, 226),
        (390, 216), (400, 209), (410, 205), (418, 214), (415, 227), (427, 231), (443, 232), (457, 234), (467, 241)],
       [3, 2.5, 2.2, 2.2, 2, 2, 2, 2, 1.8, 1.8, 1.7, 1.6, 1.6, 1.5, 1.4, 1.3, 1.1, 0.5]),
     S([(380, 255), (392, 240), (398, 228), (408, 222), (412, 212)], [0.8, 0.9, 0.9, 0.8, 0.5])],
    # 4  (217) the S climbs higher (top 413,200), the tail runs out to 467,242
    [S([(337, 250), (347, 243), (355, 240), (367, 247), (377, 252), (380, 243), (380, 230), (377, 223), (383, 217),
        (393, 210), (403, 203), (413, 200), (420, 210), (423, 223), (433, 230), (447, 232), (457, 237), (467, 242)],
       [3, 2.5, 2.2, 2.2, 2, 2, 2, 1.8, 1.8, 1.8, 1.7, 1.6, 1.6, 1.5, 1.4, 1.2, 1, 0.5]),
     S([(380, 233), (390, 225), (398, 217), (400, 227), (407, 230)], [0.8, 0.9, 0.9, 0.8, 0.5])],
    # 5  (218) it flattens along the top: a hook up to 380,192 then a wavy run right at y ~200 to 460
    [S([(337, 236), (347, 231), (355, 232), (362, 246), (367, 247), (372, 229), (373, 216), (378, 202), (380, 192),
        (388, 196), (397, 199), (407, 196), (415, 199), (423, 204), (433, 202), (447, 204), (460, 202)],
       [2.5, 2.3, 2.2, 2, 1.8, 1.8, 1.8, 1.8, 1.7, 1.7, 1.6, 1.6, 1.5, 1.5, 1.3, 1.1, 0.5]),
     S([(355, 236), (360, 246), (366, 247)], [1, 1, 0.6]),
     S([(380, 222), (390, 212), (400, 204)], [0.8, 0.8, 0.5])],
    # 6  (219) a white-hot diagonal streak (light) with two coral strands up to the right
    [S([(335, 233), (350, 220), (365, 207), (380, 195), (400, 183), (420, 175)], [1.5, 2, 2, 2, 1.6, 0.6]),
     S([(345, 233), (362, 219), (378, 206), (395, 196), (410, 186)], [0.8, 1.2, 1.2, 1, 0.5])],
    # 7  (220) gone for a frame: only the small icon (logo, not drawn) at 320,252 (221 the same)
    [],
    # 8  (222) a strand loop low left of the icon and two short strands falling at x ~332-355 (223 held)
    [S([(300, 262), (294, 256), (286, 253), (276, 253), (262, 257), (256, 263), (258, 271), (262, 277), (276, 279),
        (286, 281), (296, 289)], [0.8, 1.3, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.4, 1.3, 0.6]),
     S([(332, 192), (334, 205), (336, 215), (333, 228), (338, 236)], [0.6, 1.1, 1.1, 1, 0.5]),
     S([(355, 192), (352, 205), (346, 215), (342, 225)], [0.6, 1, 1, 0.5])],
    # 9  (224) a big arch from the bottom left over to the icon, a strand rising right of it
    [S([(240, 288), (234, 274), (242, 256), (254, 240), (266, 232), (274, 229), (282, 236), (290, 244), (300, 250),
        (304, 260), (302, 268)], [0.8, 1.6, 1.6, 1.5, 1.5, 1.4, 1.4, 1.4, 1.3, 1.2, 0.6]),
     S([(310, 275), (322, 254), (334, 234), (340, 220), (344, 204), (350, 194), (356, 184)],
       [0.5, 1, 1.2, 1.2, 1.1, 1, 0.5])],
    # 10  (225) the arch widens left (x ~218) and up (266,201); the right strand climbs to 376,182
    [S([(224, 298), (222, 277), (218, 265), (220, 251), (232, 237), (244, 227), (256, 217), (266, 201), (274, 211), (286, 223),
        (296, 233), (304, 241), (308, 247)], [0.5, 1.4, 1.6, 1.6, 1.5, 1.5, 1.4, 1.4, 1.4, 1.3, 1.3, 1.1, 0.5]),
     S([(322, 239), (332, 233), (340, 227), (352, 215), (360, 201), (368, 189), (376, 182)],
       [0.6, 1.1, 1.2, 1.2, 1.1, 1, 0.5])],
    # 11  (226) a loop round the left: down to 218,292, top 264-290,208, back to the icon
    [S([(240, 296), (232, 290), (218, 292), (214, 284), (210, 266), (210, 248), (218, 238), (230, 228), (248, 216),
        (264, 208), (280, 208), (290, 212), (294, 228), (296, 240), (302, 248)],
       [0.5, 1.2, 1.5, 1.5, 1.6, 1.6, 1.5, 1.5, 1.5, 1.4, 1.4, 1.4, 1.3, 1.2, 0.6]),
     S([(318, 236), (332, 232), (344, 220), (356, 204), (366, 190), (376, 184)], [0.6, 1.1, 1.2, 1.1, 1, 0.5])],
    # 12  (227) the loop goes squarer: left side at x ~203, top at y ~203-219
    [S([(244, 299), (240, 289), (220, 295), (208, 297), (204, 283), (202, 259), (204, 245), (210, 239), (220, 229),
        (236, 219), (252, 211), (268, 207), (284, 203), (288, 215), (290, 235), (296, 245)],
       [0.5, 1.2, 1.4, 1.5, 1.5, 1.6, 1.6, 1.5, 1.5, 1.5, 1.4, 1.4, 1.4, 1.3, 1.2, 0.6]),
     S([(336, 231), (342, 225), (348, 219), (356, 207), (364, 195), (368, 191)], [0.6, 1.1, 1.1, 1, 1, 0.5]),
     S([(340, 247), (344, 263), (338, 271)], [0.6, 0.9, 0.5])],
    # 13  (228) the strands go: only the icon (logo, not drawn) growing at 315,256 (229, 230 the same)
    [],
    # 14  (231) a small zigzag loop right of the icon
    [S([(336, 260), (342, 258), (350, 256), (358, 254), (364, 250), (368, 256), (372, 260), (364, 264), (354, 270),
        (344, 266), (338, 262)], [0.5, 1, 1.2, 1.2, 1.2, 1.2, 1.2, 1.2, 1.1, 1, 0.5])],
    # 15  (232) a jagged strand in from the left to the icon, a jagged loop at its right
    [S([(240, 231), (252, 241), (264, 239), (262, 229), (274, 235), (280, 245), (292, 247), (300, 253)],
       [0.6, 1.3, 1.4, 1.4, 1.4, 1.3, 1.2, 0.5]),
     S([(332, 251), (344, 247), (356, 239), (364, 243), (374, 251), (386, 249), (380, 263), (376, 269), (362, 285),
        (356, 275), (346, 271), (338, 267)], [0.5, 1.2, 1.4, 1.4, 1.4, 1.4, 1.4, 1.4, 1.3, 1.2, 1.1, 0.5])],
    # 16  (233) the left strand zigzags out past x 180, the right loop grows to 402,235 and down to 360,295
    [S([(180, 218), (190, 220), (202, 235), (215, 262), (222, 240), (227, 212), (237, 217), (242, 227), (245, 242),
        (255, 220), (262, 222), (270, 237), (280, 245), (292, 252)],
       [0.6, 1.5, 1.6, 1.6, 1.6, 1.6, 1.5, 1.5, 1.5, 1.5, 1.4, 1.4, 1.3, 0.6]),
     S([(337, 270), (340, 260), (345, 237), (357, 225), (367, 237), (377, 242), (390, 240), (402, 235), (395, 255),
        (390, 265), (377, 277), (367, 282), (360, 295), (352, 282), (345, 277), (337, 270)],
       [0.8, 1.4, 1.5, 1.6, 1.6, 1.5, 1.5, 1.4, 1.5, 1.5, 1.5, 1.5, 1.5, 1.4, 1.3, 0.8])],
    # 17  (234) the same two loops a touch bigger; the icon grows (r ~29)
    [S([(180, 216), (192, 216), (202, 233), (212, 258), (222, 243), (227, 228), (222, 206), (230, 201), (242, 206),
        (245, 218), (255, 218), (270, 228), (280, 243), (287, 258)],
       [0.6, 1.5, 1.6, 1.6, 1.6, 1.6, 1.5, 1.5, 1.5, 1.5, 1.4, 1.4, 1.3, 0.6]),
     S([(338, 286), (350, 253), (362, 248), (370, 256), (385, 251), (397, 246), (390, 263), (392, 278), (377, 283),
        (365, 291), (352, 298), (347, 288), (338, 286)],
       [0.6, 1.4, 1.5, 1.5, 1.5, 1.4, 1.5, 1.5, 1.5, 1.5, 1.4, 1.3, 0.6]),
     S([(357, 214), (360, 230), (352, 250)], [0.5, 1, 0.5])],
    # 18  (235) the left strand drops a tail to 190,262; the right loop is squarer
    [S([(190, 262), (195, 247), (192, 217), (205, 232), (215, 259), (222, 242), (227, 219), (222, 204), (232, 199),
        (242, 209), (255, 219), (267, 227), (280, 242), (290, 252)],
       [0.5, 1.3, 1.5, 1.6, 1.6, 1.6, 1.6, 1.5, 1.5, 1.5, 1.4, 1.4, 1.3, 0.6]),
     S([(345, 277), (350, 267), (357, 247), (370, 234), (385, 242), (397, 234), (390, 252), (392, 272), (380, 282),
        (365, 292), (352, 297), (347, 287), (345, 277)],
       [0.6, 1.4, 1.5, 1.5, 1.5, 1.4, 1.5, 1.5, 1.5, 1.5, 1.4, 1.3, 0.6])],
    # 19  (236) the loops drift left: a twisted loop at x ~188-283, a squared loop round the icon's right
    [S([(188, 212), (200, 215), (202, 237), (212, 257), (225, 250), (240, 240), (242, 227), (225, 220), (217, 205),
        (225, 202), (237, 207), (247, 210), (255, 220), (265, 237), (272, 250), (282, 255)],
       [0.6, 1.4, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.4, 1.4, 1.4, 1.3, 1.2, 0.5]),
     S([(360, 232), (360, 252), (375, 262), (387, 260), (385, 275), (377, 290), (360, 297), (350, 302), (345, 287),
        (330, 282), (322, 282)], [0.5, 1.3, 1.4, 1.4, 1.4, 1.4, 1.4, 1.3, 1.3, 1.2, 0.5])],
    # 20  (237) the left strand thins into a crooked line, the right loop hangs lower
    [S([(190, 213), (197, 211), (200, 228), (205, 243), (210, 261), (222, 253), (237, 246), (242, 233), (240, 219)],
       [0.5, 1.2, 1.3, 1.3, 1.3, 1.3, 1.2, 1.1, 0.5]),
     S([(275, 243), (282, 251), (290, 258)], [0.5, 1, 0.5]),
     S([(355, 248), (360, 263), (367, 276), (370, 293), (360, 298), (340, 296), (315, 288), (312, 303)],
       [0.5, 1.2, 1.3, 1.3, 1.3, 1.2, 1.1, 0.5])],
    # 21  (238) only thin bits left: a crooked loop at x ~197-275 and a short strand at the icon's right
    [S([(197, 209), (200, 227), (205, 247), (212, 262), (222, 257), (240, 234), (230, 217), (220, 202), (235, 199),
        (247, 207), (257, 227), (270, 247), (275, 262)], [0.5, 1, 1.1, 1.1, 1, 1, 1, 1, 1, 1, 1, 1, 0.5]),
     S([(355, 267), (358, 282), (360, 297)], [0.5, 1, 0.5])],
    # 22  (239) strands hang under the icon's ring: two legs and a short bridge
    [S([(295, 262), (290, 272), (285, 288), (288, 305)], [0.5, 1.2, 1.3, 0.6]),
     S([(343, 276), (348, 284), (350, 292), (345, 303)], [0.5, 1.2, 1.2, 0.5]),
     S([(305, 280), (320, 283), (335, 279)], [0.5, 1, 0.5])],
    # 23  (240) the left leg runs down from the ring to 278,303; bits at the bottom right
    [S([(290, 234), (288, 253), (285, 273), (285, 288), (278, 303)], [0.5, 1.3, 1.4, 1.3, 0.6]),
     S([(330, 288), (328, 301), (313, 303)], [0.5, 1.1, 0.5]),
     S([(300, 293), (310, 291)], [0.6, 0.5])],
    # 24  (241) the same two legs, a touch shorter at the right
    [S([(292, 234), (288, 257), (285, 279), (290, 297), (285, 307)], [0.5, 1.3, 1.4, 1.3, 0.6]),
     S([(327, 280), (332, 292), (322, 302)], [0.5, 1.1, 0.5])],
    # 25  (242) one jagged star-shaped loop just left of the icon
    [S([(265, 233), (259, 239), (249, 246), (262, 255), (259, 274), (256, 286), (265, 296), (271, 280), (281, 274),
        (274, 261), (281, 249), (274, 239), (271, 233), (265, 233)],
       [1, 1.3, 1.4, 1.4, 1.4, 1.4, 1.4, 1.4, 1.4, 1.4, 1.4, 1.3, 1.2, 1])],
    # 26  (243) a few short broken crackles at the left
    [S([(203, 214), (206, 226), (204, 236)], [0.5, 0.9, 0.5]),
     S([(240, 236), (250, 231), (259, 229)], [0.5, 0.9, 0.5]),
     S([(266, 246), (271, 251), (276, 256)], [0.5, 0.8, 0.5])],
    # 27  (244) the white-hot flash: a solid white comet from x ~218 to its point at 468,263 (DRAWINGS_flash)
    [],
    # 28  (245) the coral pill is out (big circle at the left, round right end at 468) with the flash still in it
    [D(228, 253, 47, 47), S([(260, 253), (437, 253)], [31, 31]), LOGO(228, 253)],
    # 29  (246) the flash pulls into a comet streak; circle r ~46 at 226,253, capsule y 224-281 to 456
    [D(226, 253, 46, 46), S([(250, 252.5), (427.5, 252.5)], [28.5, 28.5]), LOGO(226, 253)],
    # 30  (247) the streak thins; the circle rides up a little (225,249)
    [D(225, 249, 47, 47), S([(250, 252.5), (427.5, 252.5)], [28.5, 28.5]), LOGO(225, 249)],
    # 31  (248) only white streak remnants (light) over the set pill, right end 459
    [D(222, 249, 47, 47), S([(250, 252.5), (430.5, 252.5)], [28.3, 28.3]), LOGO(222, 249)],
    # 32  (249) the circle swells (r ~54) as the words start (250 the same)
    [D(216, 253, 54, 54), S([(250, 252.5), (430.5, 252.5)], [28.3, 28.3]), LOGO(216, 253)],
    # 33  (251) it eases back
    [D(213, 253, 52, 52), S([(250, 253), (431, 253)], [29, 29]), LOGO(213, 253)],
    # 34  (252) THE HOLD 252-362 (read at 252, 268, 300): circle r ~48 at 208,253 (deeper coral, drawn in the
    # pill colour), capsule y 223-283 with its round right end at 461; the white crackles rising off the top now and
    # then are light (skipped)
    [D(208, 253, 48, 48), S([(250, 253), (431, 253)], [30, 30]), LOGO(208, 253)],
    # 35  (363) exit: the words are erasing (358-366); everything swells: circle r ~55, pill y 216-291 to 459
    [D(212, 252, 55, 55), S([(250, 253.5), (421.5, 253.5)], [37.5, 37.5]), LOGO(210, 252, 40)],
    # 36  (364) the circle moves right (216,252), pill y 218-289 to 454
    [D(216, 252, 55, 55), S([(250, 253.5), (418.5, 253.5)], [35.5, 35.5]), LOGO(216, 252, 42)],
    # 37  (365) the pill pulls back (right end 423) and fattens, the circle slides to 258 (light crackles: skipped)
    [D(258, 253, 51, 51), S([(258, 254), (379, 254)], [44, 44]), LOGO(259, 253, 43)],
    # 38  (366) a stubby capsule x 245-392, y 202-304, the circle at 296
    [D(296, 253, 51, 51), S([(296, 253), (341, 253)], [51, 51]), LOGO(296, 253, 43)],
    # 39  (367) almost round: x 257-383, y 199-306
    [S([(310, 252.5), (330, 252.5)], [53, 53]), LOGO(314, 253, 41)],
    # 40  (368) the circle, a touch wide (r ~61 x 57) at 320,251 (369 held)
    [D(320, 251, 61, 57), LOGO(318, 251, 44)],
    # 41  (370) settles lower (371, 372 held)
    [D(321, 255, 59, 57), LOGO(320, 255, 43)],
    # 42  (373) a touch narrower (374 held)
    [D(320, 256, 56, 58), LOGO(321, 255, 41)],
    # 43  (375) it shrinks: r ~53
    [D(324, 255, 53, 53), LOGO(324, 255, 38)],
    # 44  (376) r ~47; the ring almost reaches the rim
    [D(320, 252, 47, 48), LOGO(320, 252, 37)],
    # 45  (377) r ~41, the ring gone, only the logo (hole ~25)
    [D(321, 253, 41, 42), LOGO(320, 252, 25)],
    # 46  (378) r ~36
    [D(320, 253, 36, 36), LOGO(320, 253, 17)],
    # 47  (379) r ~26, a tiny logo
    [D(320, 254, 26, 25), LOGO(320, 254, 9)],
    # 48  (380) gone (the cut to the split screen is at 381)
    [],
] # end DRAWINGS

DRAWINGS_flash = [[] for _ in range(27)] + [
    # 27  (244)
    [P([(468, 263), (440, 229), (402, 213), (359, 204), (327, 201), (302, 197), (284, 201), (265, 216), (243, 229),
        (227, 244), (218, 260), (227, 269), (243, 282), (265, 291), (290, 297), (327, 304), (377, 301), (415, 291),
        (446, 279)])],
    # 28  (245)
    [P([(196, 253), (221, 234), (243, 216), (265, 202), (290, 197), (327, 203), (390, 231), (434, 244), (465, 253),
        (440, 262), (390, 272), (327, 278), (296, 284), (265, 291), (234, 284), (209, 272), (196, 263)])],
    # 29  (246) the comet streak with spikes over the circle top
    [P([(181, 252), (188, 243), (225, 228), (250, 206), (313, 209), (356, 224), (419, 238), (463, 256), (419, 265),
        (356, 274), (294, 284), (256, 290), (225, 278), (188, 262)])],
    # 30  (247) thinner
    [P([(181, 249), (213, 224), (250, 199), (306, 209), (356, 228), (463, 256), (419, 262), (369, 268), (306, 274),
        (244, 281), (188, 256)])],
] + [[] for _ in range(len(FRAMES) - 31)]  # end DRAWINGS_flash

ORDER = ["DRAWINGS", "DRAWINGS_flash"]
COLOURS = {"DRAWINGS": "#ef5262", "DRAWINGS_flash": "#ffffff"}
STYLE = "flat"
TITLES = [
    {"text": "NEW VIDEO", "cx": 350, "cy": 254, "size_px": 18, "colour": "#ffffff", "t_in": 8.3, "t_out": 11.95,
     "front": True},
]

# The «Tu logo» slot over the YouTube hole during the hold (ref_pack.logo): centre and side in sim px, times in s.
LOGOS = [{"cx": 208.5, "cy": 253.5, "size": 60, "t_in": 8.4, "t_out": 12.07}]


# --- Second pass: the white-hot cores of the strands (DRAWINGS_core, white, in front of the coloured body) ---------
# Each strand is a white-hot line with a coloured glow round it; the coloured body is the inner glow. The core runs
# along the strand's own centre-line (the same points read for the body) at a fraction k of its half-width, tapered
# to 0.4 at both ends; k (and where the white stops) read by eye on each drawing at 2-4x grid crops.


def _core(st, k, a=0, b=None, cap=1.6):
    pts, hws = st[1][a:b], st[2][a:b]
    h = [round(min(cap, max(0.4, w * k)), 2) for w in hws]
    h[0] = h[-1] = 0.4
    return S(pts, h)


def _cores(items, spec, cap=1.6):
    """spec: one k for every strand of the drawing, or a list per strand (0 = no core, (k, a, b) = points a..b)."""
    strands = [it for it in items if it[0] == "s" and max(it[2]) <= 4]
    if not isinstance(spec, list):
        spec = [spec] * len(strands)
    out = []
    for st, sp in zip(strands, spec):
        k, a, b = sp if isinstance(sp, tuple) else (sp, 0, None)
        if k and len(st[1][a:b]) >= 2:
            out.append(_core(st, k, a, b, cap))
    return out

# k per drawing (default 0.6): 0 the white fades out past 418,270; 1 the lower strand is pinker; 6 the diagonal
# streak is white-hot almost to its edge; 14 the small loop is pink with a thin white line; 22-24 thin legs.
CORE_K = {0: [(0.6, 0, 9)], 1: [0.6, 0.45], 6: [0.8, 0.5], 14: 0.45, 22: 0.55, 23: 0.55, 24: 0.55}
DRAWINGS_core = [_cores(d, CORE_K.get(i, 0.6)) for i, d in enumerate(DRAWINGS)]
ORDER = ["DRAWINGS", "DRAWINGS_core", "DRAWINGS_flash"]
COLOURS["DRAWINGS_core"] = "#fff6f8"
GLOW_core = ("#ff5c78", 18, 0.8)     # the coral-pink glow round the strands (only the strands: the pill has none)
