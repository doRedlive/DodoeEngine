#version 450

#include "common/shader_parameter_sets.glsl"
#include "common/baseline_common.glsl"

layout(location = 0) in vec2 v_UV;
layout(location = 0) out vec4 o_Color;

layout(set = DOE_SET_PASS, binding = DOE_PASS_BINDING_INPUT0) uniform texture2D u_InputTexture;
layout(set = DOE_SET_PASS, binding = DOE_PASS_BINDING_INPUT1) uniform texture2D u_ExposureTexture;
layout(set = DOE_SET_PASS, binding = DOE_PASS_BINDING_SAMPLER) uniform sampler u_Sampler;

const mat3 kAcesInputMat = mat3(
    vec3(0.59719, 0.35458, 0.04823),
    vec3(0.07600, 0.90834, 0.01566),
    vec3(0.02840, 0.13383, 0.83777));

const mat3 kAcesOutputMat = mat3(
    vec3(1.60475, -0.53108, -0.07367),
    vec3(-0.10208, 1.10813, -0.00605),
    vec3(-0.00327, -0.07276, 1.07602));

vec3 RrtAndOdtFit(vec3 v) {
    vec3 a = v * (v + 0.0245786) - 0.000090537;
    vec3 b = v * (0.983729 * v + 0.4329510) + 0.238081;
    return a / b;
}

vec3 AcesFitted(vec3 color) {
    color = kAcesInputMat * color;
    color = RrtAndOdtFit(color);
    color = kAcesOutputMat * color;
    return clamp(color, 0.0, 1.0);
}

void main()
{
    vec3 hdr_color = texture(sampler2D(u_InputTexture, u_Sampler), v_UV).rgb;
    float exposure = texture(sampler2D(u_ExposureTexture, u_Sampler), vec2(0.5)).x;
    o_Color = vec4(BaselineLinearToSrgb(AcesFitted(hdr_color * exposure)), 1.0);
}
