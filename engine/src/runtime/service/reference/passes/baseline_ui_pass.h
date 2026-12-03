#pragma once

#include "runtime/service/reference/baseline_pass.h"
#include "runtime/function/render/render_scene/ui_scene_info.h"
#include "runtime/function/ui/ui_types.h"

namespace dodoe {

    class RenderScene;

    class BaselineUIPass final : public BaselineRenderPass {
        GfxDeviceHandle m_device{};
        GfxCommandListHandle m_command_list{};
        const ShaderLibrary* m_shader_library{nullptr};
        SharedRenderService* m_shared_render_service{nullptr};
        GfxSamplerHandle m_sampler{};

        GfxBindingLayoutHandle m_view_binding_layout{};
        GfxBindingLayoutHandle m_material_binding_layout{};
        GfxInputLayoutHandle m_input_layout{};
        cutie::GraphicsPipelineHandle m_pipeline{};
        cutie::BufferHandle m_instance_buffer{};
        cutie::BufferHandle m_vp_buffer{};
        cutie::BufferHandle m_quad_vertex_buffer{};
        cutie::BufferHandle m_quad_index_buffer{};
        UInt32 m_instance_capacity{0};
        Bool m_quad_buffers_initialized{false};

    public:
        Bool initialize(const BaselinePassContext& context) override;
        void shutdown() override;

        void ensurePipeline(const cutie::FramebufferInfo& framebuffer_info);
        void render(RenderScene& scene, cutie::IFramebuffer* framebuffer, const Vector2i& extent);

    private:
        void ensureInstanceCapacity(UInt32 instance_count);
    };

} // namespace dodoe
