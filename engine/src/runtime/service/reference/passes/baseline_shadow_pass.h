// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/function/graphics/draw_command_list.h"

#include "runtime/service/reference/baseline_pass.h"
#include "runtime/service/reference/baseline_frame_context.h"
#include "runtime/service/reference/baseline_shadow_data.h"


namespace dodoe {

    class RenderView;
    class RenderScene;
    class BaselineMeshDrawer;

    class BaselineShadowPass final : public BaselineRenderPass {
        GfxDeviceHandle m_device{};
        GfxCommandListHandle m_command_list{};
        const ShaderLibrary* m_shader_library{nullptr};
        SharedRenderService* m_shared_render_service{nullptr};

        cutie::GraphicsPipelineHandle m_pipeline{};
        GfxInputLayoutHandle m_input_layout{};
        GfxBindingLayoutHandle m_global_binding_layout{};
        GfxBindingLayoutHandle m_view_binding_layout{};
        cutie::BufferHandle m_global_cb{};
        cutie::BufferHandle m_view_cb{};
        cutie::BufferHandle m_skinning_placeholder{};
        cutie::IBuffer* m_bound_skinning_buffer{nullptr};
        cutie::BindingSetHandle m_global_binding_set{};
        cutie::BindingSetHandle m_view_binding_set{};

        struct ShadowLightTarget {
            GfxTextureHandle depth{};
            GfxFramebufferHandle framebuffer{};
        };
        static constexpr UInt32 kShadowMapSize = 2048;
        static constexpr UInt32 kMaxDirectionalShadowLights = 4;
        DynamicArray<ShadowLightTarget> m_light_targets{};

    public:
        Bool initialize(const BaselinePassContext& context) override;
        void shutdown() override;

        void ensurePipeline();
        DynamicArray<BaselineShadowResult> render(const BaselineFrameContext& frame, RenderView& view,
                                                  RenderScene& scene, const BaselineMeshDrawer& mesh_drawer);

    private:
        Bool ensureLightTarget(UInt32 index);
        void setSkinningBuffer(const GfxBufferHandle& buffer);
    };

} // namespace dodoe
