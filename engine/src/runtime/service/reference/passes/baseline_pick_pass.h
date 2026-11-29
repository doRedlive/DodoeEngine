// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/function/graphics/draw_command_list.h"

#include "runtime/service/reference/baseline_pass.h"
#include "runtime/service/reference/baseline_frame_context.h"

namespace dodoe {

    class RenderView;
    class BaselineMeshDrawer;

    class BaselinePickPass final : public BaselineRenderPass {
        GfxDeviceHandle m_device{};
        GfxCommandListHandle m_command_list{};
        const ShaderLibrary* m_shader_library{nullptr};
        SharedRenderService* m_shared_render_service{nullptr};

        cutie::GraphicsPipelineHandle m_pipeline{};
        GfxInputLayoutHandle m_input_layout{};
        GfxBindingLayoutHandle m_view_binding_layout{};
        GfxBindingLayoutHandle m_primitive_binding_layout{};
        cutie::BufferHandle m_view_cb{};
        cutie::BufferHandle m_primitive_cb{};
        cutie::BindingSetHandle m_view_binding_set{};
        cutie::BindingSetHandle m_primitive_binding_set{};
        GfxStagingTextureHandle m_pick_staging{};
        DynamicArray<UInt64> m_pick_ids{};
        Int32 m_pick_x{-1};
        Int32 m_pick_y{-1};
        Bool m_pick_requested{false};
        Bool m_pick_copied{false};
        Bool m_warning_logged{false};

    public:
        Bool initialize(const BaselinePassContext& context) override;
        void shutdown() override;

        void requestPick(Int32 x, Int32 y);
        [[nodiscard]] Bool hasRequest() const { return m_pick_requested; }

        void ensurePipeline(const cutie::FramebufferInfo& framebuffer_info);
        void render(const BaselineFrameContext& frame, RenderView& view,
                    const GfxViewportState& viewport_state, const BaselineMeshDrawer& mesh_drawer);
        void resolve();
    };

} // namespace dodoe
