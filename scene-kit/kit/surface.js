// Materials made by code: wood, stone, metal, cloth, paper, tiles, wet ground. Each gives colour, relief and polish
// drawings that repeat without a seam, and a three.js material that uses them. Also noise and easing the kit lacked.
import * as THREE from 'three';
import { lab, NOISE, light } from './fx.js';
import { clamp, mix, smooth, makeCanvas, colorMap, dataMap } from './common.js';

// const oak = surface('oak', { planks: 6, unit: 1 }); mesh.material = oak; wrap(mesh.geometry, oak);
// across: real metres one drawing covers (sets how big the grain is). unit: how many scene units is a metre. wrap() puts the drawing at its real size on any
// model; without it the drawing is stretched once over each face (repeat: [x, y] to tile it).
// On top of any of them, 0..1: scratches, prints (finger marks), grime, dust, wet, edges (worn rim, for a face that shows the whole drawing once).
// The rest of the options are in LIST below, with their usual values. More three.js options in `material: { clearcoat: .4 }`.
const HEAD = `
uniform float uAcross, uSeed, uKind, uTurn, uScratches, uPrints, uGrime, uDust, uWet, uEdges, uRough;
float F(float n) { return max(1., floor(min(n * uAcross, 420.) + .5)); }                                        // so many per metre, as a whole number per tile
float ln(float x, float w) { return 1. - smoothstep(w, w + fwidth(x) + 1e-5, abs(x)); }                          // a line of half width w
float tone(float x, float a, float b) { return smoothstep(a, b, x); }
`;
const TAIL = `
// Scratches: fine arcs in all directions that only show in the shine.
float scratch(vec2 uv, float s) { float v = 0.; for (int i = 0; i < 3; i++) { float n = F(5. + 4. * float(i)); vec2 q = uv * n + .35 * vec2(noise(uv * n, vec2(n), s + 3.), noise(uv * n, vec2(n), s + 4.)), c = floor(q); for (int y = -1; y < 2; y++) for (int x = -1; x < 2; x++) { vec2 e = c + vec2(x, y), k = mod(e, vec2(n)); if (dice(k, s + float(i) * 9.) > .5) continue; vec2 p = q - e - dice2(k, s + 20.); float a = dice(k, s + 40.) * PI, l = .25 + .6 * dice(k, s + 41.); vec2 d = vec2(cos(a), sin(a)); float along = dot(p, d), off = dot(p, vec2(-d.y, d.x)) + .15 * along * along; v = max(v, (1. - smoothstep(0., .008 + fwidth(off), abs(off))) * smoothstep(l, l * .4, abs(along)) * (.3 + .7 * dice(k, s + 43.))); } } return v; }
float print_(vec2 uv, float s) { float n = max(1., floor(uAcross * 7. + .5)), v = 0.; vec2 q = uv * n, c = floor(q); for (int y = -1; y < 2; y++) for (int x = -1; x < 2; x++) { vec2 e = c + vec2(x, y), k = mod(e, vec2(n)); if (dice(k, s) > .45) continue; vec2 p = (q - e - .5 - .5 * (dice2(k, s + 1.) - .5)) * uAcross / n; float a = dice(k, s + 3.) * 6.28; p = mat2(cos(a), sin(a), -sin(a), cos(a)) * p; float r = length(p * vec2(1., .72)), body = smoothstep(.0095, .0065, r); vec2 w = p + vec2(0, .003); float ridge = .5 + .5 * sin(length(w * vec2(1., .8)) * 9000. + 5. * noise(p * 400., vec2(4096), s)); v = max(v, body * mix(.55, ridge, smoothstep(.0011, .0004, fwidth(r))) * (.5 + .5 * dice(k, s + 5.))); } return v; }
void main() {
  vec2 uv = here() / uSize; if (uTurn > .5) uv = uv.yx; vec3 c = vec3(.5); float h = .5, r = uRough; paint(uv, c, h, r); float s = uSeed + 900.;
  if (uGrime > 0.) { float g = tone(fbm(uv, vec2(F(3.)), 5, s) + .55 * (.5 - h) + .25 * fbm(uv, vec2(F(30.)), 3, s + 60.), .30 - .55 * uGrime, .55 - .3 * uGrime) * min(1., uGrime * 1.5); c = mix(c, c * vec3(.30, .26, .21) + vec3(.006, .005, .003), g * .75); r = mix(r, .86, g * .8); }
  if (uEdges > 0.) { vec2 e = min(uv, 1. - uv) * uAcross; float d = min(e.x, e.y), k = uEdges * uAcross * .02 * (.25 + tone(fbm(uv, vec2(F(6.)), 3, s + 80.), -.35, .5)) * (1. + 1.4 * fbm(uv, vec2(F(45.)), 4, s + 70.)), w = tone(k - d, 0., k * .8 + 1e-4) * tone(fbm(uv, vec2(F(90.)), 3, s + 75.) + .9 * uEdges * (1. - d / max(k, 1e-4)), .0, .35); c = mix(c, min(c * 1.45 + vec3(.05, .045, .04), .8), w * .75); r = mix(r, r * .75, w); h -= .06 * w; }
  if (uScratches > 0.) { float k = scratch(uv, s + 100.) * uScratches; r = mix(r, min(1., r + .35), k); h -= .10 * k; c = mix(c, c * 1.25 + .012, k * .35); }
  if (uPrints > 0.) { float k = print_(uv, s + 200.), smear = tone(fbm(uv * mat2(1, 0, 0, 1), vec2(F(4.), F(9.)), 4, s + 210.), .02, .5); r += (k * .22 + smear * .07) * uPrints; }
  if (uDust > 0.) { float k = clamp(uDust * (.35 + .5 * fbm(uv, vec2(F(4.)), 5, s + 300.) + .5 * tone(dice(floor(uv * uSize * .5), s + 310.), .996, 1.) + .25 * (h - .5)), 0., 1.); c = mix(c, vec3(.34, .30, .24), k * .8); r = mix(r, .9, k); }
  if (uWet > 0.) { float w = fbm(uv, vec2(F(1.6)), 5, s + 400.) + .9 * (.5 - h), film = tone(w, .35 - .75 * uWet, .75 - .75 * uWet), pool = tone(w, .62 - .8 * uWet, .66 - .8 * uWet); c *= mix(1., .42, film); r = mix(r, .30, film * .8); c *= mix(1., .8, pool); r = mix(r, .035, pool); h = mix(h, .5, pool); }
  o = uKind < .5 ? vec4(c, 1) : uKind < 1.5 ? vec4(vec3(clamp(h, 0., 1.) + (dice(here(), 1.) - .5) / 255.), 1) : vec4(vec3(clamp(r, .02, 1.)), 1);
}`;

const WOOD = `
uniform float uPlanks, uGap, uTones, uAlternate, uKnots, uJoints, uPores, uRing, uFigure, uShine; uniform vec3 uColor, uDark, uGrey;
// A board is a flat cut through a log: rings around a heart that wanders along it. That gives the arches; the pores follow the rings.
void paint(vec2 uv, out vec3 c, out float h, out float r) {
  float wide = uAcross / uPlanks, id = floor(uv.y * uPlanks), k1 = dice(vec2(id, 1), uSeed), k2 = dice(vec2(id, 2), uSeed), k3 = dice(vec2(id, 3), uSeed), k4 = dice(vec2(id, 4), uSeed), x = (fract(uv.y * uPlanks) - .5) * wide, end = 1.;
  if (uJoints > .5) { float at = fract(uv.x + fract(id * .382 + k1 * .15)); end = min(at, 1. - at) * uAcross; }
  float s = uSeed + id * 31.; vec2 q = vec2(uv.x, uv.y);
  float bend = fbm(q, vec2(F(1.1), F(3.)), 3, s), fine = fbm(q, vec2(F(3.), F(46.)), 3, s + 11.), wave = noise(vec2(q.x * F(1.7), .5), vec2(F(1.7), 8.), s + 23.);
  float heart = (k1 - .5) * wide * 1.5 + .012 * wave, deep = mix(.010, .07, k2 * k2) + uFigure * (.030 * noise(vec2(q.x * F(.8), 2.5), vec2(F(.8), 8.), s + 29.) + .012 * noise(vec2(q.x * F(2.6), 5.5), vec2(F(2.6), 8.), s + 30.));
  float knot = 0., kr = 0.; vec2 kp = vec2(0); if (dice(vec2(id, 5), uSeed) < uKnots) { kp = vec2((fract(uv.x - k3 + .5) - .5) * uAcross * .62, x - (k4 - .5) * wide * .55); kr = length(kp) + .0016 * noise(uv * F(60.), vec2(F(60.)), s + 37.); knot = exp(-kr * kr / .00042); }
  float R = length(vec2(x - heart, deep)) + .011 * bend + .0011 * fine; R = mix(R, kr * .55, smoothstep(.052, .006, kr) * step(1e-6, kr));
  float ring = R / uRing + 1.5 * k3 + .55 * noise(vec2(R * 60., .5), vec2(64., 8.), s + 41.), f = fract(ring), aa = clamp(fwidth(ring) * 1.2, 0., 1.), late = mix(pow(f, 1.7) * (1. - smoothstep(.90, 1., f)), .30, smoothstep(.35, 1., aa)), early = mix(smoothstep(.45, .0, f) + smoothstep(.95, 1., f), .45, smoothstep(.35, 1., aa));
  float fibre = fbm(q, vec2(F(5.), F(260.)), 3, s + 53.), silk = fbm(q, vec2(F(2.2), F(26.)), 4, s + 59.), cloud = fbm(q, vec2(F(1.5), F(5.)), 3, s + 61.);
  float pore = tone(noise(q * vec2(F(95.), F(700.)), vec2(F(95.), F(700.)), s + 67.) + .45 * noise(q * vec2(F(40.), F(380.)), vec2(F(40.), F(380.)), s + 68.), .12, .85) * (.12 + .88 * early) * uPores;
  float fleck = tone(noise(q * vec2(F(26.), F(120.)), vec2(F(26.), F(120.)), s + 71.), .62, .8) * smoothstep(.04, .01, deep) * .5;
  vec3 light_ = uColor * (1. + .16 * cloud), dark = uDark; c = mix(light_, dark, clamp(.05 + .72 * late + .16 * silk + .17 * fibre, 0., 1.)); c *= 1. + .10 * fibre + .08 * silk; c = mix(c, uDark * .32, pore * .50); c = mix(c, uColor * 1.18, fleck);
  c = mix(c, uDark * vec3(.36, .30, .26), knot * .85); c = mix(c, uDark * .16, smoothstep(.0045, .0015, abs(kr - .0135)) * step(1e-6, kr) * .7);
  float odd = mod(id, 2.); c *= 1. + uTones * (k4 - .5) * 1.1; c *= mix(vec3(1), vec3(1.06, 1., .90), (k3 - .5) * uTones * 2.); c *= mix(1.f, mix(1.25, .42, odd), uAlternate); c = mix(c, vec3(bright(c)) * uGrey, .75 * step(.001, uGrey.r + uGrey.g));
  float edge = min((.5 * wide - abs(x)), end), gap = smoothstep(uGap * .5 + .0007, uGap * .5, edge), lip = smoothstep(uGap * .5 + .0032, uGap * .5, edge);
  h = .72 + .035 * (k1 - .5) + .05 * late - .24 * pore + .03 * fibre + .02 * silk - .16 * lip * lip - .1 * knot * (1. - knot); h = mix(h, .06, gap); c = mix(c, uDark * .05, gap * .96); c *= 1. - .25 * lip * (1. - gap);
  r = uRough * (1. - uShine * .35 * late) + .22 * pore + .05 * silk + .03 * cloud; r = mix(r, .95, gap);
}`;

// Marble: veins where a folded, warped noise crosses zero, thick ones and hair-thin ones.
const MARBLE = `
uniform vec3 uColor, uVein, uGold; uniform float uVeins, uGilt;
float vein(vec2 uv, float n, float s, float w) { vec2 q = vec2(fbm(uv, vec2(F(n)), 5, s), fbm(uv, vec2(F(n)), 5, s + 40.)); vec2 k = vec2(F(n * .8)); float v = abs(noise(uv * k + q * 1.9, k, s + 80.)); return pow(1. - smoothstep(0., w * (.35 + 1.3 * tone(noise(uv * k, k, s + 90.), -.4, .7)), v), 2.); }
void paint(vec2 uv, out vec3 c, out float h, out float r) {
  float s = uSeed, soft = fbm(uv, vec2(F(1.6)), 6, s), big = vein(uv, 1.3, s + 100., .16), thin = vein(uv, 3.2, s + 300., .05), dust_ = vein(uv, 7., s + 500., .06);
  c = mix(uColor, uVein, clamp(.10 + .22 * soft, 0., .35)); float k = clamp((.38 * big + .62 * thin * tone(soft, -.35, .25) + .22 * dust_) * uVeins, 0., .92); c = mix(c, uVein, k); c = mix(c, uGold, uGilt * tone(thin * tone(soft, -.1, .3), .35, .8)); h = .5 - .02 * k; r = uRough + .05 * k + .02 * soft; }`;
const CONCRETE = `
uniform vec3 uColor; uniform float uForms, uPits;
void paint(vec2 uv, out vec3 c, out float h, out float r) {
  float s = uSeed, wide = fbm(uv, vec2(F(1.3)), 6, s), mid = fbm(uv, vec2(F(9.)), 5, s + 20.), sand = fbm(uv, vec2(F(160.)), 2, s + 40.), stain = tone(fbm(uv + .06 * vec2(mid, wide), vec2(F(2.2), F(1.2)), 5, s + 60.), .05, .5);
  vec2 n = vec2(F(46.)); vec3 a = cells(uv * n, n, s + 80.); float hole = (1. - smoothstep(.10, .20, a.x / (.35 + 1.1 * a.z))) * step(.80, a.z) * uPits; n = vec2(F(16.)); vec3 b = cells(uv * n + .25 * mid, n, s + 90.); float big = (1. - smoothstep(.10, .17, b.x / (.3 + b.z))) * step(.88, b.z) * uPits; hole = max(hole, big);
  c = uColor * (1. + .30 * wide + .22 * mid + .16 * sand - .16 * stain); c *= mix(1., .42, hole); h = .72 + .06 * wide + .10 * mid + .10 * sand - .6 * hole; r = uRough + .12 * mid - .10 * stain + .1 * hole;
  if (uForms > .5) { float y = uv.y * uForms, id = floor(y), e = min(fract(y), 1. - fract(y)) * uAcross / uForms, l = 1. - smoothstep(.0012, .004, e); c *= 1. + .12 * (dice(vec2(id, 7), s) - .5) - .22 * l; h -= .18 * l - .05 * (dice(vec2(id, 8), s) - .5); c *= 1. + .10 * fbm(uv, vec2(F(3.), F(60.)), 3, s + id); } }`;
// Brushed metal: the strokes are in the relief and in the polish, so the shine stretches across them.
const BRUSHED = `
uniform vec3 uColor; uniform float uStroke, uRound;
void paint(vec2 uv, out vec3 c, out float h, out float r) {
  float s = uSeed, a, b, d; if (uRound > .5) { vec2 p = uv - .5; float R = length(p) * uAcross, w = atan(p.y, p.x) / 6.2832 + .5; vec2 q = vec2(w, R); a = noise(q * vec2(7., 900.), vec2(7., 65536.), s); b = noise(q * vec2(13., 2300.), vec2(13., 65536.), s + 1.); d = noise(q * vec2(5., 260.), vec2(5., 65536.), s + 2.); }
  else { a = noise(uv * vec2(F(7.), F(700.)), vec2(F(7.), F(700.)), s); b = noise(uv * vec2(F(16.), F(1400.)), vec2(F(16.), F(1400.)), s + 1.); d = noise(uv * vec2(F(3.), F(160.)), vec2(F(3.), F(160.)), s + 2.); }
  float k = .5 * a + .35 * b + .3 * d; c = uColor * (1. + .07 * k * uStroke); h = .5 + .5 * k * uStroke; r = uRough * (1. + .35 * k * uStroke); }`;
const LEATHER = `
uniform vec3 uColor; uniform float uGrain, uWorn;
void paint(vec2 uv, out vec3 c, out float h, out float r) {
  float s = uSeed, w = fbm(uv, vec2(F(12.)), 4, s); vec2 n = vec2(F(230. / uGrain)), q = uv * n + 1.1 * vec2(w, fbm(uv, vec2(F(12.)), 4, s + 9.)); vec3 a = cells(q, n, s + 20.), b = cells(q * 2. + 5., n * 2., s + 30.);
  float bump = smoothstep(.0, .34, a.y - a.x), small = smoothstep(.0, .5, b.y - b.x), crease = 1. - smoothstep(.0, .055, abs(fbm(uv + .012 * vec2(w), vec2(F(5.), F(8.)), 5, s + 40.))); h = .30 + .42 * bump * (.75 + .25 * a.z) + .10 * small - .09 * crease + .06 * w; float top = tone(h, .35, .75), old = uWorn * tone(fbm(uv, vec2(F(2.5)), 5, s + 50.) + .4 * (top - .5), -.05, .45);
  c = uColor * mix(.42, 1.08, top) * (1. + .18 * w); c = mix(c, uColor * 2.1 + .02, old * .55 * top); r = uRough + .20 * (1. - top) - .05 * bump + .10 * old; }`;
// Cloth: over and under, thread by thread. weave: 0 plain, 1 twill (denim), 2 satin, 3 basket.
const WEAVE = `
uniform vec3 uWarp, uWeft; uniform float uThreads, uWeave, uSlub, uFuzz;
void paint(vec2 uv, out vec3 c, out float h, out float r) {
  float s = uSeed, n = max(4., floor(uThreads * uAcross / 20. + .5) * 20.); vec2 per = vec2(n), wob = vec2(noise(uv * vec2(F(16.), F(5.)), vec2(F(16.), F(5.)), s), noise(uv * vec2(F(5.), F(16.)), vec2(F(5.), F(16.)), s + 3.)) * .28 * (.4 + uSlub), q = uv * n + wob, i = floor(q), f = q - i; vec2 id = mod(i, n);
  float over = uWeave < .5 ? step(.5, mod(id.x + id.y, 2.)) : uWeave < 1.5 ? step(mod(id.x + id.y, 4.), 1.5) : uWeave < 2.5 ? step(mod(id.x + 2. * id.y, 5.), 3.5) : step(.5, mod(floor(id.x / 2.) + floor(id.y / 2.), 2.));   // 1: the vertical thread is on top
  float tx = dice(vec2(id.x, 5), s), ty = dice(vec2(id.y, 6), s), fat = .5 + uSlub * .22 * noise(vec2(uv.y * F(24.), id.x * 3. + .5), vec2(F(24.), 65536.), s + 7.), wide = .5 + uSlub * .22 * noise(vec2(uv.x * F(24.), id.y * 3. + .5), vec2(F(24.), 65536.), s + 8.);
  vec2 e = f - .5; float across_ = over > .5 ? e.x / fat : e.y / wide, along = over > .5 ? e.y : e.x, round_ = sqrt(max(0., 1. - across_ * across_)), arch = cos(along * PI * .9), twist = .5 + .5 * sin((along * 2.2 + across_ * 1.1) * 6.2832);
  float px = clamp(1.6 - fwidth(uv.x * n) * 2.4, 0., 1.); h = mix(.5, .12 + .62 * round_ * (.55 + .45 * arch) + .07 * twist * round_, px); vec3 a = uWarp * (1. + .32 * (tx - .5)), b = uWeft * (1. + .32 * (ty - .5)), t = mix(b, a, over); c = t * mix(1., (.40 + .60 * round_) * (.80 + .20 * arch) * (.92 + .12 * twist), px);
  float cloud = fbm(uv, vec2(F(6.)), 5, s + 60.), hair = fbm(uv, vec2(F(220.)), 2, s + 70.); c *= 1. + .10 * cloud + uFuzz * .22 * hair; r = uRough + .08 * cloud * uFuzz + .10 * (1. - round_) * px; }`;
const KNIT = `
uniform vec3 uColor; uniform float uThreads;
void paint(vec2 uv, out vec3 c, out float h, out float r) {
  float s = uSeed; vec2 n = max(vec2(2), floor(vec2(uThreads, uThreads * 1.35) * uAcross + .5)), q = uv * n; float best = 0., tint = 0.; vec2 at_ = vec2(0);
  for (int y = -1; y < 2; y++) for (int k = 0; k < 2; k++) { vec2 e = vec2(floor(q.x), floor(q.y) + float(y)), p = q - e - vec2(.5, .5); float side_ = k == 0 ? -1. : 1.; p.x = side_ * p.x; vec2 a = vec2(.03, .62), b = vec2(.40, -.42), ab = b - a; float t = clamp(dot(p - a, ab) / dot(ab, ab), 0., 1.); vec2 m = a + ab * t + vec2(.09, .03) * sin(t * PI); float d = length((p - m) * vec2(1., .82)) / (.215 + .03 * sin(t * PI)), z = sqrt(max(0., 1. - d * d)) * (.72 + .28 * t); if (z > best) { best = z; tint = dice(mod(e, n) * 2. + float(k), s); at_ = vec2(t, dot(p - m, normalize(vec2(-ab.y, ab.x))) / .2); } }
  float ply = .5 + .5 * sin((at_.x * 2.6 + at_.y * .55) * 6.2832), fuzz = fbm(uv, vec2(F(300.)), 2, s + 9.), cloud = fbm(uv, vec2(F(5.)), 4, s + 19.); h = .08 + .74 * best + .10 * ply * best + .05 * fuzz; c = uColor * (.22 + .78 * best) * (.86 + .18 * ply) * (1. + .14 * (tint - .5) + .12 * fuzz + .08 * cloud); r = uRough; }`;
const PAPER = `
uniform vec3 uColor; uniform float uFibres, uTooth;
void paint(vec2 uv, out vec3 c, out float h, out float r) {
  float s = uSeed, form = fbm(uv, vec2(F(14.)), 5, s), tooth = fbm(uv, vec2(F(170.)), 3, s + 10.), f1 = 0.; for (int i = 0; i < 3; i++) { vec2 n = vec2(F(26. + 9. * float(i))), q = uv * n, k = floor(q); for (int y = -1; y < 2; y++) for (int x = -1; x < 2; x++) { vec2 e = k + vec2(x, y), m = mod(e, n); if (dice(m, s + float(i) * 5. + 30.) > .42) continue; vec2 p = q - e - dice2(m, s + 31. + float(i)); float a = dice(m, s + 33. + float(i)) * PI; vec2 d = vec2(cos(a), sin(a)); float al = dot(p, d), of = dot(p, vec2(-d.y, d.x)) + .5 * al * al * (dice(m, s + 35.) * 2. - 1.); f1 = max(f1, (1. - smoothstep(.006, .006 + 1.5 * fwidth(of), abs(of))) * smoothstep(.45, .25, abs(al)) * (.4 + .6 * dice(m, s + 36.))); } }
  c = uColor * (1. + .035 * form + .03 * tooth * uTooth) ; c = mix(c, uColor * vec3(.62, .55, .45), f1 * .34 * uFibres); h = .5 + .28 * tooth * uTooth + .10 * form + .10 * f1; r = uRough + .05 * form; }`;
// A painted wall: the skin the roller leaves, or the sweeps of a trowel.
const WALL = `
uniform vec3 uColor; uniform float uTrowel, uMottle;
void paint(vec2 uv, out vec3 c, out float h, out float r) {
  float s = uSeed, wide = fbm(uv, vec2(F(1.4)), 5, s), roll = fbm(uv, vec2(F(75.), F(95.)), 3, s + 10.), orange = tone(roll, -.35, .45); h = .5 + .22 * (orange - .5) + .06 * wide;
  if (uTrowel > 0.) { vec2 w = uv + .09 * vec2(fbm(uv, vec2(F(1.8)), 4, s + 20.), fbm(uv, vec2(F(1.8)), 4, s + 30.)); float a = fbm(w, vec2(F(2.), F(9.)), 5, s + 40.), b = fbm(w.yx, vec2(F(3.), F(12.)), 5, s + 50.), k = tone(fbm(uv, vec2(F(2.6)), 3, s + 60.), -.12, .12), t = mix(a, b, k); float lip = 1. - smoothstep(0., .035, abs(fbm(w, vec2(F(2.4)), 4, s + 70.))); h = mix(h, .5 + .42 * t + .10 * lip, uTrowel); wide += uTrowel * (.9 * t + .15 * lip); }
  c = uColor * (1. + uMottle * .22 * wide + .03 * (orange - .5)); r = uRough + .06 * wide; }`;
const TILES = `
uniform vec3 uColor, uGroutColor; uniform vec2 uTiles; uniform float uGrout, uShift, uTones, uBevel, uRaw, uHand;
void paint(vec2 uv, out vec3 c, out float h, out float r) {
  float s = uSeed, row = floor(uv.y * uTiles.y), sh = uShift * mod(row, 2.); vec2 q = uv * uTiles + vec2(sh, 0), i = mod(floor(q), uTiles), f = fract(q), mm = uAcross / uTiles; vec2 wob = uHand * .0016 * vec2(noise(uv * F(22.), vec2(F(22.)), s + 3.), noise(uv * F(22.), vec2(F(22.)), s + 5.)), e = min(f, 1. - f) * mm + wob; float corner = .003 * (1. + uHand), d = min(e.x, e.y); vec2 k = max(corner - (e - uGrout * .5), 0.); d = min(d, uGrout * .5 + corner - length(k)) - uGrout * .5;
  float on = smoothstep(-.0004, .0006, d), lift = 1. - pow(1. - clamp(d / max(uBevel, 1e-4), 0., 1.), 2.), t = dice(i, s), u = dice(i, s + 7.), g = fbm(uv, vec2(F(190.)), 2, s + 20.), m = fbm(uv + dice2(i, s + 9.), vec2(F(9.)), 5, s + 30.);
  vec3 tile = uColor * (1. + uTones * (t - .5)) * mix(vec3(1), vec3(1.12, 1., .86), (u - .5) * uTones) * (1. + uRaw * (.38 * m + .22 * g) + .04 * m); vec2 slope = (dice2(i, s + 11.) - .5) * (f - .5) * .20 * (1. + uHand); float pit = uRaw * tone(noise(uv * F(120.), vec2(F(120.)), s + 40.), .45, .75);
  c = mix(uGroutColor * (1. + .25 * g + .15 * m), tile * (1. - .4 * pit), on); h = mix(.16 + .08 * g, .30 + .5 * lift + slope.x + slope.y + uRaw * (.10 * m + .08 * g - .2 * pit), on); r = mix(.92, uRough + uRaw * .1 * g + .02 * m, on); }`;
const TERRAZZO = `
uniform vec3 uColor, uChipA, uChipB, uChipC; uniform float uChips;
void paint(vec2 uv, out vec3 c, out float h, out float r) {
  float s = uSeed; c = uColor * (1. + .05 * fbm(uv, vec2(F(40.)), 4, s)); for (int k = 0; k < 3; k++) { vec2 n = vec2(F((k == 0 ? 34. : k == 1 ? 70. : 150.) * uChips)), q = uv * n, w = q + .16 * vec2(noise(q * 3., n * 3., s + 5.), noise(q * 3., n * 3., s + 6.)); vec3 a = cells(w, n, s + 10. + float(k) * 9.); float on = step(a.z, .55) * smoothstep(.30, .30 - fwidth(a.x) * 1.5 - .02, a.x - .10 * a.z) * smoothstep(.02, .06, a.y - a.x); float t = fract(a.z * 37.); vec3 chip = t < .45 ? uChipA : t < .75 ? uChipB : uChipC; c = mix(c, chip * (.85 + .3 * fract(a.z * 91.)) * (1. + .12 * fbm(uv, vec2(F(90.)), 3, s + 40.)), on); } h = .5; r = uRough + .02 * fbm(uv, vec2(F(5.)), 4, s + 60.); }`;
const GROUND = `
uniform vec3 uColor, uStone; uniform float uStones;
void paint(vec2 uv, out vec3 c, out float h, out float r) {
  float s = uSeed, wide = fbm(uv, vec2(F(1.2)), 6, s), base = 0., t = 0.; for (int k = 0; k < 2; k++) { vec2 n = vec2(F(k == 0 ? 95. : 190.)); vec3 a = cells(uv * n, n, s + 9. * float(k)); float b = sqrt(max(0., 1. - pow(a.x / .62, 2.))) * (.5 + .5 * a.z) * (k == 0 ? 1. : .72); if (b > base) { base = b; t = a.z; } }
  float sand = fbm(uv, vec2(F(260.)), 2, s + 30.); h = .16 + .44 * base * uStones + .16 * sand + .22 * wide; c = mix(uColor, mix(uColor, uStone, t), base * uStones) * (1. + .25 * wide + .30 * sand); r = uRough - .1 * base; }`;
const SAND = `
uniform vec3 uColor; uniform float uRipples;
void paint(vec2 uv, out vec3 c, out float h, out float r) {
  float s = uSeed, wide = fbm(uv, vec2(F(1.5)), 4, s), n = max(1., floor(uAcross * 9. + .5)), w = uv.y * n + .9 * fbm(uv, vec2(F(1.6)), 4, s + 10.) , f = fract(w), wave = mix(smoothstep(0., .68, f), 1. - smoothstep(.68, 1., f), step(.68, f)), g = dice(floor(uv * uSize * .5), s + 20.), gg = fbm(uv, vec2(F(300.)), 2, s + 21.); h = .30 + .42 * wave * uRipples + .12 * wide + .10 * (g - .5) + .05 * gg; c = uColor * (.86 + .16 * wave * uRipples + .14 * wide) * (.80 + .42 * g); r = uRough; }`;
// Cracks: the borders of large warped cells, with thin branches.
const EARTH = `
uniform vec3 uColor; uniform float uCracks;
void paint(vec2 uv, out vec3 c, out float h, out float r) {
  float s = uSeed; vec2 w = vec2(fbm(uv, vec2(F(8.)), 5, s), fbm(uv, vec2(F(8.)), 5, s + 9.)); vec2 n = vec2(F(6. * uCracks)); vec3 a = cells(uv * n + .42 * w, n, s + 20.); n = vec2(F(17. * uCracks)); vec3 b = cells(uv * n + .6 * w, n, s + 30.); float e = a.y - a.x, i = b.y - b.x, crack = 1. - smoothstep(.02, .10, e), thin = (1. - smoothstep(.01, .06, i)) * tone(a.z, .3, .7) * .7, curl = smoothstep(.45, .08, e);
  float m = fbm(uv, vec2(F(3.)), 6, s + 40.), g = fbm(uv, vec2(F(150.)), 3, s + 50.); h = .55 + .13 * curl + .10 * m + .06 * g; h = mix(h, .05, max(crack, thin * .7)); c = uColor * (1. + .28 * m + .18 * g + .20 * (a.z - .5) + .10 * curl) * mix(1., .16, max(crack, thin)); r = uRough; }`;
const RUST = `
uniform vec3 uColor, uRust; uniform float uAmount;
void paint(vec2 uv, out vec3 c, out float h, out float r) {
  float s = uSeed, m = fbm(uv, vec2(F(3.)), 6, s) + .25 * fbm(uv, vec2(F(28.)), 4, s + 10.), k = tone(m, .42 - uAmount, .50 - uAmount), rim = tone(m, .30 - uAmount, .42 - uAmount) - k, g = fbm(uv, vec2(F(110.)), 4, s + 20.), v = fbm(uv, vec2(F(12.)), 5, s + 30.), run = tone(fbm(uv, vec2(F(46.), F(2.)), 4, s + 40.), .12, .55) * tone(m, .05 - uAmount, .45 - uAmount);
  vec3 old = mix(uRust, uRust * vec3(.32, .22, .20), tone(v, -.2, .35)); old = mix(old, uRust * vec3(1.7, 1.9, 1.6), tone(g + .6 * v, .25, .6) * .7); c = uColor * (1. + .06 * v); c = mix(c, uRust * .9, .45 * run * (1. - k)); c = mix(c, old * (1. + .3 * g), k); h = .58 - .03 * v; h = mix(h, .38 + .22 * g + .16 * v, k) + .10 * rim; r = mix(uRough + .1 * rim, .92, k); }`;
// Flakes, each tilted its own way: metal paint, sequins, glitter, frost.
const GLITTER = `
uniform vec3 uColor, uFlake; uniform float uFlakes, uTilt;
void paint(vec2 uv, out vec3 c, out float h, out float r) { float s = uSeed; vec2 n = vec2(F(uFlakes)), q = uv * n, i = floor(q), f = q - i, id = vec2(0), rel = vec2(0); float d = 9.; for (int y = -1; y < 2; y++) for (int x = -1; x < 2; x++) { vec2 e = vec2(x, y), k = mod(i + e, n), p = f - e - .1 - .8 * dice2(k, s); if (dot(p, p) < d) { d = dot(p, p); id = k; rel = p; } } vec2 t = (dice2(id, s + 5.) - .5) * uTilt; h = .5 + dot(rel, t) * .9; float u = dice(id, s + 9.); c = mix(uColor, uFlake, u) * (.7 + .6 * dice(id, s + 10.)); r = uRough + .1 * u; }`;

const wood = set => ({ glsl: WOOD, across: 1.2, depth: .0022, rough: .46, set: { planks: 7, gap: .0016, tones: .30, alternate: 0, knots: .12, joints: 0, pores: 1, ring: .0062, figure: 1, shine: .5, color: '#c69a66', dark: '#8a5a30', grey: [0, 0, 0], ...set } });
const cloth = (across, depth, rough, set, material) => ({ glsl: WEAVE, across, depth, rough, material, set: { warp: '#d8cdb8', weft: '#cfc3ac', threads: 900, weave: 0, slub: .3, fuzz: .5, ...set } });
const tiles = (across, depth, rough, set, material) => ({ glsl: TILES, across, depth, rough, material, set: { color: '#e9e5dc', groutColor: '#8d8880', tiles: [6, 6], grout: .003, shift: 0, tones: .08, bevel: .004, raw: 0, hand: 0, ...set } });
const LIST = {
  // wood: planks (how many boards), up: true (standing), alternate 0..1 (one light, one dark), tones (how different they are), joints: 1 (floor of short boards), knots, gap in metres
  oak: wood(), walnut: wood({ color: '#8a5d3c', dark: '#3d2417', tones: .35, knots: .05, pores: .8 }), pine: wood({ color: '#dfb87c', dark: '#b67a3c', knots: .55, pores: .1, ring: .0085, figure: 1.4 }), ebony: wood({ color: '#3a2a22', dark: '#120c0a', tones: .2, knots: 0, pores: .5 }), driftwood: wood({ color: '#b3a99a', dark: '#6f675d', tones: .35, knots: .4, pores: 1.3, gap: .004, grey: [1, 1, 1.02], shine: 0 }), 'one board': wood({ planks: 1, knots: .2, gap: 0 }),
  marble: { glsl: MARBLE, across: 1.2, depth: .0004, rough: .16, set: { color: '#eceae6', vein: '#7c8087', gold: '#a9813f', veins: 1, gilt: 0 }, material: { clearcoat: .5, clearcoatRoughness: .05 } }, 'black marble': { glsl: MARBLE, across: 1.2, depth: .0004, rough: .14, set: { color: '#101113', vein: '#c9c4ba', gold: '#c08a3a', veins: .55, gilt: .7 }, material: { clearcoat: .6, clearcoatRoughness: .04 } },
  concrete: { glsl: CONCRETE, across: 1.6, depth: .005, rough: .78, set: { color: '#9b9993', forms: 0, pits: 1 } },
  brushed: { glsl: BRUSHED, across: .5, depth: .00006, rough: .30, set: { color: '#c9ccd0', stroke: 1, round: 0 }, material: { metalness: 1 } }, rust: { glsl: RUST, across: .8, depth: .003, rough: .42, set: { color: '#5d7f86', rust: '#8a4a22', amount: .25 } }, 'gold leaf': { glsl: GLITTER, across: .3, depth: .0005, rough: .22, set: { color: '#b8862f', flake: '#ffe7a8', flakes: 260, tilt: 1.6 }, material: { metalness: 1 } },
  leather: { glsl: LEATHER, across: .35, depth: .0011, rough: .42, set: { color: '#6b3a22', grain: 1, worn: .3 } },
  linen: cloth(.25, .0005, .86, { slub: 1 }), denim: cloth(.22, .0005, .85, { warp: '#33476e', weft: '#c9ccd0', weave: 1, threads: 1100 }), satin: cloth(.12, .00012, .34, { warp: '#a8172c', weft: '#c04a58', weave: 2, threads: 2000, slub: .1, fuzz: .1 }, { sheen: .6, sheenColor: new THREE.Color('#ff9aa8') }), wool: cloth(.3, .0012, .95, { warp: '#7d7f86', weft: '#4d5058', weave: 3, threads: 500, slub: .5, fuzz: 1 }, { sheen: .5, sheenColor: new THREE.Color('#9a9aa2') }), knit: { glsl: KNIT, across: .3, depth: .0035, rough: .95, set: { color: '#c8553d', threads: 130 }, material: { sheen: .4, sheenColor: new THREE.Color('#e8a090') } },
  paper: { glsl: PAPER, across: .4, depth: .00035, rough: .92, set: { color: '#f1ece0', fibres: 1, tooth: 1 } }, kraft: { glsl: PAPER, across: .4, depth: .0004, rough: .9, set: { color: '#b98d5f', fibres: 2.2, tooth: 1.3 } },
  wall: { glsl: WALL, across: 1.5, depth: .0014, rough: .72, set: { color: '#d9d3c6', trowel: 0, mottle: .4 } }, plaster: { glsl: WALL, across: 1.8, depth: .006, rough: .82, set: { color: '#cbb9a0', trowel: 1, mottle: 1 } },
  tiles: tiles(1.2, .0016, .10, {}, { clearcoat: .6, clearcoatRoughness: .04 }), 'hand tiles': tiles(.8, .003, .12, { color: '#2f7f7a', tiles: [8, 8], tones: .5, bevel: .010, hand: 1 }, { clearcoat: 1, clearcoatRoughness: .05 }), brick: tiles(1, .010, .88, { color: '#9c4a34', groutColor: '#b5ada0', tiles: [4, 12], grout: .010, shift: .5, tones: .7, bevel: .003, raw: 1, hand: 2 }), 'stone floor': tiles(1.6, .006, .62, { color: '#8b857a', groutColor: '#57524a', tiles: [3, 4], grout: .008, shift: .5, tones: .35, bevel: .012, raw: .8, hand: 2 }),
  terrazzo: { glsl: TERRAZZO, across: 1, depth: 0, rough: .18, set: { color: '#e6e0d5', chipA: '#8c8577', chipB: '#b5653f', chipC: '#2f3a3f', chips: 1 }, material: { clearcoat: .4, clearcoatRoughness: .06 } },
  asphalt: { glsl: GROUND, across: 1.5, depth: .007, rough: .92, set: { color: '#2c2d2f', stone: '#6a6864', stones: 1 } }, sand: { glsl: SAND, across: 1.2, depth: .012, rough: .97, set: { color: '#d3b483', ripples: 1 } }, earth: { glsl: EARTH, across: 1.4, depth: .012, rough: .95, set: { color: '#a08468', cracks: 1 } },
};

const made = new Map();
// The three drawings alone: { color, relief, polish } canvases. size 1024 is what trace.js keeps.
export function drawings(name, options = {}) {
  const m = LIST[name]; if (!m) throw Error(`surface: there is no "${name}"; there are ${Object.keys(LIST).join(', ')}`); const { size = 1024, seed = 1, up = false, across = m.across, rough = m.rough, scratches = 0, prints = 0, grime = 0, dust = 0, wet = 0, edges = 0, ...rest } = options, own = Object.keys(rest).filter(k => !(k in m.set)); if (own.length) throw Error(`surface ${name}: does not know ${own.join(', ')}; it has ${Object.keys(m.set).join(', ')}`);
  const key = JSON.stringify([name, options]); if (made.has(key)) return made.get(key); const L = lab(), U = { uAcross: across, uSeed: seed * 100, uTurn: up ? 1 : 0, uScratches: scratches, uPrints: prints, uGrime: grime, uDust: dust, uWet: wet, uEdges: edges, uRough: rough }; for (const [k, v] of Object.entries({ ...m.set, ...rest })) U['u' + k[0].toUpperCase() + k.slice(1)] = v;
  const big = Math.min(size * 2, 4096), out = ['color', 'relief', 'polish'].map((_, kind) => { const a = L.pass(HEAD + m.glsl + TAIL, { ...U, uKind: kind }, { w: big, h: big }), b = L.pass('uniform sampler2D uIn; void main() { o = at(uIn, here()); }', { uIn: a }, { w: size, h: size }), c = makeCanvas(size, size, g => L.show(b, g, 0, 0, size, size, { raw: kind > 0 })); L.free(a, b); return c; });
  const r = { color: out[0], relief: out[1], polish: out[2] }; made.set(key, r); return r;
}
export function surface(name, { repeat, unit = 1, depth, material = {}, ...options } = {}) {
  const m = LIST[name], d = drawings(name, options), rep = repeat ?? [1, 1], mat = new THREE.MeshPhysicalMaterial({ map: colorMap(d.color, rep), bumpMap: dataMap(d.relief, rep), roughnessMap: dataMap(d.polish, rep), roughness: 1, bumpScale: (depth ?? m.depth) * unit, ...m.material, ...material });
  mat.userData.size = (options.across ?? m.across) * unit; return mat;
}
// Puts the drawing on a model at its real size, from the side each face looks to. turn: a quarter turn of the grain. Returns the geometry.
export function wrap(geometry, material, { turn = false, at = [0, 0, 0] } = {}) {
  const S = typeof material === 'number' ? material : material.userData.size, g = geometry.index ? geometry.toNonIndexed() : geometry, p = g.attributes.position, uv = new Float32Array(p.count * 2), a = new THREE.Vector3(), b = new THREE.Vector3(), c = new THREE.Vector3();
  for (let i = 0; i < p.count; i += 3) { a.fromBufferAttribute(p, i); b.fromBufferAttribute(p, i + 1).sub(a); c.fromBufferAttribute(p, i + 2).sub(a); b.cross(c); const n = [Math.abs(b.x), Math.abs(b.y), Math.abs(b.z)], k = n[1] >= n[0] && n[1] >= n[2] ? 1 : n[0] >= n[2] ? 0 : 2; for (let j = i; j < i + 3; j++) { const q = [p.getX(j) + at[0], p.getY(j) + at[1], p.getZ(j) + at[2]]; let u = k === 0 ? q[2] : q[0], v = k === 1 ? -q[2] : q[1]; if (turn) [u, v] = [v, u]; uv[j * 2] = u / S; uv[j * 2 + 1] = v / S; } }
  g.setAttribute('uv', new THREE.BufferAttribute(uv, 2)); if (g !== geometry) geometry.copy(g); return geometry;
}
export const materials = Object.keys(LIST);
// Draws on top of a material: a logo, a label, a printed face. draw(g, S) paints on a square of S pixels that is the whole drawing.
// rough: polish of the ink (0 mirror..1 chalk). raise: metres it stands out, or sinks if negative.
export function printOn(material, draw, { rough, raise = 0, unit = 1 } = {}) {
  const S = material.map?.image.width ?? 1024, ink = makeCanvas(S, S, g => draw(g, S)), rep = material.map?.repeat.toArray() ?? [1, 1], m = material.clone(); m.userData = { ...material.userData }; const over = (map, color, tint, f) => f(makeCanvas(S, S, g => { if (map) g.drawImage(map.image, 0, 0, S, S); else { g.fillStyle = color; g.fillRect(0, 0, S, S); } if (!tint) return g.drawImage(ink, 0, 0); g.drawImage(makeCanvas(S, S, q => { q.drawImage(ink, 0, 0); q.globalCompositeOperation = 'source-in'; q.fillStyle = tint; q.fillRect(0, 0, S, S); }), 0, 0); }), rep), grey = k => { const v = Math.round(clamp(k) * 255); return `rgb(${v},${v},${v})`; };
  m.map = over(material.map, '#' + material.color.getHexString(), null, colorMap); if (!material.map) m.color.set('#ffffff'); if (rough !== undefined) { m.roughnessMap = over(material.roughnessMap, grey(material.roughness), grey(rough), dataMap); m.roughness = material.roughnessMap ? material.roughness : 1; } if (raise) { const d = Math.max(material.bumpMap ? material.bumpScale : 0, Math.abs(raise) * unit * 2); m.bumpMap = over(material.bumpMap, grey(.5), grey(.5 + raise * unit / d), dataMap); m.bumpScale = d; } return m;
}

// ---------- noise in plain numbers, for movement and shapes ----------
const hash = (x, y, z, s) => { let h = Math.imul(x | 0, 374761393) ^ Math.imul(y | 0, 668265263) ^ Math.imul(z | 0, 2147483647) ^ Math.imul(s | 0, 1274126177); h = Math.imul(h ^ h >>> 13, 1103515245); h = Math.imul(h ^ h >>> 16, 2246822519); return ((h ^ h >>> 15) >>> 0) / 4294967296; };
const five = f => f * f * f * (f * (f * 6 - 15) + 10), wrapped = (i, n) => n ? ((i % n) + n) % n : i;
// -1..1, round and without squares. every: [a, b, c] makes it repeat after that many units on each axis (whole numbers).
export function gradient(x, y = 0, z = 0, seed = 0, every = [0, 0, 0]) { const X = Math.floor(x), Y = Math.floor(y), Z = Math.floor(z), a = x - X, b = y - Y, c = z - Z, u = five(a), v = five(b), w = five(c); let sum = 0; for (let k = 0; k < 8; k++) { const i = k & 1, j = k >> 1 & 1, l = k >> 2, I = wrapped(X + i, every[0]), J = wrapped(Y + j, every[1]), L = wrapped(Z + l, every[2]), h = 2 * hash(I, J, L, seed) - 1, q = 2 * Math.PI * hash(I, J, L, seed + 7919), r = Math.sqrt(1 - h * h); sum += (i ? u : 1 - u) * (j ? v : 1 - v) * (l ? w : 1 - w) * (r * Math.cos(q) * (a - i) + r * Math.sin(q) * (b - j) + h * (c - l)); } return 1.5 * sum; }
// Several sizes added up. kind: 'soft', 'billow' (clouds, smoke), 'ridge' (mountains, lightning). warp: bends it with itself, .5 smoke, 1.5 marble.
export function layers(x, y = 0, z = 0, { n = 5, kind = 'soft', warp = 0, seed = 0, gain = .5 } = {}) { if (warp) { const q = [0, 1, 2].map(i => layers(x, y, z, { n: 3, seed: seed + 50 + i })); x += warp * q[0]; y += warp * q[1]; z += warp * q[2]; } let v = 0, a = 1, all = 0; for (let i = 0; i < n; i++) { const g = gradient(x, y, z, seed + i); v += a * (kind === 'billow' ? 2 * Math.abs(g) - 1 : kind === 'ridge' ? 1 - 2 * Math.abs(g) : g); all += a; a *= gain; [x, y] = [1.6 * x + 1.2 * y + 3.1, -1.2 * x + 1.6 * y + 7.7]; z = z * 2 + 1.3; } return v / all; }
// Cells: { near, next, id: 0..1 }. next - near is 0 on the borders.
export function cell(x, y, seed = 0) { const X = Math.floor(x), Y = Math.floor(y); let near = 9, next = 9, id = 0; for (let j = -1; j < 2; j++) for (let i = -1; i < 2; i++) { const d = Math.hypot(X + i + hash(X + i, Y + j, 1, seed) - x, Y + j + hash(X + i, Y + j, 2, seed) - y); if (d < near) { next = near; near = d; id = hash(X + i, Y + j, 3, seed); } else if (d < next) next = d; } return { near, next, id }; }
// Swirls: a speed [x, y, z] that never piles up nor leaves holes. For dust, embers, leaves.
export function curl(x, y, z = 0, seed = 0) { const e = .01, p = (k, a, b, c) => gradient(a, b, c, seed + k * 31), d = (k, i) => { const s = [0, 0, 0]; s[i] = e; return (p(k, x + s[0], y + s[1], z + s[2]) - p(k, x - s[0], y - s[1], z - s[2])) / (2 * e); }; return [d(2, 1) - d(1, 2), d(0, 2) - d(2, 0), d(1, 0) - d(0, 1)]; }
// A wander that comes back to the start after `seconds`, exactly. turns: how restless.
export const looping = (t, seconds, { seed = 0, turns = 1 } = {}) => { const a = 2 * Math.PI * t / seconds; return gradient(turns * Math.cos(a) + 40, turns * Math.sin(a) + 40, .5, seed) * 1.3; };
// A shake of `freq` changes a second and about `amount` in size; like the one in motion programs. dims: how many numbers it gives.
export const wiggle = (t, { freq = 2, amount = 10, octaves = 2, seed = 0, dims = 1 } = {}) => { const one = d => { let v = 0, a = 1, all = 0; for (let o = 0; o < octaves; o++) { v += a * gradient(t * freq * 2 ** o + .37, d * 9.1 + .5, o * 5.3 + .5, seed); all += a; a *= .5; } return 1.6 * amount * v / all; }; return dims === 1 ? one(0) : Array.from({ length: dims }, (_, d) => one(d)); };

// ---------- forces that add up, and things carried by them ----------
// Each is (p, t) -> [x, y, z] a second. join(wind(...), whirl(...)); carried(field, starts, { seconds }) -> t => [[x, y, z]...]
export const wind = (v, { gusts = 0, size = 2, speed = 1, seed = 0 } = {}) => (p, t) => { const c = gusts ? curl(p[0] / size - v[0] * t * speed / size, p[1] / size, p[2] / size + t * .3, seed) : [0, 0, 0]; return v.map((x, i) => x + gusts * c[i]); };
export const whirl = (centre, { speed = 3, size = 1, pull = 0, lift = 0 } = {}) => p => { const x = p[0] - centre[0], z = p[2] - centre[2], k = speed / (1 + (x * x + z * z) / size ** 2); return [-z * k - x * pull * k, lift * k, x * k - z * pull * k]; };
export const push = (centre, { speed = 3, size = 1 } = {}) => p => { const d = p.map((x, i) => x - centre[i]), k = speed * Math.exp(-(d[0] ** 2 + d[1] ** 2 + d[2] ** 2) / size ** 2); return d.map(x => x * k); };
export const join = (...fields) => (p, t) => fields.reduce((s, f) => f(p, t).map((x, i) => x + s[i]), [0, 0, 0]);
export function carried(field, starts, { seconds = 10, step = 1 / 60 } = {}) { const n = starts.length, frames = [Float32Array.from(starts.flat())], go = i => { while (frames.length <= i) { const a = frames.at(-1), b = new Float32Array(n * 3), t = (frames.length - 1) * step; for (let k = 0; k < n; k++) { const p = [a[k * 3], a[k * 3 + 1], a[k * 3 + 2]], v = field(p, t), w = field(p.map((x, c) => x + v[c] * step / 2), t + step / 2); for (let c = 0; c < 3; c++) b[k * 3 + c] = p[c] + w[c] * step; } frames.push(b); } return frames[i]; }; return t => { const f = clamp(t / step, 0, seconds / step), i = Math.floor(f), k = f - i, a = go(i), b = go(i + 1); return Array.from({ length: n }, (_, q) => [0, 1, 2].map(c => mix(a[q * 3 + c], b[q * 3 + c], k))); }; }

// ---------- easing and time ----------
export const circ = x => Math.sqrt(1 - (1 - clamp(x)) ** 2);                                             // leaves at once, brakes round
export const back = (x, past = .06) => { x = clamp(x) - 1; const c = .6 + past * 11; return 1 + (c + 1) * x ** 3 + c * x * x; };   // goes past by about that share, once, and returns
export const windup = (x, by = .15) => { x = clamp(x); return x < .22 ? -by * smooth(x / .22) : (1 + by) * (1 - 2 ** (-10 * (x - .22) / .78)) / (1 - 2 ** -10) - by; };   // goes back a little first, then shoots
// Springs by name: [seconds of one swing, bounce 0..1]. springy(t - start, 'snappy') -> 0..1 (past 1 if it bounces).
export const SPRINGS = { snappy: [.34, 0], smooth: [.48, 0], camera: [.56, 0], quick: [.24, .08], weighted: [.44, .04], tactile: [.36, .14], settle: [.30, .20], jelly: [.28, .62] };
export const springy = (t, name = 'snappy') => { if (t <= 0) return 0; const [d, bounce] = Array.isArray(name) ? name : SPRINGS[name], w = 2 * Math.PI / d, z = 1 - bounce; if (z >= 1) return 1 - Math.exp(-w * t) * (1 + w * t); const q = w * Math.sqrt(1 - z * z); return 1 - Math.exp(-z * w * t) * (Math.cos(q * t) + z * w / q * Math.sin(q * t)); };
// Slow motion, pause, fast, backwards: retime([[0, 1], [2, .15], [4, 1]]) reads "from second 0 at speed 1, at 2 slowed to .15, at 4 normal again".
// It gives the moment of the action for each moment of the film. Use it on every exposure (inside place()) and the blur is right too.
export function retime(rows, { soft = .25 } = {}) { const speed = t => { let v = rows[0][1]; for (let i = 1; i < rows.length; i++) v = mix(v, rows[i][1], smooth((t - rows[i][0]) / soft + .5)); return v; }, h = 1 / 240, sum = [0]; return Object.assign(t => { if (t <= 0) return t * speed(0); const f = t / h, i = Math.floor(f); while (sum.length <= i + 1) sum.push(sum.at(-1) + speed((sum.length - .5) * h) * h); return mix(sum[i], sum[i + 1], f - i); }, { speed }); }
export { NOISE, light };
