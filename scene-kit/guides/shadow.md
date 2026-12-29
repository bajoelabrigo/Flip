Shadow theatre: jointed leather puppets behind a lit cloth. Best for parables, legends, partings and reunions.
- `shadowStage(W, H)` from `flip/shadow.js`. Every frame: `lamp(t, x, y, warm)`, then `cast(blur, alpha, c => …)` from far to near, then `finish(t)`, then the text on `g`.
- `puppet(c, { x, y, h, dir, kind: 'father' | 'son', t, pose: { leg: [[thigh, shin], [thigh, shin]], arm: [[upper, fore], [upper, fore]], lean, head, fly, drop, staff } })`. Angles in radians from hanging down, positive towards the front. `stride(phase, step, lift)` gives the legs. For another person write a puppet the same way: profile, joints, a few holes that let coloured light in (`hole`).
- Everything is told by the silhouette: profile heads, hands apart from the body, one gesture per moment. Check in the preview that each figure is understood without colour.
- Far from the cloth is large blur and pale; near it is sharp and black. A figure that comes closer sharpens, that is the entrance.
- When two puppets meet, their arms must close around each other and nothing may stick out behind: look at that instant closely.
- The feet follow the ground (`heightAt`) and stop when the walk stops. The lamp trembles a little all the time and gets warmer at the turning point.
- Ground in the lowest fifth, sky with room for the text on top.
- Puppets move smoothly. Do not move them by steps: the walk stutters and the feet slide on the ground.
