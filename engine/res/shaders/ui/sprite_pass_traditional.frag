#version 450

// Non-bindless sprite pixel shader — single texture slot fallback

#include "common/shader_parameter_sets.glsl"
#include "common/sprite_shape.glsl"

layout(set = DOE_SET_MATERIAL, binding = DOE_MATERIAL_BINDING_BASE_COLOR) uniform texture2D u_Texture;
layout(set = DOE_SET_MATERIAL, binding = DOE_MATERIAL_BINDING_SAMPLER) uniform sampler u_TextureSampler;

layout(location = 0) in vec2 v_UV;
layout(location = 1) in vec4 v_Color;
layout(location = 2) flat in uint v_TexIndex;
layout(location = 3) flat in uint v_Flags;
layout(location = 4) in float v_ShapeParam;

layout(location = 0) out vec4 o_Color;

void main()
{
    vec4 texColor = texture(sampler2D(u_Texture, u_TextureSampler), v_UV);
    o_Color = apply_sprite_shape(texColor * v_Color, v_UV, v_Flags, v_ShapeParam);
}
