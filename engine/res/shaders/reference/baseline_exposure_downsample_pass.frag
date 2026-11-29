#version 450

#include "common/shader_parameter_sets.glsl"

layout(location = 0) in vec2 v_UV;
layout(location = 0) out vec4 o_Value;

layout(set = DOE_SET_PASS, binding = DOE_PASS_BINDING_CONSTANTS) uniform ExposureDownsampleUBO {
    vec4 u_Params;
};

layout(set = DOE_SET_PASS, binding = DOE_PASS_BINDING_INPUT0) uniform texture2D u_Source;
layout(set = DOE_SET_PASS, binding = DOE_PASS_BINDING_SAMPLER) uniform sampler u_Sampler;

void main()
{
    if (u_Params.x > 0.5) {
        vec3 color = texture(sampler2D(u_Source, u_Sampler), v_UV).rgb;
        float luminance = dot(color, vec3(0.2126, 0.7152, 0.0722));
        luminance = clamp(luminance, u_Params.y, u_Params.z);
        o_Value = vec4(log2(max(luminance, 1e-8)), 0.0, 0.0, 1.0);
    } else {
        vec2 texel_size = 1.0 / vec2(textureSize(sampler2D(u_Source, u_Sampler), 0));
        float l0 = texture(sampler2D(u_Source, u_Sampler), v_UV + texel_size * vec2(-0.5, -0.5)).x;
        float l1 = texture(sampler2D(u_Source, u_Sampler), v_UV + texel_size * vec2( 0.5, -0.5)).x;
        float l2 = texture(sampler2D(u_Source, u_Sampler), v_UV + texel_size * vec2(-0.5,  0.5)).x;
        float l3 = texture(sampler2D(u_Source, u_Sampler), v_UV + texel_size * vec2( 0.5,  0.5)).x;
        o_Value = vec4((l0 + l1 + l2 + l3) * 0.25, 0.0, 0.0, 1.0);
    }
}
