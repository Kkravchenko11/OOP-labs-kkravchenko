#version 440

float larger(float a, float b) { return a > b ? a : b; }
vec2 smaller(vec2 a, vec2 b) { return mix(b, a, lessThan(a, b)); }
layout(location = 0) in vec2 qt_TexCoord0;
layout(location = 0) out vec4 fragColor;
layout(std140, binding = 0) uniform buf {
    mat4 qt_Matrix;
    float qt_Opacity;
    float time;
    float kind;
    vec4 region;
    vec2 pixelSize;
};
layout(binding = 1) uniform sampler2D source;

float hash(vec2 p)
{
    vec3 v = fract(p.xyx * vec3(0.1031, 0.11369, 0.13787));
    v += dot(v, v.yzx + 19.19);
    return fract((v.x + v.y) * v.z);
}

float noise(vec2 p)
{
    vec2 i = floor(p);
    vec2 f = smoothstep(0.0, 1.0, fract(p));
    return mix(mix(hash(i), hash(i + vec2(1,0)), f.x),
               mix(hash(i + vec2(0,1)), hash(i + vec2(1)), f.x), f.y);
}

float fork(vec2 p, float seed)
{
    float x = 32.0 * noise(vec2(p.y * 0.031, seed))
            + 12.0 * noise(vec2(p.y * 0.124, seed))
            + 4.0 * noise(vec2(p.y * 0.45, seed));
    float d = abs(p.x - x + 24.0);
    return 1.0 / (1.0 + d*d) + 0.18 / (1.0 + d*d*0.012);
}

void main()
{
    vec2 uv = qt_TexCoord0;
    vec2 p = region.xy + uv * region.zw;
    vec2 rim = smoothstep(vec2(0), vec2(0.12), smaller(uv, 1.0-uv));
    float alpha = rim.x * rim.y;
    vec3 art = texture(source, p * pixelSize).rgb;
    vec3 color = art;
    if (kind < 0.5) {
        // Lit panes only, preserving the mullions and stonework.
        float t = time + region.x;
        float flame = 0.42*sin(t*5.3) + 0.29*sin(t*9.4+p.x*0.07) + 0.16*sin(t*16.3);
        alpha *= smoothstep(0.07, 0.34, art.r-art.b);
        color += vec3(0.42,0.31,0.09) * (0.25 + flame);
    } else if (kind < 1.5) {
        // Fan of translucent shafts issuing from a high stained glass window.
        float u = (uv.x + uv.y*0.56 - 0.76) / (0.13 + uv.y*0.23);
        float rays = noise(vec2(u*6.0, time*0.18)) + 0.35*noise(vec2(u*23.0, time*0.26));
        alpha *= (1.0-smoothstep(0.25,1.0,abs(u))) * (1.0-uv.y*uv.y) * (0.11+0.32*rays);
        color = region.x < 1700.0 ? vec3(0.49,0.91,1.0) : vec3(1.0,0.48,0.57);
    } else if (kind < 2.5) {
        // The pulse follows crimson fibres in the original roots.
        float pulse = pow(0.5+0.5*sin(time*2.45 - p.x*0.021 + p.y*0.037), 3.0);
        alpha *= smoothstep(0.035,0.19,art.r-larger(art.g,art.b));
        color += vec3(0.66,0.055,0.025) * (0.09 + pulse);
    } else if (kind < 3.5) {
        // Inverse rigid rotation about the top link. The shorter pendulums
        // return a little sooner. Slow gusts change amplitude, not lamp shape.
        float phase = region.x*0.014;
        float swing = time*2.05*sqrt(70.0/region.w) + phase;
        float gust = 0.026 + 0.011*sin(time*0.73-phase);
        float angle = gust*sin(swing) + 0.006*sin(1.27*time-phase);
        vec2 arm = (uv-vec2(0.5,0.0))*region.zw;
        float s = sin(angle), c = cos(angle);
        vec2 rotated = mat2(c,-s,s,c)*arm;
        // Keep the beam, flag and adjacent branches outside the swing.
        float h = region.w-arm.y;
        float halfWidth = 6.0 + 12.0*smoothstep(8.0,22.0,h)*(1.0-smoothstep(43.0,56.0,h));
        alpha *= 1.0-smoothstep(halfWidth,halfWidth+5.0,abs(arm.x));
        color = texture(source, (p+rotated-arm)*pixelSize).rgb;
        color += vec3(0.049,0.029,0.011)*smoothstep(0.53,0.92,color.r)*sin(time*4.2+phase);
    } else {
        // A single storm front crosses all the windows. Mask the stone tracery.
        alpha *= smoothstep(0.09,0.47,art.r-larger(art.g,art.b));
        vec2 q = (p + vec2(time*33.0, 0.0)) * vec2(0.009,0.024);
        float cloud = noise(q)*0.62 + noise(q*2.3)*0.26 + noise(q*5.1)*0.12;
        color *= 1.14 - 0.64*smoothstep(0.24,0.77,cloud);
        float age = mod(time+5.1, 7.6);
        float flash = exp(-age*9.0) + 0.44*exp(-abs(age-0.29)*13.0);
        if (age < 1.2) {
            float seed = floor((time+5.1)/7.6) + region.x;
            float offset = hash(vec2(seed,1.0)) - 0.5;
            vec2 d = vec2((uv.x-0.5+offset*0.49)*region.z + (uv.y-0.5)*offset*95.0, p.y);
            float bolt = fork(d,seed);
            if (uv.y > 0.37)
                bolt += 0.76*fork(d-vec2((uv.y-0.37)*120.0,0),seed+1.0);
            color += flash * (vec3(0.27,0.22,0.35) + vec3(2.4,2.8,3.4)*bolt);
        }
    }
    fragColor = vec4(clamp(color,0.0,1.0),1.0) * (qt_Opacity * alpha);
}
