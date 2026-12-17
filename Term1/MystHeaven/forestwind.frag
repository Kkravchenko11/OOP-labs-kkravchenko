#version 440

float smaller(float a, float b) { return a < b ? a : b; }
float larger(float a, float b) { return a > b ? a : b; }

layout(location = 0) in vec2 qt_TexCoord0;
layout(location = 0) out vec4 fragColor;
layout(std140, binding = 0) uniform buf {
    mat4 qt_Matrix;
    float qt_Opacity;
    vec4 region;
    vec2 pixelSize;
    vec2 pivot;
    float forked;
    vec2 sway;
};
layout(binding = 1) uniform sampler2D source;

float crown(vec2 point, vec2 centre, vec2 radius)
{
    vec2 v = (point-centre)/radius;
    return dot(v,v);
}

void main()
{
    vec2 p = region.xy + qt_TexCoord0 * region.zw;
    vec2 halfSize = region.zw*0.5;
    vec2 centre = region.xy+halfSize;
    float r = crown(p,centre,halfSize);
    if (forked > 0.5) {
        // A single continuous displacement field across the overlapping
        // boughs. Leave the suspension bridge and aqueduct outside the mask.
        r = smaller(crown(p,vec2(678,206),vec2(52,51)),
                crown(p,vec2(744,211),vec2(68,52)));
        r = smaller(r,crown(p,vec2(803,243),vec2(60,42)));
        r = smaller(r,crown(p,vec2(744,253),vec2(53,34)));
    }
    float coverage = 1.0-smoothstep(0.72,1.0,r);
    vec2 arm = p-pivot;
    float reach = larger(58.0,length(centre-pivot));
    float flex = smoothstep(0.1,1.22,length(arm)/reach);
    float gust = mix(sway.x,sway.y,flex);
    // A hanging frond and an upright bough both yield downwind.
    float side = centre.y > pivot.y ? -1.0 : 1.0;
    float angle = side*gust*(0.009+0.008*flex);
    float s = sin(angle), c = cos(angle);
    vec2 delta = mat2(c,-s,s,c)*arm-arm;
    delta.x -= flex*0.62*gust;
    vec2 uv = (p + delta*(1.0-smoothstep(0.42,1.0,r))) * pixelSize;
    // Protect the violet sky and distant stonework around the red leaves.
    vec3 still = texture(source,p*pixelSize).rgb;
    vec3 moved = texture(source,uv).rgb;
    coverage *= smoothstep(0.01,0.095,larger(still.r-still.b,moved.r-moved.b));

    // Preserve the painted edges at the same sharpness as the HD panorama.
    vec2 dx = vec2(0.5 * pixelSize.x, 0.0);
    vec2 dy = vec2(0.0, 0.5 * pixelSize.y);
    vec3 sampleColor = texture(source, uv).rgb;
    vec3 mean = 0.25 * (texture(source, uv + dx).rgb + texture(source, uv - dx).rgb
                      + texture(source, uv + dy).rgb + texture(source, uv - dy).rgb);
    vec3 colour = sampleColor + clamp((sampleColor - mean) * 0.42, -0.065, 0.065);
    fragColor = vec4(clamp(colour, 0.0, 1.0), 1.0) * (coverage * qt_Opacity);
}
