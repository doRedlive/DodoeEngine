// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/function/graphics/gfx.h"

#include "baseline_shadow_data.h"

namespace dodoe {

    enum class BaselineLightType : UInt32 {
        Ambient = 0,
        Directional = 1,
        Point = 2,
        Spot = 3,
    };

    struct BaselineLightShaderData {
        Vector4f light_color_intensity{1.0f, 1.0f, 1.0f, 1.0f};
        Vector4f light_position_radius{0.0f, 0.0f, 0.0f, 0.0f};
        Vector4f light_direction_type{0.0f, 0.0f, 0.0f, 0.0f};
        Matrix4f view_projection{1.0f};
        Matrix4f inverse_view_projection{1.0f};
        StaticArray<Matrix4f, kShadowCascadeCount> cascade_view_projections{
            Matrix4f(1.0f), Matrix4f(1.0f), Matrix4f(1.0f), Matrix4f(1.0f)};
        Vector4f cascade_split_depths{0.0f};
        Vector4f camera_direction{0.0f, -1.0f, 0.0f, 0.0f};
        Vector4f shadow_params{0.0025f, 0.0f, 0.0f, 2.0f};
        Vector4f camera_position{0.0f, 0.0f, 0.0f, 0.0f};
        Vector4f irradiance_sh[9]{};
        Vector4f ibl_params{0.0f, 0.0f, 0.0f, 0.0f};
        Vector4f light_falloff{0.0f, 0.0f, 0.0f, 0.0f};
        Vector4f contact_params{0.0f, 0.0f, 0.0f, 0.0f};
    };

    struct BaselineFrameLights {
        DynamicArray<BaselineLightShaderData> lights{};
        DynamicArray<GfxTextureHandle> shadow_maps{};
        GfxTextureHandle skybox_texture{};
    };

    class BaselineLightList {
    public:
        static constexpr Size_t kAmbientIndex = 0;

        static void build(RenderView& view, RenderScene& scene,
                          const DynamicArray<BaselineShadowResult>& shadows,
                          BaselineFrameLights& out);
    };

} // namespace dodoe
