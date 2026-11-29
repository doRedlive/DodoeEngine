// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/service/reference/baseline_pass.h"
#include "runtime/service/reference/baseline_frame_context.h"
#include "runtime/service/reference/baseline_fullscreen_pass.h"

namespace dodoe {

    class RenderView;

    class BaselineOutlinePass final : public BaselineRenderPass {
        BaselineFullscreenPass m_pass{};

    public:
        Bool initialize(const BaselinePassContext& context) override;
        void shutdown() override;

        void ensurePipeline(const cutie::FramebufferInfo& framebuffer_info);
        void render(const BaselineFrameContext& frame, const GfxViewportState& viewport_state);
    };

} // namespace dodoe
