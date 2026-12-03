// do@Redlive

#include "baseline_renderer.h"

#include "baseline_debug_view.h"
#include "baseline_settings.h"

#include "runtime/function/render/render_view/render_view_family.h"
#include "runtime/function/render/render_view/render_view.h"
#include "runtime/function/render/render_scene/render_scene.h"
#include "runtime/function/render/render_pipeline/render_view_utils.h"
#include "runtime/function/render/render_settings.h"
#include "runtime/function/render/render_frame/frame_telemetry.h"
#if defined(DODOE_DEBUG_ENABLED) && defined(DODOE_IMGUI_ENABLED)
#include "runtime/service/debug/debug_imgui.h"
#endif

namespace dodoe {

    namespace {
        constexpr Float kReversedZClearDepth = 0.0f;
    }

    Bool BaselineRenderer::initialize(const BaselineRendererCreateInfo& info) {
        if (!info.device) {
            DO_ERROR("BaselineRenderer: device is null");
            return false;
        }
        m_context.device = info.device;
        m_context.shader_library = info.shader_library;
        m_context.shared_render_service = info.shared_render_service;
        m_context.command_list = info.device->createCommandList();
        if (!m_context.command_list) {
            DO_ERROR("BaselineRenderer: failed to create raw command list");
            return false;
        }

        GfxSamplerDesc sampler_desc;
        sampler_desc.setAllFilters(true)
            .setMaxAnisotropy(8.0f)
            .setAllAddressModes(GfxSamplerAddressMode::Clamp);
        m_context.sampler = info.device->createSampler(sampler_desc);

        m_mesh_drawer.initialize(m_context);
        m_gbuffer_pass = create_scope<BaselineGBufferPass>();
        m_lighting_pass = create_scope<BaselineLightingPass>();
        m_shadow_pass = create_scope<BaselineShadowPass>();
        m_sky_pass = create_scope<BaselineSkyPass>();
        m_sprite_pass = create_scope<BaselineSpritePass>();
        m_outline_pass = create_scope<BaselineOutlinePass>();
        m_temporal_aa_pass = create_scope<BaselineTemporalAAPass>();
        m_exposure_pass = create_scope<BaselineExposurePass>();
        m_post_process_pass = create_scope<BaselinePostProcessPass>();
        m_ui_pass = create_scope<BaselineUIPass>();
#if defined(DODOE_DEBUG_ENABLED) && defined(DODOE_IMGUI_ENABLED)
        m_imgui_pass = create_scope<BaselineImGuiPass>();
        m_pick_pass = create_scope<BaselinePickPass>();
#endif
        m_present_pass = create_scope<BaselinePresentPass>();

        BaselineRenderPass* passes[] = {
            m_gbuffer_pass.get(), m_lighting_pass.get(), m_shadow_pass.get(), m_sky_pass.get(),
            m_sprite_pass.get(), m_outline_pass.get(), m_temporal_aa_pass.get(), m_exposure_pass.get(),
            m_post_process_pass.get(), m_ui_pass.get(),
#if defined(DODOE_DEBUG_ENABLED) && defined(DODOE_IMGUI_ENABLED)
            m_imgui_pass.get(), m_pick_pass.get(),
#endif
            m_present_pass.get()};
        for (BaselineRenderPass* pass : passes) {
            if (!pass->initialize(m_context)) {
                return false;
            }
        }
        m_present_pass->setUIPass(m_ui_pass.get());
#if defined(DODOE_DEBUG_ENABLED) && defined(DODOE_IMGUI_ENABLED)
        m_present_pass->setImGuiPass(m_imgui_pass.get());
#endif
        DO_INFO("BaselineRenderer: initialized (UE-aligned deferred renderer)");
        return true;
    }

    void BaselineRenderer::shutdown() {
        if (m_context.device) {
            m_context.device->waitForIdle();
        }
        m_present_pass.reset();
        m_ui_pass.reset();
#if defined(DODOE_DEBUG_ENABLED) && defined(DODOE_IMGUI_ENABLED)
        m_pick_pass.reset();
        m_imgui_pass.reset();
#endif
        m_post_process_pass.reset();
        m_exposure_pass.reset();
        m_temporal_aa_pass.reset();
        m_outline_pass.reset();
        m_sprite_pass.reset();
        m_sky_pass.reset();
        m_shadow_pass.reset();
        m_lighting_pass.reset();
        m_gbuffer_pass.reset();
        m_mesh_drawer.shutdown();
        m_textures.release();
        m_lights = BaselineFrameLights{};
        m_temporal.reset();
        m_targets_recreated = false;
        m_temporal_aa_was_active = false;
        m_context = BaselinePassContext{};
    }

    void BaselineRenderer::transition(const GfxTextureHandle& texture, GfxResourceStates state) {
        m_context.command_list->setTextureState(texture->getRHI(), GfxAllSubresources, state);
    }

    void BaselineRenderer::flushBarriers() {
        RenderFrameCounters::Self().addBarrier();
        m_context.command_list->commitBarriers();
    }

    GfxTextureHandle BaselineRenderer::ResolvePresentColor() const {
        switch (GetBaselineDebugView()) {
        case BaselineDebugView::SceneColor:
            return m_textures.getSceneColor();
        case BaselineDebugView::TaaOutput:
            return m_textures.getTemporalAAHistoryWrite();
        case BaselineDebugView::ToneMap:
            return m_textures.getToneMapColor();
        case BaselineDebugView::GBufferA:
            return m_textures.getGbufferA();
        case BaselineDebugView::GBufferB:
            return m_textures.getGbufferB();
        case BaselineDebugView::GBufferC:
            return m_textures.getGbufferC();
        case BaselineDebugView::GBufferD:
            return m_textures.getGbufferD();
        case BaselineDebugView::Velocity:
            return m_textures.getVelocity();
        case BaselineDebugView::Depth:
            return m_textures.getDepth();
        case BaselineDebugView::ShadowMap:
            for (const auto& shadow_map : m_lights.shadow_maps) {
                if (shadow_map && shadow_map->isGpuReady()) {
                    return shadow_map;
                }
            }
            return m_textures.getToneMapColor();
        case BaselineDebugView::ExposureState:
            return m_textures.getExposureStateWrite();
        case BaselineDebugView::Off:
        default:
            break;
        }
        return m_textures.getToneMapColor();
    }

    Bool BaselineRenderer::beginFrame(GfxContext& gfx, UInt32 swapchain_image_index, RenderViewFamily& view_family) {
        (void)view_family;
        const auto framebuffer = gfx.getSwapchainFramebuffer(swapchain_image_index);
        if (!framebuffer || !framebuffer->isGpuReady()) {
            DO_ERROR("BaselineRenderer: swapchain framebuffer is unavailable, index={}", swapchain_image_index);
            return false;
        }
        const auto extent = gfx.getSwapchainExtent2D();
        if (!m_textures.matches(extent)) {
            if (!m_textures.create(m_context.device, extent)) {
                DO_ERROR("BaselineRenderer: failed to create scene textures for {}x{}", extent.x, extent.y);
                return false;
            }
            m_targets_recreated = true;
            m_temporal.reset();
        }

        ensurePipelines(framebuffer->getFramebufferInfo().getRHI());
#if defined(DODOE_DEBUG_ENABLED) && defined(DODOE_IMGUI_ENABLED)
        Int32 pick_x = -1;
        Int32 pick_y = -1;
        if (DebugImGui::ConsumePickRequest(pick_x, pick_y)) {
            m_pick_pass->requestPick(pick_x, pick_y);
        }
#endif
        m_context.command_list->open();
        return true;
    }

    void BaselineRenderer::ensurePipelines(const cutie::FramebufferInfo& swapchain_framebuffer_info) {
        const auto& textures = m_textures;
        m_gbuffer_pass->ensurePipeline(textures.getGbufferFramebufferInfo());
        m_lighting_pass->ensurePipeline(textures.getSceneColorFramebufferInfo());
        m_shadow_pass->ensurePipeline();
        m_sky_pass->ensurePipeline(textures.getSceneColorFramebufferInfo());
        m_sprite_pass->ensurePipeline(textures.getSpriteFramebufferInfo());
        m_outline_pass->ensurePipeline(textures.getSceneColorFramebufferInfo());
        m_temporal_aa_pass->ensurePipelines(textures.getTemporalAAFramebufferInfo());
        m_exposure_pass->ensurePipelines();
        m_post_process_pass->ensurePipelines(textures.getLdrFramebufferInfo());
        m_ui_pass->ensurePipeline(swapchain_framebuffer_info);
#if defined(DODOE_DEBUG_ENABLED) && defined(DODOE_IMGUI_ENABLED)
        m_imgui_pass->ensurePipeline(swapchain_framebuffer_info);
        m_pick_pass->ensurePipeline(textures.getPickFramebufferInfo());
#endif
        m_present_pass->ensurePipeline(swapchain_framebuffer_info);
    }

    void BaselineRenderer::renderGBuffer(const BaselineFrameContext& frame, RenderView& view, RenderScene& scene,
                                         const GfxViewportState& viewport_state) {
        const auto& textures = *frame.textures;
        m_context.command_list->beginMarker("Baseline.GBuffer");
        transition(textures.getSceneColor(), GfxResourceStates::RenderTarget);
        transition(textures.getGbufferA(), GfxResourceStates::RenderTarget);
        transition(textures.getGbufferB(), GfxResourceStates::RenderTarget);
        transition(textures.getGbufferC(), GfxResourceStates::RenderTarget);
        transition(textures.getGbufferD(), GfxResourceStates::RenderTarget);
        transition(textures.getVelocity(), GfxResourceStates::RenderTarget);
        transition(textures.getDepth(), GfxResourceStates::DepthWrite);
        flushBarriers();

        GfxCommandListHandle command_list = frame.command_list;
        command_list->clearTextureFloat(textures.getSceneColor()->getRHI(), GfxAllSubresources, GfxColor(0.0f, 0.0f, 0.0f, 1.0f));
        command_list->clearTextureFloat(textures.getGbufferA()->getRHI(), GfxAllSubresources, GfxColor(0.5f, 0.5f, 1.0f, 1.0f));
        command_list->clearTextureFloat(textures.getGbufferB()->getRHI(), GfxAllSubresources, GfxColor(0.0f, 0.5f, 1.0f, 0.0f));
        command_list->clearTextureFloat(textures.getGbufferC()->getRHI(), GfxAllSubresources, GfxColor(0.0f, 0.0f, 0.0f, 1.0f));
        command_list->clearTextureFloat(textures.getGbufferD()->getRHI(), GfxAllSubresources, GfxColor(0.0f, 0.0f, 0.0f, 0.0f));
        command_list->clearTextureFloat(textures.getVelocity()->getRHI(), GfxAllSubresources, GfxColor(0.0f, 0.0f, 0.0f, 0.0f));
        command_list->clearDepthStencilTexture(textures.getDepth()->getRHI(), GfxAllSubresources,
            true, kReversedZClearDepth, false, 0);

        m_gbuffer_pass->render(frame, view, scene, viewport_state, textures.getGbufferFramebuffer(), m_mesh_drawer);
        m_context.command_list->endMarker();
    }

    void BaselineRenderer::renderLighting(const BaselineFrameContext& frame, RenderView& view, RenderScene& scene,
                                          const GfxViewportState& viewport_state) {
        const auto& textures = *frame.textures;
        m_context.command_list->beginMarker("Baseline.Shadow");
        const DynamicArray<BaselineShadowResult> shadows = m_shadow_pass->render(frame, view, scene, m_mesh_drawer);
        m_context.command_list->endMarker();

        BaselineLightList::build(view, scene, shadows, m_lights);

        m_context.command_list->beginMarker("Baseline.Lighting");
        transition(textures.getSceneColor(), GfxResourceStates::RenderTarget);
        transition(textures.getGbufferA(), GfxResourceStates::ShaderResource);
        transition(textures.getGbufferB(), GfxResourceStates::ShaderResource);
        transition(textures.getGbufferC(), GfxResourceStates::ShaderResource);
        transition(textures.getGbufferD(), GfxResourceStates::ShaderResource);
        transition(textures.getDepth(), GfxResourceStates::ShaderResource);
        flushBarriers();

        m_lighting_pass->render(frame, scene, viewport_state, textures.getSceneColorFramebuffer(), m_lights);
        m_context.command_list->endMarker();

        m_context.command_list->beginMarker("Baseline.Sky");
        m_sky_pass->render(frame, view, viewport_state, m_lights.skybox_texture);
        m_context.command_list->endMarker();

        m_context.command_list->beginMarker("Baseline.Sprite");
        transition(textures.getDepth(), GfxResourceStates::DepthRead);
        flushBarriers();
        m_sprite_pass->render(view, scene, textures.getSpriteFramebuffer(), viewport_state);
        m_context.command_list->endMarker();

        m_context.command_list->beginMarker("Baseline.Outline");
        transition(textures.getSceneColor(), GfxResourceStates::RenderTarget);
        transition(textures.getGbufferD(), GfxResourceStates::ShaderResource);
        flushBarriers();
        m_outline_pass->render(frame, viewport_state);
        m_context.command_list->endMarker();
    }

    void BaselineRenderer::renderPostProcess(const BaselineFrameContext& frame, RenderView& view,
                                             const GfxViewportState& viewport_state) {
        BaselineSceneTextures& textures = *frame.textures;
        GfxTextureHandle scene_color = textures.getSceneColor();

        if (GetBaselineSettings().IsTaaEnabled()) {
            m_context.command_list->beginMarker("Baseline.TemporalAA");
            m_temporal_aa_pass->render(frame, view, viewport_state, scene_color);
            scene_color = textures.getTemporalAAHistoryWrite();
            m_context.command_list->endMarker();
        }

        m_context.command_list->beginMarker("Baseline.Exposure");
        m_exposure_pass->render(frame, scene_color);
        m_context.command_list->endMarker();

        m_context.command_list->beginMarker("Baseline.PostProcess");
        m_post_process_pass->render(frame, view, viewport_state, scene_color, textures.getExposureStateWrite());
        m_context.command_list->endMarker();
    }

    void BaselineRenderer::renderView(const BaselineFrameContext& frame, RenderView& view, RenderViewFamily& view_family,
                                      RenderScene& scene) {
        const auto viewport_state = rendering_pipeline_utils::BuildViewportState(view, frame.extent);

        m_gbuffer_pass->prepareView(view, view_family);
        m_mesh_drawer.uploadInstances(view);

        renderGBuffer(frame, view, scene, viewport_state);
#if defined(DODOE_DEBUG_ENABLED) && defined(DODOE_IMGUI_ENABLED)
        m_pick_pass->render(frame, view, viewport_state, m_mesh_drawer);
#endif
        renderLighting(frame, view, scene, viewport_state);
        renderPostProcess(frame, view, viewport_state);
    }

    void BaselineRenderer::render(GfxContext& gfx, UInt32 swapchain_image_index,
                                  RenderViewFamily& view_family, RenderScene& scene) {
        if (!m_context.device || !m_context.command_list) {
            DO_ERROR("BaselineRenderer: render skipped, device or command list is null");
            return;
        }
        if (!beginFrame(gfx, swapchain_image_index, view_family)) {
            return;
        }

        const Bool temporal_aa_active = GetBaselineSettings().IsTaaEnabled();
        BaselineFrameContext frame{};
        static_cast<BaselinePassContext&>(frame) = m_context;
        frame.textures = &m_textures;
        frame.extent = m_textures.getExtent();
        frame.delta_seconds = view_family.getDeltaSeconds();
        for (auto& view : view_family.getViews()) {
            m_temporal.beginFrame(view.getUnjitteredViewProjection(), m_targets_recreated,
                temporal_aa_active, m_temporal_aa_was_active);
            frame.temporal = m_temporal;
            renderView(frame, view, view_family, scene);
        }
        m_targets_recreated = false;
        m_temporal_aa_was_active = temporal_aa_active;
        m_temporal.endFrame();

        const GfxTextureHandle present_color = ResolvePresentColor();
        m_context.command_list->beginMarker("Baseline.Present");
        m_present_pass->render(gfx, swapchain_image_index, m_textures.getExtent(), present_color, scene);
        m_context.command_list->endMarker();

        m_context.command_list->close();
        m_context.device->executeCommandList(m_context.command_list.Get());
#if defined(DODOE_DEBUG_ENABLED) && defined(DODOE_IMGUI_ENABLED)
        m_pick_pass->resolve();
#endif
        m_context.device->runGarbageCollection();
    }

} // namespace dodoe
