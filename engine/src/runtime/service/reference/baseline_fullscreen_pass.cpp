// do@Redlive

#include "baseline_fullscreen_pass.h"

#include "runtime/function/render/render_frame/frame_telemetry.h"
#include "runtime/function/render/shader/shader_library.h"
#include "runtime/function/render/render_service/shared_render_service.h"
#include "runtime/function/render/render_service/binding_resource_cache.h"
#include "runtime/function/render/render_pipeline/render_fullscreen_utils.h"

namespace dodoe {

    namespace {
        constexpr UInt32 kFullscreenConstantBufferVersions = 4096;
    }

    void BaselineFullscreenPass::initialize(const BaselinePassContext& context,
                                            const GfxBindingLayoutDesc& binding_layout_desc,
                                            UInt64 constant_buffer_size) {
        m_device = context.device;
        m_command_list = context.command_list;
        m_shader_library = context.shader_library;
        m_shared_render_service = context.shared_render_service;
        m_sampler = context.sampler;
        m_constant_buffer_size = constant_buffer_size;

        if (m_shared_render_service) {
            if (auto* binding_layout_cache = m_shared_render_service->getBindingResourceCache()) {
                m_binding_layout = binding_layout_cache->getOrCreate(binding_layout_desc);
            }
        }
        if (m_constant_buffer_size > 0 && m_device) {
            GfxBufferDesc cb_desc;
            cb_desc.setByteSize(static_cast<UInt32>(m_constant_buffer_size))
                .setIsConstantBuffer(true)
                .setIsVolatile(true)
                .setMaxVersions(kFullscreenConstantBufferVersions)
                .setDebugName("BaselineFullscreenCB");
            m_constants = m_device->createBuffer(cb_desc);
        }
    }

    void BaselineFullscreenPass::shutdown() {
        m_pipeline = nullptr;
        m_binding_layout = nullptr;
        m_constants = nullptr;
        m_shader_library = nullptr;
        m_shared_render_service = nullptr;
        m_sampler = nullptr;
        m_command_list = nullptr;
        m_device = nullptr;
    }

    void BaselineFullscreenPass::ensurePipeline(const cutie::FramebufferInfo& framebuffer_info,
                                                PixelShaderSelector pixel_shader,
                                                Bool additive_blend, Bool alpha_blend) {
        if (m_pipeline || !m_shader_library) {
            return;
        }
        createPipeline(framebuffer_info, baseline::FindShader(m_shader_library, pixel_shader),
            additive_blend, alpha_blend);
    }

    void BaselineFullscreenPass::ensurePipeline(const cutie::FramebufferInfo& framebuffer_info,
                                                const GfxShaderHandle& pixel_shader,
                                                Bool additive_blend, Bool alpha_blend) {
        if (m_pipeline) {
            return;
        }
        createPipeline(framebuffer_info, pixel_shader, additive_blend, alpha_blend);
    }

    void BaselineFullscreenPass::createPipeline(const cutie::FramebufferInfo& framebuffer_info,
                                                const GfxShaderHandle& pixel_shader,
                                                Bool additive_blend, Bool alpha_blend) {
        if (!m_shader_library || !m_binding_layout || !m_device) {
            return;
        }
        const auto vertex_shader = baseline::FindShader(m_shader_library, "reference/baseline_fullscreen.vert");
        if (!vertex_shader || !pixel_shader) {
            DO_ERROR("BaselineFullscreenPass: shaders are not loaded");
            return;
        }
        const auto pipeline_desc = rendering_pipeline_utils::BuildFullscreenPipelineDesc(
            vertex_shader, pixel_shader, m_binding_layout, additive_blend, alpha_blend);
        m_pipeline = m_device->createGraphicsPipeline(pipeline_desc, framebuffer_info);
    }

    void BaselineFullscreenPass::writeConstants(const void* data, Size_t size) {
        if (!m_constants) {
            return;
        }
        m_command_list->writeBuffer(m_constants.Get(), data, size);
    }

    void BaselineFullscreenPass::draw(cutie::IFramebuffer* framebuffer, const GfxViewportState& viewport,
                                      const GfxBindingSetDesc& resources) {
        if (!m_pipeline) {
            return;
        }
        GfxBindingSetDesc desc = resources;
        if (m_constants) {
            desc.addItem(GfxBindingSetItem::ConstantBuffer(0, m_constants.Get()));
        }
        desc.addItem(GfxBindingSetItem::Sampler(9, m_sampler.Get()));
        auto binding_set = m_device->createBindingSet(desc, m_binding_layout.Get());

        GfxGraphicsState graphics_state;
        graphics_state.setPipeline(m_pipeline.Get());
        graphics_state.setFramebuffer(framebuffer);
        graphics_state.setViewport(viewport);
        graphics_state.addBindingSet(binding_set.Get());
        m_command_list->setGraphicsState(graphics_state);
        RenderFrameCounters::Self().addDrawCall(1);
        m_command_list->draw(GfxDrawArguments().setVertexCount(6).setInstanceCount(1));
    }

} // namespace dodoe
