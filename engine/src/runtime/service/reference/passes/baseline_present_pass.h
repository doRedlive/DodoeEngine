// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/service/reference/baseline_pass.h"

namespace dodoe {

    class GfxContext;
    class BaselineImGuiPass;
    class BaselineUIPass;
    class RenderScene;

    class BaselinePresentPass final : public BaselineRenderPass {
        GfxDeviceHandle m_device{};
        GfxCommandListHandle m_command_list{};
        const ShaderLibrary* m_shader_library{nullptr};
        SharedRenderService* m_shared_render_service{nullptr};
        GfxSamplerHandle m_sampler{};

        cutie::GraphicsPipelineHandle m_pipeline{};
        GfxBindingLayoutHandle m_binding_layout{};
        BaselineUIPass* m_ui_pass{nullptr};
#ifdef DODOE_DEBUG_ENABLED
        BaselineImGuiPass* m_imgui_pass{nullptr};
#endif

    public:
        Bool initialize(const BaselinePassContext& context) override;
        void shutdown() override;

        void ensurePipeline(const cutie::FramebufferInfo& framebuffer_info);
        void setUIPass(BaselineUIPass* ui_pass) { m_ui_pass = ui_pass; }
        void setImGuiPass(BaselineImGuiPass* imgui_pass);
        void render(GfxContext& gfx, UInt32 swapchain_image_index,
                    const Vector2i& extent, const GfxTextureHandle& scene_color, RenderScene& scene);
    };

} // namespace dodoe
