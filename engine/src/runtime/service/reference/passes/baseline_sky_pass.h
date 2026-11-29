// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/service/reference/baseline_pass.h"
#include "runtime/service/reference/baseline_frame_context.h"
#include "runtime/service/reference/baseline_fullscreen_pass.h"

namespace dodoe {

    class RenderView;

    class BaselineSkyPass final : public BaselineRenderPass {
        BaselineFullscreenPass m_pass{};

    public:
        Bool initialize(const BaselinePassContext& context) override;
        void shutdown() override;

        void ensurePipeline(const cutie::FramebufferInfo& framebuffer_info);
        void render(const BaselineFrameContext& frame, RenderView& view,
                    const GfxViewportState& viewport_state, const GfxTextureHandle& skybox);
    };

} // namespace dodoe
