Living map: a journey over a 3D relief, with the vehicle, the weather and the names of the places.
- `reliefMap({ bounds: [west, south, east, north], coasts, ranges, green })` from `flip/map.js` gives `{ group, x(lon), z(lat), height(lon, lat), clock, storm }`. Set `clock.value = t` and `storm.value` 0..1 on every frame. 10 to 30 degrees wide works best.
- The coast must be right. Use real coordinates (public domain data such as Natural Earth, simplified to a point every .2 to .5 degrees, passed in `data`), or write the points and compare the preview with an atlas. Islands named in the story are never left out. Do not draw modern borders on an old story.
- `ranges`: mountains as lines [lon, lat, lon, lat, width, height]. `green(lon, lat)`: 0 desert to 1 forest.
- The route is a CatmullRomCurve3 of [lon, lat] points that never crosses land; draw it behind the vehicle with `setDrawRange`. Say in the script when a route is a tradition or a guess.
- `cargoShip()` with `fill(t, storm)`, `pin()`, `clouds(seed)(x, y, z, width, lumps)`. Keep clouds off the vehicle and off the names; fade them with sprite opacity.
- The camera follows an average of the route, not each turn of the vehicle, and comes down at the arrival. The weather carries the feeling: sun, storm, first light.
- Names: project the point and draw them on the finished picture, one or two at a time, kept inside the frame.
