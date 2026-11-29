// do@Redlive

#pragma once

#include "dopch.h"

#if defined(DODOE_DEBUG_ENABLED) && defined(DODOE_IMGUI_ENABLED)

#include "runtime/service/reference/baseline_pass.h"

namespace dodoe {

    class ShaderLibrary;

    class BaselineImGuiPass final : public BaselineRenderPass {
        GfxDeviceHandle m_device{};
        GfxCommandListHandle m_command_list{};
        const ShaderLibrary* m_shader_library{nullptr};
        GfxSamplerHandle m_sampler{};

        cutie::GraphicsPipelineHandle m_pipeline{};
        GfxBindingLayoutHandle m_binding_layout{};
        GfxInputLayoutHandle m_input_layout{};
        cutie::BufferHandle m_vertex_buffer{};
        cutie::BufferHandle m_index_buffer{};
        cutie::BufferHandle m_constant_buffer{};

    public:
        Bool initialize(const BaselinePassContext& context) override;
        void shutdown() override;

        void ensurePipeline(const cutie::FramebufferInfo& framebuffer_info);
        void render(cutie::IFramebuffer* framebuffer);
    };

} // namespace dodoe

#endif // DODOE_DEBUG_ENABLED && DODOE_IMGUI_ENABLED
