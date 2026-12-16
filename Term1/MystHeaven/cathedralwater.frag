#version 440

layout(location = 0) in vec2 qt_TexCoord0;
layout(location = 0) out vec4 fragColor;
layout(std140, binding = 0) uniform buf {
    mat4 qt_Matrix;
    float qt_Opacity;
    float time;
    vec4 region;
    vec2 pixelSize;
};
layout(binding = 1) uniform sampler2D source;

// Logical panorama coordinates, independent of monitor resolution and camera.
// Trace the stepped edge of the water around the altar and broken pillars.
float shoreline(float x)
{
    if (x < 386.0) return 723.0 - 5.0 * smoothstep(215.0, 350.0, x);
    if (x < 432.0) return 634.0 + 69.0 * (1.0 - smoothstep(388.0, 399.0, x));
    if (x < 730.0) return 659.0 - 4.0 * smoothstep(660.0, 730.0, x);
    if (x < 760.0) return 646.0;
    if (x < 851.0) return 652.0;
    if (x < 959.0) return 645.0;
    if (x < 1100.0) return 637.0;
    if (x < 1228.0) return 660.0 + 14.0 * smoothstep(1160.0, 1228.0, x);
    if (x < 1284.0) return 676.0;
    if (x < 1392.0) return 679.0;
    if (x < 1544.0) return 685.0 + 19.0 * smoothstep(1392.0, 1544.0, x);
    return 714.0;
}

float island(vec2 point, vec2 center, vec2 size)
{
    return smoothstep(0.87, 1.15, length((point - center) / size));
}

// Long, broken ribbons below individual candle groups.
float candle(float x, float center, float width)
{
    float d = (x - center) / width;
    return 1.0 / (1.0 + d * d);
}

void main()
{
    vec2 p = region.xy + region.zw * qt_TexCoord0;
    float shore = shoreline(p.x);
    float h = p.y - shore;
    float mask = smoothstep(0.0, 7.0, h)
               * smoothstep(178.0, 222.0, p.x) * (1.0 - smoothstep(1715.0, 1742.0, p.x));
    if (mask <= 0.0) {
        fragColor = vec4(0.0);
        return;
    }

    // Keep the foreground rubble, moss, and the partly submerged rocks still.
    mask *= island(p, vec2(423,713), vec2(32,22))
          * island(p, vec2(477,717), vec2(40,21))
          * island(p, vec2(735,724), vec2(108,25))
          * island(p, vec2(1077,652), vec2(20,12))
          * island(p, vec2(1150,732), vec2(84,13))
          * island(p, vec2(1656,762), vec2(54,15));

    // Wave spacing and displacement grow towards the viewer. Advance two
    // crossing swells plus short ripples in the same space as the artwork.
    float depth = clamp((p.y - 633.0) / 137.0, 0.0, 1.0);
    float z = log(1.0 + 3.5 * depth) * 42.0;
    float swell = sin(z * 0.54 + p.x * 0.035 - time * 1.95);
    float crossWave = sin(z * 0.87 - p.x * 0.061 + time * 2.37 + swell * 0.64);
    float ripple = sin(z * 1.96 + p.x * 0.084 - time * 3.76 + crossWave * 1.8);
    float fine = sin(z * 3.65 - p.x * 0.17 + time * 4.9 + swell + ripple);
    float slope = 0.45 * swell + 0.32 * crossWave + 0.16 * ripple + 0.07 * fine;
    vec2 shift = vec2(3.4 * crossWave + 1.8 * ripple, 4.6 * slope) * (0.36 + depth) * mask;
    vec2 displaced = p + shift;
    vec3 painted = texture(source, displaced * pixelSize).rgb;

    // Reflect the actual pillars and stained glass, bending the reflected
    // image more strongly than the painted ripples on the surface.
    vec2 reflected = vec2(p.x + shift.x * 3.5, shore - h * 1.85 + shift.y * 7.5);
    vec3 architecture = texture(source, reflected * pixelSize).rgb;
    vec3 color = mix(painted, architecture * vec3(0.57, 0.85, 0.98), 0.22 + 0.10 * slope);
    float crest = smoothstep(0.35, 0.84, slope + 0.16 * fine);
    float light = smoothstep(0.09, 0.50, painted.b);
    color += vec3(0.17, 0.48, 0.57) * (0.15 * slope + 0.48 * crest) * light;

    float x = p.x + shift.x * 1.35;
    float trail = candle(x, 535.0, 2.2) + candle(x, 563.0, 4.5)
                + candle(x, 600.0, 1.9) + candle(x, 621.0, 3.3)
                + candle(x, 1315.0, 2.8) + candle(x, 1345.0, 5.0)
                + candle(x, 1371.0, 2.4) + candle(x, 1717.0, 3.0);
    float flicker = 0.83 + 0.11 * sin(time * 7.1) + 0.06 * sin(time * 14.5);
    float glints = smoothstep(0.02, 0.84, ripple * 0.59 + fine * 0.41 + slope * 0.38);
    color += vec3(0.58, 0.89, 1.0) * trail * flicker * (0.10 + glints * 0.86);
    float alpha = mask * qt_Opacity;
    fragColor = vec4(clamp(color, 0.0, 1.0) * alpha, alpha);
}
