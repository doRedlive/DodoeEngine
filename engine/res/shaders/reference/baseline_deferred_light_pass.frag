#version 450 core

#include "common/shader_parameter_sets.glsl"
#include "common/baseline_common.glsl"

layout(location = 0) in vec2 v_UV;
layout(location = 0) out vec4 o_Color;

const uint kBaselineLightTypeAmbient = 0u;
const uint kBaselineLightTypeDirectional = 1u;
const uint kBaselineLightTypePoint = 2u;
const uint kBaselineLightTypeSpot = 3u;

const float kBaselineIblMaxRadiance = 3.0;

layout(set = DOE_SET_PASS, binding = DOE_PASS_BINDING_CONSTANTS) uniform BaselineDeferredLightUBO {
    vec4 u_LightColorIntensity;
    vec4 u_LightPositionRadius;
    vec4 u_LightDirectionType;
    mat4 u_ViewProjection;
    mat4 u_InvViewProjection;
    mat4 u_CascadeViewProjections[4];
    vec4 u_CascadeSplits;
    vec4 u_CameraDirection;
    vec4 u_ShadowParams;
    vec4 u_CameraPosition;
    vec4 u_IrradianceSH[9];
    vec4 u_IblParams;
    vec4 u_LightFalloff;
    vec4 u_ContactParams;
};

layout(set = DOE_SET_PASS, binding = DOE_PASS_BINDING_INPUT0) uniform texture2D u_GBufferA;
layout(set = DOE_SET_PASS, binding = DOE_PASS_BINDING_INPUT1) uniform texture2D u_GBufferB;
layout(set = DOE_SET_PASS, binding = DOE_PASS_BINDING_INPUT2) uniform texture2D u_GBufferC;
layout(set = DOE_SET_PASS, binding = DOE_PASS_BINDING_INPUT3) uniform texture2D u_ShadowMap;
layout(set = DOE_SET_PASS, binding = DOE_PASS_BINDING_INPUT4) uniform textureCube u_SkyboxTexture;
layout(set = DOE_SET_PASS, binding = DOE_PASS_BINDING_INPUT5) uniform texture2D u_BrdfLut;
layout(set = DOE_SET_PASS, binding = DOE_PASS_BINDING_INPUT7) uniform texture2D u_SceneDepth;
layout(set = DOE_SET_PASS, binding = DOE_PASS_BINDING_SAMPLER) uniform sampler u_Sampler;
#include "common/baseline_shadow_csm.glsl"

vec3 evalIrradianceSH(vec3 n) {
    vec3 result = vec3(0.0);
    result += u_IrradianceSH[0].rgb * 0.282095;
    result += u_IrradianceSH[1].rgb * (0.488603 * n.y);
    result += u_IrradianceSH[2].rgb * (0.488603 * n.z);
    result += u_IrradianceSH[3].rgb * (0.488603 * n.x);
    result += u_IrradianceSH[4].rgb * (1.092548 * n.x * n.z);
    result += u_IrradianceSH[5].rgb * (1.092548 * n.y * n.z);
    result += u_IrradianceSH[6].rgb * (0.315392 * (3.0 * n.z * n.z - 1.0));
    result += u_IrradianceSH[7].rgb * (1.092548 * n.x * n.y);
    result += u_IrradianceSH[8].rgb * (0.546274 * (n.x * n.x - n.y * n.y));
    return max(result, vec3(0.0));
}

vec3 reconstructWorldPosition(vec2 uv, float depth) {
    vec3 ndc = vec3(uv.x * 2.0 - 1.0, 1.0 - uv.y * 2.0, depth);
    vec4 world = u_InvViewProjection * vec4(ndc, 1.0);
    return world.xyz / max(abs(world.w), 1e-6);
}

float computeContactShadow(vec3 world_position, vec3 normal, vec3 dir_to_light) {
    if (u_ContactParams.x <= 0.0) {
        return 1.0;
    }
    float steps = max(u_ContactParams.z, 1.0);
    float march_length = u_ContactParams.x;
    float thickness = max(u_ContactParams.y, 1e-4);
    vec3 camera_forward = normalize(u_CameraDirection.xyz);
    vec3 start = world_position + normal * 0.01;
    float occlusion = 0.0;
    for (float i = 1.0; i <= steps; i += 1.0) {
        float t = (i / steps) * march_length;
        vec3 sample_pos = start + dir_to_light * t;
        vec4 sample_clip = u_ViewProjection * vec4(sample_pos, 1.0);
        if (sample_clip.w <= 0.0001) {
            break;
        }
        vec3 ndc = sample_clip.xyz / sample_clip.w;
        vec2 uv = vec2(ndc.x * 0.5 + 0.5, 0.5 - ndc.y * 0.5);
        if (uv.x < 0.0 || uv.x > 1.0 || uv.y < 0.0 || uv.y > 1.0) {
            break;
        }
        float scene_depth = texture(sampler2D(u_SceneDepth, u_Sampler), uv).r;
        if (scene_depth <= 1e-6) {
            continue;
        }
        float sample_view_z = dot(sample_pos - u_CameraPosition.xyz, camera_forward);
        float scene_view_z = dot(reconstructWorldPosition(uv, scene_depth) - u_CameraPosition.xyz, camera_forward);
        float delta = sample_view_z - scene_view_z;
        float bias = 0.005 + 0.002 * sample_view_z;
        float occluded = (delta > bias && delta < thickness) ? 1.0 : 0.0;
        float fade = 1.0 - t / march_length;
        occlusion += occluded * fade;
    }
    occlusion /= steps;
    return 1.0 - clamp(occlusion * 4.0, 0.0, 1.0);
}

float shadowDither() {
    return fract(sin(dot(gl_FragCoord.xy, vec2(12.9898, 78.233))) * 43758.5453);
}

void main()
{
    float depth = texture(sampler2D(u_SceneDepth, u_Sampler), v_UV).r;
    if (depth <= 1e-6) {
        o_Color = vec4(0.0);
        return;
    }

    vec4 gbuffer_a = texture(sampler2D(u_GBufferA, u_Sampler), v_UV);
    vec4 gbuffer_b = texture(sampler2D(u_GBufferB, u_Sampler), v_UV);
    vec4 gbuffer_c = texture(sampler2D(u_GBufferC, u_Sampler), v_UV);

    vec3 n = BaselineOctDecode(gbuffer_a.rg);
    vec3 base_color = BaselineSrgbToLinear(gbuffer_c.rgb);
    float ao = clamp(gbuffer_c.a, 0.0, 1.0);
    float metallic = clamp(gbuffer_b.r, 0.0, 1.0);
    float specular = clamp(gbuffer_b.g, 0.0, 1.0);
    float roughness = clamp(gbuffer_b.b, kBaselineMinRoughness, 1.0);

    vec3 position = reconstructWorldPosition(v_UV, depth);
    vec3 v = normalize(u_CameraPosition.xyz - position);

    const uint light_type = uint(u_LightDirectionType.w + 0.5);
    vec3 color = vec3(0.0);

    if (light_type == kBaselineLightTypeAmbient) {
        float intensity = u_IblParams.x;
        float specular_strength = intensity * u_IblParams.z * pow(1.0 - roughness, 2.0);
        float max_mip = max(u_IblParams.y, 1.0);
        float NoV = max(dot(n, v), 1e-4);
        vec3 f0 = mix(vec3(0.08 * specular), base_color, metallic);
        vec3 f = BaselineFSchlick(f0, NoV);
        vec3 kD = (vec3(1.0) - f) * (1.0 - metallic);
        vec3 irradiance = min(evalIrradianceSH(n), vec3(kBaselineIblMaxRadiance));
        vec3 diffuse = kD * irradiance * base_color * intensity;
        vec3 R = reflect(-v, n);
        vec3 prefiltered = textureLod(samplerCube(u_SkyboxTexture, u_Sampler), R, roughness * max_mip).rgb;
        prefiltered = min(prefiltered, vec3(kBaselineIblMaxRadiance));
        vec2 env_brdf = textureLod(sampler2D(u_BrdfLut, u_Sampler), vec2(NoV, roughness), 0.0).rg;
        vec3 ibl_specular = prefiltered * (f * env_brdf.x + env_brdf.y) * specular_strength;
        color = (diffuse + ibl_specular) * ao;
    } else if (light_type == kBaselineLightTypeDirectional) {
        vec3 dir_to_light = normalize(-u_LightDirectionType.xyz);
        float shadow = 1.0;
        if (u_LightFalloff.w > 0.5) {
            ivec2 atlas_size = textureSize(sampler2D(u_ShadowMap, u_Sampler), 0);
            float atlas_texel = 2.0 / float(max(atlas_size.x, atlas_size.y));
            shadow = BaselineComputeDirectionalShadow(
                atlas_texel, position, n, dir_to_light,
                u_CameraPosition.xyz, normalize(u_CameraDirection.xyz),
                u_CascadeViewProjections, u_CascadeSplits, u_ShadowParams, shadowDither());
        }
        shadow *= computeContactShadow(position, n, dir_to_light);
        color = BaselineEvaluateDirect(base_color, metallic, specular, roughness, n, v, dir_to_light,
                                       u_LightColorIntensity.rgb * shadow);
    } else {
        vec3 light_vector = u_LightPositionRadius.xyz - position;
        float distance_to_light = length(light_vector);
        if (distance_to_light < max(u_LightFalloff.x, 0.0) + u_LightPositionRadius.w) {
            vec3 l = normalize(light_vector);
            float falloff = BaselineDistanceAttenuation(u_LightPositionRadius.xyz, position,
                                                        u_LightPositionRadius.w, u_LightFalloff.x);
            if (light_type == kBaselineLightTypeSpot) {
                falloff *= BaselineSpotAttenuation(l, normalize(u_LightDirectionType.xyz),
                                                   u_LightFalloff.y, u_LightFalloff.z);
            }
            float contact = computeContactShadow(position, n, l);
            color = BaselineEvaluateDirect(base_color, metallic, specular, roughness, n, v, l,
                                           u_LightColorIntensity.rgb * falloff * contact);
        }
    }

    o_Color = vec4(color, 1.0);
}
