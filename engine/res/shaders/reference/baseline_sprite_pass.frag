#version 450

#include "common/shader_parameter_sets.glsl"
#include "common/baseline_common.glsl"

const uint kMaxTextures = 1024u;
layout(set = DOE_SET_MATERIAL, binding = DOE_MATERIAL_BINDING_SAMPLER) uniform sampler u_TextureSampler;
layout(set = DOE_SET_BINDLESS, binding = DOE_BINDLESS_BINDING_TEXTURES) uniform texture2D u_Textures[kMaxTextures];

layout(location = 0) in vec2 v_UV;
layout(location = 1) in vec4 v_Color;
layout(location = 2) flat in uint v_TexIndex;

layout(location = 0) out vec4 o_Color;

void main()
{
    uint texture_index = min(v_TexIndex, kMaxTextures - 1u);
    vec4 tex_color = texture(sampler2D(u_Textures[texture_index], u_TextureSampler), v_UV);
    vec3 color = BaselineSrgbToLinear(tex_color.rgb) * BaselineSrgbToLinear(v_Color.rgb);
    o_Color = vec4(color, tex_color.a * v_Color.a);
}
