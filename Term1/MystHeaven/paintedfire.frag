#version 440

float smaller(float a, float b) { return a < b ? a : b; }
float larger(float a, float b) { return a > b ? a : b; }

layout(location = 0) in vec2 qt_TexCoord0;
layout(location = 0) out vec4 fragColor;
layout(std140, binding = 0) uniform buf {
    mat4 qt_Matrix;
    float qt_Opacity;
    float time;
    vec4 region;
    vec2 pixelSize;
    float campfire;
    float cold;
};
layout(binding = 1) uniform sampler2D source;

float hash(vec2 p)
{
    vec3 q = fract(p.xyx * vec3(0.1031, 0.1030, 0.0973));
    q += dot(q, q.yzx + 33.33);
    return fract((q.x + q.y) * q.z);
}

float noise2d(vec2 p)
{
    vec2 i = floor(p);
    vec2 f = fract(p);
    f = f * f * (3.0 - 2.0 * f);
    return mix(mix(hash(i), hash(i + vec2(1, 0)), f.x),
               mix(hash(i + vec2(0, 1)), hash(i + vec2(1, 1)), f.x), f.y);
}

// Only the bright, warm pigment can feed the flame. Never displace the
// panorama itself: dark beams, tiles and ironwork remain in front of it.
float heat(vec3 rgb)
{
    return smoothstep(0.49, 0.95, rgb.r) * smoothstep(0.08, 0.37, rgb.r - rgb.b);
}

void main()
{
    vec2 p = qt_TexCoord0;
    vec2 uv = (region.xy + p * region.zw) * pixelSize;
    vec4 painted = texture(source, uv);
    vec3 base = painted.rgb;
    float edge = 1.0 - smoothstep(0.30, 0.50, length(p - vec2(0.5, 0.5)));
    float openAir = smoothstep(0.24, 0.56, base.r) * smoothstep(-0.05, 0.16, base.r - base.b);
    float hot = heat(base);

    // Follow rising currents through the actual embers below each pixel.
    // Separate scales keep the flame front from moving as one sheet.
    vec2 flow = p * vec2(13.0, 5.5) + vec2(-1.8, 5.4) * time;
    float drift = noise2d(flow * 0.43) - 0.5;
    flow.x += 2.5 * drift;
    float turbulence = noise2d(flow) * 0.68 + noise2d(flow * 2.7 + time) * 0.32;
    vec2 stepUV = region.zw * pixelSize * vec2(0.065 * drift - 0.014, 0.054);
    float plume = 0.0;
    for (int i = 1; i <= 6; ++i) {
        vec3 sampleColor = texture(source, uv + float(i) * stepUV).rgb;
        plume = larger(plume, heat(sampleColor) * (1.0 - float(i) * 0.13));
    }
    float rise = plume * smoothstep(0.25, 0.82, turbulence + drift * 0.28);
    float shimmer = (turbulence - 0.46) * 1.45 + 0.09 * sin(time * 8.7);
    vec3 color = base + hot * shimmer * vec3(0.47, 0.68, 0.38)
                      + rise * vec3(0.92, 0.42, 0.09);
    float mask = edge * openAir * larger(hot, smaller(1.0, rise * 3.5));
    if (campfire > 0.5) {
        // The ring of stones occupies the bottom quarter. Only move light
        // above it, keeping the silhouette and the contact edge stationary.
        float flame = (1.0 - smoothstep(0.63, 0.8, p.y)) * smoothstep(0.05, 0.4, base.r);
        vec2 offset = stepUV * (turbulence - 0.45) * 1.8 * flame;
        vec3 flicker = texture(source, uv + offset).rgb;
        color = mix(base, color + (flicker - base) * 0.82, flame);
        mask = painted.a;
    }
    if (cold > 0.5) {
        float warmth = smoothstep(0.025, 0.18, base.r - base.b);
        vec3 blue = vec3(color.b * 0.87 + color.g * 0.14,
                         color.r * 0.32 + color.g * 0.74, color.r * 1.17);
        color = mix(color, blue, warmth);
    }
    vec3 rgb = campfire > 0.5 ? clamp(color, vec3(0), vec3(mask))
                              : clamp(color, 0.0, 1.0) * mask;
    fragColor = vec4(rgb, mask) * qt_Opacity;
}
