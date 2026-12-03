// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/function/graphics/gfx.h"
#include "runtime/function/graphics/gfx_context.h"

#include "baseline_pass.h"
#include "baseline_frame_context.h"
#include "baseline_light_data.h"
#include "baseline_mesh_drawer.h"
#include "baseline_scene_textures.h"
#include "passes/baseline_gbuffer_pass.h"
#include "passes/baseline_lighting_pass.h"
#include "passes/baseline_shadow_pass.h"
#include "passes/baseline_sky_pass.h"
#include "passes/baseline_sprite_pass.h"
#include "passes/baseline_outline_pass.h"
#include "passes/baseline_imgui_pass.h"
#include "passes/baseline_pick_pass.h"
#include "passes/baseline_temporal_aa_pass.h"
#include "passes/baseline_exposure_pass.h"
#include "passes/baseline_post_process_pass.h"
#include "passes/baseline_present_pass.h"
#include "passes/baseline_ui_pass.h"

namespace dodoe {

    class RenderViewFamily;
    class RenderScene;

    struct BaselineRendererCreateInfo {
        GfxDeviceHandle device{};
        const ShaderLibrary* shader_library{nullptr};
        SharedRenderService* shared_render_service{nullptr};
    };

    class BaselineRenderer final : public Managed<BaselineRenderer, BaselineRendererCreateInfo> {
        friend class Managed<BaselineRenderer, BaselineRendererCreateInfo>;

        BaselinePassContext m_context{};
        BaselineSceneTextures m_textures{};
        BaselineTemporalState m_temporal{};
        BaselineFrameLights m_lights{};
        Bool m_targets_recreated{false};
        Bool m_temporal_aa_was_active{false};

        BaselineMeshDrawer m_mesh_drawer{};
        Scope<BaselineGBufferPass> m_gbuffer_pass{};
        Scope<BaselineLightingPass> m_lighting_pass{};
        Scope<BaselineShadowPass> m_shadow_pass{};
        Scope<BaselineSkyPass> m_sky_pass{};
        Scope<BaselineSpritePass> m_sprite_pass{};
        Scope<BaselineOutlinePass> m_outline_pass{};
        Scope<BaselineTemporalAAPass> m_temporal_aa_pass{};
        Scope<BaselineExposurePass> m_exposure_pass{};
        Scope<BaselinePostProcessPass> m_post_process_pass{};
        Scope<BaselineUIPass> m_ui_pass{};
#if defined(DODOE_DEBUG_ENABLED) && defined(DODOE_IMGUI_ENABLED)
        Scope<BaselineImGuiPass> m_imgui_pass{};
        Scope<BaselinePickPass> m_pick_pass{};
#endif
        Scope<BaselinePresentPass> m_present_pass{};

    public:
        void render(GfxContext& gfx, UInt32 swapchain_image_index, RenderViewFamily& view_family, RenderScene& scene);

    private:
        Bool initialize(const BaselineRendererCreateInfo& info);
        void shutdown();

        Bool beginFrame(GfxContext& gfx, UInt32 swapchain_image_index, RenderViewFamily& view_family);
        void ensurePipelines(const cutie::FramebufferInfo& swapchain_framebuffer_info);
        void renderView(const BaselineFrameContext& frame, RenderView& view, RenderViewFamily& view_family,
                        RenderScene& scene);
        void renderGBuffer(const BaselineFrameContext& frame, RenderView& view, RenderScene& scene,
                           const GfxViewportState& viewport_state);
        void renderLighting(const BaselineFrameContext& frame, RenderView& view, RenderScene& scene,
                            const GfxViewportState& viewport_state);
        void renderPostProcess(const BaselineFrameContext& frame, RenderView& view,
                               const GfxViewportState& viewport_state);

        void transition(const GfxTextureHandle& texture, GfxResourceStates state);
        void flushBarriers();

        [[nodiscard]] GfxTextureHandle ResolvePresentColor() const;
    };

} // namespace dodoe
