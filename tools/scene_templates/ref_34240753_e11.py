"""34240753 E11 (Título líquido: chorro naranja «FOR MORE COOL STUFF», over the glass), drawing by drawing, read by eye
off the grid and written by hand. Sim px. --box 0,0,640,360. 30 fps; video 45.37-48.37 s (the swap 1363-1383, empty
1385-1410, the exit 1411-1449, empty from 1451). Split from E10 at the swap (one orange stream, three passes).
STATUS: done -- 35 entries: the swap 1361-1385 on twos (+1 at 1363), the exit 1410-1451 on twos. Read at 1.0-1.5x grid
crops, checked with the red outline on the reference (scratch ti-34240753/e11/c1-c2); accepted at about +-5 px (the
streaks and dashes of the swap +-6-8 px).
What happens: swap: 1363 an orange drop at the left edge (15-32, 190-222); 1365-1369 it shoots right as a tapered
streak into a wide band over CHECK / OUR (x 140-270, y 140-180), with drops under it; 1371-1379 the band and its
streaks run right across both lines (x 250-550 by 1377-1379) and the old letters scramble into glyph noise and come
back as the new words as it passes (sweep x ~100 at 1366, ~25 px per frame); 1381-1383 the last streak leaves at the
right (x 510-600) as dashes; gone 1385. Exit: 1411 a drop at the bottom under the C (157,358); 1413-1423 it rises as
a thin wavy thread to the C with a little bulb on top, thinning; 1425 it waves; 1427-1429 its bottom curls into a
crescent at the bottom left (x 90-255, y 280-357) and C O O L are pulled off along it; 1431 thin crescent and dashes;
1431-1441 a new teardrop thread rises at x ~462 under STUFF (S T U F F pulled off), waving at 1441; 1443 it coils
into an S (x 415-495, y 257-357); 1445 it breaks into crescents and a ring (FOR MORE pulled into it, E first);
1447-1449 thin crescents and dashes; gone 1451.
Corrections to the LIST: the exit stream rises from the bottom twice (x ~157 under the C at 1411, x ~462 under STUFF
at 1431), it does not drop from the top at x ~383; the swap starts at 1363 and is done by 1385; the words: FOR MORE
x 167-473, caps 132-177; COOL STUFF x 138-503, caps 186-231 (read at 1.8x on frame 1400).
Lists: DRAWINGS (#f7a81b, the orange liquid; STYLE core).
Text (TITLES): same face as E10 (Fredoka Bold): FOR MORE 62 (renders 305 wide, reference 306), COOL STUFF 61 (365,
reference 365). One TITLE per letter: t_in when the swap sweep has passed it (old letter out + 4 frames of scramble),
t_out when the exit stream pulls it off (C 1426 ... F 1439; E 1440 ... F 1448).
Not captured: the scrambled glyphs of the swap (4 frames per letter, left as a gap between the old and new TITLE);
the letters' flight along the stream into the curl (they vanish in place); their shine strokes and dark edge;
specks under ~1.5 px; the odd frames 1364-1384 and 1412-1450 (on twos).
TITLE AUDIT (2026-12-03): the source promo's own English sample text («FOR MORE / COOL STUFF») is not copied: the
titles say «PARA MÁS / COSAS GENIALES» (Spanish sample text the user edits) at the same place; sizes and letter
positions refitted to the old line widths (measured with PIL on the same font). Everything above about the text
describes the reference. Line 2 size 45.2 (was 61); each new letter takes the out frame of the nearest old letter
(t_in still follows x)."""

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


_M = {
    1361: [],
    1363: [S([(15, 191), (20, 202), (27, 213), (32, 222)], [3, 6, 6, 4])],
    1365: [S([(57, 232), (80, 228), (105, 220), (125, 208), (137, 200)], [1, 4, 7, 8, 5]), D(37, 226, 10, 3, 10),
           D(142, 243, 8, 8)],
    1367: [P([(140, 200), (150, 182), (165, 172), (182, 168), (190, 176), (185, 186), (170, 192), (160, 205), (150, 222),
              (135, 235), (128, 230), (130, 215)]), D(92, 222, 9, 3, -20), D(57, 232, 7, 2.5), D(118, 213, 6, 3)],
    1369: [P([(143, 172), (145, 155), (155, 143), (175, 140), (200, 141), (225, 148), (250, 155), (268, 160), (265, 172),
              (240, 176), (210, 180), (180, 180), (158, 178)]), S([(165, 190), (175, 183), (187, 178)], [2, 4, 2]),
           D(150, 203, 5, 4), D(103, 217, 5, 2.5)],
    1371: [S([(80, 148), (95, 143), (107, 141)], [3, 4, 2]), D(196, 173, 7, 3, -15), D(158, 186, 5, 2),
           D(263, 180, 20, 15, -10), S([(247, 212), (270, 222), (300, 228), (327, 226)], [3, 8, 9, 5]), D(110, 215, 3, 2)],
    1373: [D(130, 200, 11, 17, 10), S([(120, 145), (145, 145), (167, 142)], [4, 5, 3]),
           P([(300, 200), (320, 188), (345, 178), (370, 170), (390, 160), (405, 150), (410, 158), (400, 170), (380, 185),
              (355, 195), (335, 205), (315, 215), (300, 218), (290, 212)]),
           D(283, 186, 10, 3), D(276, 221, 7, 3), D(307, 224, 13, 3, -10), D(380, 230, 10, 7, -30)],
    1375: [P([(145, 160), (165, 155), (190, 158), (212, 165), (222, 176), (210, 184), (185, 181), (160, 174), (145, 168)]),
           S([(160, 232), (190, 228), (215, 222), (240, 212), (267, 201)], [2, 6, 7, 6, 3]), D(293, 193, 5, 3),
           D(388, 178, 18, 16), D(360, 183, 10, 3, -20),
           S([(408, 206), (395, 220), (378, 235), (365, 250), (360, 258)], [5, 8, 8, 6, 3])],
    1377: [D(232, 174, 12, 4), D(265, 160, 14, 10, -30), S([(272, 178), (260, 195), (250, 210), (242, 222)], [6, 8, 8, 4]),
           D(197, 222, 7, 3), D(282, 145, 6, 5),
           S([(405, 153), (440, 145), (480, 142), (520, 145), (528, 150)], [2, 4, 5, 4, 2]),
           P([(387, 212), (410, 203), (440, 195), (460, 190), (480, 192), (493, 200), (490, 210), (475, 213), (455, 210),
              (430, 212), (405, 216)]), D(377, 229, 10, 4, -20)],
    1379: [S([(295, 135), (282, 150), (268, 165), (258, 178)], [4, 8, 8, 4]), D(477, 198, 17, 15), D(447, 201, 5, 3),
           S([(523, 152), (538, 158), (547, 170)], [3, 6, 4]), D(380, 224, 5, 3)],
    1381: [S([(512, 220), (530, 212), (555, 200), (580, 185), (600, 172)], [2, 6, 8, 8, 6]), D(490, 215, 5, 3),
           D(550, 175, 3, 3)],
    1383: [D(430, 160, 8, 4, 20), D(590, 182, 8, 3), D(560, 202, 10, 3, -20), D(495, 212, 8, 2)],
    1385: [],
    1410: [],
    1411: [D(157, 358, 3, 3)],
    1413: [S([(156, 288), (158, 278), (166, 274), (170, 285), (165, 305), (160, 325), (158, 345), (158, 362)],
             [2, 4, 5, 5, 5, 5, 5, 5])],
    1415: [S([(158, 212), (160, 235), (164, 260), (162, 290), (158, 320), (155, 362)], [3, 5, 5, 5, 5, 5])],
    1417: [D(155, 203, 9, 7), S([(156, 205), (157, 240), (157, 280), (156, 320), (153, 362)], [4, 4, 4, 4.5, 5])],
    1419: [D(153, 206, 6, 6), S([(155, 205), (156, 250), (157, 300), (155, 362)], [3, 3.5, 4, 4])],
    1421: [D(154, 205, 6, 5), S([(155, 208), (155, 260), (156, 310), (155, 362)], [2.5, 2.5, 3, 3])],
    1423: [S([(157, 205), (158, 250), (159, 300), (158, 352)], [2, 2.5, 2.5, 2])],
    1425: [S([(156, 212), (162, 240), (166, 270), (160, 300), (154, 330), (152, 358)], [3, 3, 3, 3, 3, 2.5])],
    1427: [S([(170, 282), (195, 295), (222, 292), (238, 305), (232, 320), (200, 324), (165, 320), (140, 318), (115, 324),
              (105, 335), (115, 348), (140, 355), (150, 356)], [2, 4, 5, 5, 5, 5, 5, 5, 5, 5, 4, 2, 1])],
    1429: [S([(257, 305), (235, 298), (200, 299), (170, 308), (142, 316), (115, 316), (92, 322), (88, 333), (105, 343),
              (130, 347)], [2, 4, 5, 5, 5, 5, 5, 4, 3, 1.5])],
    1431: [S([(95, 312), (78, 320), (72, 335), (80, 348), (95, 352)], [1, 2, 2, 2, 1]), D(137, 315, 12, 1.5),
           D(230, 305, 8, 1.5), S([(463, 325), (462, 340), (462, 362)], [1, 2.5, 3.5])],
    1433: [S([(462, 208), (462, 250), (463, 300), (462, 340), (462, 362)], [1, 2.5, 5, 7, 7])],
    1435: [S([(462, 196), (462, 240), (462, 290), (462, 330), (462, 362)], [1, 3, 5, 7, 7])],
    1437: [S([(463, 205), (463, 250), (462, 300), (462, 362)], [1.5, 4, 6, 7])],
    1439: [S([(462, 228), (462, 260), (460, 300), (458, 340), (458, 362)], [2, 4, 6, 7, 7])],
    1441: [S([(467, 218), (472, 245), (468, 270), (458, 295), (460, 320), (468, 340), (475, 358)], [3, 5, 6, 6, 6, 5, 3])],
    1443: [S([(470, 262), (445, 265), (425, 275), (430, 292), (455, 300), (480, 310), (488, 325), (475, 342), (445, 350),
              (420, 345)], [6, 7, 7, 7, 8, 9, 9, 8, 7, 5])],
    1445: [S([(420, 310), (398, 318), (390, 335), (398, 352), (420, 357)], [3, 6, 7, 6, 3]),
           S([(492, 290), (510, 282), (530, 288), (538, 303), (530, 318), (510, 325), (495, 322)], [2, 6, 7, 7, 7, 6, 2]),
           D(420, 294, 10, 2), D(455, 295, 10, 2),
           S([(430, 320), (450, 312), (475, 315), (490, 325), (480, 340), (455, 345)], [3, 5, 5, 5, 4, 2])],
    1447: [S([(398, 305), (385, 320), (383, 340), (392, 354)], [1, 3, 3, 1]), D(420, 309, 4, 2), D(450, 327, 4, 5),
           D(498, 339, 4, 8), S([(555, 290), (550, 310), (538, 330)], [1, 4, 2]), D(470, 292, 3, 2)],
    1449: [S([(553, 290), (551, 302), (548, 314)], [1, 2, 1]), S([(384, 314), (382, 328)], [1, 1.5])],
    1451: [],
}

FRAMES = sorted(_M)
TIMES = [round(f / 30.0, 4) for f in FRAMES]
DRAWINGS = [_M[f] for f in FRAMES]
ORDER = ["DRAWINGS"]
COLOURS = {"DRAWINGS": "#f7a81b"}
STYLE = "core"
# One TITLE per letter: (letter, cx, frame out). Fredoka Bold; FOR MORE 62 cy 154.5, COOL STUFF 61 cy 208.5 (frame
# 1400). In = the swap sweep (x 100 at 1366, 25 px per frame) + 4 frames of scramble.
_LINES = [
    (154.5, 61.5, [
        ("P", 185.9, 1448), ("A", 226.2, 1446), ("R", 266.8, 1445), ("A", 307.4, 1443), ("M", 369.2, 1442),
        ("Á", 416.2, 1441), ("S", 455.3, 1440),
    ]),
    (208.5, 45.2, [
        ("C", 152.9, 1426), ("O", 183.4, 1427), ("S", 212.1, 1427), ("A", 240.8, 1428), ("S", 269.5, 1429),
        ("G", 309.1, 1432), ("E", 338.9, 1432), ("N", 367.6, 1433), ("I", 388.2, 1435), ("A", 409.9, 1435),
        ("L", 439.0, 1437), ("E", 465.5, 1437), ("S", 491.5, 1439),
    ]),
]
TITLES = [{"text": _c, "cx": _x, "cy": _y, "size_px": _s, "colour": "#ffffff",
           "t_in": round((1370 + (_x - 100) / 25.0) / 30.0, 3), "t_out": round(_b / 30.0, 3), "font": "Fredoka",
           "weight": 700}
          for _y, _s, _L in _LINES for _c, _x, _b in _L]
