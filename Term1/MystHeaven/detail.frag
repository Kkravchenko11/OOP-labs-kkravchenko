#version 440

vec2 smaller(vec2 a, vec2 b) { return mix(b, a, lessThan(a, b)); }
vec2 larger(vec2 a, vec2 b) { return mix(b, a, greaterThan(a, b)); }

layout(location = 0) in vec2 qt_TexCoord0;
layout(location = 0) out vec4 fragColor;
layout(std140, binding = 0) uniform buf {
    mat4 qt_Matrix;
    float qt_Opacity;
    vec2 texels;
    float amount;
    vec4 cell;
};
layout(binding = 1) uniform sampler2D source;

void main()
{
    // Rasterize just the requested cell. Neither the main sample nor its
    // sharpening taps may read neighbouring poses, even during a turn.
    vec2 size = texels / cell.zw;
    vec2 low = (cell.xy * size + 0.5) / texels;
    vec2 high = ((cell.xy + 1.0) * size - 0.5) / texels;
    vec2 pos = (cell.xy + qt_TexCoord0) * size - 0.5;
    // Tighten the bilinear transition only when magnifying the source.
    vec2 f = fract(pos);
    vec2 gain = clamp(1.0 - fwidth(pos), 0.0, 1.0);
    vec2 uv = (pos + 0.5 + gain * (smoothstep(0.0, 1.0, f) - f)) / texels;
    vec2 dx = vec2(1.0 / texels.x, 0);
    vec2 dy = vec2(0, 1.0 / texels.y);
    uv = clamp(uv, low, high);
    vec4 center = texture(source, uv);
    vec4 mean = 0.25 * (texture(source, larger(low, uv - dx)) + texture(source, smaller(high, uv + dx))
                      + texture(source, larger(low, uv - dy)) + texture(source, smaller(high, uv + dy)));
    // Bound edge contrast and keep translucent silhouettes premultiplied.
    vec4 detail = clamp((center - mean) * amount, vec4(-0.065), vec4(0.065));
    vec4 outPixel = center + detail;
    float alpha = clamp(outPixel.a, 0.0, 1.0);
    fragColor = vec4(clamp(outPixel.rgb, vec3(0), vec3(alpha)), alpha) * qt_Opacity;
}
