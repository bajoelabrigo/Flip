Technical cutaway: a blueprint that draws itself, turns solid, opens and shows how the machine works.
- `cutaway({ stretch })` from `flip/cutaway.js`. Build with `box(w, h, d, material, x, y, z)` and `part(geometry, material, x, y, z, { parent })` inside `model`; each part leaves its edges in the drawing. Call `ready()` once. Every frame: move the parts, set `solid.constant` (solid to the left of that x) and `slice.constant` (cut away in front of that z), then `trace(grown, solidness, opacity)`.
- Set `gl.localClippingEnabled = true`. A part that must stay whole when the rest is cut gets its own `clippingPlanes: [solid]`.
- Four beats: lines (1 s), solid (1 s), opens (1 s), works (the rest). The machine working is the point, so give it at least half of the time.
- The mechanism must be true: look for a reliable drawing of it, keep the order of the steps, and check levels, turns and contacts in the preview. Do not write a measure that you have not checked.
- `pool(x0, x1, bottom)` and `wave(pool, level, t, height)` are water. Arrows show where something flows, only while it flows. One dimension line at most, in yellow.
- Real materials (stone, wood, iron) against the blue sheet, one bright colour for the part that matters.
- A wide machine in a vertical picture: `stretch` below 1, or show one half and travel to the other.
