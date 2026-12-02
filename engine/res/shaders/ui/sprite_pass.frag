#version 450 core

#include "common/shader_parameter_sets.glsl"
#include "common/sprite_shape.glsl"

layout(location = 0) out vec4 o_Color;

layout(location = 0) in vec2 v_UV;
layout(location = 1) in vec4 v_Color;
layout(location = 2) flat in uint v_TexIndex;
layout(location = 3) flat in uint v_Flags;
layout(location = 4) in float v_ShapeParam;

const uint kMaxTextures = 1024u;
layout(set = DOE_SET_MATERIAL, binding = DOE_MATERIAL_BINDING_SAMPLER) uniform sampler u_TextureSampler;
layout(set = DOE_SET_BINDLESS, binding = DOE_BINDLESS_BINDING_TEXTURES) uniform texture2D u_Textures[kMaxTextures];

void main()
{
    uint textureIndex = min(v_TexIndex, kMaxTextures - 1u);
    vec4 texColor = texture(sampler2D(u_Textures[textureIndex], u_TextureSampler), v_UV);
    vec4 color = apply_sprite_shape(texColor * v_Color, v_UV, v_Flags, v_ShapeParam);
    o_Color = color;
}
