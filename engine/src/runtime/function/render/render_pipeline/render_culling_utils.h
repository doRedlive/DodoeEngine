// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/core/math/math.h"

#include <limits>

namespace dodoe::rendering_pipeline_utils {

    [[nodiscard]] inline StaticArray<Vector4f, 6> ExtractViewFrustumPlanes(const Matrix4f& view_projection) {
        StaticArray<Vector4f, 6> planes{};
        const Matrix4f transposed = Math::Transpose(view_projection);
        planes[0] = transposed[3] + transposed[0];
        planes[1] = transposed[3] - transposed[0];
        planes[2] = transposed[3] + transposed[1];
        planes[3] = transposed[3] - transposed[1];
        planes[4] = transposed[3] + transposed[2];
        planes[5] = transposed[3] - transposed[2];

        for (auto& plane : planes) {
            const Float length = Math::Length(Vector3f(plane));
            if (length > std::numeric_limits<Float>::epsilon()) {
                plane /= length;
            }
        }
        return planes;
    }

    [[nodiscard]] inline StaticArray<Vector4f, 6> ExtractViewFrustumPlanesZO(
        const Matrix4f& view_projection) {
        const Matrix4f transposed = Math::Transpose(view_projection);
        StaticArray<Vector4f, 6> planes{
            transposed[3] + transposed[0],
            transposed[3] - transposed[0],
            transposed[3] + transposed[1],
            transposed[3] - transposed[1],
            transposed[2],
            transposed[3] - transposed[2]};

        for (auto& plane : planes) {
            const Float length = Math::Length(Vector3f(plane));
            if (length > std::numeric_limits<Float>::epsilon()) {
                plane /= length;
            }
        }
        return planes;
    }

    [[nodiscard]] inline StaticArray<Vector4f, 6> ExpandFrustumDepthPlanes(
        const StaticArray<Vector4f, 6>& planes, const Float distance) {
        auto expanded = planes;
        expanded[4].w += distance;
        expanded[5].w += distance;
        return expanded;
    }

    [[nodiscard]] inline Bool IntersectsAABBFrustum(const StaticArray<Vector4f, 6>& frustum_planes,
                                                    const Vector3f& center, const Vector3f& extents) {
        for (const auto& plane : frustum_planes) {
            const Vector3f normal = Vector3f(plane);
            const Float radius = Math::Dot(Math::Abs(normal), extents);
            const Float distance = Math::Dot(normal, center) + plane.w;
            if (distance + radius < 0.0f) {
                return false;
            }
        }
        return true;
    }

} // namespace dodoe::rendering_pipeline_utils
