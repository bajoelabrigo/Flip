2D ink character inside a painted 3D set, for "one bad night" stories told by a narrator.
- `inkPerson({shirt, hat, height})`; every frame call `userData.pose({handL, handR, footL, footR, eyes, mouth, look, tilt, bounce, snore, sweat})` and `userData.light(brightness, tint)` to match the room.
- The character is flat and faces +z: keep the camera within about 35° of the front. Fingers and feet touch things; check hands against levers and doors in the preview.
- Paint every surface with brush noise (`fbm`) and give the set one warm practical light plus cold moonlight. When the mood changes, change the light, not only the face.
- `cinemaCamera` with aperture .05–.1; slow push-ins; shake only for one hit, short and dying away.
