Realistic object: one everyday thing, macro lens, a hidden fact shown in cuts and close-ups.
- Realism comes from: real proportions, bevelled edges, a bump or roughness map on every surface, reflections (RoomEnvironment, or a studio .hdr passed in `assets` and named in `data.hdr`), depth of field and soft shadows. Nothing perfectly clean or perfectly flat.
- MeshPhysicalMaterial: clearcoat for glaze and varnish, transmission + thickness for clear plastic and glass, metalness 1 with roughness .2–.35 for metal.
- Section views: `clippingPlanes` on the material (`gl.localClippingEnabled = true`) and a coloured cap, to show the inside.
- n: 20–28 exposures for the final render. Slow camera; the cut or the detail is the event.
- Real wood, stone or metal textures passed in `assets` look better than painted ones.
