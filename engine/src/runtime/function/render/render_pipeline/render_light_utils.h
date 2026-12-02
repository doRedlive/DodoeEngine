// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/core/math/math.h"

namespace dodoe::rendering_pipeline_utils {

    [[nodiscard]] inline Matrix4f BuildDirectionalLightViewProjection(const Vector3f& direction) {
        const Vector3f light_direction = Math::Length(direction) > 0.0001f
            ? Math::Normalize(direction)
            : Math::Normalize(Vector3f(0.3f, -0.8f, -0.5f));
        const Vector3f light_eye = Vector3f(0.0f, 0.0f, 0.0f) - light_direction * 30.0f;
        const Matrix4f view = Math::LookAt(light_eye, Vector3f(0.0f, 0.0f, 0.0f), Vector3f(0.0f, 1.0f, 0.0f));
        const Matrix4f proj = Math::OrthoRH_ZO(-25.0f, 25.0f, -25.0f, 25.0f, 0.1f, 80.0f);
        return proj * view;
    }

    [[nodiscard]] inline Matrix4f BuildDirectionalLightViewProjection(const Vector3f& direction,
                                                                      const Vector3f& center, Float extent) {
        const Vector3f light_direction = Math::Length(direction) > 0.0001f
            ? Math::Normalize(direction)
            : Math::Normalize(Vector3f(0.3f, -0.8f, -0.5f));
        const Float half_extent = Math::Clamp(extent, 10.0f, 500.0f);
        const Vector3f light_eye = center - light_direction * (half_extent * 2.0f);
        const Matrix4f view = Math::LookAt(light_eye, center, Vector3f(0.0f, 1.0f, 0.0f));
        const Matrix4f proj = Math::OrthoRH_ZO(-half_extent, half_extent, -half_extent, half_extent,
            0.01f, half_extent * 4.0f);
        return proj * view;
    }

} // namespace dodoe::rendering_pipeline_utils
