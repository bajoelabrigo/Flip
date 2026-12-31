// A film in one take: a world made of distance formulas (GLSL) and lit by following rays of light. For soft
// characters, fog, a lamp that touches everything around it, wet ground and a camera that never cuts.
import { clamp, mix, random } from './common.js';

// ---------- the picture ----------
// const f = film(W, H, { world, exposures: 24 }); f.paint(t, pose); f.canvas; f.ground(x, z)
// world is GLSL and defines: float land(vec2 xz) height of the ground; vec2 map(vec3 p) -> (distance, which thing);
//   void look(vec3 p, inout vec3 n, float id, inout Skin s) colour of that thing (n = grain(...) gives it texture); vec3 sky(vec3 dir); vec3 air(vec3 o, vec3 d, float far).
// pose(t) returns { cam, at, zoom (1 wide, 3 close), focus: distance, blur, lamp: [x,y,z], lampColor: [r,g,b], glow and glowColor: a second lamp, moon: direction,
//   moonColor, fog, expose, ...anything else }. A number, a list of 2 to 4, or of 9 (a turn) arrives in GLSL as u + Name.
const TOOLS = `#version 300 es
precision highp float; precision highp int;
#define PI 3.14159265
uniform vec3 uCam, uAt, uLamp, uLampColor, uGlow, uGlowColor, uMoon, uMoonColor; uniform vec2 uSize, uNudge; uniform float uZoom, uFocus, uBlur, uFog, uExpose, uTime, uPass, uPicture, uSurvey;
float seeThrough = 0.; vec3 seeTint = vec3(0);   // set by look() for something you see through: seeThrough 1.5 glass, 1.33 water, 2.4 diamond; seeTint what it takes away per unit of thickness (vec3(.2, 1., 1.) is red glass)
struct Skin { vec3 color; float rough, shine, thin; vec3 light; };   // rough 0 mirror..1 chalk, shine 0..1 of the reflection seen from the front, thin 0..1 lets light through, light: shines by itself
bool toLamp = false;                                                   // true while a ray asks "does the lamp reach here?": leave the lamp itself out of map()
uint mash(uvec3 v) { v = v * 1664525u + 1013904223u; v.x += v.y * v.z; v.y += v.z * v.x; v.z += v.x * v.y; v ^= v >> 16; v.x += v.y * v.z; v.y += v.z * v.x; return v.x ^ v.y; }
float dice(vec3 cell) { return float(mash(uvec3(ivec3(cell) + 100000)) >> 8) / 16777216.; }
float dice(vec2 cell) { return dice(vec3(cell, 5)); }
float cloud(vec2 p) { vec2 i = floor(p), f = p - i; f = f * f * (3. - 2. * f); return mix(mix(dice(i), dice(i + vec2(1, 0)), f.x), mix(dice(i + vec2(0, 1)), dice(i + 1.), f.x), f.y); }
float cloud(vec3 p) { vec3 i = floor(p), f = p - i; f = f * f * (3. - 2. * f); vec2 e = vec2(0, 1);
  return mix(mix(mix(dice(i), dice(i + e.yxx), f.x), mix(dice(i + e.xyx), dice(i + e.yyx), f.x), f.y), mix(mix(dice(i + e.xxy), dice(i + e.yxy), f.x), mix(dice(i + e.xyy), dice(i + e.yyy), f.x), f.y), f.z); }
float melt(float a, float b, float k) { float h = clamp(.5 + .5 * (b - a) / k, 0., 1.); return mix(b, a, h) - k * h * (1. - h); }    // joins two shapes like clay
float carve(float a, float b, float k) { return -melt(-a, b, k); }                                                                     // takes b out of a
float egg(vec3 p, vec3 r) { float a = length(p / r), b = length(p / (r * r)); return a * (a - 1.) / max(b, 1e-4); }
float limb(vec3 p, vec3 a, vec3 b, float ra, float rb) { vec3 ab = b - a, ap = p - a; float k = clamp(dot(ap, ab) / dot(ab, ab), 0., 1.); return length(ap - ab * k) - mix(ra, rb, k); }
float slab(vec3 p, vec3 h, float r) { vec3 q = abs(p) - h + r; return length(max(q, 0.)) + min(max(q.x, max(q.y, q.z)), 0.) - r; }
float ring(vec3 p, float R, float r) { return length(vec2(length(p.xz) - R, p.y)) - r; }
void put(inout vec2 m, float d, float id) { if (d < m.x) m = vec2(d, id); }
// Skip what is far: if (far(m, p, centre, radius)) return; before measuring something with many parts.
bool far(inout vec2 m, vec3 p, vec3 c, float r) { float d = length(p - c) - r; if (d < .15) return false; m.x = min(m.x, d); return true; }
vec3 grain(vec3 n, vec3 p, float size, float amount) { p /= size; float k = cloud(p); vec3 g = vec3(cloud(p + vec3(.12, 0, 0)), cloud(p + vec3(0, .12, 0)), cloud(p + vec3(0, 0, .12))) - k; return normalize(n - amount * 8. * (g - n * dot(g, n))); }
`;
const RAYS = `
out vec4 result; int throwN = 0;
float roll() { throwN++; return fract(dice(vec3(gl_FragCoord.xy, float(throwN))) + uPass * fract(float(throwN) * .7548777 + .56984)); }
vec3 ball() { float z = 1. - 2. * roll(), a = 2. * PI * roll(); return vec3(sqrt(max(0., 1. - z * z)) * vec2(cos(a), sin(a)), z); }
vec2 travel(vec3 o, vec3 d, float limit, int steps) { float t = .01; vec2 h = vec2(1, 0); for (int i = 0; i < steps; i++) { h = map(o + d * t); if (h.x < .0007 + .0007 * t) return vec2(t, h.y); t += h.x; if (t > limit) break; } return vec2(limit, 0); }
vec3 side(vec3 p, float t) { vec3 n = vec3(0); for (int i = min(int(uPass), 0); i < 4; i++) { vec3 k = .5773 * (2. * vec3(float(((i + 3) >> 1) & 1), float((i >> 1) & 1), float(i & 1)) - 1.); n += k * map(p + k * (.0009 + .0009 * t)).x; } return normalize(n); }   // one map() in a loop: Windows compiles every written call apart
float open(vec3 p, vec3 d, float limit, int steps) { float t = .015; for (int i = 0; i < steps && t < limit; i++) { float h = map(p + d * t).x; if (h < .0012) return 0.; t += max(h, .008); } return 1.; }
vec3 lit(vec3 p, vec3 n, vec3 v, Skin s) {                             // what the lamp and the moon put on a point
  vec3 sum = vec3(0);
  for (int k = min(int(uPass), 0); k < 3; k++) {
    vec3 c = k == 0 ? uLampColor : k == 1 ? uMoonColor : uGlowColor; if (c.r + c.g + c.b < .001) continue;
    vec3 q = (k == 0 ? uLamp : uGlow) - p, l = k != 1 ? normalize(q) : normalize(uMoon + .03 * ball()); if (k != 1) c /= dot(q, q) + .02;
    float f = dot(n, l), front = max((f + .3 * s.thin) / (1. + .3 * s.thin), 0.), through = s.thin * .5 * max(-f, 0.); if (front + through < .001) continue;
    vec3 at = p + n * .012, to = k != 1 ? p + q + ball() * .05 - at : l * 9.; toLamp = k != 1; float seen = open(at, normalize(to), length(to), 36); toLamp = false;
    vec3 h = normalize(l + v); float a = max(s.rough * s.rough, .02), nh = max(dot(n, h), 0.), g = nh * nh * (a * a - 1.) + 1.;
    sum += c * (s.color * (front * seen + through * mix(.4, 1., seen)) / PI + max(f, 0.) * seen * s.shine * min(a * a / (PI * g * g), 6.) * .25);
  } return sum;
}
void main() {
  if (uSurvey > 0.) { result = vec4(land((gl_FragCoord.xy / 512. - .5) * uSurvey)); return; }
  vec2 q = (2. * (gl_FragCoord.xy + uNudge) - uSize) / uSize.y; vec3 f = normalize(uAt - uCam), r = normalize(cross(f, vec3(0, 1, 0))), u = cross(r, f), d = normalize(f * uZoom + r * q.x + u * q.y);
  float a = 2. * PI * roll(), w = uBlur * sqrt(roll()); vec3 o = uCam + w * (r * cos(a) + u * sin(a)), eye = d; d = normalize(uCam + d * uFocus / dot(d, f) - o);
  vec3 sum = vec3(0), keep = vec3(1); bool sharp = true, through = false, calm = false;
  for (int turn = min(int(uPass), 0), b = 0; turn < 8 && b < 2; turn++) {
    float limit = b == 0 ? 60. : through ? 30. : 9.; vec2 h = travel(o, d, limit, b == 0 ? 230 : through ? 120 : 45); float t = h.x, clear = exp(-t * uFog);
    if (b == 0) {                                                       // the lamp seen in the fog: one point near it on this ray
      sum += air(o, d, t); float m = dot(uLamp - o, d), D = length(o + d * m - uLamp) + .03, A = atan(-m / D), B = atan((t - m) / D), s = m + D * tan(mix(A, B, roll()));
      if (s > 0.) { vec3 at = o + d * s, to = uLamp - at; toLamp = true; sum += uLampColor * uFog * .05 * (B - A) / D * exp(-s * uFog) * open(at, normalize(to), length(to), 36); toLamp = false; }
    }
    vec3 back = sky(b == 0 && !through ? eye : d); sum += keep * back * (1. - clear); keep *= clear; if (h.y < .5) { sum += keep * (calm ? min(back, vec3(.6)) : back); break; }      // the far sky stays sharp: a star out of focus is a handful of dots
    vec3 p = o + d * t, n = side(p, t); Skin s = Skin(vec3(.3), .8, .04, 0., vec3(0)); seeThrough = 0.; seeTint = vec3(0); look(p, n, h.y, s);
    if (seeThrough > 1.) {   // bends in, crosses, bends out; each colour a little differently
      through = true; float eta = seeThrough + .012 * (roll() - .5), c = max(dot(n, -d), 0.), r0 = (eta - 1.) / (eta + 1.); r0 *= r0;
      if (roll() < r0 + (1. - r0) * pow(1. - c, 5.)) { d = reflect(d, n); o = p + n * .01; continue; }
      d = refract(d, n, 1. / eta); o = p - n * .01;
      for (int j = 0; j < 4; j++) { float k = .002; for (int i = 0; i < 60; i++) { float w = -map(o + d * k).x; if (w < .0008) break; k += w; } keep *= exp(-seeTint * k); vec3 q = o + d * k, m = -side(q, k + t), gone = refract(d, m, eta); float e = max(dot(m, -d), 0.);
        if (dot(gone, gone) < .1 || roll() < r0 + (1. - r0) * pow(1. - sqrt(max(0., 1. - eta * eta * (1. - e * e))), 5.)) { d = reflect(d, m); o = q + m * .01; } else { d = gone; o = q - m * .01; break; } }
      continue;
    }
    if (sharp) sum += keep * (b == 0 ? s.light : min(s.light, vec3(4)));
    sum += keep * min(lit(p, n, -d, s), vec3(b == 0 ? 30. : 1.5));
    float edge = s.shine + (1. - s.shine) * pow(1. - max(dot(n, -d), 0.), 5.) * (1. - s.rough), pick = clamp(edge * 1.5, .1, .85); sharp = roll() < pick; calm = !sharp || s.rough > .35;
    if (sharp) { keep *= edge / pick; d = normalize(reflect(d, n) + s.rough * s.rough * ball()); } else { keep *= s.color / (1. - pick); d = normalize(n * 1.002 + ball()); }
    if (dot(d, n) < 0.) d = reflect(d, n); o = p + n * .008; b++;
  }
  sum = min(sum * uExpose, vec3(40)); result = vec4(any(isnan(sum)) ? vec3(0) : sum, 1);
}`;
const PRINT = `#version 300 es
precision highp float; precision highp int; uniform sampler2D uImage; uniform vec2 uSize; uniform float uPicture; out vec4 result;
float speck(vec2 p) { uvec3 v = uvec3(p, uPicture) * 1664525u + 1013904223u; v.x += v.y * v.z; v.y += v.z * v.x; v.z += v.x * v.y; v ^= v >> 16; v.x += v.y * v.z; return float(v.x >> 8) / 16777216.; }
void main() { vec2 uv = gl_FragCoord.xy / uSize; vec4 c = texelFetch(uImage, ivec2(gl_FragCoord.xy), 0); vec3 x = c.rgb / c.a, halo = vec3(0); float all = 0., up = log2(uSize.y / 720.);
  for (int k = 1; k < 7; k++) { float lod = max(float(k) + up, 0.), wide = exp2(lod); for (int j = -1; j < 2; j++) for (int i = -1; i < 2; i++) { float w = float((2 - abs(i)) * (2 - abs(j))); vec4 g = textureLod(uImage, uv + vec2(i, j) * wide / uSize, lod); halo += w * g.rgb / max(g.a, 1e-3); all += w; } }
  x = mix(x, halo / all, .15); vec2 v = (uv - .5) * vec2(uSize.x / uSize.y, 1.); x *= 1. - .30 * smoothstep(.25, 1.1, length(v));
  x = x * (2.51 * x + .03) / (x * (2.43 * x + .59) + .14); x = pow(clamp(x, 0., 1.), vec3(1. / 2.2)); x = mix(x, x * x * (3. - 2. * x), .25);
  result = vec4(x + (speck(gl_FragCoord.xy) + speck(gl_FragCoord.xy + 401.) - 1.) * .02, 1); }`;

export function film(W, H, { world, exposures = 24, fps = 24, shutter = .5, plot = 64 }) {
  const canvas = typeof OffscreenCanvas !== 'undefined' && !globalThis.document ? new OffscreenCanvas(W, H) : Object.assign(document.createElement('canvas'), { width: W, height: H });
  const gl = canvas.getContext('webgl2', { preserveDrawingBuffer: true, antialias: false, powerPreference: 'high-performance' }); if (!gl || !gl.getExtension('EXT_color_buffer_float')) throw Error('film needs WebGL 2 with float pictures'); gl.getExtension('OES_texture_float_linear');
  const link = (src, name) => { const p = gl.createProgram(); for (const [k, s] of [[gl.VERTEX_SHADER, '#version 300 es\nvoid main(){ gl_Position = vec4(vec2(gl_VertexID % 2, gl_VertexID / 2) * 4. - 1., 0, 1); }'], [gl.FRAGMENT_SHADER, src]]) { const o = gl.createShader(k); gl.shaderSource(o, s); gl.compileShader(o); gl.attachShader(p, o); if (!gl.getShaderParameter(o, gl.COMPILE_STATUS)) { const log = gl.getShaderInfoLog(o), n = +(/0:(\d+)/.exec(log)?.[1] ?? 0); throw Error(`${name}: ${log}\n${s.split('\n').slice(Math.max(0, n - 2), n + 1).join('\n')}`); } } gl.linkProgram(p); if (!gl.getProgramParameter(p, gl.LINK_STATUS)) throw Error(name + ': ' + gl.getProgramInfoLog(p)); const at = {}; for (let i = 0; i < gl.getProgramParameter(p, gl.ACTIVE_UNIFORMS); i++) { const n = gl.getActiveUniform(p, i).name; at[n] = gl.getUniformLocation(p, n); } return { p, at }; };
  // World first: its uniforms and formulas; then the rays that look at it.
  const see = link(TOOLS + world + RAYS, 'world'), print = link(PRINT, 'print');
  const send = (g, o) => { for (const [k, v] of Object.entries(o)) { const at = g.at['u' + k[0].toUpperCase() + k.slice(1)]; if (!at) continue; const a = Array.isArray(v) ? v : [v]; if (!a.every(Number.isFinite)) throw Error(`pose(): ${k} is not a number: ${a}`); if (a.length === 9) gl.uniformMatrix3fv(at, false, a); else gl[`uniform${a.length}fv`](at, a); } };
  const tex = gl.createTexture(); gl.bindTexture(gl.TEXTURE_2D, tex); gl.texStorage2D(gl.TEXTURE_2D, Math.floor(Math.log2(Math.max(W, H))) + 1, gl.RGBA16F, W, H); gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, gl.LINEAR_MIPMAP_LINEAR); for (const k of [gl.TEXTURE_WRAP_S, gl.TEXTURE_WRAP_T]) gl.texParameteri(gl.TEXTURE_2D, k, gl.CLAMP_TO_EDGE);
  const buffer = gl.createFramebuffer(); gl.bindFramebuffer(gl.FRAMEBUFFER, buffer); gl.framebufferTexture2D(gl.FRAMEBUFFER, gl.COLOR_ATTACHMENT0, gl.TEXTURE_2D, tex, 0);
  // Height of the ground, read once from the same formula: feet stand exactly on what is seen.
  const survey = gl.createTexture(), sb = gl.createFramebuffer(), map = new Float32Array(512 * 512 * 4); gl.bindTexture(gl.TEXTURE_2D, survey); gl.texStorage2D(gl.TEXTURE_2D, 1, gl.RGBA32F, 512, 512); gl.bindFramebuffer(gl.FRAMEBUFFER, sb); gl.framebufferTexture2D(gl.FRAMEBUFFER, gl.COLOR_ATTACHMENT0, gl.TEXTURE_2D, survey, 0); gl.viewport(0, 0, 512, 512); gl.useProgram(see.p); send(see, { survey: plot }); gl.drawArrays(gl.TRIANGLES, 0, 3); gl.readPixels(0, 0, 512, 512, gl.RGBA, gl.FLOAT, map);
  const ground = (x, z) => { const u = clamp((x / plot + .5) * 512 - .5, 0, 510.99), v = clamp((z / plot + .5) * 512 - .5, 0, 510.99), i = u | 0, j = v | 0, h = (a, b) => map[(b * 512 + a) * 4]; return mix(mix(h(i, j), h(i + 1, j), u - i), mix(h(i, j + 1), h(i + 1, j + 1), u - i), v - j); };
  const spread = (i, b) => { let f = 1, r = 0; for (i++; i; i = Math.floor(i / b)) r += (f /= b) * (i % b); return r; }, one = new Float32Array(4); let owed = 0;
  return { canvas, ground, paint(t, pose, n = exposures) { if (globalThis.flip?.draft) n = Math.min(n, 5); if (globalThis.flip?.quick) n = Math.min(n, 2);   // only being checked: a draft is enough
    gl.bindTexture(gl.TEXTURE_2D, tex); gl.bindFramebuffer(gl.FRAMEBUFFER, buffer); gl.viewport(0, 0, W, H); gl.clearColor(0, 0, 0, 0); gl.clear(gl.COLOR_BUFFER_BIT); gl.useProgram(see.p); send(see, { survey: 0, size: [W, H], picture: Math.round(t * fps) }); gl.enable(gl.BLEND); gl.blendFunc(gl.ONE, gl.ONE); gl.enable(gl.SCISSOR_TEST);
    for (let s = 0; s < n; s++) { const tt = Math.max(0, t + ((s + .5) / n - .5) * shutter / fps); send(see, { zoom: 2, blur: .02, fog: .03, expose: 1, moon: [0, 1, 0], moonColor: [0, 0, 0], lampColor: [0, 0, 0], lamp: [0, 9, 0], glow: [0, 9, 0], glowColor: [0, 0, 0], focus: 5, time: tt, ...pose(tt), pass: s, nudge: [spread(s, 2) - .5, spread(s, 3) - .5] });
      for (let y = 0; y < H; y += 128) { gl.scissor(0, y, W, 128); gl.drawArrays(gl.TRIANGLES, 0, 3); if ((owed += W * 128) > 4e5) { gl.readPixels(0, 0, 1, 1, gl.RGBA, gl.FLOAT, one); owed = 0; } } }   // in strips, waiting for each: Windows stops a card that does not answer for 2 s
    if (gl.isContextLost()) throw Error('the graphics card stopped: fewer exposures or a smaller picture');
    gl.disable(gl.BLEND); gl.disable(gl.SCISSOR_TEST); gl.bindFramebuffer(gl.FRAMEBUFFER, null); gl.generateMipmap(gl.TEXTURE_2D); gl.useProgram(print.p); send(print, { size: [W, H], picture: Math.round(t * fps) }); gl.drawArrays(gl.TRIANGLES, 0, 3);
  } };
}

// ---------- the movement ----------
export const rise = (t, a, b) => { const x = clamp((t - a) / (b - a)); return x * x * x * (x * (x * 6 - 15) + 10); };   // 0..1, soft at both ends
// track([[time, value or list]...])(t): goes through all of them on one smooth line, without stopping in between.
export function track(rows) { const L = rows.map(([t, v]) => [t, [v].flat()]), lone = !Array.isArray(rows[0][1]), slope = (i, c) => { if (!i || i === L.length - 1) return 0; const a = (L[i][1][c] - L[i - 1][1][c]) / (L[i][0] - L[i - 1][0]), b = (L[i + 1][1][c] - L[i][1][c]) / (L[i + 1][0] - L[i][0]); return a * b <= 0 ? 0 : 2 * a * b / (a + b); };
  return t => { t = clamp(t, L[0][0], L.at(-1)[0]); let i = 0; while (i < L.length - 2 && t > L[i + 1][0]) i++; const [a, p] = L[i], [b, q] = L[i + 1], d = b - a, k = (t - a) / d, out = p.map((x, c) => x * (1 + 2 * k) * (1 - k) ** 2 + q[c] * k * k * (3 - 2 * k) + d * (slope(i, c) * k * (1 - k) ** 2 - slope(i + 1, c) * k * k * (1 - k))); return lone ? out[0] : out; }; }
// The same movement, later and rounder: head .1, chest .2, cloak .35.
export const after = (move, delay, soft = delay * .6) => t => { let sum = null, all = 0; for (let i = -3; i <= 3; i++) { const w = 4 - Math.abs(i), v = [move(t - delay + i / 3 * soft)].flat(); sum = sum ? sum.map((s, c) => s + w * v[c]) : v.map(x => x * w); all += w; } const r = sum.map(s => s / all); return r.length === 1 ? r[0] : r; };
// Something that hangs from `move` (a number in time): swings, goes past, stops last.
export function hang(move, { speed = 1.1, brake = .25, until = 60 } = {}) { const h = 1 / 240, w = 2 * Math.PI * speed, s = []; let x = move(0), v = 0; for (let i = 0; i * h <= until; i++) { s.push(x); v += (w * w * (move(i * h) - x) - 2 * brake * w * v) * h; x += v * h; } return t => { const i = clamp(t / h, 0, s.length - 1.001), k = i | 0; return mix(s[k], s[k + 1], i - k); }; }
// Turn (around y), lean (forward) and tip (to the side) as the 9 numbers of a mat3: columns = its left, up, front.
export function facing(turn, lean = 0, tip = 0) { const [s, c, sl, cl, st, ct] = [Math.sin(turn), Math.cos(turn), Math.sin(lean), Math.cos(lean), Math.sin(tip), Math.cos(tip)], f = [s * cl, -sl, c * cl], x = [c, 0, -s], u = [s * sl, cl, c * sl]; return [...x.map((v, i) => v * ct + u[i] * st), ...u.map((v, i) => v * ct - x[i] * st), ...f]; }
export const from = (p, m, v) => [0, 1, 2].map(i => p[i] + m[i] * v[0] + m[3 + i] * v[1] + m[6 + i] * v[2]);   // a point of the character in the world

// Steps over any ground. way(s) -> [x, z] at s metres, he waits at `start`; steps: [[lifts, lands, metres]...], left and right in turn.
// The foot that carries never moves. hips follow the feet; `feet(t)` -> [{ p, roll, down }, { ... }].
export function walk({ way, steps, ground, wide = .2, lift = .13, foot = .03, heel = .5, start = 0 }) {
  const dir = s => { const a = way(s - .05), b = way(s + .05); return Math.atan2(b[0] - a[0], b[1] - a[1]); }, spot = (s, k) => { const [x, z] = way(s), a = dir(s), o = (k ? -1 : 1) * wide / 2, X = x + Math.cos(a) * o, Z = z - Math.sin(a) * o; return [X, ground(X, Z) + foot, Z]; };
  const own = [0, 1].map(k => [{ lifts: -9, lands: -8, p: spot(start, k), s: start }, ...steps.filter((_, i) => i % 2 === k).map(([lifts, lands, s]) => ({ lifts, lands, s, p: spot(s, k) }))]);
  const one = (k, t) => { const L = own[k]; let i = L.length - 1; while (i && t < L[i].lifts) i--; const S = L[i], P = L[Math.max(0, i - 1)], next = L[i + 1]; if (t >= S.lands) return { p: S.p, s: S.s, down: true, roll: next ? heel * rise(t, next.lifts - .16, next.lifts) : 0 }; const u = (t - S.lifts) / (S.lands - S.lifts), m = rise(u, 0, 1), len = Math.abs(S.s - P.s); return { p: S.p.map((x, c) => mix(P.p[c], x, m) + (c === 1 ? Math.sin(Math.PI * u) * lift * Math.min(1, .3 + len) : 0)), s: mix(P.s, S.s, m), down: false, roll: heel * (1 - rise(u, 0, .6)) - .3 * Math.sin(Math.PI * clamp((u - .45) / .55)) }; };
  const middle = after(t => { const a = one(0, t), b = one(1, t); return [(a.s + b.s) / 2, Math.min(a.p[1], b.p[1])]; }, 0, .26), near = (t, c, w) => Math.exp(-(((t - c) / w) ** 2)), dip = t => steps.reduce((s, q) => s + near(t, q[1] + .1, .1), 0), sway = t => steps.reduce((s, q, i) => s + (i % 2 ? 1 : -1) * near(t, (q[0] + q[1]) / 2, .17), 0);
  return { feet: t => [one(0, t), one(1, t)], dip, sway, at: t => { const [s, y] = middle(t), [x, z] = way(s), a = dir(s), o = -.035 * sway(t); return { p: [x + Math.cos(a) * o, y - foot - .035 * dip(t), z - Math.sin(a) * o], turn: a, s }; } };
}

// ---------- the proof ----------
// proof(pose, seconds, { fps, feet: t => walked.feet(t), circles: [[from, to]], ground: f.ground, solids: [[x, y, z, radius]...] }) -> list of what is wrong; empty = good.
// The view may turn 14 degrees a second (40 inside a planned circle), change its speed little by little, a planted foot slides 0 and the lens never enters a stone.
export function proof(pose, seconds, { fps = 24, feet, circles = [], ground, solids = [] } = {}) {
  const bad = [], unit = v => { const l = Math.hypot(...v); return v.map(x => x / l); }; let dir, turn = 0, step, worst = {}, old;
  const note = (what, t, x, limit) => { if (x > limit && !(worst[what]?.x > x)) worst[what] = { t, x, limit }; };
  for (let i = 0; i <= seconds * fps; i++) { const t = i / fps, q = pose(t), d = unit(q.at.map((x, k) => x - q.cam[k])), far = Math.hypot(...q.at.map((x, k) => x - q.cam[k])), f = feet?.(t);
    if (dir && !q.jump) { const a = Math.acos(clamp(d[0] * dir[0] + d[1] * dir[1] + d[2] * dir[2], -1, 1)) * 57.3 * fps, v = q.cam.map((x, k) => (x - step.cam[k]) * fps); note('view turns, degrees a second', t, a, circles.some(([x, y]) => t >= x && t <= y) ? 40 : 14); note('view jerks, degrees a second in one frame', t, Math.abs(a - turn), 2.5); if (step.v) note('camera jerks, share of the distance', t, Math.hypot(...v.map((x, k) => x - step.v[k])) / far, .06); turn = a; step = { cam: q.cam, v }; } else step = { cam: q.cam };
    if (ground) note('camera under the ground, metres', t, ground(q.cam[0], q.cam[2]) + .12 - q.cam[1], 0); for (const s of solids) note(`camera inside the thing at ${s.slice(0, 3).map(x => x.toFixed(1))}, metres`, t, s[3] + .15 - Math.hypot(...q.cam.map((x, k) => x - s[k])), 0);
    if (f && old) f.forEach((x, k) => x.down && old[k].down && note('foot slides, metres', t, Math.hypot(...x.p.map((y, c) => y - old[k].p[c])), .0005)); dir = d; old = f; }
  for (const [what, w] of Object.entries(worst)) bad.push(`${w.t.toFixed(2)} s ${what}: ${w.x.toFixed(3)} (limit ${w.limit})`); return bad;
}
export { clamp, mix, random };
