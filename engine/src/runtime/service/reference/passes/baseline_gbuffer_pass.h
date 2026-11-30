// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/function/graphics/draw_command_list.h"

#include "runtime/service/reference/baseline_pass.h"
#include "runtime/service/reference/baseline_frame_context.h"
#include "runtime/service/reference/baseline_material_bindings.h"
#include "runtime/service/reference/baseline_mesh_drawer.h"

namespace dodoe {

    class RenderView;
    class RenderViewFamily;
    class RenderScene;
    struct MaterialInstance;

    class BaselineGBufferPass final : public BaselineRenderPass {
        struct BaselineViewShaderData {
            Matrix4f view_projection{1.0f};
            Matrix4f prev_view_projection{1.0f};
            Vector4f prev_jitter_uv{0.0f, 0.0f, 0.0f, 0.0f};
            Matrix4f unjittered_view_projection{1.0f};
        };

        GfxDeviceHandle m_device{};
        GfxCommandListHandle m_command_list{};
        const ShaderLibrary* m_shader_library{nullptr};
        SharedRenderService* m_shared_render_service{nullptr};

        cutie::GraphicsPipelineHandle m_pipeline{};
        GfxInputLayoutHandle m_input_layout{};
        GfxBindingLayoutHandle m_global_binding_layout{};
        GfxBindingLayoutHandle m_view_binding_layout{};
        GfxBindingLayoutHandle m_material_binding_layout{};
        GfxBindingLayoutHandle m_primitive_binding_layout{};
        GfxBindingLayoutHandle m_bindless_binding_layout{};
        cutie::BufferHandle m_global_cb{};
        cutie::BufferHandle m_view_cb{};
        cutie::BufferHandle m_primitive_cb{};
        cutie::BufferHandle m_skinning_placeholder{};
        cutie::IBuffer* m_bound_skinning_buffer{nullptr};
        cutie::BindingSetHandle m_global_binding_set{};
        cutie::BindingSetHandle m_view_binding_set{};
        cutie::BindingSetHandle m_primitive_binding_set{};
        GfxBindingSetHandle m_material_binding_set{};
        GfxBindingSetHandle m_bindless_binding_set{};
        BaselineMaterialBindings m_material_bindings{};
        Bool m_material_warning_logged{false};

        void setSkinningBuffer(const GfxBufferHandle& buffer);

    public:
        Bool initialize(const BaselinePassContext& context) override;
        void shutdown() override;

        void ensurePipeline(const cutie::FramebufferInfo& framebuffer_info);
        void prepareView(RenderView& view, RenderViewFamily& view_family);
        void render(const BaselineFrameContext& frame, RenderView& view, RenderScene& scene,
                    const GfxViewportState& viewport_state, cutie::IFramebuffer* framebuffer,
                    const BaselineMeshDrawer& mesh_drawer);
    };

} // namespace dodoe
