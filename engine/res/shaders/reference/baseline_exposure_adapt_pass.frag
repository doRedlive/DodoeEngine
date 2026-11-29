#version 450

#include "common/shader_parameter_sets.glsl"

layout(location = 0) in vec2 v_UV;
layout(location = 0) out vec4 o_Value;

layout(set = DOE_SET_PASS, binding = DOE_PASS_BINDING_CONSTANTS) uniform ExposureAdaptUBO {
    vec4 u_Params;
    vec4 u_Mode;
};

layout(set = DOE_SET_PASS, binding = DOE_PASS_BINDING_INPUT0) uniform texture2D u_PreviousExposure;
layout(set = DOE_SET_PASS, binding = DOE_PASS_BINDING_INPUT1) uniform texture2D u_LogAverage;
layout(set = DOE_SET_PASS, binding = DOE_PASS_BINDING_SAMPLER) uniform sampler u_Sampler;

void main()
{
    float previous = texture(sampler2D(u_PreviousExposure, u_Sampler), vec2(0.5)).x;
    float log_average = texture(sampler2D(u_LogAverage, u_Sampler), vec2(0.5)).x;
    float ev100 = clamp(log_average, u_Params.y, u_Params.z);
    float target = u_Params.x * 0.18 / exp2(ev100);
    float manual_target = exp2(u_Mode.w);
    target = mix(target, manual_target, u_Mode.z);
    float speed = target > previous ? u_Mode.x : u_Mode.y;
    float alpha = 1.0 - exp(-max(u_Params.w, 1e-4) * speed);
    o_Value = vec4(mix(previous, target, alpha), 0.0, 0.0, 1.0);
}
