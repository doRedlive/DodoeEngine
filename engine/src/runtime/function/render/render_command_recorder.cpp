// do@Redlive

#include "render_command_recorder.h"

#include <mutex>

namespace dodoe {

    void RenderCommandRecorder::initialize(const RenderingPipelineType pipeline, const Bool baseline) {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_render_path.valid = true;
        m_render_path.pipeline = pipeline;
        m_render_path.baseline = baseline;
    }

    void RenderCommandRecorder::recordResourceCommand(ResourceCommand&& cmd) {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_pending.resource_commands.push_back(std::move(cmd));
    }

    void RenderCommandRecorder::recordSceneCommand(SceneCommand&& cmd) {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_pending.scene_commands.push_back(std::move(cmd));
    }

    void RenderCommandRecorder::recordRenderPath(const Bool baseline, const RenderingPipelineType pipeline) {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_pending.render_path.valid = true;
        m_pending.render_path.baseline = baseline;
        m_pending.render_path.pipeline = pipeline;
        m_render_path = m_pending.render_path;
    }

    void RenderCommandRecorder::collectInto(RenderFramePacket& packet) {
        std::lock_guard<std::mutex> lock(m_mutex);
        packet.resource_commands = std::move(m_pending.resource_commands);
        packet.scene_commands = std::move(m_pending.scene_commands);
        packet.render_path = m_pending.render_path;
        m_pending.resource_commands.clear();
        m_pending.scene_commands.clear();
        m_pending.render_path = {};
    }

    void RenderCommandRecorder::clear() {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_pending.resource_commands.clear();
        m_pending.scene_commands.clear();
        m_pending.render_path = {};
    }

} // namespace dodoe
