Collage: still pictures become a film. Cut-outs stand at different distances and the camera travels between them.
- Material first. Per shot: a background picture, the subject cut out (PNG with transparency) and one or two loose objects. The user's photos can be cut out in Flip (`segment_clip`), or generated on a flat green background and keyed. Always ask for pictures without letters: the scene writes them.
- `await picture(asset('street.jpg'))`, then `layer(pic, {height, x, y, z, foot, shadow})`: subject at z 0, background at -15 to -25 and large enough to fill the frame while the camera moves, something in front at z 2 to 5.
- The camera never rests: push in, drift, settle. When it goes "into" something, go all the way; a timid push is not seen.
- Every change of shot has a reason: `iris()` opening from a hole of the shot (aim it with `onPicture`), an object that crosses close to the lens, a sheet that lands. The cut falls at the fastest moment.
- Something always moves: `particles()` at all depths, a light that crosses (`userData.light(v)`), paper that settles.
- `risingWords`: two to six words per shot, not the whole sentence of the voice; `*word*` is the one to remember. Upper third, never over a face.
- Real people who gave no permission: show their hands, their back, their objects. Write "recreation" when a picture is not a real document.
- Check in the preview: background edges inside the frame, feet on the ground, leftover green on the edges, letters showing before their time.
- Loose papers (notes, labels, cut-outs that land) move by steps with `stepped(t)` and tremble with `boil` of `flip/crumple.js`, like paper moved by hand. Compute the step from the `t` of the frame, not from the `tt` of `cinema`, or the motion blur doubles the piece. The camera and the layers of the landscape stay smooth.
