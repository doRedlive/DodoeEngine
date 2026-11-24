// do@Redlive
// Knight!

#include "render_system.h"

#include "render_settings.h"
#include "runtime/core/memory/memory.h"
#include "runtime/function/graphics/draw_command_list.h"
#include "runtime/core/thread/render_thread.h"
#include "runtime/core/context/system_context.h"
#include "runtime/function/time/time_system.h"
#include "runtime/function/render/render_service/submission_executor.h"
#include "render_frame/frame_telemetry.h"
#if defined(DODOE_DEBUG_ENABLED) && defined(DODOE_IMGUI_ENABLED)
#include "runtime/function/ui/imgui/imgui_builder.h"
#include "runtime/function/ui/imgui/imgui_viewport_renderer.h"
#endif//DODOE_DEBUG_ENABLED && DODOE_IMGUI_ENABLED

namespace dodoe {

    Bool RenderSystem::initialize(const RenderSystemCreateInfo& info) {
        DO_PROFILE_SCOPE_CATEGORY("RenderSystem::initialize", "startup");
        m_window_manager = info.window_manager;

        auto window = m_window_manager->getWindow();
        auto backend_api = RenderSettings::GetRenderBackendApiType();
        DO_INFO("Render Backend API is {}.", RenderSettings::GetRenderBackendApiTypeStr());
        m_view_manager = RenderViewManager::Create({m_window_manager, RenderSettings::IsCreateDefaultViewTarget()});

        const bool enable_validation =
#ifdef DODOE_DEBUG_ENABLED
            true;
#else
            false;
#endif//DODOE_DEBUG_ENABLED
        Vector2i init_pixel = window->getPixelSize();
        if (window->isHostMode()) {
            init_pixel.x = std::max(init_pixel.x, 1);
            init_pixel.y = std::max(init_pixel.y, 1);
        }
        m_gfx = GfxContext::Create({window->getNativeWindow(), backend_api, enable_validation,
            RenderSettings::GetFeatureSettings(), window->isHostMode() ? window->getNativeHandle() : nullptr,
            static_cast<UInt32>(init_pixel.x), static_cast<UInt32>(init_pixel.y)});
        GDrawCommandList.setDevice(*m_gfx);

        m_frame_scheduler = RenderFrameScheduler::Create({m_gfx->getDevice()});
        m_shared_render_service = SharedRenderService::Create({m_gfx.get()});
        m_render_scene = RenderScene::Create({m_shared_render_service.get()});
        m_render_pipeline = RenderPipeline::Create({
            std::thread::hardware_concurrency(),
            m_gfx.get(),
            m_shared_render_service.get()
        });
        const Bool initialized = m_render_scene && m_shared_render_service && m_render_pipeline && m_frame_scheduler;
        DO_INFO("Initialization {}.", initialized ? "completed" : "failed");
        if (!initialized) return false;
        setupRenderThreading();
        return true;
    }

    void RenderSystem::shutdown() {
        DO_PROFILE_SCOPE_CATEGORY("RenderSystem::shutdown", "shutdown");
        DO_PROFILE_MARK("RenderSystem::shutdown.stopRenderThread", "shutdown");
        if (m_render_thread) {
            m_render_thread->stop();
            m_render_thread.reset();
        }
        (void)acquireApplicationGraphicsContext();
        DO_PROFILE_MARK("RenderSystem::shutdown.releaseQueues", "shutdown");
        RenderFramePacket leftover_packet;
        while (m_frame_packet_queue.tryPop(leftover_packet)) {
        }
        m_frame_packet_queue.close();
        {
            std::lock_guard<std::mutex> lock(m_record_mutex);
            m_recording_packet.resource_commands.clear();
            m_recording_packet.scene_commands.clear();
        }
        m_gfx->waitForIdle();
        m_retired_command_lists.clear();
        m_pending_resource_commands.beginFrame();
        RenderPipeline::Destroy(m_render_pipeline);
        RenderFrameScheduler::Destroy(m_frame_scheduler);
        RenderScene::Destroy(m_render_scene);
        SharedRenderService::Destroy(m_shared_render_service);
        m_gfx->waitForIdle();
        m_gfx->clearGarbage();
        GfxContext::Destroy(m_gfx);
        RenderViewManager::Destroy(m_view_manager);
        DO_INFO("Shutdown completed.");
    }

    void RenderSystem::stopRenderThread() {
        DO_PROFILE_SCOPE_CATEGORY("RenderSystem::stopRenderThread", "shutdown");
        if (m_render_thread) {
            m_render_thread->stop();
        }
    }

    void RenderSystem::enqueueResourceCommand(ResourceCommand&& cmd) {
        std::lock_guard<std::mutex> lock(m_record_mutex);
        m_recording_packet.resource_commands.push_back(std::move(cmd));
    }

    void RenderSystem::enqueueSceneCommand(SceneCommand&& cmd) {
        std::lock_guard<std::mutex> lock(m_record_mutex);
        m_recording_packet.scene_commands.push_back(std::move(cmd));
    }

    Bool RenderSystem::acquireApplicationGraphicsContext() {
        DO_PROFILE_SCOPE_CATEGORY("RenderSystem::acquireApplicationGraphicsContext", "synchronization");
        return m_gfx->acquireOpenGLContext();
    }

    void RenderSystem::releaseApplicationGraphicsContext() {
        DO_PROFILE_SCOPE_CATEGORY("RenderSystem::releaseApplicationGraphicsContext", "synchronization");
        m_gfx->releaseOpenGLContext();
    }

    Bool RenderSystem::beginMainThreadFrame() {
        return true;
    }

    void RenderSystem::submitFrame() {
        DO_PROFILE_SCOPE_CATEGORY("RenderSystem::submitFrame", "frame");
        if (!m_render_thread) return;
#if defined(DODOE_DEBUG_ENABLED) && defined(DODOE_IMGUI_ENABLED)
        if (!RenderSettings::IsEnableBaselineRender()) {
            ImGuiBuilder::RenderPlatformWindows();
        }
#endif//DODOE_DEBUG_ENABLED && DODOE_IMGUI_ENABLED

        FrameCommand frame_command{};
        if (auto window = m_window_manager->getWindow()) {
            frame_command.window_size = Vector2i(window->getWidth(), window->getHeight());
            frame_command.pixel_size = window->getPixelSize();
        }
        if (auto* time_sys = GetTimeSystem()) {
            frame_command.frame_time = time_sys->getCurrentTime();
            frame_command.frame_delta = time_sys->getDeltaTime();
        }
        for (auto& target : m_view_manager->getTargets()) {
            auto* cam = target->getCamera();
            FrameCommandTargetView entry{};
            entry.target = target.get();
            entry.view = cam ? cam->getView() : Matrix4f(1.0f);
            entry.proj = cam ? cam->getProj() : Matrix4f(1.0f);
            entry.background = cam ? cam->getBackground() : Vector4f(0.0f, 0.0f, 0.0f, 1.0f);
#ifdef DODOE_EDITOR_ENABLED
            entry.show_editor = cam && cam->isEditorCamera();
#endif//DODOE_EDITOR_ENABLED
            frame_command.targets.push_back(std::move(entry));
        }

        RenderFramePacket packet{};
        packet.frame = std::move(frame_command);
#if defined(DODOE_DEBUG_ENABLED) && defined(DODOE_IMGUI_ENABLED)
        if (!RenderSettings::IsEnableBaselineRender()) {
            packet.imgui = ImGuiBuilder::TakeRenderPacket();
            packet.viewport_packets = ImGuiBuilder::TakeViewportPackets();
        }
#endif
        {
            std::lock_guard<std::mutex> lock(m_record_mutex);
            packet.resource_commands = std::move(m_recording_packet.resource_commands);
            packet.scene_commands = std::move(m_recording_packet.scene_commands);
            m_recording_packet.resource_commands.clear();
            m_recording_packet.scene_commands.clear();
        }
        m_frame_packet_queue.push(std::move(packet));

        if (RenderSettings::IsSingleThread()) {
            m_render_thread->executeFrameOnce();
        } else {
            m_render_thread->submitFrame();
        }
    }

    void RenderSystem::setupRenderThreading() {
        DO_PROFILE_SCOPE_CATEGORY("RenderSystem::setupRenderThreading", "startup");
        if (RenderSettings::IsSingleThread()) {
            m_render_thread = create_scope<RenderThread>(RenderFrameTask([this] {
                renderFrame();
            }));
            m_render_thread->start(false);
            DO_INFO("Single-thread rendering initialized.");
            return;
        }

        releaseApplicationGraphicsContext();
        m_render_thread = create_scope<RenderThread>(RenderFrameTask([this] {
            renderFrameOnRenderThread();
        }), RenderFrameTask([this] {
            releaseApplicationGraphicsContext();
            m_context_acquired = false;
        }));
        m_render_thread->start(true);
        DO_INFO("Dual-thread rendering initialized.");
    }

    void RenderSystem::renderFrameOnRenderThread() {
        DO_PROFILE_SCOPE_CATEGORY("RenderSystem::renderFrameOnRenderThread", "frame");
        if (!m_context_acquired) {
            if (!acquireApplicationGraphicsContext()) {
                DO_ERROR("RenderSystem failed to acquire graphics context for render thread.");
                return;
            }
            m_context_acquired = true;
        }
        renderFrame();
    }

    void RenderSystem::renderFrame() {
        DO_PROFILE_SCOPE_CATEGORY("RenderSystem::renderFrame", "frame");
        GfxRenderScope render_scope;
        releaseCompletedCommandLists();
        Memory::ResetFrame();
        RenderFrameCounters::Self().reset();

        RenderFramePacket packet;
        if (!m_frame_packet_queue.tryPop(packet)) {
            packet.frame = m_last_frame_command;
        } else {
            m_last_frame_command = packet.frame;
        }
#if defined(DODOE_DEBUG_ENABLED) && defined(DODOE_IMGUI_ENABLED)
        ImGuiBuilder::SetActiveRenderPacket(&packet.imgui);
#endif

        auto* gfx = m_gfx.get();
        auto* pipeline = m_render_pipeline.get();

        Vector2i cur_window = packet.frame.window_size;
        Vector2i cur_pixel  = packet.frame.pixel_size;

        if (cur_pixel.x <= 0 || cur_pixel.y <= 0) {
            return;
        }

        for (auto& entry : packet.frame.targets) {
            auto* target = entry.target;
            const auto& vp = target->getViewport();
            if (vp.getWindowSize().x != cur_window.x || vp.getWindowSize().y != cur_window.y ||
                vp.getPixelSize().x != cur_pixel.x || vp.getPixelSize().y != cur_pixel.y) {
                target->resize(cur_window, cur_pixel);
            }
        }

        const auto swapchain_extent = m_gfx->getSwapchainExtent2D();
        if (swapchain_extent.x != cur_pixel.x || swapchain_extent.y != cur_pixel.y) {
            DO_PROFILE_SCOPE_CATEGORY("RenderSystem::resizeTargets", "swapchain");
            m_gfx->waitForIdle();
            m_frame_scheduler->retireCompletedFrames();
            m_retired_command_lists.clear();
            m_shared_render_service->getFramebufferCache()->reset();
            m_shared_render_service->getBindingSetCache()->clear();
            m_frame_scheduler->resetTransientResources();
            if (!m_gfx->recreateSwapchain(static_cast<UInt32>(cur_pixel.x),
                                          static_cast<UInt32>(cur_pixel.y))) {
                DO_ERROR("RenderSystem failed to recreate swapchain on window resize.");
                return;
            }
            pipeline->onResize(static_cast<UInt32>(cur_pixel.x),
                               static_cast<UInt32>(cur_pixel.y));
            m_gfx->clearGarbage();
        }

        for (auto& entry : packet.frame.targets) {
            entry.target->clearGeometryDirty();
        }

        auto* scene = m_render_scene.get();

        {
            DO_PROFILE_SCOPE_CATEGORY("RenderSystem::realizeResourceCommands", "render-command");
            for (auto& cmd : packet.resource_commands) {
                realizeResourceCommand(cmd);
            }
        }

        const auto pipeline_type = RenderSettings::GetRenderingPipelineType();
        const Bool defer_uploads_to_frame = !RenderSettings::IsEnableBaselineRender() &&
            (pipeline_type == RenderingPipelineType::Only2D || pipeline_type == RenderingPipelineType::OnlyGUI);
        if (!defer_uploads_to_frame) {
            DO_PROFILE_SCOPE_CATEGORY("RenderSystem::executeDeferredCommands", "render-command");
            auto pending = GDrawCommandList.detachRecordedCommands();
            if (!pending.isEmpty() || !pending.getRealizePlan().empty()) {
                auto& gfx_cmd = m_gfx->getCommandList();
                gfx_cmd->open();
                SubmissionExecutor::prepareAndReplay(pending, m_gfx->getDevice(), *gfx_cmd);
                gfx_cmd->close();
                m_gfx->getDevice()->executeCommandList(gfx_cmd);
            }
            retireCommandList(std::move(pending));
        }

        {
            DO_PROFILE_SCOPE_CATEGORY("RenderSystem::applySceneCommands", "render-command");
            for (auto& cmd : packet.scene_commands) {
                applySceneCommand(*scene, cmd);
            }
        }

        UInt32 image_index = 0;
        if (!m_gfx->acquireNextSwapchainImage(image_index)) {
            return;
        }
        DO_PROFILE_MARK("RenderSystem::renderFrame.swapchainAcquired", "swapchain");
#ifdef DODOE_PERF_ENABLED
        const UInt64 render_frame_start_us = TimeSystem::GetSteadyTimeUs();
#endif//DODOE_PERF_ENABLED

        auto frame_ctx = m_frame_scheduler->beginFrame(image_index);
        {
            DO_PROFILE_SCOPE_CATEGORY("RenderSystem::processDeferredDeletions", "frame");
            if (const auto completed = m_frame_scheduler->getCompletedFrame()) {
                m_shared_render_service->processDeferredDeletions(*completed);
            }
        }
        DO_PROFILE_SCOPE_CATEGORY("RenderSystem::buildFrame", "frame");

        const Float frame_time = packet.frame.frame_time;
        const Float frame_delta = packet.frame.frame_delta;

        frame_ctx.command_list->setDevice(m_gfx->getDevice());
        if (defer_uploads_to_frame) {
            // Keep one-shot uploads until they have actually been submitted.
            // A failed frame must not discard texture initialization data.
            m_pending_resource_commands.setDevice(m_gfx->getDevice());
            m_pending_resource_commands.append(GDrawCommandList.detachRecordedCommands());
        }
        {
            DO_PROFILE_SCOPE_CATEGORY("RenderSystem::sceneFlush", "frame");
            if (RenderSettings::IsEnableBaselineRender() && RenderSettings::IsGpuDrivenSupported()) {
                DrawCommandList upload_list;
                upload_list.setDevice(*m_gfx);
                scene->flushUpdates(upload_list);
                auto& upload_cmd = m_gfx->getCommandList();
                upload_cmd->open();
                SubmissionExecutor::prepareAndReplay(upload_list, m_gfx->getDevice(), *upload_cmd);
                upload_cmd->close();
                m_gfx->getDevice()->executeCommandList(upload_cmd);
                retireCommandList(std::move(upload_list));
            } else {
                scene->flushUpdates(*frame_ctx.command_list);
            }
            m_shared_render_service->getMaterialSystem()->prepare();
        }
        DO_PROFILE_MARK("RenderSystem::renderFrame.sceneFlushed", "frame");

        {
            DO_PROFILE_SCOPE_CATEGORY("RenderSystem::pipelineRender", "frame");
            DO_PROFILE_MARK("RenderSystem::renderFrame.renderViewTargets", "frame");
            if (RenderSettings::IsEnableBaselineRender()) {
                static Bool s_baseline_branch_logged = false;
                if (!s_baseline_branch_logged) {
                    s_baseline_branch_logged = true;
                    DO_INFO("RenderSystem: baseline branch active, hook_valid={}",
                        static_cast<bool>(m_baseline_renderer_hook));
                }
                if (m_baseline_renderer_hook) {
                    for (auto& entry : packet.frame.targets) {
                        auto* target = entry.target;
                        auto family = target->getViewport().buildViewFamily(*scene, frame_time, frame_delta, entry.view, entry.proj, false, entry.background);
                        family.buildVisiblePrimitives(*scene);
                        m_baseline_renderer_hook(*gfx, frame_ctx.swapchain_image_index, family, *scene);
                    }
                }
            } else {
                for (auto& entry : packet.frame.targets) {
                    auto* target = entry.target;
                    Bool show_editor = entry.show_editor;
                    auto family = target->getViewport().buildViewFamily(*scene, frame_time, frame_delta, entry.view, entry.proj, show_editor, entry.background);
                    pipeline->render(
                        family, *scene, frame_ctx.swapchain_image_index, *frame_ctx.command_list,
                        frame_ctx.staging, frame_ctx.transient_resource_pool);
                }
            }
        }

        {
            DO_PROFILE_SCOPE_CATEGORY("RenderSystem::submitGfxCommands", "frame");
            auto& gfx_cmd = m_gfx->getCommandList();
            auto gfx_device = m_gfx->getDevice();
            if (defer_uploads_to_frame)
                m_pending_resource_commands.append(GDrawCommandList.detachRecordedCommands());
            const Bool uploads_ready = !defer_uploads_to_frame ||
                SubmissionExecutor::prepareResources(m_pending_resource_commands, gfx_device);
            const Bool frame_ready = uploads_ready &&
                SubmissionExecutor::prepareResources(*frame_ctx.command_list, gfx_device);
            if (!m_gpu_frame_queries[0]) {
                m_gpu_frame_queries[0] = gfx_device->createTimerQuery();
                m_gpu_frame_queries[1] = gfx_device->createTimerQuery();
            }
            cutie::ITimerQuery* write_query = m_gpu_frame_queries[m_gpu_frame_query_slot].Get();
            cutie::ITimerQuery* read_query = m_gpu_frame_queries[m_gpu_frame_query_slot ^ 1].Get();
            Bool measured = write_query && read_query;
            if (measured && m_gpu_frame_ms_valid) {
                if (gfx_device->pollTimerQuery(read_query)) {
                    m_last_gpu_frame_ms = gfx_device->getTimerQueryTime(read_query) * 1000.0f;
                    gfx_device->resetTimerQuery(read_query);
                } else {
                    measured = false;
                }
            }
            gfx_cmd->open();
            if (measured) {
                gfx_cmd->beginTimerQuery(write_query);
            }
            if (defer_uploads_to_frame && uploads_ready) {
                SubmissionExecutor::replay(m_pending_resource_commands, *gfx_cmd);
            }
            if (frame_ready) {
                SubmissionExecutor::replay(*frame_ctx.command_list, *gfx_cmd);
            } else {
                DO_ERROR("RenderSystem: skipped frame draws because resource preparation failed");
            }
            if (measured) {
                gfx_cmd->endTimerQuery(write_query);
                m_gpu_frame_query_slot ^= 1;
                m_gpu_frame_ms_valid = true;
            }
            gfx_cmd->close();
            gfx_device->executeCommandList(gfx_cmd);
            if (defer_uploads_to_frame && uploads_ready) {
                retireCommandList(m_pending_resource_commands.detachRecordedCommands());
            }
        }
        gfx->getDevice()->setEventQuery(frame_ctx.completion_query, GfxCommandQueue::Graphics);
        DO_PROFILE_MARK("RenderSystem::renderFrame.commandsSubmitted", "frame");
        if (!m_gfx->presentSwapchainImage(frame_ctx.swapchain_image_index)) {
            DO_ERROR("RenderSystem failed to present swapchain image {}", frame_ctx.swapchain_image_index);
        }
        m_gfx->clearGarbage();

#ifdef DODOE_PERF_ENABLED
        {
            const UInt64 render_frame_end_us = TimeSystem::GetSteadyTimeUs();
            const auto& counters = RenderFrameCounters::Self();
            FrameTelemetry telemetry{};
            telemetry.frame_number = frame_ctx.frame_number;
            telemetry.delta_time_ms = frame_delta * 1000.0f;
            telemetry.render_thread_ms =
                static_cast<Float>(render_frame_end_us - render_frame_start_us) / 1000.0f;
            telemetry.draw_call_count = static_cast<UInt32>(counters.getDrawCalls());
            telemetry.indirect_draw_call_count = static_cast<UInt32>(counters.getIndirectDrawCalls());
            telemetry.dispatch_count = static_cast<UInt32>(counters.getDispatches());
            telemetry.barrier_count = static_cast<UInt32>(counters.getBarriers());
            telemetry.drawn_instance_count = counters.getDrawnInstances();
            telemetry.pending_deletion_count = 0;
            telemetry.gpu_frame_ms = m_last_gpu_frame_ms;
            m_frame_scheduler->recordTelemetry(telemetry);
        }
#endif

#if defined(DODOE_DEBUG_ENABLED) && defined(DODOE_IMGUI_ENABLED)
        if (!RenderSettings::IsEnableBaselineRender()) {
            for (auto& entry : packet.viewport_packets) {
                ImGuiViewportRenderer::RenderWindowOnRenderThread(entry.viewport, entry.packet);
            }
            m_gfx->acquireOpenGLContext();
        }
#endif//DODOE_DEBUG_ENABLED && DODOE_IMGUI_ENABLED
    }

    void RenderSystem::realizeResourceCommand(ResourceCommand& cmd) {
        switch (cmd.type) {
        case ResourceCommandType::CreateTexture:
            if (auto* texture_manager = m_shared_render_service->getTextureManager()) {
                (void)texture_manager->realizeTexture(cmd);
            }
            break;
        case ResourceCommandType::CreateBuffer:
            if (cmd.buffer) {
                GDrawCommandList.requestRealize(cmd.buffer);
                if (!cmd.resource_data.empty()) {
                    GDrawCommandList.writeBuffer(cmd.buffer, cmd.resource_data.data(), cmd.resource_data.size(), 0);
                }
            }
            break;
        default:
            break;
        }
    }

    void RenderSystem::applySceneCommand(RenderScene& scene, SceneCommand& cmd) {
        switch (cmd.type) {
        case SceneCommandType::AddPrimitive:
            scene.addPrimitive(std::move(cmd.primitive));
            break;
        case SceneCommandType::RemovePrimitive:
            scene.removePrimitive(cmd.id);
            break;
        case SceneCommandType::UpdatePrimitiveTransform:
            scene.updatePrimitiveTransform(cmd.id, cmd.transform);
            break;
        case SceneCommandType::AddLight:
            scene.addLightSceneInfo(std::move(cmd.light));
            break;
        case SceneCommandType::RemoveLight:
            scene.removeLightSceneInfo(cmd.id);
            break;
        case SceneCommandType::UpdateLightTransform:
            scene.updateLightSceneInfoTransform(cmd.id, cmd.transform);
            break;
        case SceneCommandType::AddSprite:
            scene.addSprite(std::move(cmd.sprite));
            break;
        case SceneCommandType::RemoveSprite:
            scene.removeSprite(cmd.id);
            break;
        case SceneCommandType::UpdateSpriteTransform:
            scene.updateSpriteTransform(cmd.id, cmd.transform);
            break;
        case SceneCommandType::SubmitUIBatch:
            scene.submitUIInstances(std::move(cmd.ui_scene_infos));
            break;
        case SceneCommandType::UpdateSkinning:
            scene.updateSkinning(std::move(cmd.skinning_matrices));
            break;
        default:
            break;
        }
    }

    void RenderSystem::retireCommandList(DrawCommandList&& list) {
        if (list.isEmpty() && list.getRealizePlan().empty()) {
            return;
        }
        const auto device = m_gfx->getDevice();
        auto completion = device->createEventQuery();
        if (!completion) {
            device->waitForIdle();
            return;
        }
        device->setEventQuery(completion, GfxCommandQueue::Graphics);
        m_retired_command_lists.push_back({std::move(list), completion});
        releaseCompletedCommandLists();
    }

    void RenderSystem::releaseCompletedCommandLists() {
        const auto device = m_gfx->getDevice();
        while (!m_retired_command_lists.empty() &&
               device->pollEventQuery(m_retired_command_lists.front().completion)) {
            m_retired_command_lists.pop_front();
        }
    }

} // namespace dodoe
