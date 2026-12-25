Pixel-art explainer without a voice: how something works, cut to the beat.
- `pixelScreen(w, h, 4)`: draw the 3D picture small, `dither()`, then text with `text()` in CAPITALS so it stays sharp, then `show()`. The renderer has the small size (`screen.w`, `screen.h`).
- One statement per panel, at most two short lines (about (w/16) letters per line at size 2). Every panel names what moves now.
- Choose the music first (`detect_beats`) and pass its BPM and first beat in `data`; changes land on beats.
- The mechanism must be right: gear ratios, contact points, order of steps. Mark parts with a colour each and keep it.
- `outlined(geometry, toon(color))` gives the dark contour.
