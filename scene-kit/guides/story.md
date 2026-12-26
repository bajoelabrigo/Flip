Illustrated story: a short 2D animated film. One hero, one wish, one consequence, and a last line that changes what came before.
- Script in five or six sentences: something happens to the hero (cause), they act, somebody pays for it, they understand, they put it right. The last sentence reveals why it mattered. No morals spoken aloud.
- One light tells the story: everything is cool and dark except what matters. Pass it to `hero({ light })`, `glow()` and the windows, so all of them change together.
- `stage(g, W, H, cam)` gives `plane(depth, fn, blur)`: sky .05, far hills .3, houses .45, subject 1, grass close to the lens 1.7 with blur. Never fewer than four distances; the camera always travels a little.
- Order of the drama: anticipation, action, reaction. The face changes after the event, not with it. The hero is `hero({ face: calm | smile | wonder | sad, look, hands, step, kneel, lean, back })`; same `h` and colours in every shot. `handAt()` says where a hand is.
- Alternate sizes: wide to place, close for the face, detail of the object. Cut on movement.
- `weather()`, `fog()`, `stars()` keep the air alive. `filmed()` goes last.

With finished illustrations (the user's, or from any picture generator)
- Fix the hero in one sentence (age, hair, coat, boots, colours) and the style in another; paste both, word for word, in every prompt. Ask for no letters. Reject a picture where the hero changed.
- Better than words: approve one picture of the hero first and give it as the reference image of every other shot ("the same girl from the reference picture, in a new place: …"). When a reference shows a place you do not want, crop it to the character. Say how many important objects there are ("only one star in the whole picture").
- `living(g, picture, W, H, t, k, { from, to, breathe })` moves the camera over it and makes hair, cloth, smoke or water sway. Add `glow`, `weather` and `filmed` on top so all shots share one air.
- With an image-to-video generator (for example the user's own ComfyUI): start each clip from its approved picture, ask only for the movement, 3 to 5 seconds, then put the clips straight on the timeline with import_media and add_clip. Look at the hands, the face and the last second before accepting one.
