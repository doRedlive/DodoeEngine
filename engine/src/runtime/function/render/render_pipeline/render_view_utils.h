// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/function/graphics/gfx.h"
#include "runtime/function/render/render_view/render_view_family.h"
#include "runtime/core/math/math.h"

namespace dodoe::rendering_pipeline_utils {

    [[nodiscard]] inline Vector3f ExtractCameraPosition(const RenderView& view) {
        const Matrix4f inverse_view = Math::Inverse(view.getViewMatrix());
        return Vector3f(inverse_view[3]);
    }

    [[nodiscard]] inline Vector3f ExtractCameraDirection(const RenderView& view) {
        const Matrix4f inverse_view = Math::Inverse(view.getViewMatrix());
        return Math::Normalize(-Vector3f(inverse_view[2]));
    }

    [[nodiscard]] inline GfxViewportState BuildViewportState(const RenderView& view, const Vector2i& fallback_extent) {
        const auto viewport_rect = view.getViewportRect();
        const Float offset_x = static_cast<Float>(viewport_rect.x);
        const Float offset_y = static_cast<Float>(viewport_rect.y);
        const Float width = viewport_rect.z > 0 ? static_cast<Float>(viewport_rect.z) : static_cast<Float>(fallback_extent.x);
        const Float height = viewport_rect.w > 0 ? static_cast<Float>(viewport_rect.w) : static_cast<Float>(fallback_extent.y);
        return GfxViewportState().addViewportAndScissorRect(
            GfxViewport(offset_x, offset_x + width, offset_y, offset_y + height, 0.0f, 1.0f)
        );
    }

} // namespace dodoe::rendering_pipeline_utils
