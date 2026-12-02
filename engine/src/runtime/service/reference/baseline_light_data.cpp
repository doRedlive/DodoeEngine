// do@Redlive

#include "baseline_light_data.h"

#include "baseline_common.h"
#include "baseline_settings.h"

#include "runtime/function/render/render_scene/render_scene.h"
#include "runtime/function/render/render_scene/light_scene_info.h"
#include "runtime/function/render/texture/texture_manager.h"
#include "runtime/function/render/render_pipeline/render_pipeline_pass_utils.h"
#include "runtime/core/math/math.h"

namespace dodoe {

    namespace {
        constexpr Size_t kIrradianceShCoefficientCount = 9;
        constexpr Float kIblSpecularScale = 0.35f;
    }

    void BaselineLightList::build(RenderView& view, RenderScene& scene,
                                  const DynamicArray<BaselineShadowResult>& shadows,
                                  BaselineFrameLights& out) {
        out.lights.clear();
        out.shadow_maps.clear();
        out.skybox_texture = nullptr;

        const Matrix4f view_projection = view.getViewProjectionMatrix();
        const Vector4f camera_direction(rendering_pipeline_utils::ExtractCameraDirection(view), 0.0f);
        const Vector4f camera_position(rendering_pipeline_utils::ExtractCameraPosition(view), 0.0f);
        const BaselineSettings& settings = GetBaselineSettings();
        const Vector4f contact_params(
            settings.contact_shadow_length,
            settings.contact_shadow_thickness,
            static_cast<Float>(settings.contact_shadow_steps),
            0.0f);

        BaselineLightShaderData ambient{};
        ambient.view_projection = view_projection;
        ambient.inverse_view_projection = Math::Inverse(view_projection);
        ambient.camera_direction = camera_direction;
        ambient.camera_position = camera_position;
        ambient.contact_params = contact_params;
        ambient.light_direction_type = Vector4f(0.0f, 0.0f, 0.0f,
            static_cast<Float>(BaselineLightType::Ambient));

        Float sky_intensity = 0.0f;
        UInt32 sky_max_mip = 1;
        for (const auto& light_info : scene.getLightSceneInfos()) {
            if (light_info.getLightType() != LightType::Sky || !light_info.isEnabled()) {
                continue;
            }
            const auto& sky_data = light_info.getSkyLightData();
            const auto& cubemap = sky_data.cubemap;
            if (cubemap && cubemap->getGpuHandle() && cubemap->getGpuHandle()->isGpuReady()) {
                out.skybox_texture = cubemap->getGpuHandle();
                if (const Vector4f* sh = cubemap->getIrradianceSH()) {
                    for (Size_t b = 0; b < kIrradianceShCoefficientCount; ++b) {
                        ambient.irradiance_sh[b] = sh[b];
                    }
                }
                sky_intensity = sky_data.intensity;
                UInt32 face_size = static_cast<UInt32>(cubemap->getFaceSize());
                UInt32 mip_count = 1;
                while ((face_size >> mip_count) != 0) {
                    ++mip_count;
                }
                sky_max_mip = mip_count - 1;
            }
            break;
        }
        if (!out.skybox_texture) {
            out.skybox_texture = scene.getTextureManager()->getFallbackCubemap()->getGpuHandle();
        }
        ambient.ibl_params = Vector4f(sky_intensity, static_cast<Float>(sky_max_mip), kIblSpecularScale, 0.0f);
        out.lights.push_back(ambient);
        out.shadow_maps.push_back(nullptr);

        for (const auto& light_info : scene.getLightSceneInfos()) {
            if (!light_info.isEnabled() || light_info.getLightType() == LightType::Sky) {
                continue;
            }

            BaselineLightShaderData light{};
            light.view_projection = view_projection;
            light.inverse_view_projection = Math::Inverse(view_projection);
            light.camera_direction = camera_direction;
            light.camera_position = camera_position;
            light.contact_params = contact_params;
            light.ibl_params = Vector4f(0.0f, static_cast<Float>(sky_max_mip), 0.0f, 0.0f);

            const BaselineShadowResult* shadow_result = nullptr;
            switch (light_info.getLightType()) {
            case LightType::Directional: {
                const auto& data = light_info.getDirectionalLightData();
                const Vector3f light_color = baseline::SrgbToLinear(data.color);
                light.light_color_intensity = Vector4f(light_color * data.irradiance, data.irradiance);
                light.light_direction_type = Vector4f(Math::Normalize(data.direction),
                    static_cast<Float>(BaselineLightType::Directional));
                for (const auto& shadow : shadows) {
                    if (shadow.has_shadow && shadow.light_id == light_info.getId()) {
                        shadow_result = &shadow;
                        break;
                    }
                }
                break;
            }
            case LightType::Point: {
                const auto& data = light_info.getPointLightData();
                const Vector3f light_color = baseline::SrgbToLinear(data.color);
                light.light_color_intensity = Vector4f(light_color * data.intensity, data.intensity);
                light.light_position_radius = Vector4f(Vector3f(light_info.getWorldTransform()[3]), data.radius);
                light.light_direction_type = Vector4f(0.0f, 0.0f, 0.0f,
                    static_cast<Float>(BaselineLightType::Point));
                light.light_falloff = Vector4f(Math::Max(data.range, 0.0f), 0.0f, 0.0f, 0.0f);
                break;
            }
            case LightType::Spot: {
                const auto& data = light_info.getSpotLightData();
                const Vector3f light_color = baseline::SrgbToLinear(data.color);
                light.light_color_intensity = Vector4f(light_color * data.intensity, data.intensity);
                light.light_position_radius = Vector4f(Vector3f(light_info.getWorldTransform()[3]), data.radius);
                const Vector3f forward = Math::Normalize(Vector3f(light_info.getWorldTransform()[2]));
                light.light_direction_type = Vector4f(forward, static_cast<Float>(BaselineLightType::Spot));
                light.light_falloff = Vector4f(
                    Math::Max(data.range, 0.0f),
                    Math::Cos(Math::Radians(data.inner_angle)),
                    Math::Cos(Math::Radians(data.outer_angle)), 0.0f);
                break;
            }
            case LightType::Sky:
            default:
                continue;
            }

            if (shadow_result) {
                light.light_falloff.w = 1.0f;
                light.cascade_view_projections = shadow_result->cascade_view_projections;
                light.cascade_split_depths = shadow_result->cascade_split_depths;
                light.shadow_params = shadow_result->shadow_params;
            }
            out.lights.push_back(light);
            out.shadow_maps.push_back(shadow_result ? shadow_result->shadow_map : GfxTextureHandle{});
        }
    }

} // namespace dodoe
