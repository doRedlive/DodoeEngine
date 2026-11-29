// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/service/reference/baseline_pass.h"
#include "runtime/service/reference/baseline_frame_context.h"
#include "runtime/service/reference/baseline_fullscreen_pass.h"

namespace dodoe {

    class RenderView;

    class BaselinePostProcessPass final : public BaselineRenderPass {
        BaselineFullscreenPass m_tone_map{};

    public:
        Bool initialize(const BaselinePassContext& context) override;
        void shutdown() override;

        void ensurePipelines(const cutie::FramebufferInfo& framebuffer_info);
        void render(const BaselineFrameContext& frame, RenderView& view,
                    const GfxViewportState& viewport_state,
                    const GfxTextureHandle& hdr_color, const GfxTextureHandle& exposure_state);
    };

} // namespace dodoe
