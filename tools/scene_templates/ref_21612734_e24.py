"""21612734 E24 (Elemento: ola que gira), drawing by drawing. STATUS: IN PROGRESS - 8 of ~42 drawings done
(frames 1406, 1407, 1409, 1410, 1411, 1412, 1414, 1415; 24 drawings/s inside 30 fps, 1408 and 1413 hold the drawing
before). t0 = 46.8667 s. RESUME AT FRAME 1416 (47.2000 s). Still to draw (ref_frames.py 46.8 48.9): 1416, 1417, 1419,
1420, 1421, 1422, 1424, 1425, 1426, 1427, 1429, 1430, 1431, 1432, 1434, 1435, 1436, 1437, 1439, 1440, 1441, 1442,
1444, 1445, 1446, 1447, 1449, 1450, 1451, 1452, 1454, 1455, 1456, 1457, 1459 (1459: a couple of tiny specks near
(270,345); end with an empty drawing if the next frames are dark; 1467 is already E25, the flame).
Read by eye off the grid (60,20,140,140 at 2.5; 40,20,200,180 at 2.5; 40,20,260,200 at 2; 200,20,330,180 at 2.5)
and written by hand; checked with the scratch dif.py view (white both, red reference only, green ours only), two
passes each. Sim px. --box 40,20,340,360 so far (the wave later reaches about x 40-400, y 40-330).
What happens (from the 4 fps sheet): a white tooth appears under the logo at (95,40), grows into a comma, its foot
sweeps right into a wide crescent with dark slots (1414) whose right end curls up into a round head (1415); then
(still to draw) the wave rolls over into a «?»-shaped hook with splinters at its back (47.4-47.7), turns into a
U-shaped curl with flying bits (48.0), shrinks to a small hook at the right with specks (48.33) and is gone (48.6).
Colours: DRAWINGS = #ffffff (flat white over the dark vignette page).
No text.
Not captured: the mister FLASH logo (not drawn; the first drawings sit under it)."""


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


FRAMES = [1406, 1407, 1409, 1410, 1411, 1412, 1414, 1415]
TIMES = [round(f / 30.0, 4) for f in FRAMES]
DRAWINGS = [
    # 0 1406: a thin white tooth appears under the logo, tip up-right
    [S([(98.8, 35.2), (95.5, 40), (93.5, 45), (93, 49)], [0.4, 1.3, 2, 1.8])],
    # 1 1407: it lengthens down-left
    [S([(95, 40), (90.5, 47), (87, 54), (85, 60), (84.5, 63)], [0.4, 1.5, 2.4, 2.8, 2.4])],
    # 2 1409: a fat comma
    [S([(93, 44), (89.5, 50), (85.5, 57), (83.5, 64), (83, 71), (84, 76)], [0.5, 2.5, 4.5, 5.5, 5, 3])],
    # 3 1410: a long comma hanging down
    [P([(90, 48), (86, 55), (81, 62), (76, 72), (74, 85), (75, 97), (78, 106), (84, 112), (90, 111), (92.5, 106),
        (90.5, 98), (88.5, 88), (88, 75), (88, 62)])],
    # 4 1411: the comma swells, its foot turning right
    [P([(86.8, 55.2), (82, 62), (78, 70), (75.5, 82), (74, 100), (76, 112), (80, 123), (86.5, 130.5), (96, 135.5),
        (106, 135), (112.5, 129), (112, 121), (103, 111), (95.5, 102), (90, 91), (87, 80), (86.5, 68)])],
    # 5 1412: the foot sweeps right into a crescent
    [P([(82, 66), (78, 74), (75.5, 84), (74.5, 100), (77, 110), (78.5, 118), (83.5, 128.5), (88.5, 138), (95, 147), (101.5, 153.5),
        (114, 159), (127, 157.5), (134.5, 151), (135, 145), (134, 137), (126, 127), (112, 120), (98, 108), (92, 100),
        (88, 92), (85, 82), (83.5, 73)])],
    # 6 1414: a wide crescent sweeping right, two dark slots in it
    [P([(79, 72.5), (81, 88), (89, 102), (102, 114.5), (121, 125), (141, 133.5), (165, 139), (200, 141.5),
        (230, 141), (234, 145), (234, 157.5), (227.5, 165), (205, 172), (175, 177), (145, 176), (121, 168),
        (102, 155), (87, 135.5), (77.5, 115), (76, 95), (77, 77.5)]),
     HS([(127.5, 131), (137.5, 136), (146, 138)], [0.8, 1.8, 1]), HS([(137.5, 168.5), (150, 170), (160, 170.5)], [0.8, 1.8, 0.8])],
    # 7 1415: the crescent's right end curls up into a round head
    [P([(79, 75), (83.5, 92), (94, 107), (111, 120), (136, 130.5), (170, 138), (200, 137), (225, 122), (240, 104),
        (250, 92), (260, 82), (272, 81), (284, 84), (291, 94), (293, 102), (292, 113), (282, 132), (270, 143),
        (254, 155), (233, 167), (212, 172), (200, 174), (170, 176), (140, 172.5), (110, 160), (90, 140), (79, 115),
        (77, 90)]),
     HS([(102, 136), (106, 140), (109, 144)], [0.5, 1.3, 0.5]), HS([(128, 134.5), (140, 139), (155, 142)], [0.8, 2, 0.8]),
     HS([(142, 169), (152, 170), (165, 171)], [0.6, 1.6, 0.6])],
]
COLOURS = {"DRAWINGS": "#ffffff"}
