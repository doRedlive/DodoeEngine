// do@Redlive

#pragma once

#include "dopch.h"

#include "render_command.h"
#include "render_settings.h"
#include "runtime/function/graphics/gfx_context.h"
#include "runtime/function/graphics/draw_command_list.h"
#include "runtime/function/render/render_command_recorder.h"
#include "runtime/function/render/render_frame/render_frame_scheduler.h"
#include "render_service/shared_render_service.h"
#include "render_view/render_view_manager.h"
#include "render_pipeline/render_pipeline.h"
#include "render_scene/render_scene.h"

#include "runtime/function/window/window_manager.h"
#include "runtime/core/container/spsc_queue.h"
#include "runtime/core/thread/render_thread.h"

#if defined(DODOE_DEBUG_ENABLED) && defined(DODOE_IMGUI_ENABLED)
#include "runtime/function/ui/imgui/imgui_builder.h"
#endif

namespace dodoe {

    class RenderViewFamily;

    struct RenderSystemCreateInfo {
        WindowManager* window_manager;
    };

    class RenderSystem : public Managed<RenderSystem, RenderSystemCreateInfo> {
        static constexpr Size_t kFramePacketQueueCapacity = 4;

        Scope<GfxContext> m_gfx{nullptr};
        Scope<RenderFrameScheduler> m_frame_scheduler{nullptr};
        Scope<RenderScene> m_render_scene{nullptr};
        Scope<RenderPipeline> m_render_pipeline{nullptr};
        Scope<RenderViewManager> m_view_manager{nullptr};
        Scope<SharedRenderService> m_shared_render_service{nullptr};
        Scope<RenderThread> m_render_thread{nullptr};
        Bool m_context_acquired{false};

        WindowManager* m_window_manager{nullptr};

        std::function<void(GfxContext&, UInt32, RenderViewFamily&, RenderScene&)> m_baseline_renderer_hook{nullptr};

        RenderCommandRecorder m_command_recorder{};

        SpscQueue<RenderFramePacket, kFramePacketQueueCapacity> m_frame_packet_queue;
        FrameCommand m_last_frame_command{};
        GfxTimerQuery m_gpu_frame_queries[2]{};
        UInt32 m_gpu_frame_query_slot{0};
        Float m_last_gpu_frame_ms{0.0f};
        Bool m_gpu_frame_ms_valid{false};
        struct RetiredCommandList {
            DrawCommandList commands{};
            GfxEventQueryHandle completion{};
        };
        std::deque<RetiredCommandList> m_retired_command_lists{};
        DrawCommandList m_pending_resource_commands{};

        friend class Managed<RenderSystem, RenderSystemCreateInfo>;
    public:
        [[nodiscard]] GfxContext* getGfx() const { return m_gfx.get(); }
        [[nodiscard]] RenderViewManager* getViewManager() const { return m_view_manager.get(); }
        [[nodiscard]] RenderPipeline* getRenderingPipeline() const { return m_render_pipeline.get(); }
        [[nodiscard]] RenderScene* getRenderScene() const { return m_render_scene.get(); }
        [[nodiscard]] SharedRenderService* getSharedRenderService() const { return m_shared_render_service.get(); }
        [[nodiscard]] RenderFrameScheduler* getFrameScheduler() const { return m_frame_scheduler.get(); }
        [[nodiscard]] const RenderPathCommand& getRenderPath() const { return m_command_recorder.requestedRenderPath(); }
        [[nodiscard]] RenderCommandRecorder& getCommandRecorder() { return m_command_recorder; }

        void stopRenderThread();
        void setBaselineRendererHook(std::function<void(GfxContext&, UInt32, RenderViewFamily&, RenderScene&)> hook);
        void stageResourceCommand(ResourceCommand& cmd);
        void applyRenderPathCommand(RenderPathCommand& cmd);
        void applySceneCommand(RenderScene& scene, SceneCommand& cmd);
        void retireCommandList(DrawCommandList&& list);
        void submitFrame();

    private:
        Bool initialize(const RenderSystemCreateInfo& info);
        void shutdown();
        void setupRenderThreading();

        [[nodiscard]] Bool acquireApplicationGraphicsContext();
        void releaseApplicationGraphicsContext();
        void renderFrameOnRenderThread();
        void renderFrame();
        void releaseCompletedCommandLists();

        void resolveFramePacket(RenderFramePacket& packet);
        Bool prepareRenderTargets(const RenderFramePacket& packet, Vector2i window_size, Vector2i pixel_size);
        Bool applyFrameCommands(RenderFramePacket& packet);
        FrameContext beginFrameSubmission(UInt32 image_index, Bool defer_uploads);
        void flushSceneUpdates(RenderScene& scene, FrameContext& frame_ctx);
        void renderViews(RenderFramePacket& packet, RenderScene& scene, FrameContext& frame_ctx);
        void submitFrameCommands(FrameContext& frame_ctx, Bool defer_uploads);
        void presentFrame(FrameContext& frame_ctx);
        void recordFrameTelemetry(const FrameContext& frame_ctx, Float frame_delta, UInt64 frame_start_us);
        void renderViewportOverlays(RenderFramePacket& packet);
    };

} // namespace dodoe
