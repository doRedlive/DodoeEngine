// do@Redlive

#ifndef DOE_BASELINE_COMMON_GLSL
#define DOE_BASELINE_COMMON_GLSL

const float kBaselinePi = 3.14159265359;
const float kBaselineMinRoughness = 0.08;

vec3 BaselineSrgbToLinear(vec3 c) {
    vec3 lo = c / 12.92;
    vec3 hi = pow((c + 0.055) / 1.055, vec3(2.4));
    return mix(lo, hi, step(vec3(0.04045), c));
}

vec3 BaselineLinearToSrgb(vec3 c) {
    c = max(c, vec3(0.0));
    vec3 lo = c * 12.92;
    vec3 hi = 1.055 * pow(c, vec3(1.0 / 2.4)) - 0.055;
    return mix(lo, hi, step(vec3(0.0031308), c));
}

vec2 BaselineOctEncode(vec3 n) {
    n /= abs(n.x) + abs(n.y) + abs(n.z);
    vec2 e = n.xy;
    if (n.z < 0.0) {
        e = (1.0 - abs(e.yx)) * vec2(n.x >= 0.0 ? 1.0 : -1.0, n.y >= 0.0 ? 1.0 : -1.0);
    }
    return e * 0.5 + 0.5;
}

vec3 BaselineOctDecode(vec2 e) {
    e = e * 2.0 - 1.0;
    vec3 n = vec3(e.x, e.y, 1.0 - abs(e.x) - abs(e.y));
    if (n.z < 0.0) {
        n.xy = (1.0 - abs(n.yx)) * vec2(n.x >= 0.0 ? 1.0 : -1.0, n.y >= 0.0 ? 1.0 : -1.0);
    }
    return normalize(n);
}

float BaselineDistributionGGX(float NoH, float a) {
    float a2 = a * a;
    float d = (NoH * a2 - NoH) * NoH + 1.0;
    return a2 / max(kBaselinePi * d * d, 1e-5);
}

float BaselineVisSmithJointApprox(float NoV, float NoL, float a) {
    float vis_v = NoL * (NoV * (1.0 - a) + a);
    float vis_l = NoV * (NoL * (1.0 - a) + a);
    return 0.5 / max(vis_v + vis_l, 1e-5);
}

vec3 BaselineFSchlick(vec3 f0, float VoH) {
    float fc = pow(1.0 - VoH, 5.0);
    return f0 + (1.0 - f0) * fc;
}

vec3 BaselineEvaluateDirect(vec3 base_color, float metallic, float specular, float roughness,
                            vec3 n, vec3 v, vec3 l, vec3 radiance) {
    float a = roughness * roughness;
    vec3 h = normalize(v + l);
    float NoV = max(dot(n, v), 1e-4);
    float NoL = max(dot(n, l), 0.0);
    float NoH = max(dot(n, h), 0.0);
    float VoH = max(dot(v, h), 0.0);
    vec3 f0 = mix(vec3(0.08 * specular), base_color, metallic);
    vec3 f = BaselineFSchlick(f0, VoH);
    float d = BaselineDistributionGGX(NoH, a);
    float vis = BaselineVisSmithJointApprox(NoV, NoL, a);
    vec3 specular_brdf = d * vis * f;
    vec3 diffuse_brdf = base_color * (1.0 - metallic) / kBaselinePi;
    return (diffuse_brdf + specular_brdf) * radiance * NoL;
}

float BaselineDistanceAttenuation(vec3 light_pos, vec3 pos, float source_radius, float attenuation_range) {
    float dist = length(light_pos - pos);
    float soft = source_radius * source_radius * 0.25;
    float inv_square = 1.0 / max(dist * dist + soft, 1e-4);
    float window = clamp(1.0 - pow(dist / max(attenuation_range, 1e-4), 4.0), 0.0, 1.0);
    return inv_square * window * window;
}

float BaselineSpotAttenuation(vec3 l, vec3 dir, float cos_inner, float cos_outer) {
    float cos_angle = dot(l, dir);
    float t = clamp((cos_angle - cos_outer) / max(cos_inner - cos_outer, 1e-4), 0.0, 1.0);
    return t * t;
}

#endif
