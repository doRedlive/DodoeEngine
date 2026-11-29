// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/service/reference/baseline_pass.h"
#include "runtime/service/reference/baseline_frame_context.h"
#include "runtime/service/reference/baseline_fullscreen_pass.h"

namespace dodoe {

    class RenderView;

    class BaselineTemporalAAPass final : public BaselineRenderPass {
        BaselineFullscreenPass m_pass{};
        BaselineFullscreenPass m_depth_copy{};

        GfxDeviceHandle m_device{};
        const ShaderLibrary* m_shader_library{nullptr};
        GfxTextureHandle m_prev_depth[2]{};
        GfxFramebufferHandle m_prev_depth_framebuffer[2]{};
        Vector2i m_prev_depth_extent{0, 0};
        UInt32 m_prev_depth_index{0};
        Vector2f m_prev_jitter_uv{0.0f, 0.0f};
        Bool m_has_prev_frame{false};

    public:
        Bool initialize(const BaselinePassContext& context) override;
        void shutdown() override;

        void ensurePipelines(const cutie::FramebufferInfo& framebuffer_info);
        void render(const BaselineFrameContext& frame, RenderView& view,
                    const GfxViewportState& viewport_state, const GfxTextureHandle& scene_color);

    private:
        void ensurePrevDepthTargets(const Vector2i& extent);
    };

} // namespace dodoe
