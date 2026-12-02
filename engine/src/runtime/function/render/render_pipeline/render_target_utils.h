// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/function/graphics/gfx.h"
#include "runtime/function/render/render_graph/render_graph_resource.h"
#include "runtime/core/math/math.h"

namespace dodoe::rendering_pipeline_utils {

    [[nodiscard]] inline RenderGraphTextureDesc MakeSwapchainRT2D(
        const Vector2i& swapchain_extent,
        const GfxFormat format,
        const String& debug_name,
        const UInt32 sample_count = 1)
    {
        return MakeRenderTarget2D(
            static_cast<UInt32>(swapchain_extent.x),
            static_cast<UInt32>(swapchain_extent.y),
            format, debug_name, sample_count);
    }

    [[nodiscard]] inline RenderGraphTextureDesc MakeSwapchainDepth2D(
        const Vector2i& swapchain_extent,
        const GfxFormat format,
        const String& debug_name,
        const UInt32 sample_count = 1)
    {
        return MakeDepthTarget2D(
            static_cast<UInt32>(swapchain_extent.x),
            static_cast<UInt32>(swapchain_extent.y),
            format, debug_name, sample_count);
    }

} // namespace dodoe::rendering_pipeline_utils
