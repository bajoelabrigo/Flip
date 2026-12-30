Directing, writing and pacing: what to decide before the code, and how to look at what comes out. For any style.

## Before drawing
- Write the last picture first, the one that proves the idea. Then the one just before it. The film is the way between both.
- One sentence with a subject and a verb: "a clip falls, is cut and ends up a video". If it needs an "and also", they are two films.
- Table: second, what is seen, what causes it, what follows, what sounds. An empty "what causes it" is a beat to think again.
- Cause and effect in the same picture. If the cause is outside, let it be heard and show somebody or something that reacts late.
- The strongest contrast, the sharpest edge and the biggest movement belong to the event. Look at the frame as a black shape, then in three greys: does the eye go there?

## Words
- One idea a sentence, said as to one person. Start with somebody or something doing something; keep the surprise for the end and stop there.
- A text needs `readTime(text)` seconds: words / 3.5, never under .6, counted from when its last word is still, not from when the first one starts to come. Every entrance of `flip/type.js` tells it in `.settled`.
- The word that matters lands when the voice says it; the rest is already there or comes after.
- Never two things to read at once, nor a text over the one thing to look at. The title of a chart is its conclusion ("Wednesday doubles"), not its subject.
- Big titles with letters closer (-.03 to -.04 em); small capitals wider (+.08 em). `hang` for a straight left edge; figures of the same width when they count.

## Time and weight
- A fall accelerates and stops at the contact. It never slows down before the blow: what slows down afterwards is the thing that takes it. Smooth curves at both ends are for light, focus and opacity.
- Weight is preparation, delay between the parts, and a late end. Small things are quick; big ones start and stop slowly.
- The length of a spring is not its end: ask for `.rest` or `.settled` before starting a hold, a reading time or the next action.
- The next action starts when the one before is half done; but before the biggest blow, almost nothing for half a second.
- One clock. The time of item i comes from i, never from adding rounded steps.
- What goes away leaves before what comes is there (handoff). Two half-transparent things at once are nobody's.
- Over a cut something goes on: a direction, a speed, an edge, a colour, a height. A cut put there to hide a bad join is still a bad join: look at the two frames before and the two after.
- A loop closes in place, speed, light and sound. Return `loop: true` and check_scene compares the end with the beginning.
- No more than two flashes in one second, ever; over three can cause seizures.

## Hands and interfaces
- The hand reaches the exact point, presses, the thing answers, and only then does it leave. People type in bursts, not like a metronome (`rhythm`).
- A label tied to something (`callout`) reads its point after the camera moves, so that it is never late. Decide what happens when the point is lost: hide it.
- Charts start at zero, with true figures and their source at the foot. When bars change places, look at the frames in the middle.

## What gives away a machine
Grey boxes in a grid, everything entering in the same way and at the same rhythm, blurry balls of light, stacked transparent copies instead of blur, invented figures, things that float without a shadow, a cut-out with other light, grain or black than its background.

## Looking
1. Without sound: is it understood? Then only the sound of the main blow: does it tell it too?
2. At the smallest size at which it will be seen: a phone at arm's length.
3. One frame per shot, plus the two at each side of every cut and blow. check_scene gives them in `watch`.
4. Change one thing at a time, and say beforehand what should get better. Pick the cheapest look that can prove you wrong.
5. Tell the user what you saw, what was only measured, and what nobody has checked.

## Telling check_scene what is on purpose
Return, besides canvas, duration and draw, only what is true:
- `cuts: [2.1, 4]` hard cuts: nothing is said about what changes there. `joins: [6]` places where nobody should notice the join.
- `holds: [[7, 8.5]]` still on purpose; it complains if something moves.
- `steps: 12` drawings a second of a style that moves in steps. `loop: true`.
- `subjects: t => [{ name, x, y, w, h, alpha, solid, bleed }]` what the eye follows: x, y its centre in pixels. `solid` things cannot overlap; `bleed: true` may leave the picture.
- `bodies: t => [{ name, p, q, h or r, fixed, group }]` solids in 3D (`p` place, `q` turn as four numbers, `h` half sizes or `r` radius). With physics.js: `bodies: t => w.bodies.map((b, i) => ({ ...run.pose(i, t), h: b.h, r: b.r, fixed: !b.im, name: b.kind }))`.
- `events` with the true time of each blow: a sudden stop or a shake there is not a fault.
Do not declare something only to silence a fault: look at the frame first.
