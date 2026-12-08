#version 330 core
in vec2 v_texCoord;
out vec4 fragColor;

uniform sampler2D u_currentTexture; // pass input 0
uniform sampler2D u_fromTexture;    // outgoing clip layer
uniform sampler2D u_toTexture;      // incoming clip layer
uniform vec2 u_resolution;
uniform float u_progress;           // 0..1 across the transition window

// Straight-alpha source-over. Clip layers are transparent outside the clip rect.
vec4 over(vec4 top, vec4 bot) {
    float oa = top.a + bot.a * (1.0 - top.a);
    if (oa <= 0.0001) return vec4(0.0);
    vec3 rgb = (top.rgb * top.a + bot.rgb * bot.a * (1.0 - top.a)) / oa;
    return vec4(rgb, oa);
}

float hash21(vec2 p) {
    vec3 p3 = fract(vec3(p.xyx) * 0.1031);
    p3 += dot(p3, p3.yzx + 33.33);
    return fract((p3.x + p3.y) * p3.z);
}

float valueNoise(vec2 p) {
    vec2 i = floor(p);
    vec2 f = fract(p);
    f = f * f * (3.0 - 2.0 * f);
    float a = hash21(i);
    float b = hash21(i + vec2(1.0, 0.0));
    float c = hash21(i + vec2(0.0, 1.0));
    float d = hash21(i + vec2(1.0, 1.0));
    return mix(mix(a, b, f.x), mix(c, d, f.x), f.y);
}

uniform float turns;

void main() {
    vec2 uv = v_texCoord;
    // Both layers rotate about the centre and the incoming one scales up out of the outgoing
    // one, so the frame never splits into two halves that do not agree on a centre.
    float eased = u_progress * u_progress * (3.0 - 2.0 * u_progress);
    float aspect = u_resolution.x / max(u_resolution.y, 1.0);
    // Aspect-corrected space, so a spin about the centre stays circular on a wide canvas.
    vec2 p = uv - 0.5;
    p.x *= aspect;

    // The outgoing layer turns away; the incoming one turns in and lands straight and full size at the end.
    // Before 0.33 both shared one angle and the incoming one ended 2.2x zoomed (and tilted for a
    // fractional turn), then jumped back when the transition was over.
    float angleOut = eased * 6.2831853 * turns;
    float angleIn = (eased - 1.0) * 6.2831853 * turns;
    vec2 rOut = vec2(p.x * cos(angleOut) - p.y * sin(angleOut), p.x * sin(angleOut) + p.y * cos(angleOut));
    vec2 rIn = vec2(p.x * cos(angleIn) - p.y * sin(angleIn), p.x * sin(angleIn) + p.y * cos(angleIn));
    rOut.x /= aspect;
    rIn.x /= aspect;
    vec2 fromUv = rOut + 0.5;

    float zoom = mix(1.0 / 0.45, 1.0, eased);
    vec2 toUv = (rIn * zoom) + 0.5;

    vec4 outgoing = vec4(0.0);
    if (fromUv.x >= 0.0 && fromUv.x <= 1.0 && fromUv.y >= 0.0 && fromUv.y <= 1.0)
        outgoing = texture(u_fromTexture, fromUv);
    vec4 incoming = vec4(0.0);
    if (toUv.x >= 0.0 && toUv.x <= 1.0 && toUv.y >= 0.0 && toUv.y <= 1.0)
        incoming = texture(u_toTexture, toUv);

    // The outgoing layer fades as the incoming one takes over; a straight mix of two rotated
    // layers would show both at half opacity through the middle of the turn.
    outgoing *= 1.0 - eased;
    incoming *= eased;
    // Incoming on top: at full progress it has to be the only thing left.
    fragColor = over(incoming, outgoing);
}
