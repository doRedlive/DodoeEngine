#version 450 core

#include "common/shader_parameter_sets.glsl"
#include "common/baseline_common.glsl"

layout(location = 0) out vec4 o_SceneColor;
layout(location = 1) out vec4 o_GBufferA;
layout(location = 2) out vec4 o_GBufferB;
layout(location = 3) out vec4 o_GBufferC;
layout(location = 4) out vec4 o_GBufferD;
layout(location = 5) out vec4 o_Velocity;

layout(location = 0) in vec3 v_Normal;
layout(location = 1) in vec2 v_UV;
layout(location = 2) in vec3 v_WorldPosition;
layout(location = 3) flat in uint v_TexIndex;
layout(location = 4) in vec4 v_ColorTint;
layout(location = 5) flat in uint v_Selected;
layout(location = 6) in vec4 v_CurrClip;
layout(location = 7) in vec4 v_PrevClip;

layout(set = DOE_SET_GLOBAL, binding = DOE_GLOBAL_BINDING_CONSTANTS) uniform GlobalConstants {
    vec4 u_TimeData;
};
layout(set = DOE_SET_VIEW, binding = DOE_VIEW_BINDING_CONSTANTS) uniform ViewConstants {
    mat4 u_ViewProjection;
    mat4 u_PrevViewProjection;
    vec4 u_PrevJitterUV;
    mat4 u_UnjitteredViewProjection;
};
layout(set = DOE_SET_PRIMITIVE, binding = DOE_PRIMITIVE_BINDING_CONSTANTS) uniform PrimitiveConstants {
    ivec4 u_DrawData;
    vec4 u_MaterialData;
    vec4 u_EmissiveData;
};

const uint kMaxTextures = 1024u;
layout(set = DOE_SET_MATERIAL, binding = DOE_MATERIAL_BINDING_SAMPLER) uniform sampler u_TextureSampler;
layout(set = DOE_SET_BINDLESS, binding = DOE_BINDLESS_BINDING_TEXTURES) uniform texture2D u_Textures[kMaxTextures];

const float kShadingModelLit = 1.0 / 15.0;

vec2 ndcToUv(vec2 ndc) {
    return vec2(ndc.x * 0.5 + 0.5, 0.5 - ndc.y * 0.5);
}

vec3 perturbNormal(vec3 surf_position, vec3 surf_normal, vec3 tangent_space_normal) {
    vec3 sigma_x = dFdx(surf_position);
    vec3 sigma_y = dFdy(surf_position);
    vec3 r1 = cross(sigma_y, surf_normal);
    vec3 r2 = cross(surf_normal, sigma_x);
    float det = dot(sigma_x, r1);
    float face = gl_FrontFacing ? 1.0 : -1.0;
    det *= face;
    vec2 slope = tangent_space_normal.xy / max(tangent_space_normal.z, 0.1);
    vec3 gradient = sign(det) * (slope.x * r1 + slope.y * r2);
    return normalize(abs(det) * surf_normal - gradient);
}

void main()
{
    vec3 n = normalize(v_Normal);
    if (u_DrawData.w >= 0) {
        vec3 tangent_space = texture(sampler2D(u_Textures[uint(u_DrawData.w)], u_TextureSampler), v_UV).xyz;
        bool fallback_white = tangent_space.r >= 0.999 && tangent_space.g >= 0.999 && tangent_space.b >= 0.999;
        if (!fallback_white) {
            n = perturbNormal(v_WorldPosition, n, tangent_space * 2.0 - 1.0);
        }
    }
    vec3 base_color = BaselineSrgbToLinear(texture(sampler2D(u_Textures[v_TexIndex], u_TextureSampler), v_UV).rgb);
    base_color *= BaselineSrgbToLinear(v_ColorTint.rgb);
    float metallic = clamp(u_MaterialData.x, 0.0, 1.0);
    float roughness = clamp(u_MaterialData.y, 0.04, 1.0);
    float ao = clamp(u_MaterialData.z, 0.0, 1.0);
    if (u_DrawData.z != 0) {
        vec4 mr_ao = texture(sampler2D(u_Textures[uint(u_DrawData.y)], u_TextureSampler), v_UV);
        metallic = clamp(metallic * mr_ao.b, 0.0, 1.0);
        roughness = clamp(roughness * mr_ao.g, 0.04, 1.0);
        ao = clamp(ao * mr_ao.r, 0.0, 1.0);
    }
    vec3 emissive = BaselineSrgbToLinear(max(u_EmissiveData.rgb, vec3(0.0)));
    if (u_EmissiveData.w > 0.0) {
        vec3 emissive_tex = BaselineSrgbToLinear(texture(sampler2D(u_Textures[uint(u_EmissiveData.w) - 1u], u_TextureSampler), v_UV).rgb);
        emissive *= emissive_tex;
    }

    vec2 velocity = vec2(0.0);
    if (v_CurrClip.w > 0.0001 && v_PrevClip.w > 0.0001) {
        velocity = ndcToUv(v_CurrClip.xy / v_CurrClip.w) - ndcToUv(v_PrevClip.xy / v_PrevClip.w);
    }

    o_SceneColor = vec4(max(emissive, vec3(0.0)), 1.0);
    o_GBufferA = vec4(BaselineOctEncode(n), 1.0, 1.0);
    o_GBufferB = vec4(metallic, 0.5, roughness, kShadingModelLit);
    o_GBufferC = vec4(BaselineLinearToSrgb(base_color), ao);
    o_GBufferD = vec4(0.0, 0.0, 0.0, float(v_Selected));
    o_Velocity = vec4(velocity, 0.0, 1.0);
}
