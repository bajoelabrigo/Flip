"""39880637 E07 (Tercio inferior: hebras cian y rosa, right half of the two-pane split, over the man's hands), drawing
by drawing, read by eye off the grid and written by hand. Sim px. --box 400,190,640,310. 30 fps, video 24.07-29.53 s.
STATUS: done -- 46 drawings between the empty start and end: the shot cuts in at 722 (empty), the entry 724-736 on
twos (even frames), 737-759 on ones (2026-12-01: the white changes on the odd frames and the cyan and pink on the even
ones, each held two frames -- the odd frames are put in by _odd()), the colours held three frames 758-760, then
everything on twos on the odd frames 761-773, the hold 775-869 (one drawing), the exit 870-879 (872 held to 879),
880-885 on ones, empty from 886. Read at 2-3x crops; side-by-side checks of 728-752, 754, 760, 764, 850, and of every
frame 737-761 with the red outline (2026-12-01); accepted at about +-6 px.
What happens: a cyan sliver rises over the forearm (724-726), swells into a flame with a pink ball (728), a broad
column with pink blobs top and bottom (730-732), a round head with a pink ring hanging under it (734), leans over to
the right into a long tongue (736) and flattens into a long blob and then a bar (738-748) while pink strands stream
out to the right and curl down at the pane's right edge (738-746) and a white hook swings into a crescent, a C and an
arc at the left (742-748). The pink pours in along the bottom left (748-750), spreads under the cyan (752) and squares
into the bottom bar with drips (754-758); white arcs, a cup, a slash and a smile cross the bars (754-768) and fade to
specks at the pink bar's right (770-774). Hold: cyan bar 407-559 x 230-257 over the pink bar 407-560 x 263-292. Exit:
both stretch a little (870-879), the pink squeezes to the centre (880-884), then the cyan (882-885).
Lists, back to front: DRAWINGS_pink (#dc5a90, the bottom bar), DRAWINGS_cyan (#77d3fa, the column, blob and top bar;
the "cyan-to-white" gradient is too faint to see, read at five points of the hold, so one flat colour), DRAWINGS
(#ffffff, hooks, arcs and specks), DRAWINGS_pfront (#dc5a90, the pink balls, rings, strands and drops that lie over
the cyan at 728-756).
RR() is a rounded bar from its corners (x0, y0, x1, y1) and radius as read.
Text (TITLES, front): EDWARD JOHNSON (white on the cyan bar, x 422-537, caps y 240-250) and PROFESSOR (white on the
pink bar, x 442-515, caps y 272-282), read on 870; the list's "dark navy" is only the letters' thin shadow. They
write on letter by letter (EDWARD JOHNSON about 748-766, PROFESSOR about 758-774): t_in about halfway. They squeeze
out with the bars (t_out 29.47 / 29.4).
Gloss (2026-12-01): the bars' soft light in the hold, read frame by frame, as see-through lists in front:
DRAWINGS_glossc (#d0fff8, pale mint on the cyan bar: in from the left 786-793, draws back to the right end 802-804 and
comes back 805-807, recedes to the left 819-822) and DRAWINGS_glossp (#ffa8d8, light pink on the pink bar: opens from
the middle 782-784, leaves to the right 796-804; in from the left 821-823, leaves to the right 834-838). Their soft, blotchy edges are
drawn as straight hard edges.
Not captured: the cyan's soft see-through edge where the thumb crosses it at 738-740 is drawn solid; the pink strand
lumps at the right edge are a few drops; the white letters showing through at 750-756 are not holes; specks under
~1 px dropped.
TITLE AUDIT (2026-12-03): the source promo's own English sample text («PROFESSOR») is not copied: the titles say
«CATEDRÁTICO» (Spanish sample text the user edits) at the same place; sizes and letter positions refitted to the old
line widths (measured with PIL on the same font). Everything above about the text describes the reference. The name
(EDWARD JOHNSON) is kept."""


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


def RR(x0, y0, x1, y1, r, hole=False):
    """A rounded bar: the four corners (read off the grid) with arcs of radius r."""
    import math
    corners = []
    for cx, cy, a0 in ((x1 - r, y0 + r, -90), (x1 - r, y1 - r, 0), (x0 + r, y1 - r, 90), (x0 + r, y0 + r, 180)):
        corners.append([(cx + r * math.cos(math.radians(a0 + k * 30)), cy + r * math.sin(math.radians(a0 + k * 30)))
                        for k in range(4)])
    pts = []
    step = max(1.0, r * math.pi / 6)   # straight edges get points as close as the arc's, so the smoothing keeps corners
    for i, c in enumerate(corners):
        pts += c
        (ax, ay), (bx, by) = c[-1], corners[(i + 1) % 4][0]
        n = int(math.hypot(bx - ax, by - ay) / step)
        pts += [(ax + (bx - ax) * j / (n + 1), ay + (by - ay) * j / (n + 1)) for j in range(1, n + 1)]
    return ("hp" if hole else "p", [(round(x, 1), round(y, 1)) for x, y in pts])


FRAMES = [722, 724, 726, 728, 730, 732, 734, 736, 738, 740, 742, 744, 746, 748, 750, 752, 754, 756, 758, 759, 761, 763, 765,
          767, 769, 771, 773, 775, 870, 872, 880, 881, 882, 883, 884, 885, 886]   # the odd frames 737-757 are put in by _odd()
TIMES = [round(f / 30.0, 4) for f in FRAMES]

DRAWINGS_pink = [
    # 0  (722-723) the shot cuts in: nothing yet
    [],
    # 1  (724)
    [],
    # 2  (726)
    [],
    # 3  (728)
    [],
    # 4  (730)
    [],
    # 5  (732)
    [],
    # 6  (734)
    [],
    # 7  (736)
    [],
    # 8  (738)
    [],
    # 9  (740)
    [],
    # 10  (742)
    [],
    # 11  (744)
    [],
    # 12  (746)
    [],
    # 13  (748)
    [],
    # 14  (750-751) the pink pours in along the bottom left as a slanted slab
    [P([(407, 265), (430, 263), (455, 264), (470, 266), (480, 276), (490, 290), (500, 302), (503, 312), (407, 312)])],
    # 15  (752-753) the pink spreads right under the cyan bar
    [P([(407, 265), (440, 265), (465, 268), (480, 276), (500, 280), (530, 282), (555, 285), (565, 292), (563, 300),
        (545, 305), (500, 306), (450, 305), (407, 305)])],
    # 16  (754-755) the pink squares into the bottom bar, drips hanging from its right half
    [P([(410, 262), (555, 262), (560, 268), (559, 285), (550, 290), (545, 300), (540, 307), (532, 303), (525, 295),
        (510, 298), (500, 305), (493, 300), (490, 297), (410, 298), (407, 290), (407, 270)])],
    # 17  (756-757) the pink bottom bar, one drip left
    [RR(407, 264, 560, 300, 8), D(525, 302, 4, 3)],
    # 18  (758-759) the pink bottom bar, a drip at its right end
    [RR(407, 263, 560, 292, 8), S([(552, 290), (553, 300), (554, 306)], [3, 2.5, 2])],
    # 19  (759-760) the pink bottom bar
    [RR(407, 264, 560, 293, 8)],
    # 20  (761-762) the pink bottom bar
    [RR(407, 263, 560, 293, 8)],
    # 21  (763-764) the pink bottom bar
    [RR(407, 263, 560, 292, 8)],
    # 22  (765-766) the pink bottom bar
    [RR(407, 263, 560, 292, 8)],
    # 23  (767-768) the pink bottom bar
    [RR(407, 263, 560, 292, 8)],
    # 24  (769-770) the pink bottom bar
    [RR(407, 263, 560, 292, 8)],
    # 25  (771-772) the pink bottom bar
    [RR(407, 263, 560, 292, 8)],
    # 26  (773-774) the pink bottom bar
    [RR(407, 263, 560, 292, 8)],
    # 27  (775-) the hold: a pink bar under a cyan bar
    [RR(407, 263, 560, 292, 8)],
    # (870) the exit: the bars stretch a little
    [RR(406, 264, 560, 290, 8)],
    # (872) both bars at their widest
    [RR(405, 263, 564, 291, 8)],
    # (880) the pink bar starts to pull in
    [RR(406, 264, 560, 287, 8)],
    # (881) the pink bar shrinks
    [RR(410, 263, 550, 288, 8)],
    # (882) the pink bar is half size; the cyan pulls in
    [RR(436, 262, 521, 277, 5)],
    # (883) the pink is a sliver; the cyan shrinks
    [RR(464, 260, 495, 266, 2)],
    # (884) the cyan bar is small; a pink speck
    [RR(472, 261, 480, 263, 1)],
    # (885) a small cyan slip
    [],
    # (886) gone
    [],
] # end DRAWINGS_pink

DRAWINGS_cyan = [
    # 0  (722)
    [],
    # 1  (724-725) a cyan sliver over the forearm
    [S([(419, 307), (424, 300), (430, 292), (433, 289)], [1, 2.5, 2, 1])],
    # 2  (726-727) the sliver stretches up to the right
    [S([(420, 306), (428, 297), (437, 288), (445, 280), (451, 273)], [1, 3, 3.5, 3, 1.5])],
    # 3  (728-729) the cyan swells up into a tall flame
    [P([(443, 251), (455, 250), (458, 258), (462, 265), (468, 268), (465, 272), (458, 275), (452, 285), (448, 293),
        (440, 300), (430, 305), (420, 308), (418, 305), (425, 297), (432, 290), (435, 280), (437, 268), (440, 258)])],
    # 4  (730-731) the cyan grows into a broad column
    [P([(440, 238), (450, 236), (460, 240), (470, 240), (470, 255), (465, 265), (455, 275), (452, 290), (450, 300),
        (440, 302), (420, 304), (425, 298), (433, 290), (434, 275), (435, 260), (437, 247)])],
    # 5  (732-733) the cyan column fills up to the top
    [P([(428, 222), (450, 221), (462, 224), (470, 228), (475, 240), (475, 258), (468, 265), (460, 272), (452, 285),
        (440, 288), (432, 287), (430, 270), (429, 250), (428, 235)])],
    # 6  (734-735) the cyan rounds into a big head
    [P([(433, 220), (447, 212), (463, 210), (473, 215), (480, 222), (483, 235), (478, 245), (468, 252), (463, 265),
        (458, 280), (447, 285), (437, 283), (430, 270), (428, 255), (428, 235)])],
    # 7  (736-737) the cyan head leans over to the right into a long tongue
    [P([(433, 212), (443, 205), (460, 208), (475, 218), (485, 227), (500, 233), (520, 240), (526, 245), (520, 250),
        (500, 252), (480, 252), (460, 258), (447, 262), (435, 257), (430, 242), (431, 225)])],
    # 8  (738-739) the cyan stretches out to the right into a long flat blob with a drip at its left
    [P([(430, 224), (444, 214), (460, 210), (472, 214), (484, 222), (500, 230), (520, 236), (538, 238), (536, 244),
        (524, 250), (516, 256), (504, 254), (492, 246), (480, 242), (464, 244), (454, 250), (448, 264), (444, 270),
        (440, 260), (436, 244), (430, 234)])],
    # 9  (740-741) the cyan blob lengthens
    [P([(428, 222), (440, 212), (460, 208), (476, 212), (492, 218), (512, 226), (536, 232), (548, 236), (546, 242),
        (536, 248), (516, 256), (500, 256), (484, 246), (468, 242), (454, 248), (448, 258), (446, 266), (442, 258),
        (434, 246), (428, 234)])],
    # 10  (742-743) the cyan blob reaches further right
    [P([(428, 218), (444, 214), (468, 216), (492, 220), (516, 226), (540, 230), (552, 232), (550, 238), (540, 246),
        (524, 254), (512, 256), (500, 252), (484, 246), (468, 242), (454, 244), (448, 256), (446, 264), (444, 256),
        (436, 242), (428, 232)])],
    # 11  (744-745) the cyan flattens into a long bar
    [P([(428, 216), (444, 214), (480, 216), (520, 222), (544, 228), (554, 232), (552, 238), (540, 242), (520, 248),
        (500, 252), (488, 250), (468, 246), (456, 246), (448, 252), (446, 258), (442, 254), (436, 246), (428, 234)])],
    # 12  (746-747) the cyan stretches left to the pane's edge as a wavy bar
    [P([(402, 230), (425, 225), (475, 225), (525, 230), (550, 230), (556, 235), (552, 242), (525, 250), (490, 257),
        (460, 255), (430, 250), (405, 252), (401, 245)])],
    # 13  (748-749) the cyan top bar
    [P([(402, 228), (430, 225), (475, 225), (525, 228), (555, 230), (557, 238), (550, 245), (500, 250), (450, 250),
        (410, 248), (402, 243)])],
    # 14  (750-751) the cyan top bar
    [RR(407, 230, 559, 257, 8)],
    # 15  (752-753) the cyan top bar
    [RR(407, 230, 559, 258, 8)],
    # 16  (754-755) the cyan top bar
    [RR(407, 230, 559, 257, 8)],
    # 17  (756-757) the cyan top bar
    [RR(407, 230, 559, 257, 8)],
    # 18  (758-759) the cyan top bar
    [RR(407, 230, 559, 257, 8)],
    # 19  (759-760) the cyan top bar
    [RR(407, 230, 559, 257, 8)],
    # 20  (761-762) the cyan top bar
    [RR(407, 230, 559, 257, 8)],
    # 21  (763-764) the cyan top bar
    [RR(407, 230, 559, 257, 8)],
    # 22  (765-766) the cyan top bar
    [RR(407, 230, 559, 257, 8)],
    # 23  (767-768) the cyan top bar
    [RR(407, 230, 559, 257, 8)],
    # 24  (769-770) the cyan top bar
    [RR(407, 230, 559, 257, 8)],
    # 25  (771-772) the cyan top bar
    [RR(407, 230, 559, 257, 8)],
    # 26  (773-774) the cyan top bar
    [RR(407, 230, 559, 257, 8)],
    # 27  (775-) the hold
    [RR(407, 230, 559, 257, 8)],
    # (870)
    [RR(406, 231, 560, 257, 8)],
    # (872)
    [RR(405, 231, 564, 258, 8)],
    # (880)
    [RR(405, 230, 565, 257, 8)],
    # (881)
    [RR(405, 230, 564, 258, 8)],
    # (882)
    [RR(410, 232, 559, 258, 8)],
    # (883)
    [RR(410, 235, 549, 260, 8)],
    # (884)
    [RR(436, 245, 522, 259, 5)],
    # (885)
    [RR(462, 254, 495, 260, 2)],
    # (886)
    [],
] # end DRAWINGS_cyan

DRAWINGS = [
    # 0  (722)
    [],
    # 1  (724)
    [],
    # 2  (726)
    [],
    # 3  (728)
    [],
    # 4  (730)
    [],
    # 5  (732)
    [],
    # 6  (734)
    [],
    # 7  (736)
    [],
    # 8  (738-739) a white speck
    [D(484, 266, 2, 2)],
    # 9  (740-741) a white dab under the cyan
    [D(492, 266, 7, 3)],
    # 10  (742-743) a white hook under the cyan
    [D(494, 278, 5, 5), S([(496, 268), (503, 272), (500, 278)], [2, 2.5, 2])],
    # 11  (744-745) the white hook swings out into a crescent
    [P([(445, 272), (455, 269), (462, 272), (470, 278), (480, 280), (490, 279), (500, 274), (503, 276), (497, 284),
        (485, 288), (468, 288), (452, 286), (443, 280)])],
    # 12  (746-747) a thick white C under the cyan's left end
    [S([(432, 246), (430, 258), (435, 270), (447, 280), (465, 284), (485, 283), (498, 279)],
       [3, 5, 5, 4.5, 3.5, 2.5, 1])],
    # 13  (748-749) the white C opens into a tall arc at the left
    [S([(450, 223), (437, 230), (427, 248), (427, 263), (435, 275), (447, 280)], [2, 4, 5, 5, 4, 1.5]),
     D(470, 283, 3, 1)],
    # 14  (750-751) the white arc thins over the cyan bar's left
    [S([(440, 232), (450, 222), (465, 218), (480, 218)], [1, 2, 2, 1])],
    # 15  (752-753) the white arc over the cyan bar
    [S([(432, 232), (440, 224), (455, 220), (475, 219), (490, 222)], [1, 2, 2.5, 2, 1])],
    # 16  (754-755) a white arc over the cyan bar, another at the pink bar's left end
    [S([(455, 228), (470, 220), (490, 217), (505, 220)], [1, 2, 2, 1]),
     S([(418, 258), (412, 270), (412, 282), (417, 292)], [1, 2, 2, 1])],
    # 17  (756-757) the white arcs swing wider
    [S([(450, 236), (460, 225), (480, 218), (505, 220), (522, 228), (530, 238)], [1, 2, 3, 3, 2, 1]),
     S([(420, 258), (413, 272), (413, 285), (420, 293)], [1, 2.5, 2.5, 1]), D(515, 268, 1.5, 1.5)],
    # 18  (758-759) the white arc curls down over the cyan bar's right; a small arc on the pink
    [S([(505, 222), (518, 225), (528, 233), (532, 245), (527, 256), (518, 262), (510, 262)], [1, 2, 3, 3, 3, 2, 1]),
     S([(420, 292), (430, 285), (445, 282), (455, 283)], [1, 2, 2, 1])],
    # 19  (759-760) white threads cross the bars: a cup and a slash
    [S([(480, 245), (490, 253), (505, 257), (520, 254), (527, 246)], [1, 2, 2.5, 2, 1]),
     S([(443, 250), (460, 258), (480, 266), (500, 274), (515, 281)], [1, 1.5, 2, 1.5, 1]),
     S([(440, 292), (448, 285), (457, 284)], [1, 1.5, 1])],
    # 20  (761-762) the white threads: a stalk, a cup and a slash between the bars
    [S([(474, 231), (477, 240), (480, 250)], [1, 2, 1]), S([(470, 258), (485, 268), (505, 271), (520, 265)], [1, 2, 2, 1]),
     S([(455, 250), (470, 262), (487, 278)], [1, 1.5, 1])],
    # 21  (763-764) a white smile and a slash on the pink bar, a drop at the top
    [S([(470, 270), (478, 282), (490, 288), (503, 288), (512, 282)], [1, 2, 2.5, 2, 1]),
     S([(500, 265), (506, 270), (512, 275)], [1, 1.5, 1]), D(477, 220, 2, 4)],
    # 22  (765-766) the smile slides right and thins; the slash
    [S([(480, 288), (490, 292), (505, 291), (515, 285)], [1, 2, 2, 1]), S([(502, 268), (510, 275), (516, 281)], [1, 1.5, 1])],
    # 23  (767-768) a last white slash
    [S([(508, 282), (515, 275), (522, 266)], [1, 1.5, 1])],
    # 24  (769-770) a small white arc and dots at the pink bar's right
    [S([(530, 267), (537, 264), (545, 266)], [1, 1.5, 1]), D(515, 282, 1.5, 2), D(523, 277, 1.5, 1.5)],
    # 25  (771-772) the arc turns down; dots
    [S([(540, 258), (545, 263), (547, 270)], [1, 1.5, 1]), D(528, 269, 1.5, 2), D(523, 288, 1, 1)],
    # 26  (773-774) white specks fading
    [D(537, 262, 1.5, 1), D(522, 272, 1, 1), D(545, 272, 1, 1)],
    # 27  (775)
    [],
    # 28  (870)
    [],
    # 29  (872)
    [],
    # 30  (880)
    [],
    # 31  (881)
    [],
    # 32  (882)
    [],
    # 33  (883)
    [],
    # 34  (884)
    [],
    # 35  (885)
    [],
    # 36  (886)
    [],
] # end DRAWINGS

DRAWINGS_pfront = [
    # 0  (722)
    [],
    # 1  (724)
    [],
    # 2  (726)
    [],
    # 3  (728-729) a pink ball pops out on the cyan's right
    [D(458, 280, 8, 8)],
    # 4  (730-731) two pink blobs on it: one at the top, one at the bottom right
    [D(456, 232, 9, 12),
     P([(453, 270), (462, 267), (472, 272), (478, 282), (476, 292), (468, 300), (458, 300), (452, 292), (450, 282)])],
    # 5  (732-733) pink dabs at the top, a pink hook curling at the bottom right
    [D(424, 224, 5, 5), D(460, 229, 8, 11, 20),
     S([(455, 265), (450, 275), (452, 290), (458, 300), (470, 303), (480, 300), (484, 292), (480, 285), (472, 284)],
       [4, 5, 5, 5, 4, 4, 3, 3, 2])],
    # 6  (734-735) a pink blob on top, a pink flick at the left, a dab, and a pink ring hanging at the bottom
    [D(466, 202, 11, 13), S([(420, 213), (425, 222), (430, 232)], [3, 4, 2]), D(459, 229, 4, 3),
     S([(450, 257), (450, 277), (453, 293), (467, 305), (480, 303), (487, 293), (485, 283), (480, 280)],
       [3, 4, 4, 4, 4, 3, 3, 1.5])],
    # 7  (736-737) pink: a blob on top, a dab at the left, a strand along the tongue, the ring pulled long
    [D(464, 200, 9, 9), D(462, 227, 3, 2), D(432, 245, 5, 5),
     S([(462, 245), (475, 247), (490, 250), (505, 252), (520, 253), (533, 254)], [3, 4, 3, 3, 3, 1.5]),
     S([(450, 249), (447, 272), (448, 292), (455, 305), (467, 309), (480, 305), (487, 295), (485, 285)],
       [3, 3, 3, 3, 3, 3, 2, 1.5]), D(470, 272, 3, 5)],
    # 8  (738-739) pink strands stream out to the right under the cyan; short pink strokes at its left
    [S([(462, 244), (500, 252), (540, 258), (572, 264), (600, 270)], [2, 3, 3, 3, 3]),
     S([(495, 258), (520, 262), (540, 264), (572, 270), (600, 277)], [2, 4, 4, 4, 4]),
     S([(430, 238), (435, 245), (440, 252)], [3, 3, 2]), S([(447, 252), (448, 265), (447, 280)], [2, 3, 2]),
     S([(442, 276), (445, 283), (448, 290)], [2, 2, 1]), D(454, 253, 5, 3), D(480, 202, 1.5, 1.5)],
    # 9  (740-741) two pink strands along under the cyan to the right edge; a pink drip at its left
    [S([(456, 256), (480, 258), (516, 256), (540, 258), (570, 262), (600, 264)], [1.5, 2, 3, 3, 3, 3]),
     S([(495, 262), (520, 266), (550, 270), (580, 272), (600, 274)], [2, 4, 4, 4, 4]),
     S([(444, 250), (446, 258), (448, 266)], [2, 2.5, 1.5]), D(442, 276, 1.5, 1.5)],
    # 10  (742-743) pink dabs under the cyan, a pink strand and a drop at the right
    [S([(530, 258), (550, 263), (570, 268), (590, 274), (600, 278)], [2, 4, 4, 4, 3]), D(586, 276, 6, 4),
     S([(595, 277), (612, 278), (625, 272), (632, 262), (633, 252)], [5, 6, 6, 5, 3]),
     D(464, 242, 4, 2), D(457, 258, 3, 2), D(498, 263, 6, 2), D(475, 256, 5, 2),
     S([(444, 250), (446, 258)], [2, 1.5])],
    # 11  (744-745) a thin pink strand at the right, a drop and dabs
    [S([(530, 256), (555, 262), (580, 268), (595, 272)], [1.5, 3, 3, 2]),
     S([(607, 222), (610, 233), (620, 250), (628, 263), (630, 275), (623, 285), (613, 292), (600, 295)],
       [3, 3, 3, 3, 4, 4, 3, 2]), S([(575, 284), (590, 288), (600, 292)], [2, 3, 3]),
     D(465, 244, 3, 1.5), D(500, 262, 4, 1.5), D(456, 256, 2, 1.5)],
    # 12  (746-747) a long pink strand curls down at the right; pink dabs
    [S([(600, 220), (610, 235), (620, 250), (627, 265), (625, 280), (610, 295), (590, 302), (575, 307)],
       [1, 2, 2, 2, 2, 3, 4, 4]),
     D(545, 257, 4, 2), D(565, 260, 5, 2), D(550, 275, 3, 3), D(588, 272, 3, 4), D(602, 272, 3, 2),
     D(585, 287, 4, 2), D(485, 257, 3, 1.5)],
    # 13  (748-749) pink slides in at the bottom left; drops at the right
    [P([(458, 292), (470, 288), (490, 290), (510, 296), (515, 305), (500, 308), (480, 306), (462, 302)]),
     S([(602, 225), (608, 235), (615, 243)], [1, 3, 2]), D(620, 277, 6, 3), D(565, 273, 4, 1.5), D(585, 258, 2, 1.5)],
    # 14  (750-751) pink threads and specks at the right
    [S([(615, 235), (620, 250), (622, 265)], [1, 1.5, 1]), D(620, 285, 5, 2), D(560, 273, 4, 1.5), D(590, 295, 3, 1.5)],
    # 15  (752-753) pink threads and specks at the right
    [S([(617, 250), (622, 262), (625, 272)], [1, 2, 1.5]), D(578, 282, 5, 1.5), D(585, 305, 5, 1.5),
     D(560, 262, 3, 1.5)],
    # 16  (754-755) pink specks at the right
    [D(605, 290, 3, 1.5), D(615, 278, 2, 1.5)],
    # 17  (756)
    [],
    # 18  (758)
    [],
    # 19  (759)
    [],
    # 20  (761)
    [],
    # 21  (763)
    [],
    # 22  (765)
    [],
    # 23  (767)
    [],
    # 24  (769)
    [],
    # 25  (771)
    [],
    # 26  (773)
    [],
    # 27  (775)
    [],
    # 28  (870)
    [],
    # 29  (872)
    [],
    # 30  (880)
    [],
    # 31  (881)
    [],
    # 32  (882)
    [],
    # 33  (883)
    [],
    # 34  (884)
    [],
    # 35  (885)
    [],
    # 36  (886)
    [],
] # end DRAWINGS_pfront


# 24 drawings a second (2026-12-01, checked frame by frame): from 737 to 759 the white changes on the odd frames and
# the cyan and pink on the even ones, each held two frames, so the picture changes every frame; the colours then hold
# three frames (758-760) and everything changes on the odd frames, on twos, to the hold (761-775). Each even entry above
# (738-758) was read on its even frame: its colours appeared on that frame, its white one frame before. So the odd frame
# before it shows the same white over the colours of the entry before; _odd() puts those frames in.
def _odd():
    for k in range(18, 7, -1):   # entries 8-18 (738-758): the frame before each
        FRAMES.insert(k, FRAMES[k] - 1)
        for n in ("DRAWINGS_pink", "DRAWINGS_cyan", "DRAWINGS_pfront"):
            globals()[n].insert(k, globals()[n][k - 1])
        DRAWINGS.insert(k, DRAWINGS[k])
    TIMES[:] = [round(f / 30.0, 4) for f in FRAMES]


_odd()

ORDER = ["DRAWINGS_pink", "DRAWINGS_cyan", "DRAWINGS", "DRAWINGS_pfront", "DRAWINGS_glossp", "DRAWINGS_glossc"]   # back to front
COLOURS = {"DRAWINGS_pink": "#dc5a90", "DRAWINGS_cyan": "#77d3fa", "DRAWINGS": "#ffffff", "DRAWINGS_pfront": "#dc5a90",
           "DRAWINGS_glossp": "#ffa8d8", "DRAWINGS_glossc": "#d0fff8"}
OPACITY_glossp = 0.7   # the light pink on the pink bar is see-through
OPACITY_glossc = 0.7   # the pale mint on the cyan bar is see-through
STYLE = "flat"
TITLES = [{"text": "EDUARDO JUÁREZ", "cx": 483, "cy": 245, "size_px": 12.5, "colour": "#ffffff", "t_in": 25.23,
           "t_out": 29.47, "front": True},
          {"text": "CATEDRÁTICO", "cx": 478.5, "cy": 277, "size_px": 11.7, "colour": "#ffffff", "t_in": 25.53,
           "t_out": 29.4, "front": True}]


# ------------------------------------------------------------------------------------------------------- the gloss
# The light on the bars during the hold, read by eye off the grid: soft pale sweeps that cross a bar and any shine
# that sits on it. Each gloss list is written as {frame: [shapes]}; a frame that is not in FRAMES is put in (the
# hold: every other list repeats the drawing showing then, the bars do not change), so a sweep moves drawing by
# drawing. A gloss drawing stays until the next one given for that list ([] ends it). Their soft edges are drawn hard.

def _dense(pts, step=3.0):
    """Points every `step` px along a closed outline, so the smoothing keeps straight edges straight."""
    import math
    out = []
    for i, (ax, ay) in enumerate(pts):
        bx, by = pts[(i + 1) % len(pts)]
        n = max(1, int(math.hypot(bx - ax, by - ay) / step))
        out += [(round(ax + (bx - ax) * j / n, 1), round(ay + (by - ay) * j / n, 1)) for j in range(n)]
    return out


def GB(body, xa, xb, ya=None, yb=None):
    """A band of light across a bar: the part of `body` (a rounded bar (x0, y0, x1, y1, r), or a list of shapes)
    between x = xa and xb (each a number or None, or (x at y = -10, x at y = 370) for a slanted edge), and between
    y = ya and yb if given."""
    out = [RR(*body)] if isinstance(body, tuple) else list(body)
    t, b = -10, 370
    if xa is not None:
        at, ab = xa if isinstance(xa, tuple) else (xa, xa)
        out.append(HP(_dense([(-40, t), (at, t), (ab, b), (-40, b)], 6.0)))
    if xb is not None:
        bt, bb = xb if isinstance(xb, tuple) else (xb, xb)
        out.append(HP(_dense([(bt, t), (680, t), (680, b), (bb, b)], 6.0)))
    if ya is not None:
        out.append(HP(_dense([(-40, -40), (680, -40), (680, ya), (-40, ya)], 6.0)))
    if yb is not None:
        out.append(HP(_dense([(-40, yb), (680, yb), (680, 400), (-40, 400)], 6.0)))
    return out


def _gloss(lists):
    """lists: {gloss list name: {frame: shapes}}. Puts in the frames not yet in FRAMES and sets each gloss list."""
    g = globals()
    names = [n for n in g if (n == "DRAWINGS" or n.startswith("DRAWINGS_")) and n not in lists]
    keys = sorted({f for d in lists.values() for f in d})
    for f in keys:
        if f not in FRAMES:
            i = max(k for k, v in enumerate(FRAMES) if v < f)
            FRAMES.insert(i + 1, f)
            for n in names:
                g[n].insert(i + 1, g[n][i])
    for n, d in lists.items():
        cur, out = [], []
        for f in FRAMES:
            cur = d.get(f, cur) if f >= keys[0] else []
            out.append(cur)
        g[n] = out
    TIMES[:] = [round(f / 30.0, 4) for f in FRAMES]


C = (407, 230, 559, 257, 8)   # the cyan bar in the hold
P_ = (407, 263, 560, 292, 8)  # the pink bar in the hold
_gloss({
    "DRAWINGS_glossc": {
        786: GB(C, None, 440), 787: GB(C, None, 450), 788: GB(C, None, 460), 789: GB(C, None, 470),
        790: GB(C, None, 480), 791: GB(C, None, 495), 792: GB(C, None, 520), 793: GB(C, None, None),
        802: GB(C, 460, None), 803: GB(C, 480, None), 804: GB(C, 500, None), 805: GB(C, 470, None),
        806: GB(C, 440, None), 807: GB(C, None, None),
        819: GB(C, None, 510), 820: GB(C, None, 480), 821: GB(C, None, 440), 822: [],
    },
    "DRAWINGS_glossp": {
        782: GB(P_, 480, 520), 783: GB(P_, 470, 545), 784: GB(P_, None, None),
        796: GB(P_, 470, None), 798: GB(P_, 500, None), 801: GB(P_, 520, None), 804: [],
        821: GB(P_, None, 470), 822: GB(P_, None, 500), 823: GB(P_, None, None),
        834: GB(P_, 460, None), 835: GB(P_, 490, None), 836: GB(P_, 520, None), 837: GB(P_, 535, None), 838: [],
    },
})

# soft edges: each gloss band fades out at both sides, as the reference's light does
GRADIENT_glossc = ([(0.0, "#d0fff8", 0.0), (0.5, "#d0fff8", 1.0), (1.0, "#d0fff8", 0.0)], 0.0)
GRADIENT_glossp = ([(0.0, "#ffa8d8", 0.0), (0.5, "#ffa8d8", 1.0), (1.0, "#ffa8d8", 0.0)], 0.0)
