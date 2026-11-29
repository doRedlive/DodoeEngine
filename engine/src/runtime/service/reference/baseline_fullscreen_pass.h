// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/function/graphics/gfx.h"

#include "baseline_pass.h"
#include "baseline_shaders.h"

namespace dodoe {

    class BaselineFullscreenPass {
    public:
        using PixelShaderSelector = const char*;

        void initialize(const BaselinePassContext& context, const GfxBindingLayoutDesc& binding_layout_desc,
                        UInt64 constant_buffer_size);
        void shutdown();

        void ensurePipeline(const cutie::FramebufferInfo& framebuffer_info, PixelShaderSelector pixel_shader,
                            Bool additive_blend = false, Bool alpha_blend = false);
        void ensurePipeline(const cutie::FramebufferInfo& framebuffer_info, const GfxShaderHandle& pixel_shader,
                            Bool additive_blend = false, Bool alpha_blend = false);
        [[nodiscard]] Bool isReady() const { return m_pipeline != nullptr; }

        void writeConstants(const void* data, Size_t size);
        void draw(cutie::IFramebuffer* framebuffer, const GfxViewportState& viewport,
                  const GfxBindingSetDesc& resources);

    private:
        void createPipeline(const cutie::FramebufferInfo& framebuffer_info, const GfxShaderHandle& pixel_shader,
                            Bool additive_blend, Bool alpha_blend);

        GfxDeviceHandle m_device{};
        GfxCommandListHandle m_command_list{};
        const ShaderLibrary* m_shader_library{nullptr};
        SharedRenderService* m_shared_render_service{nullptr};
        GfxSamplerHandle m_sampler{};
        GfxBindingLayoutHandle m_binding_layout{};
        cutie::BufferHandle m_constants{};
        UInt64 m_constant_buffer_size{0};
        cutie::GraphicsPipelineHandle m_pipeline{};
    };

} // namespace dodoe
