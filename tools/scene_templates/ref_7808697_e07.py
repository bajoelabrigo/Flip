"""7808697 e07 (a row of smoke rings flying left), drawing by drawing: 10 drawings at 24 drawings/s (15.017 s on),
read by eye off the grid and written by hand as elliptical loops. Sim px. White cartoon smoke with a pale-blue cel
shadow: four nested upright smoke rings seen side-on, the front one biggest; they slide left and swell as they come,
the rims lumpy and broken by gaps (the shot cuts at 15.42 s)."""

import math


def S(pts, hws):
    return ("s", pts, hws)


def D(cx, cy, rx, ry, ang=0.0):
    return ("d", cx, cy, rx, ry, ang)


def R(cx, cy, rx, ry, hw, n=28):
    """One ring: a closed elliptical stroke, a little thicker on its left (front) side."""
    pts, hws = [], []
    for k in range(n + 1):
        a = 2 * math.pi * k / n
        pts.append((cx + rx * math.cos(a), cy + ry * math.sin(a)))
        hws.append(hw * (1.0 - 0.25 * math.cos(a)))
    return S(pts, hws)


STYLE = "core"
PALETTE = ("#f3fbfd", "#b5d9e4", "#ffffff", "#9cc5d3")
COLOURS = {"DRAWINGS": "#f3fbfd"}

TIMES = [15.0167, 15.0500, 15.1000, 15.1333, 15.1833, 15.2167, 15.2667, 15.3000, 15.3500, 15.3833]

DRAWINGS = [
    # 0  four rings, small, on the right
    [R(411, 178, 15, 47, 4), R(434, 180, 15, 38, 3), R(455, 178, 9, 32, 2.5), R(467, 180, 4, 12, 2)],
    # 1
    [R(380, 182, 15, 60, 6), R(408, 182, 12, 55, 4), R(436, 185, 13, 45, 4), R(460, 183, 5, 17, 2)],
    # 2
    [R(349, 182, 29, 63, 7), R(388, 182, 22, 57, 5), R(418, 183, 13, 52, 4), R(441, 180, 10, 23, 3)],
    # 3
    [R(326, 182, 22, 70, 5), R(358, 183, 14, 62, 4), R(385, 183, 12, 52, 3.5), R(410, 183, 8, 35, 3)],
    # 4
    [R(307, 181, 28, 73, 6), R(340, 183, 22, 65, 5), R(366, 185, 22, 58, 4), R(397, 188, 10, 30, 3)],
    # 5
    [R(285, 176, 31, 81, 6), R(321, 178, 26, 75, 5), R(345, 180, 18, 62, 4), R(366, 188, 13, 50, 3)],
    # 6
    [R(265, 178, 34, 78, 6), R(311, 178, 26, 75, 5), R(345, 182, 13, 66, 4), R(363, 188, 10, 48, 3)],
    # 7
    [R(252, 175, 39, 83, 6), R(292, 182, 23, 75, 5), R(329, 180, 18, 66, 4), R(352, 185, 10, 45, 3)],
    # 8
    [R(240, 174, 45, 86, 6), R(298, 180, 29, 78, 6), R(332, 184, 15, 66, 4), R(348, 190, 11, 55, 3)],
    # 9
    [R(227, 172, 39, 84, 6), R(283, 180, 24, 78, 5), R(311, 182, 16, 70, 4), R(332, 186, 11, 52, 3)],
]
