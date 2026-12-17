#version 440

float smaller(float a, float b) { return a < b ? a : b; }

layout(location = 0) in vec2 qt_TexCoord0;
layout(location = 0) out vec4 fragColor;
layout(std140, binding = 0) uniform buf {
    mat4 qt_Matrix;
    float qt_Opacity;
    float time;
    float radius;
    vec4 region;
    vec2 pixelSize;
};
layout(binding = 1) uniform sampler2D source;

float hash(vec2 p)
{
    vec3 q = fract(p.xyx * vec3(0.1031, 0.1030, 0.0973));
    q += dot(q, q.yzx + 33.33);
    return fract((q.x + q.y) * q.z);
}

float noiseAt(vec2 p)
{
    vec2 i = floor(p);
    vec2 f = fract(p);
    f = f * f * (3.0 - 2.0 * f);
    return mix(mix(hash(i), hash(i + vec2(1, 0)), f.x),
               mix(hash(i + vec2(0, 1)), hash(i + vec2(1, 1)), f.x), f.y);
}

void main()
{
    vec2 p = qt_TexCoord0;
    float age = 1.0 - p.y;
    // Smoke rises vertically at the roof before catching the wind. A gust
    // reaches the upper edge later than the base of the column.
    float drift = region.z - 2.0 * radius;
    float gust = sin(time*0.83-age*3.9) + 0.43*sin(time*1.51-age*6.2);
    float axis = radius + drift*age*(0.79 + age*0.21) + radius*0.105*age*gust;
    float spread = radius*(0.32 + 0.67*smoothstep(0.0,0.88,age));
    float lateral = (p.x*region.z-axis)/spread;
    float fade = smoothstep(0.0,0.11,age)*(1.0-smoothstep(0.61,1.0,age));
    if (abs(lateral) > 1.25) {
        fragColor = vec4(0.0);
        return;
    }

    // Two scales of rolling eddies. Expand and decelerate with height so
    // that fine detail sheds from the edges rather than sliding as a stripe.
    float rise = age*(3.9+1.7*age);
    vec2 flow = vec2(lateral*1.35,rise-time*0.86);
    vec2 curl = vec2(noiseAt(flow*0.81+vec2(4.3,time*0.27)),
                     noiseAt(flow.yx*0.94+vec2(8.1,-time*0.19)))-0.5;
    vec2 billow = flow + curl*1.38;
    float coarse = noiseAt(billow);
    float fine = noiseAt(billow*2.24 + vec2(0.14,-0.35)*time);
    float density = 0.66*coarse + 0.25*fine + 0.09*noiseAt(billow*4.61-time*0.29);
    float d = lateral + 0.44*curl.x;
    float mask = fade*(1.0-smoothstep(0.12,1.0,abs(d)));
    vec2 uv = (region.xy + p * region.zw) * pixelSize;
    vec3 painted = texture(source, uv).rgb;
    mask *= smoothstep(0.14,0.24,painted.b)*(1.0-smoothstep(0.54,0.76,painted.r));
    // Retain the violet sky, backlit ash and the roof silhouette. A small
    // displacement keeps the painted contour alive without dragging beams.
    vec2 offset = (curl + vec2(0.17*gust,0.13))*smaller(9.0,spread*0.21);
    vec3 rolling = texture(source, uv + offset * pixelSize).rgb;
    vec3 smoke = painted + clamp(rolling-painted,vec3(-0.048),vec3(0.048));
    float depth = smoothstep(0.22,0.82,density);
    smoke = mix(smoke,vec3(0.15,0.115,0.207),depth*0.39);
    smoke += vec3(0.081,0.062,0.085)*(1.0-depth);
    smoke += vec3(0.092,0.033,0.008)*(1.0-smoothstep(0.0,0.46,age))*fine;
    float alpha = mask * qt_Opacity;
    fragColor = vec4(smoke * alpha, alpha);
}
