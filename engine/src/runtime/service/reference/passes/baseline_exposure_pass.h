// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/service/reference/baseline_pass.h"
#include "runtime/service/reference/baseline_frame_context.h"
#include "runtime/service/reference/baseline_fullscreen_pass.h"

namespace dodoe {

    class BaselineExposurePass final : public BaselineRenderPass {
        BaselineFullscreenPass m_downsample{};
        BaselineFullscreenPass m_adapt{};

    public:
        Bool initialize(const BaselinePassContext& context) override;
        void shutdown() override;

        void ensurePipelines();
        void render(const BaselineFrameContext& frame, const GfxTextureHandle& hdr_input);
    };

} // namespace dodoe
