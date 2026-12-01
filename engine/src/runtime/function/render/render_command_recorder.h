// do@Redlive

#pragma once

#include "dopch.h"

#include "render_command.h"
#include "render_settings.h"

namespace dodoe {

    class DODOE_API RenderCommandRecorder {
    public:
        void initialize(RenderingPipelineType pipeline, Bool baseline);

        void recordResourceCommand(ResourceCommand&& cmd);
        void recordSceneCommand(SceneCommand&& cmd);
        void recordRenderPath(Bool baseline, RenderingPipelineType pipeline);

        void collectInto(RenderFramePacket& packet);

        [[nodiscard]] const RenderPathCommand& requestedRenderPath() const { return m_render_path; }

        void clear();

    private:
        std::mutex m_mutex{};
        RenderFramePacket m_pending{};
        RenderPathCommand m_render_path{};
    };

} // namespace dodoe
