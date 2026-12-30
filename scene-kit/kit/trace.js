// Real light for any three.js scene: follows rays over the actual models, so glass bends what is behind it,
// metal reflects its surroundings, lamps have a size and white walls pass their light on.
import * as THREE from 'three';

// const look = tracer(W, H); look(scene, camera, t, place, { n: 64 }); look.canvas
// place(tt, i) sets the whole scene for the instant tt, like cinemaCamera: each exposure sees its own instant, which is the motion blur.
// camera.userData = { target, aperture (lens radius, 0 = all sharp), focus?: distance }.
// Materials: MeshStandardMaterial and MeshPhysicalMaterial with color, map, bumpMap (bumpScale in scene units), roughness, roughnessMap, metalness,
//   clearcoat, clearcoatRoughness, transmission + ior (solid glass or water; attenuationColor at attenuationDistance), dispersion, sheen, sheenColor, emissive.
//   material.userData.thin = true: a pane or bubble, not a solid. material.userData.through = 0..1: paper, leaf, lampshade: light goes through.
// Lights: RectAreaLight (a panel, the best key light), DirectionalLight (sun; userData.size = degrees, .5 real, 3 soft), PointLight and SpotLight (userData.size = radius).
//   light.userData.seen = true: the camera sees it too. In reflections they always show.
// scene.userData.sky = { top, middle, bottom, power }: colours of the surroundings. scene.background (a colour): what the camera sees behind; without it, the sky.
// scene.userData.haze = density of the air (.02 shows the beam of a window), hazeColor.
const HEAD = `#version 300 es
precision highp float; precision highp int; precision highp sampler2D; precision highp sampler2DArray;
#define PI 3.14159265
#define LAMPS 12
uniform sampler2D uTri, uNode, uTop, uMat; uniform sampler2DArray uArt;
uniform mat4 uView; uniform vec2 uSize, uNudge; uniform float uTan, uFocus, uLens, uPass, uPicture, uHaze, uCone; uniform vec3 uHazeColor, uSkyTop, uSkyMid, uSkyLow, uBack; uniform float uSkyPower, uHasBack; uniform int uBounces, uLampCount;
uniform vec4 uL0[LAMPS], uL1[LAMPS], uL2[LAMPS], uL3[LAMPS]; uniform float uPick[LAMPS];   // place + kind, colour + size, side a / direction, side b / cone
layout(location=0) out vec4 oLight; layout(location=1) out vec4 oSkin; layout(location=2) out vec4 oShape;
int throwN = 0;
uint mash(uvec3 v) { v = v * 1664525u + 1013904223u; v.x += v.y * v.z; v.y += v.z * v.x; v.z += v.x * v.y; v ^= v >> 16; v.x += v.y * v.z; v.y += v.z * v.x; return v.x ^ v.y; }
float roll() { throwN++; return fract(float(mash(uvec3(gl_FragCoord.xy, uint(throwN) + uint(uPicture) * 512u)) >> 8) / 16777216. + uPass * fract(float(throwN) * .7548777 + .56984)); }
vec4 at(sampler2D s, int i) { return texelFetch(s, ivec2(i & 2047, i >> 11), 0); }
float bright(vec3 c) { return dot(c, vec3(.2126, .7152, .0722)); }
void frame(vec3 n, out vec3 a, out vec3 b) { float s = n.z >= 0. ? 1. : -1., k = -1. / (s + n.z), m = n.x * n.y * k; a = vec3(1. + s * n.x * n.x * k, s * m, -s * n.x); b = vec3(m, s + n.y * n.y * k, -n.y); }
struct Hit { float t; vec3 n, g; vec2 uv; int mat; float fine; vec3 tint; int tri, own; vec2 w; };
bool box(vec3 lo, vec3 hi, vec3 o, vec3 inv, float far, out float near) { vec3 a = (lo - o) * inv, b = (hi - o) * inv, m = min(a, b), M = max(a, b); near = max(max(m.x, m.y), max(m.z, 0.)); return near <= min(min(M.x, M.y), min(M.z, far)); }
// The nearest thing on the ray; as a shadow ray, how much light gets through (glass lets its colour pass).
bool walk(vec3 O, vec3 D, float far, bool shadow, inout Hit h, inout vec3 pass) {
  h.t = far; h.tri = -1; vec3 inv = 1. / D; int st[20], in_[28]; int sp = 0, node = 0; float nr;
  for (int guard = 0; guard < 4000; guard++) {
    vec4 a = at(uTop, node * 2), b = at(uTop, node * 2 + 1); int count = int(b.w), first = int(a.w);
    if (count == 0) { vec4 c0 = at(uTop, first * 2), c1 = at(uTop, first * 2 + 1), d0 = at(uTop, first * 2 + 2), d1 = at(uTop, first * 2 + 3); float na, nb; bool ha = box(c0.xyz, c1.xyz, O, inv, h.t, na), hb = box(d0.xyz, d1.xyz, O, inv, h.t, nb);
      if (ha && hb) { bool swap = nb < na; st[sp++] = swap ? first : first + 1; node = swap ? first + 1 : first; continue; } if (ha) { node = first; continue; } if (hb) { node = first + 1; continue; }
    } else {
      int q = first; vec4 r0 = at(uTop, q), r1 = at(uTop, q + 1), r2 = at(uTop, q + 2), r3 = at(uTop, q + 3); vec3 o = vec3(dot(r0, vec4(O, 1.)), dot(r1, vec4(O, 1.)), dot(r2, vec4(O, 1.))), d = vec3(dot(r0.xyz, D), dot(r1.xyz, D), dot(r2.xyz, D)), iv = 1. / d; int ip = 0, k = int(r3.x), mat = int(r3.y); bool clear = shadow && r3.z > .5;
      for (int g2 = 0; g2 < 3000; g2++) {
        vec4 e = at(uNode, k * 2), f = at(uNode, k * 2 + 1); int n = int(f.w), start = int(e.w);
        if (n == 0) { vec4 c0 = at(uNode, start * 2), c1 = at(uNode, start * 2 + 1), d0 = at(uNode, start * 2 + 2), d1 = at(uNode, start * 2 + 3); float na, nb; bool ha = box(c0.xyz, c1.xyz, o, iv, h.t, na), hb = box(d0.xyz, d1.xyz, o, iv, h.t, nb);
          if (ha && hb) { bool swap = nb < na; in_[ip++] = swap ? start : start + 1; k = swap ? start + 1 : start; continue; } if (ha) { k = start; continue; } if (hb) { k = start + 1; continue; }
        } else for (int i = start; i < start + n; i++) {
          vec3 p0 = at(uTri, i * 6).xyz, e1 = at(uTri, i * 6 + 1).xyz - p0, e2 = at(uTri, i * 6 + 2).xyz - p0, pv = cross(d, e2); float det = dot(e1, pv); if (abs(det) < 1e-14) continue; float id = 1. / det; vec3 tv = o - p0; float u = dot(tv, pv) * id; if (u < 0. || u > 1.) continue; vec3 qv = cross(tv, e1); float v = dot(d, qv) * id; if (v < 0. || u + v > 1.) continue; float t = dot(e2, qv) * id;
          if (t > 0. && t < h.t) { if (shadow) { if (!clear) { pass = vec3(0); return true; } vec4 m = at(uMat, mat * 8); pass *= .93 * sqrt(clamp(m.rgb, 0., 1.)) * exp(-at(uMat, mat * 8 + 3).rgb * .35 * length(e1)); } else { h.t = t; h.tri = i; h.own = q; h.mat = mat; h.w = vec2(u, v); } }
        }
        if (ip == 0) break; k = in_[--ip];
      }
    }
    if (sp == 0) break; node = st[--sp];
  }
  return h.tri >= 0;
}
vec4 art(float layer, vec2 uv, float lod) { return textureLod(uArt, vec3(uv, layer), lod); }
struct Skin { vec3 color, glow, sigma, sheen; float rough, metal, coat, coatRough, clear, ior, through, prism; bool thin; };
// Everything about the point that was hit: position on the model, normal, colour, polish.
void read(inout Hit h, vec3 D, float width, out Skin s) {
  int i = h.tri * 6; vec4 p0 = at(uTri, i), p1 = at(uTri, i + 1), p2 = at(uTri, i + 2), n0 = at(uTri, i + 3), n1 = at(uTri, i + 4), n2 = at(uTri, i + 5), r0 = at(uTop, h.own), r1 = at(uTop, h.own + 1), r2 = at(uTop, h.own + 2), tint = at(uTop, h.own + 4); vec3 w = vec3(1. - h.w.x - h.w.y, h.w), e1 = p1.xyz - p0.xyz, e2 = p2.xyz - p0.xyz, N = cross(e1, e2);
  vec2 u0 = vec2(p0.w, n0.w), d1 = vec2(p1.w, n1.w) - u0, d2 = vec2(p2.w, n2.w) - u0; int m = h.mat * 8; vec4 a = at(uMat, m), b = at(uMat, m + 1), c = at(uMat, m + 2), d = at(uMat, m + 3), e = at(uMat, m + 4), f = at(uMat, m + 5), g = at(uMat, m + 6), k = at(uMat, m + 7);
  vec3 n = normalize(n0.xyz * w.x + n1.xyz * w.y + n2.xyz * w.z), G = normalize(N); mat3 back = mat3(r0.xyz, r1.xyz, r2.xyz); vec3 wg = normalize(back * G), wn = normalize(back * n);
  h.uv = (u0 + d1 * w.y + d2 * w.z) * f.xy + f.zw; float dens = sqrt(abs(d1.x * d2.y - d1.y * d2.x) * abs(f.x * f.y) / max(length(N), 1e-12)) * pow(abs(dot(r0.xyz, cross(r1.xyz, r2.xyz))), .3333), lod = max(0., log2(max(1024. * width * dens / max(abs(dot(wg, D)), .15), 1.)) );
  s.color = a.rgb * tint.rgb; s.rough = a.w; s.glow = b.rgb; s.metal = b.w; s.coat = c.x; s.coatRough = c.y; s.clear = c.z; s.ior = c.w; s.sigma = d.rgb; s.thin = d.w > .5; s.through = g.y; s.prism = g.z; s.sheen = k.rgb;
  if (e.x >= 0.) { vec4 q = art(e.x, h.uv, lod); s.color *= pow(q.rgb, vec3(2.2)); if (g.w > .5) s.glow *= pow(q.rgb, vec3(2.2)); } if (e.z >= 0.) s.rough *= art(e.z, h.uv, lod).g;
  if (e.y >= 0. && e.w != 0.) { float st = exp2(lod) / 1024.; float hu = (art(e.y, h.uv + vec2(st, 0), lod).r - art(e.y, h.uv - vec2(st, 0), lod).r) / (2. * st), hv = (art(e.y, h.uv + vec2(0, st), lod).r - art(e.y, h.uv - vec2(0, st), lod).r) / (2. * st); vec2 q1 = d1 * f.xy, q2 = d2 * f.xy; float f1 = hu * q1.x + hv * q1.y, f2 = hu * q2.x + hv * q2.y; vec3 slope = (cross(e2, N) * f1 + cross(N, e1) * f2) / max(dot(N, N), 1e-20); wn = normalize(back * (n - e.w * slope)); }
  h.g = dot(wg, D) > 0. ? -wg : wg; h.n = dot(wn, h.g) < 0. ? -wn : wn; if (dot(h.n, D) > -.01) h.n = normalize(h.n - D * (dot(h.n, D) + .02)); h.tint = vec3(dot(wg, D) > 0. ? 1. : 0.); s.rough = clamp(s.rough, .03, 1.); s.coatRough = clamp(s.coatRough, .03, 1.);
}
float D_(float nh, float a) { float q = nh * nh * (a * a - 1.) + 1.; return a * a / (PI * q * q); }
float G1(float c, float a) { return 2. * c / (c + sqrt(a * a + (1. - a * a) * c * c)); }
float fres(float c, float f0) { return f0 + (1. - f0) * pow(clamp(1. - c, 0., 1.), 5.); }
vec3 half_(vec3 v, float a) {   // half vector as seen from v, in the frame of the surface
  vec3 q = normalize(vec3(a * v.x, a * v.y, v.z)); float l = q.x * q.x + q.y * q.y; vec3 A = l > 1e-7 ? vec3(-q.y, q.x, 0) / sqrt(l) : vec3(1, 0, 0), B = cross(q, A); float r = sqrt(roll()), p = 2. * PI * roll(), x = r * cos(p), y = r * sin(p), s = .5 * (1. + q.z); y = mix(sqrt(max(0., 1. - x * x)), y, s); vec3 h = x * A + y * B + sqrt(max(0., 1. - x * x - y * y)) * q; return normalize(vec3(a * h.x, a * h.y, max(h.z, 1e-6))); }
struct Mix { vec3 f0; float coat, spec; };
Mix shares(Skin s, float nv) { Mix m; float d0 = pow((s.ior - 1.) / (s.ior + 1.), 2.); m.f0 = mix(vec3(d0), s.color, s.metal); m.coat = s.coat * fres(nv, .04); float F = bright(m.f0 + (1. - m.f0) * pow(1. - nv, 5.) * (1. - .7 * s.rough)), D = bright(s.color) * (1. - s.metal); m.coat = s.coat > 0. ? clamp(m.coat / (m.coat + F + D + 1e-4), .12, .8) : 0.; m.spec = clamp(F / (F + D + 1e-4), s.metal > .99 ? 1. : .1, s.metal > .5 ? 1. : .9); return m; }
// What the surface sends from l towards v, times the cosine; pdf: how often sample() picks that l.
vec3 answer(Skin s, Mix m, vec3 n, vec3 v, vec3 l, out float pdf) {
  float nl = dot(n, l), nv = max(dot(n, v), 1e-3); pdf = 0.; float base = (1. - m.coat) * (1. - m.spec) / PI;
  if (nl <= 0.) { if (s.through <= 0.) return vec3(0); pdf = base * -nl * s.through; return s.color * (1. - s.metal) * s.through * -nl / PI; }
  vec3 h = normalize(l + v); float nh = max(dot(n, h), 0.), vh = max(dot(v, h), 0.), a = s.rough * s.rough; vec3 F = m.f0 + (1. - m.f0) * pow(1. - vh, 5.); float D = D_(nh, a), g = G1(nv, a); vec3 out_ = F * D * g * G1(nl, a) / (4. * nv); pdf = (1. - m.coat) * m.spec * D * g / (4. * nv);
  out_ += (1. - F) * (1. - s.metal) * s.color * (1. - s.through) * nl / PI; pdf += base * nl * (1. - s.through);
  float edge = pow(1. - vh, 4.); out_ += s.sheen * edge * nl * .5;
  if (s.coat > 0.) { float c = s.coatRough * s.coatRough, Fc = s.coat * fres(vh, .04), Dc = D_(nh, c), gc = G1(nv, c); out_ = out_ * (1. - Fc) + Fc * Dc * gc * G1(nl, c) / (4. * nv); pdf += m.coat * Dc * gc / (4. * nv); }
  return out_;
}
vec3 choose(Skin s, Mix m, vec3 n, vec3 v) {
  vec3 A, B; frame(n, A, B); vec3 q = vec3(dot(v, A), dot(v, B), max(dot(v, n), 1e-3)); float r = roll(); float a = -1.; if (r < m.coat) a = s.coatRough * s.coatRough; else if (r < m.coat + (1. - m.coat) * m.spec) a = s.rough * s.rough;
  if (a >= 0.) { vec3 h = half_(q, a), l = reflect(-q, h); return normalize(A * l.x + B * l.y + n * l.z); }
  float c = sqrt(roll()), p = 2. * PI * roll(), z = sqrt(max(0., 1. - c * c)); if (roll() < s.through) z = -z; return normalize(A * c * cos(p) + B * c * sin(p) + n * z);
}
vec3 sky(vec3 d) { float y = d.y; return uSkyPower * (y > 0. ? mix(uSkyMid, uSkyTop, pow(y, .55)) : mix(uSkyMid, uSkyLow, min(1., -y * 5.))); }
// Light number i seen from p in direction l: its brightness, its distance and how often aim() picks l. Kinds: 0 panel, 1 ball, 2 sun.
bool faces(int i, vec3 p, vec3 l, out vec3 shine, out float far, out float pdf) {
  vec4 a = uL0[i], b = uL1[i], c = uL2[i], d = uL3[i]; shine = b.rgb; int kind = int(a.w);
  if (kind == 0) { vec3 u = c.xyz, w = d.xyz, n = cross(u, w); float area = 4. * length(n); n = normalize(n); float k = -dot(l, n); if (k <= 1e-4) return false; far = dot(p - a.xyz, n) / k; if (far <= 0.) return false; vec3 q = p + l * far - a.xyz; if (abs(dot(q, u)) > dot(u, u) || abs(dot(q, w)) > dot(w, w)) return false; pdf = far * far / (k * area); return true; }
  float top; vec3 to; if (kind == 2) { to = c.xyz; top = b.w; far = 1e5; } else { to = a.xyz - p; float z = dot(to, to), r2 = b.w * b.w; if (z <= r2) return false; far = sqrt(z); to /= far; top = sqrt(1. - r2 / z); far -= b.w; if (d.w > -1.) shine *= smoothstep(d.w, d.z, dot(-to, c.xyz)); }
  if (dot(l, to) < top) return false; pdf = 1. / (2. * PI * max(1. - top, 1e-7)); return true;
}
vec3 aim(int i, vec3 p) {
  vec4 a = uL0[i], b = uL1[i]; if (int(a.w) == 0) return normalize(a.xyz + uL2[i].xyz * (2. * roll() - 1.) + uL3[i].xyz * (2. * roll() - 1.) - p);
  vec3 to = int(a.w) == 2 ? uL2[i].xyz : normalize(a.xyz - p); float z = dot(a.xyz - p, a.xyz - p), top = int(a.w) == 2 ? b.w : sqrt(max(0., 1. - b.w * b.w / z)), k = mix(top, 1., roll()) , r = sqrt(max(0., 1. - k * k)), q = 2. * PI * roll(); vec3 A, B; frame(to, A, B); return normalize(to * k + (A * cos(q) + B * sin(q)) * r);
}
int pick(out float chance) { float r = roll(), sum = 0.; for (int i = 0; i < uLampCount; i++) { sum += uPick[i]; if (r < sum || i == uLampCount - 1) { chance = uPick[i]; return i; } } chance = 1.; return 0; }
void main() {
  vec2 q = (2. * (gl_FragCoord.xy + uNudge) - uSize) / uSize.y * uTan; vec3 X = uView[0].xyz, Y = uView[1].xyz, Z = -uView[2].xyz, o = uView[3].xyz, d = X * q.x + Y * q.y + Z; float ang = 2. * PI * roll(), rad = uLens * sqrt(roll()); vec3 eye = o + rad * (cos(ang) * X + sin(ang) * Y); d = normalize(o + d * uFocus - eye); o = eye;
  vec3 sum = vec3(0), keep = vec3(1), inside = vec3(0), none = vec3(1); float last = 0., trip = 0.; bool guide = false, soft = false; Hit h; Skin s; oSkin = vec4(1, 1, 1, 0); oShape = vec4(0, 0, 0, 0); float prism = roll();
  for (int b = 0; b < uBounces; b++) {
    bool hit = walk(o, d, 1e4, false, h, none);
    // The air between: one point of it, lit by one lamp.
    if (b == 0 && uHaze > 0.) { float L = min(h.t, 60.), z = roll() * L, ch; if (uLampCount > 0) { vec3 p = o + d * z; int i = pick(ch); vec3 l = aim(i, p), c; float far, pd; if (faces(i, p, l, c, far, pd)) { vec3 pass = vec3(1); Hit e; walk(p, l, far * .999, true, e, pass); float g = .35, mu = dot(d, l), ph = (1. - g * g) / (4. * PI * pow(1. + g * g - 2. * g * mu, 1.5)); sum += min(uHazeColor * uHaze * L * exp(-uHaze * z) * ph * pass * c / (pd * ch), vec3(8)); } } keep *= exp(-uHaze * L); }
    // Lamps met on the way: shared with the direct look at them, so neither counts twice.
    for (int i = 0; i < uLampCount; i++) { vec3 c; float far, pd; if (b == 0 && uL1[i].w < 0.) continue; if (b == 0 && uL2[i].w < .5) continue; if (faces(i, o, d, c, far, pd) && far < h.t) { float w = last <= 0. ? 1. : last * last / (last * last + pd * pd * uPick[i] * uPick[i]); vec3 add = keep * c * w; sum += b == 0 ? add : min(add, vec3(soft ? 6. : 30.)); } }
    if (!hit) { vec3 c = b == 0 && uHasBack > .5 ? uBack : sky(d); sum += keep * (soft ? min(c, vec3(6)) : c); if (!guide) { oSkin = vec4(1); oShape = vec4(-d, 0); } break; }
    if (dot(inside, inside) > 0.) keep *= exp(-inside * h.t); trip += h.t; read(h, d, uCone * trip, s); vec3 p = o + d * h.t, v = -d; float eps = 2e-4 * max(1., length(p) * .2);
    sum += keep * (soft ? min(s.glow, vec3(5)) : s.glow);
    if (s.clear > 0. && roll() < s.clear) {   // glass, water, bubbles
      bool leaving = h.tint.x > .5; float ior = s.ior + s.prism * .02 * (prism - .5); if (s.prism > 0. && b == 0) keep *= clamp(vec3(3. * (.5 + .5 * cos(2. * PI * (prism - vec3(.0, .33, .67))))), 0., 3.) * .6667; vec3 n = h.n; if (s.rough > .04) { vec3 A, B; frame(n, A, B); vec3 m = half_(vec3(dot(v, A), dot(v, B), max(dot(v, n), 1e-3)), s.rough * s.rough); n = normalize(A * m.x + B * m.y + n * m.z); }
      float eta = s.thin ? 1. / ior : leaving ? ior : 1. / ior, c = abs(dot(d, n)), k = 1. - eta * eta * (1. - c * c), F = 1.; if (k > 0.) { float r = sqrt(k), x = (eta * c - r) / (eta * c + r), y = (c - eta * r) / (c + eta * r); F = .5 * (x * x + y * y); if (s.thin) F = 2. * F / (1. + F); }
      if (roll() < F) { d = reflect(d, n); o = p + h.g * eps; if (dot(d, h.g) < 0.) d = reflect(d, h.g); } else { if (!s.thin) { d = normalize(eta * d + (eta * c - sqrt(max(k, 0.))) * n); inside = leaving ? vec3(0) : s.sigma; } o = p - h.g * eps; keep *= s.color; }
      last = 0.; if (b == uBounces - 1) sum += keep * .3 * sky(d); continue; }
    if (!guide) { guide = true; vec3 al = mix(s.color, vec3(1), max(s.metal, 0.)); oSkin = vec4(max(al, .02), 1); oShape = vec4(h.n, trip); }
    Mix m = shares(s, max(dot(h.n, v), 1e-3));
    if (uLampCount > 0) { float ch; int i = pick(ch); vec3 l = aim(i, p), c; float far, pd, pb; if (faces(i, p, l, c, far, pd)) { vec3 f = answer(s, m, h.n, v, l, pb); if (f.r + f.g + f.b > 1e-5) { vec3 pass = vec3(1); Hit e; bool under = dot(l, h.g) < 0.; if (!under || s.through > 0.) { walk(p + (under ? -h.g : h.g) * eps, l, far * .9995 - eps, true, e, pass); float all = pd * ch, w = all * all / (all * all + pb * pb); vec3 add = keep * f * c * pass * w / all; sum += b == 0 ? min(add, vec3(60)) : min(add, vec3(6)); } } } }
    d = choose(s, m, h.n, v); float pb; vec3 f = answer(s, m, h.n, v, d, pb); if (pb <= 1e-6) break; bool under = dot(d, h.g) < 0.; if (under && s.through <= 0.) break; keep *= f / pb; o = p + (under ? -h.g : h.g) * eps; last = pb; soft = soft || s.rough > .25 && (s.coat < .5 || pb < 2.); trip += pb < 1. ? 3. : 0.;
    if (b > 2) { float live = clamp(max(keep.r, max(keep.g, keep.b)), .05, .95); if (roll() > live) break; keep /= live; }
  }
  if (any(isnan(sum)) || any(isinf(sum))) sum = vec3(0); oLight = vec4(sum, 1); vec3 de = sum / oSkin.rgb; float y = bright(de); oSkin.w = min(y * y, 2e3);
}`;
// Cleans the grain: averages neighbours that are the same surface and whose light could be the same given how noisy it is.
const CLEAN = `#version 300 es
precision highp float; precision highp int; precision highp sampler2D; uniform sampler2D uLight, uSkin, uShape; uniform float uStep, uN, uForce; uniform int uTurn; out vec4 o;
vec3 base(ivec2 p) { return max(texelFetch(uSkin, p, 0).rgb / uN, .02); }
float bright(vec3 c) { return dot(c, vec3(.2126, .7152, .0722)); }
void main() { ivec2 p = ivec2(gl_FragCoord.xy), top = textureSize(uLight, 0) - 1; vec4 c = texelFetch(uLight, p, 0); if (uTurn == 0) { vec3 q = c.rgb / uN / base(p); float y = 0., yy = 0.; for (int j = -1; j < 2; j++) for (int i = -1; i < 2; i++) { ivec2 k = clamp(p + ivec2(i, j), ivec2(0), top); y += bright(texelFetch(uLight, k, 0).rgb / uN / base(k)); yy += texelFetch(uSkin, k, 0).w / uN; } y /= 9.; yy /= 9.; o = vec4(q, max(yy - y * y, 0.) / uN); return; }
  vec4 s = texelFetch(uShape, p, 0) / uN; float z = s.w, y = bright(c.rgb), sum = 1.; vec3 n = s.xyz; float dev = 0.; for (int j = -1; j < 2; j++) for (int i = -1; i < 2; i++) dev += texelFetch(uLight, clamp(p + ivec2(i, j), ivec2(0), top), 0).w * (i == 0 ? 2. : 1.) * (j == 0 ? 2. : 1.) / 16.; dev = uForce * sqrt(dev) + 1e-4; vec4 all = c; float K[3] = float[3](1., .6667, .1667); float slope = max(fwidth(z), z * .002);
  for (int j = -2; j < 3; j++) for (int i = -2; i < 3; i++) { if (i == 0 && j == 0) continue; ivec2 k = p + ivec2(i, j) * int(uStep); if (any(lessThan(k, ivec2(0))) || any(greaterThan(k, top))) continue; vec4 q = texelFetch(uLight, k, 0), t = texelFetch(uShape, k, 0) / uN; float w = K[abs(i)] * K[abs(j)] * pow(max(dot(n, t.xyz) / max(length(n) * length(t.xyz), 1e-4), 0.), 96.) * exp(-abs(z - t.w) / (slope * uStep * length(vec2(i, j)) + 1e-4) - abs(y - bright(q.rgb)) / dev); if (z == 0. && t.w == 0.) w = K[abs(i)] * K[abs(j)]; all += vec4(q.rgb * w, q.w * w * w); sum += w; }
  o = vec4(all.rgb / sum, all.w / (sum * sum)); }`;
const PRINT = `#version 300 es
precision highp float; precision highp int; precision highp sampler2D; uniform sampler2D uLight, uSkin; uniform vec2 uSize; uniform float uN, uExpose, uGlow, uDark, uGrain, uPicture, uContrast, uWarm; out vec4 o;
float speck(vec2 p) { uvec3 v = uvec3(p, uPicture) * 1664525u + 1013904223u; v.x += v.y * v.z; v.y += v.z * v.x; v.z += v.x * v.y; v ^= v >> 16; v.x += v.y * v.z; return float(v.x >> 8) / 16777216.; }
vec3 film(vec3 x) { mat3 a = mat3(.59719, .076, .0284, .35458, .90834, .13383, .04823, .01566, .83777), b = mat3(1.60475, -.10208, -.00327, -.53108, 1.10813, -.07276, -.07367, -.00605, 1.07602); x = a * x; x = (x * (x + .0245786) - .000090537) / (x * (.983729 * x + .432951) + .238081); return clamp(b * x, 0., 1.); }
void main() { vec2 uv = gl_FragCoord.xy / uSize; vec3 x = texelFetch(uLight, ivec2(gl_FragCoord.xy), 0).rgb, halo = vec3(0); float all = 0., up = log2(uSize.y / 720.);
  if (uGlow > 0.) { for (int k = 1; k < 7; k++) { float lod = max(float(k) + up, 0.), wide = exp2(lod); for (int j = -1; j < 2; j++) for (int i = -1; i < 2; i++) { float w = float((2 - abs(i)) * (2 - abs(j))); halo += w * min(textureLod(uLight, uv + vec2(i, j) * wide / uSize, lod).rgb, vec3(20)); all += w; } } x = mix(x, halo / all, uGlow); }
  vec2 v = (uv - .5) * vec2(uSize.x / uSize.y, 1.); x *= uExpose * (1. - uDark * smoothstep(.25, 1.1, length(v))) * vec3(1. + .12 * uWarm, 1., 1. - .14 * uWarm); x = film(x); x = mix(12.92 * x, 1.055 * pow(x, vec3(1. / 2.4)) - .055, step(.0031308, x)); x = mix(x, x * x * (3. - 2. * x), uContrast); o = vec4(x + (speck(gl_FragCoord.xy) + speck(gl_FragCoord.xy + 401.) - 1.) * uGrain, 1); }`;
const MULTIPLY = `#version 300 es
precision highp float; precision highp int; precision highp sampler2D; uniform sampler2D uLight, uSkin; uniform float uN; out vec4 o; void main() { ivec2 p = ivec2(gl_FragCoord.xy); o = vec4(texelFetch(uLight, p, 0).rgb * max(texelFetch(uSkin, p, 0).rgb / uN, .02), 1); }`;

// ---------- the models, sorted in boxes inside boxes so that a ray only looks at what is near it ----------
// boxes: 6 numbers each. Returns { nodes: 8 numbers each [min, first | max, count], order }.
function sortBoxes(boxes, count, leaf) {
  const order = Uint32Array.from({ length: count }, (_, i) => i), mid = new Float32Array(count * 3), nodes = [], B = 12; for (let i = 0; i < count; i++) for (let k = 0; k < 3; k++) mid[i * 3 + k] = (boxes[i * 6 + k] + boxes[i * 6 + 3 + k]) / 2;
  const grow = (b, i) => { for (let k = 0; k < 3; k++) { if (boxes[i * 6 + k] < b[k]) b[k] = boxes[i * 6 + k]; if (boxes[i * 6 + 3 + k] > b[3 + k]) b[3 + k] = boxes[i * 6 + 3 + k]; } }, none = () => [1e30, 1e30, 1e30, -1e30, -1e30, -1e30], face = b => { const x = b[3] - b[0], y = b[4] - b[1], z = b[5] - b[2]; return x < 0 ? 0 : x * y + y * z + z * x; };
  const make = (from, to) => { const b = none(); for (let i = from; i < to; i++) grow(b, order[i]); nodes.push([...b, from, to - from]); return nodes.length - 1; }; const todo = [make(0, count)];
  while (todo.length) { const id = todo.pop(), nd = nodes[id], from = nd[6], n = nd[7], to = from + n; if (n <= leaf) continue; let best = Infinity, axis = -1, cut = 0; const lo = [1e30, 1e30, 1e30], hi = [-1e30, -1e30, -1e30]; for (let i = from; i < to; i++) for (let k = 0; k < 3; k++) { const v = mid[order[i] * 3 + k]; if (v < lo[k]) lo[k] = v; if (v > hi[k]) hi[k] = v; }
    for (let k = 0; k < 3; k++) { const w = hi[k] - lo[k]; if (w < 1e-9) continue; const bins = Array.from({ length: B }, none), num = new Array(B).fill(0); for (let i = from; i < to; i++) { const q = Math.min(B - 1, Math.floor((mid[order[i] * 3 + k] - lo[k]) / w * B)); num[q]++; grow(bins[q], order[i]); } const right = []; let b = none(), c = 0; const join = (a, z) => { for (let q = 0; q < 3; q++) { a[q] = Math.min(a[q], z[q]); a[q + 3] = Math.max(a[q + 3], z[q + 3]); } }; for (let q = B - 1; q > 0; q--) { join(b, bins[q]); c += num[q]; right[q] = face(b) * c; } b = none(); c = 0; for (let q = 0; q < B - 1; q++) { join(b, bins[q]); c += num[q]; const cost = face(b) * c + right[q + 1]; if (c && c < n && cost < best) { best = cost; axis = k; cut = lo[k] + w * (q + 1) / B; } } }
    if (axis < 0) { if (n <= 8) continue; }   // all in one place
    let m = from; if (axis >= 0) { for (let i = from; i < to; i++) if (mid[order[i] * 3 + axis] < cut) { const x = order[i]; order[i] = order[m]; order[m++] = x; } } if (m === from || m === to) m = (from + to) >> 1; const a = make(from, m); make(m, to); nd[6] = a; nd[7] = 0; todo.push(a, a + 1); }
  return { nodes, order };
}
function model(geometry, group) {
  const p = geometry.attributes.position, nAt = geometry.attributes.normal ?? (geometry.computeVertexNormals(), geometry.attributes.normal), uv = geometry.attributes.uv, ix = geometry.index, first = Math.max(group?.start ?? 0, geometry.drawRange.start), end = Math.min((group ? group.start + group.count : Infinity), ix ? ix.count : p.count, geometry.drawRange.start + geometry.drawRange.count), count = Math.max(0, Math.floor((end - first) / 3)), boxes = new Float32Array(count * 6), id = i => ix ? ix.getX(i) : i;
  for (let i = 0; i < count; i++) { for (let k = 0; k < 3; k++) { boxes[i * 6 + k] = 1e30; boxes[i * 6 + 3 + k] = -1e30; } for (let c = 0; c < 3; c++) { const q = id(first + i * 3 + c); [p.getX(q), p.getY(q), p.getZ(q)].forEach((v, k) => { boxes[i * 6 + k] = Math.min(boxes[i * 6 + k], v - 1e-6); boxes[i * 6 + 3 + k] = Math.max(boxes[i * 6 + 3 + k], v + 1e-6); }); } }
  const { nodes, order } = sortBoxes(boxes, count, 3), tris = new Float32Array(count * 24); for (let i = 0; i < count; i++) for (let c = 0; c < 3; c++) { const q = id(first + order[i] * 3 + c); tris.set([p.getX(q), p.getY(q), p.getZ(q), uv ? uv.getX(q) : 0], i * 24 + c * 4); tris.set([nAt.getX(q), nAt.getY(q), nAt.getZ(q), uv ? uv.getY(q) : 0], i * 24 + 12 + c * 4); }
  return { nodes, tris, count, box: nodes[0]?.slice(0, 6), version: p.version };
}

export function tracer(W, H) {
  const canvas = Object.assign(document.createElement('canvas'), { width: W, height: H }), gl = canvas.getContext('webgl2', { preserveDrawingBuffer: true, antialias: false, powerPreference: 'high-performance' }); if (!gl || !gl.getExtension('EXT_color_buffer_float')) throw Error('tracer needs WebGL 2 with float pictures'); gl.getExtension('OES_texture_float_linear');
  const link = src => { const p = gl.createProgram(); for (const [k, s] of [[gl.VERTEX_SHADER, '#version 300 es\nvoid main(){ gl_Position = vec4(vec2(gl_VertexID % 2, gl_VertexID / 2) * 4. - 1., 0, 1); }'], [gl.FRAGMENT_SHADER, src]]) { const o = gl.createShader(k); gl.shaderSource(o, s); gl.compileShader(o); gl.attachShader(p, o); } gl.linkProgram(p); if (!gl.getProgramParameter(p, gl.LINK_STATUS)) throw Error(gl.getAttachedShaders(p).map(s => gl.getShaderInfoLog(s)).join('\n') || gl.getProgramInfoLog(p) || 'the graphics card stopped'); const at = {}, n = gl.getProgramParameter(p, gl.ACTIVE_UNIFORMS); for (let i = 0; i < n; i++) { const u = gl.getActiveUniform(p, i); at[u.name.replace('[0]', '')] = [gl.getUniformLocation(p, u.name), u.type]; } return { p, at }; };
  const send = (g, o) => { gl.useProgram(g.p); for (const [k, v] of Object.entries(o)) { const u = g.at[k]; if (!u) continue; const a = typeof v === 'number' || typeof v === 'boolean' ? [+v] : v; if (!Array.prototype.every.call(a, Number.isFinite)) throw Error(`${k} is not a number: ${a}`); ({ [gl.FLOAT]: () => gl.uniform1fv(u[0], a), [gl.FLOAT_VEC2]: () => gl.uniform2fv(u[0], a), [gl.FLOAT_VEC3]: () => gl.uniform3fv(u[0], a), [gl.FLOAT_VEC4]: () => gl.uniform4fv(u[0], a), [gl.FLOAT_MAT4]: () => gl.uniformMatrix4fv(u[0], false, a) }[u[1]] ?? (() => gl.uniform1iv(u[0], a)))(); } };
  const see = link(HEAD), clean = link(CLEAN), times = link(MULTIPLY), print = link(PRINT);
  const sheet = (levels = 1) => { const t = gl.createTexture(); gl.bindTexture(gl.TEXTURE_2D, t); gl.texStorage2D(gl.TEXTURE_2D, levels, gl.RGBA16F, W, H); gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, levels > 1 ? gl.LINEAR_MIPMAP_LINEAR : gl.NEAREST); gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MAG_FILTER, levels > 1 ? gl.LINEAR : gl.NEAREST); for (const k of [gl.TEXTURE_WRAP_S, gl.TEXTURE_WRAP_T]) gl.texParameteri(gl.TEXTURE_2D, k, gl.CLAMP_TO_EDGE); return t; }, stage = (...t) => { const f = gl.createFramebuffer(); gl.bindFramebuffer(gl.FRAMEBUFFER, f); t.forEach((x, i) => gl.framebufferTexture2D(gl.FRAMEBUFFER, gl.COLOR_ATTACHMENT0 + i, gl.TEXTURE_2D, x, 0)); gl.drawBuffers(t.map((_, i) => gl.COLOR_ATTACHMENT0 + i)); return f; };
  const light = sheet(), skin = sheet(), shape = sheet(), A = sheet(), B = sheet(), done = sheet(Math.floor(Math.log2(Math.max(W, H))) + 1), all = stage(light, skin, shape), fA = stage(A), fB = stage(B), fDone = stage(done);
  const bind = (g, o) => Object.entries(o).forEach(([k, t], i) => { gl.activeTexture(gl.TEXTURE0 + i); gl.bindTexture(k === 'uArt' ? gl.TEXTURE_2D_ARRAY : gl.TEXTURE_2D, t); send(g, { [k]: i }); }), draw = to => { gl.bindFramebuffer(gl.FRAMEBUFFER, to); gl.viewport(0, 0, W, H); gl.drawArrays(gl.TRIANGLES, 0, 3); };
  const store = () => { const t = gl.createTexture(); let rows = 0; return { t, put(a) { gl.activeTexture(gl.TEXTURE7); gl.bindTexture(gl.TEXTURE_2D, t); const need = Math.max(1, Math.ceil(a.length / 8192)); if (need * 8192 !== a.length) { const b = new Float32Array(need * 8192); b.set(a); a = b; } if (need > rows) { rows = need; gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA32F, 2048, rows, 0, gl.RGBA, gl.FLOAT, a); gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, gl.NEAREST); gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MAG_FILTER, gl.NEAREST); } else gl.texSubImage2D(gl.TEXTURE_2D, 0, 0, 0, 2048, need, gl.RGBA, gl.FLOAT, a); } }; }, tri = store(), node = store(), topT = store(), mat = store();
  const known = new Map(); let packed = '', arts = [], artT = null, artKey = '', owed = 0; const one = new Float32Array(4), m4 = new THREE.Matrix4(), inv = new THREE.Matrix4(), col = new THREE.Color(), v3 = new THREE.Vector3(), white = new THREE.Color(1, 1, 1);
  const layer = map => { if (!map?.image) return -1; let i = arts.indexOf(map); if (i < 0) { i = arts.length; arts.push(map); } return i; };
  // Reads the scene as it is now.
  function gather(scene) {
    scene.updateMatrixWorld(true); const things = [], mats = [], lamps = [];
    scene.traverseVisible(o => {
      if (o.isLight) { lamps.push(o); return; } if (!o.isMesh) return; const g = o.geometry, list = Array.isArray(o.material) ? o.material : [o.material], parts = Array.isArray(o.material) && g.groups.length ? g.groups : [null];
      for (const part of parts) { const key = g.uuid + (part ? `:${part.start}:${part.count}` : ''); let m = known.get(key); if (!m || m.version !== g.attributes.position.version) known.set(key, m = model(g, part)); if (!m.count) continue; const material = list[part?.materialIndex ?? 0]; let k = mats.indexOf(material); if (k < 0) k = mats.push(material) - 1; const n = o.isInstancedMesh ? o.count : 1; for (let i = 0; i < n; i++) { let world = o.matrixWorld; if (o.isInstancedMesh) { o.getMatrixAt(i, m4); world = m4.premultiply(o.matrixWorld); if (o.instanceColor) o.getColorAt(i, col); } things.push({ m, key, k, world: world.clone(), tint: o.isInstancedMesh && o.instanceColor ? col.clone() : white, clear: material.transmission > 0 }); } }
    });
    const keys = [...new Set(things.map(x => x.key))], stamp = keys.map(k => k + known.get(k).version).join();
    if (stamp !== packed) { packed = stamp; let nt = 0, nn = 0; for (const k of keys) { nt += known.get(k).count; nn += known.get(k).nodes.length; } const T = new Float32Array(nt * 24), N = new Float32Array(nn * 8); nt = nn = 0; for (const k of keys) { const m = known.get(k); m.root = nn; T.set(m.tris, nt * 24); m.nodes.forEach((q, i) => N.set([q[0], q[1], q[2], q[7] ? q[6] + nt : q[6] + nn, q[3], q[4], q[5], q[7]], (nn + i) * 8)); nt += m.count; nn += m.nodes.length; } tri.put(T); node.put(N); }
    // Where each thing is
    const n = things.length, boxes = new Float32Array(Math.max(1, n) * 6), b3 = new THREE.Box3(); things.forEach((x, i) => { const b = x.m.box; b3.min.set(b[0], b[1], b[2]); b3.max.set(b[3], b[4], b[5]); b3.applyMatrix4(x.world); boxes.set([...b3.min.toArray(), ...b3.max.toArray()], i * 6); });
    const { nodes, order } = n ? sortBoxes(boxes, n, 1) : { nodes: [[0, 0, 0, 0, 0, 0, 0, 0]], order: [] }, base = nodes.length * 2, T = new Float32Array((base + n * 5) * 4); nodes.forEach((q, i) => T.set([q[0], q[1], q[2], q[7] ? base + q[6] * 5 : q[6], q[3], q[4], q[5], q[7] ? 1 : 0], i * 8)); if (!n) T.set([1e9, 1e9, 1e9, 0, 1e9, 1e9, 1e9, 0], 0);
    order.forEach((q, i) => { const x = things[q], e = inv.copy(x.world).invert().elements; T.set([e[0], e[4], e[8], e[12], e[1], e[5], e[9], e[13], e[2], e[6], e[10], e[14], x.m.root, x.k, x.clear ? 1 : 0, 0, x.tint.r, x.tint.g, x.tint.b, 0], (base + i * 5) * 4); }); topT.put(T);
    const M = new Float32Array(Math.max(1, mats.length) * 32); mats.forEach((q, i) => { const far = q.attenuationDistance, sig = q.transmission > 0 && Number.isFinite(far) && far > 0 ? q.attenuationColor.toArray().map(c => -Math.log(Math.max(c, 1e-3)) / far) : [0, 0, 0], plain = q.isMeshBasicMaterial, e = plain ? q.color.toArray() : (q.emissive?.toArray() ?? [0, 0, 0]).map(c => c * (q.emissiveIntensity ?? 1)), rep = (q.map ?? q.bumpMap ?? q.roughnessMap), sh = q.sheen ? q.sheenColor.toArray().map(c => c * q.sheen) : [0, 0, 0];
      M.set([...(plain ? [0, 0, 0] : q.color.toArray()), q.roughness ?? 1, ...e, q.metalness ?? 0, q.clearcoat ?? 0, q.clearcoatRoughness ?? 0, q.transmission ?? 0, q.ior ?? 1.5, ...sig, q.userData.thin ? 1 : 0, layer(q.map), layer(q.bumpMap), layer(q.roughnessMap), q.bumpMap ? q.bumpScale : 0, rep?.repeat.x ?? 1, rep?.repeat.y ?? 1, rep?.offset.x ?? 0, rep?.offset.y ?? 0, 0, q.userData.through ?? 0, q.dispersion ?? 0, plain || q.emissiveMap ? 1 : 0, ...sh, 0], i * 32); }); mat.put(M);
    const key = arts.map(a => a.uuid + a.version).join(); if (key !== artKey || !artT) { artKey = key; if (artT) gl.deleteTexture(artT); artT = gl.createTexture(); gl.activeTexture(gl.TEXTURE7); gl.bindTexture(gl.TEXTURE_2D_ARRAY, artT); const S = 1024, small = !arts.length; gl.texStorage3D(gl.TEXTURE_2D_ARRAY, small ? 1 : 11, gl.RGBA8, small ? 1 : S, small ? 1 : S, Math.max(1, arts.length)); arts.forEach((a, i) => { const c = Object.assign(document.createElement('canvas'), { width: S, height: S }), g = c.getContext('2d'); if (a.flipY) { g.translate(0, S); g.scale(1, -1); } g.drawImage(a.image, 0, 0, S, S); gl.texSubImage3D(gl.TEXTURE_2D_ARRAY, 0, 0, 0, i, S, S, 1, gl.RGBA, gl.UNSIGNED_BYTE, c); }); if (!small) gl.generateMipmap(gl.TEXTURE_2D_ARRAY); gl.texParameteri(gl.TEXTURE_2D_ARRAY, gl.TEXTURE_MIN_FILTER, small ? gl.NEAREST : gl.LINEAR_MIPMAP_LINEAR); }
    const L = [0, 1, 2, 3].map(() => new Float32Array(48)), pickN = new Float32Array(12); let nL = 0, sum = 0;
    for (const l of lamps) { if (l.isAmbientLight || l.isHemisphereLight || !(l.intensity > 0)) continue; if (nL === 12) throw Error('tracer: at most 12 lights on at once'); const c = l.color.toArray().map(x => x * l.intensity), p = v3.setFromMatrixPosition(l.matrixWorld).toArray(), size = l.userData.size, i = nL * 4; let power, seen = l.userData.seen ? 1 : 0;
      if (l.isRectAreaLight) { const e = l.matrixWorld.elements, x = [e[0], e[1], e[2]].map(k => k * l.width / 2), y = [e[4], e[5], e[6]].map(k => k * l.height / 2); L[0].set([...p, 0], i); L[1].set([...c, 1], i); L[2].set([...y, seen], i); L[3].set([...x, -1], i); power = l.width * l.height * Math.PI; }   // y x x: the lit face is the one it looks to (-z)
      else { const to = l.target ? new THREE.Vector3().setFromMatrixPosition(l.target.matrixWorld).sub(v3).normalize() : new THREE.Vector3(0, -1, 0); if (l.isDirectionalLight) { const cos = Math.cos((size ?? .5) * Math.PI / 360), k = 1 / (Math.PI * (1 - cos * cos)); L[0].set([...p, 2], i); L[1].set([...c.map(x => x * k), cos], i); L[2].set([-to.x, -to.y, -to.z, seen], i); L[3].set([0, 0, 0, -1], i); power = 25; } else { const r = size ?? .05, k = 1 / (Math.PI * r * r); L[0].set([...p, 1], i); L[1].set([...c.map(x => x * k), r], i); L[2].set([to.x, to.y, to.z, seen], i); L[3].set(l.isSpotLight ? [0, 0, Math.cos(l.angle * (1 - l.penumbra)), Math.cos(l.angle)] : [0, 0, -2, -2], i); power = l.isSpotLight ? 2 : 4; } }
      pickN[nL] = (c[0] * .3 + c[1] * .6 + c[2] * .1 + 1e-6) * power; sum += pickN[nL]; nL++; }
    for (let i = 0; i < nL; i++) pickN[i] = .7 * pickN[i] / sum + .3 / nL;
    return { uL0: L[0], uL1: L[1], uL2: L[2], uL3: L[3], uPick: pickN, uLampCount: nL };
  }
  const spread = (i, b) => { let f = 1, r = 0; for (i++; i; i = Math.floor(i / b)) r += (f /= b) * (i % b); return r; }, rgb = c => c === undefined || c === null ? [0, 0, 0] : Array.isArray(c) ? c : new THREE.Color(c).toArray();
  // n: exposures (24 to look, 64–96 to deliver). clean 0..5: how much grain is averaged away. bounces 5 (8–12 with glass inside glass).
  const look = (scene, cam, t, place, { n = 64, shutter = .5 / 30, bounces = 6, clean: turns = 5, force = 3, expose = 1, glow = .06, vignette = .25, grain = .015, contrast = .12, warm = 0 } = {}) => {
    if (globalThis.flip?.quick) { n = Math.min(n, 2); turns = Math.min(turns, 3); } const sky = scene.userData.sky ?? { top: '#33404f', middle: '#5b6470', bottom: '#2a2623' }, bg = scene.background?.isColor ? scene.background.toArray() : null;
    gl.bindFramebuffer(gl.FRAMEBUFFER, all); gl.disable(gl.SCISSOR_TEST); gl.clearColor(0, 0, 0, 0); gl.clear(gl.COLOR_BUFFER_BIT); send(see, { uSize: [W, H], uPicture: Math.round(t * 1000) % 8191, uHaze: scene.userData.haze ?? 0, uHazeColor: rgb(scene.userData.hazeColor ?? '#ffffff'), uSkyTop: rgb(sky.top), uSkyMid: rgb(sky.middle), uSkyLow: rgb(sky.bottom), uSkyPower: sky.power ?? 1, uHasBack: bg ? 1 : 0, uBack: bg ?? [0, 0, 0], uBounces: bounces });
    for (let i = 0; i < n; i++) {
      place(Math.max(0, t + ((i + .5) / n - .5) * shutter), i); if (cam.userData.target) cam.lookAt(cam.userData.target); cam.updateMatrixWorld(true); const lamps = gather(scene), focus = cam.userData.focus ?? (cam.userData.target ? cam.position.distanceTo(cam.userData.target) : 5), tan = Math.tan(cam.fov * Math.PI / 360);
      bind(see, { uTri: tri.t, uNode: node.t, uTop: topT.t, uMat: mat.t, uArt: artT }); send(see, { ...lamps, uView: cam.matrixWorld.elements, uTan: tan, uCone: 2 * tan / H, uFocus: focus, uLens: cam.userData.aperture ?? 0, uPass: i, uNudge: [spread(i, 2) - .5, spread(i, 3) - .5] });
      gl.bindFramebuffer(gl.FRAMEBUFFER, all); gl.viewport(0, 0, W, H); gl.enable(gl.BLEND); gl.blendFunc(gl.ONE, gl.ONE); gl.enable(gl.SCISSOR_TEST); for (let y = 0; y < H; y += 128) { gl.scissor(0, y, W, 128); gl.drawArrays(gl.TRIANGLES, 0, 3); if ((owed += W * 128) > 4e5) { gl.readPixels(0, y, 1, 1, gl.RGBA, gl.FLOAT, one); owed = 0; } }   // in strips, waiting for each: Windows stops a card that does not answer for 2 s
      gl.disable(gl.BLEND); gl.disable(gl.SCISSOR_TEST);
    }
    if (gl.isContextLost()) throw Error('the graphics card stopped: fewer exposures or a smaller picture');
    bind(clean, { uLight: light, uSkin: skin, uShape: shape }); send(clean, { uN: n, uTurn: 0, uStep: 1, uForce: force }); draw(fA); let from = A, to = B; for (let i = 0; i < turns; i++) { bind(clean, { uLight: from, uSkin: skin, uShape: shape }); send(clean, { uTurn: 1, uStep: 2 ** i }); draw(from === A ? fB : fA);[from, to] = [to, from]; }
    bind(times, { uLight: from, uSkin: skin }); send(times, { uN: n }); draw(fDone); gl.activeTexture(gl.TEXTURE0); gl.bindTexture(gl.TEXTURE_2D, done); gl.generateMipmap(gl.TEXTURE_2D); bind(print, { uLight: done, uSkin: skin }); send(print, { uSize: [W, H], uN: n, uExpose: expose, uGlow: glow, uDark: vignette, uGrain: grain, uPicture: Math.round(t * 1000) % 8191, uContrast: contrast, uWarm: warm }); draw(null);
  };
  return Object.assign(look, { canvas });
}
