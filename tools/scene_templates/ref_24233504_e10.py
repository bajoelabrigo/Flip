"""24233504 E10 (Transicion: tinte azul que cae), drawing by drawing, read by eye off the grid and written by hand.
Sim px. --box 0,0,640,360.
STATUS: IN PROGRESS -- only frame 790 drawn (checked with the overlay). RESUME READING AT FRAME 791. 790 is the first
mark (789 is the plain sea; the list's 26.33 s = frame 790 is right). A new drawing every frame 790-~803 (contact
sheet): blue tint drops and fingers fall from the top (790-793), spread down and join (794-797), cover the frame except
untinted holes that shrink and leave at the bottom (a white-foam lobe at about 330-390 x, 180-330 y in 796-801 and
thin untinted strands at the bottom left until about 803) -- check the end frame by frame (first fully blue frame).
One list: DRAWINGS = the blue tint. It is a translucent colour blend over the sea footage (bright blue over the foam,
dark navy over the dark sea and rocks: the "dark curls" of 793-799 are the same tint over dark footage, not a second
colour). Untinted strands inside it (e.g. the pale curl through the tint at the left in 794-796) are HP holes.
Over the dark sea the tint edge is hard to see: read it where it crosses foam and follow the shape between.
Colour: #0b70c9 (one pixel of the tint over flat white foam, frame 801 at 600,150).
Text (not drawn, TITLES clip with "front": True, over the tint): "SOUND FX INCLUDED", white bold caps, one line about
470 px wide, cap height about 27 px, centred at x about 322; it slides down from above the top edge (first seen at
794) to y about 78 at 803 and keeps moving down through E11 (y about 200 at 844, off the bottom after 857) -- measure
cx/cy/size on grid crops before writing TITLES (one dict per stretch of the slide).
E11 is NOT this element reversed: in E11 the tint melts away with its own holes (round bubbles and drips opening from
the top down, 844-857), so E11 is drawn as its own module."""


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


FRAMES = list(range(790, 791))
TIMES = [round(f / 30.0, 4) for f in FRAMES]

DRAWINGS = [
    # 0  (790) three tint drops hang from the top: a round one at 412-451 (to y 46), thin fingers at 505-521 (to 72) and 559-583 (to 96)
    [P([(410, -14), (412, 0), (413, 20), (418, 35), (426, 44), (434, 46), (442, 42), (448, 30), (450, 15), (451, 0), (452, -14)]), P([(504, -14), (505, 0), (506, 25), (507, 45), (509, 60), (512, 72), (516, 68), (519, 55), (520, 35), (521, 15), (522, -14)]), P([(558, -14), (559, 0), (561, 24), (565, 60), (568, 76), (572, 88), (577, 95), (581, 88), (580, 70), (578, 50), (577, 30), (576, 0), (576, -14)])],
]

ORDER = ["DRAWINGS"]
COLOURS = {"DRAWINGS": "#0b70c9"}   # the blue tint as seen over the white foam; it is a translucent colour blend over the sea footage
STYLE = "flat"
