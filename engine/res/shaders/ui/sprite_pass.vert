#version 450 core

#include "common/shader_parameter_sets.glsl"

layout(location = 0) in vec3 a_Position;
layout(location = 1) in vec2 a_UV;
layout(location = 2) in vec4 a_Color;
layout(location = 3) in uint a_TexIndex;
layout(location = 4) in vec4 i_Transform;
layout(location = 5) in vec4 i_RotationTexIndex;
layout(location = 6) in vec4 i_UVRect;
layout(location = 7) in vec4 i_ColorData;

layout(location = 0) out vec2 v_UV;
layout(location = 1) out vec4 v_Color;
layout(location = 2) flat out uint v_TexIndex;
layout(location = 3) flat out uint v_Flags;
layout(location = 4) out float v_ShapeParam;

layout(set = DOE_SET_VIEW, binding = DOE_VIEW_BINDING_CONSTANTS) uniform SpriteCameraUBO
{
    mat4 u_ViewProjection;
};

void main()
{
    vec2 position = i_Transform.xy;
    vec2 scale = i_Transform.zw;
    float rotation = i_RotationTexIndex.x;
    float worldZ = i_RotationTexIndex.y;
    uint texIndex = floatBitsToUint(i_RotationTexIndex.z);
    float shapeParam = i_RotationTexIndex.w;
    vec2 uvMin = i_UVRect.xy;
    vec2 uvMax = i_UVRect.zw;
    uint packedColor = floatBitsToUint(i_ColorData.x);
    const uint flags = floatBitsToUint(i_ColorData.w);

    float c = cos(rotation);
    float s = sin(rotation);
    mat2 rotationMatrix = mat2(c, -s, s, c);
    vec2 localPosition = a_Position.xy * scale;
    if ((flags & 256u) != 0u) { localPosition.x += a_Position.y * shapeParam; }
    vec2 worldPosition = rotationMatrix * localPosition + position;

    vec2 uv = a_UV;
    if ((flags & 1u) != 0u) { uv.x = 1.0 - uv.x; }  // kSpriteFlagFlipX
    if ((flags & 2u) != 0u) { uv.y = 1.0 - uv.y; }  // kSpriteFlagFlipY
    // Inverse of Tiled's diagonal-then-H/V transform, in bottom-left UV space.
    if ((flags & 128u) != 0u) { uv = vec2(1.0 - uv.y, 1.0 - uv.x); }

    v_UV = mix(uvMin, uvMax, uv);
    v_Color = vec4(
        float((packedColor >> 24u) & 0xFFu) / 255.0,
        float((packedColor >> 16u) & 0xFFu) / 255.0,
        float((packedColor >> 8u) & 0xFFu) / 255.0,
        float((packedColor >> 0u) & 0xFFu) / 255.0);
    v_TexIndex = texIndex;
    v_Flags = flags;
    v_ShapeParam = shapeParam;
    gl_Position = u_ViewProjection * vec4(worldPosition, worldZ, 1.0);
}
