// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/core/math/math.h"

namespace dodoe::baseline {

    inline Vector3f SrgbToLinear(const Vector3f& color) {
        Vector3f result;
        for (UInt32 i = 0; i < 3u; ++i) {
            const Float c = color[static_cast<Size_t>(i)];
            result[static_cast<Size_t>(i)] = c <= 0.04045f
                ? c / 12.92f
                : Math::Pow((c + 0.055f) / 1.055f, 2.4f);
        }
        return result;
    }

    inline Vector3f LinearToSrgb(const Vector3f& color) {
        Vector3f result;
        for (UInt32 i = 0; i < 3u; ++i) {
            const Float c = Math::Max(color[static_cast<Size_t>(i)], 0.0f);
            result[static_cast<Size_t>(i)] = c <= 0.0031308f
                ? c * 12.92f
                : 1.055f * Math::Pow(c, 1.0f / 2.4f) - 0.055f;
        }
        return result;
    }

    inline Float LinearToSrgbChannel(Float c) {
        c = Math::Max(c, 0.0f);
        return c <= 0.0031308f ? c * 12.92f : 1.055f * Math::Pow(c, 1.0f / 2.4f) - 0.055f;
    }

    inline Matrix4f MakeReversedZProjection(const Matrix4f& projection) {
        Matrix4f result = projection;
        for (UInt32 i = 0; i < 4u; ++i) {
            result[static_cast<Size_t>(i)][2] = result[static_cast<Size_t>(i)][3] - result[static_cast<Size_t>(i)][2];
        }
        return result;
    }

    inline Bool DetectCameraCut(const Matrix4f& previous_view_projection, const Matrix4f& view_projection) {
        Float max_diff = 0.0f;
        for (UInt32 i = 0; i < 4u; ++i) {
            for (UInt32 j = 0; j < 4u; ++j) {
                max_diff = Math::Max(max_diff,
                    Math::Abs(previous_view_projection[static_cast<Size_t>(i)][static_cast<Size_t>(j)] -
                              view_projection[static_cast<Size_t>(i)][static_cast<Size_t>(j)]));
            }
        }
        return max_diff > 2.0f;
    }

    inline Float ExposureKey() { return 0.18f; }

} // namespace dodoe::baseline
