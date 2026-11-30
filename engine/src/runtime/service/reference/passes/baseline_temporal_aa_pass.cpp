// do@Redlive

#include "baseline_temporal_aa_pass.h"

#include "runtime/service/reference/baseline_binding_layouts.h"
#include "runtime/service/reference/baseline_scene_textures.h"

#include "runtime/function/render/shader/shader_library.h"
#include "runtime/function/render/render_view/render_view.h"
#include "runtime/function/render/render_view/taa_view_extension.h"
#include "runtime/function/render/render_frame/frame_telemetry.h"

namespace dodoe {

    namespace {
        constexpr UInt64 kTemporalAAConstantBufferSize = sizeof(Vector4f) * 4;

        struct TemporalAAConstantsData {
            Vector4f params{0.0f, 0.0f, 0.0f, 0.9f};
            Vector4f prev_params{0.0f, 0.0f, 0.0f, 0.0f};
            Vector4f tuning{1.5f, 0.00001f, 16.0f, 0.2f};
            Vector4f scale{0.0f, 0.1f, 0.0f, 0.0f};
        };

        static_assert(sizeof(TemporalAAConstantsData) == kTemporalAAConstantBufferSize);
    }

    Bool BaselineTemporalAAPass::initialize(const BaselinePassContext& context) {
        m_device = context.device;
        m_shader_library = context.shader_library;
        m_pass.initialize(context,
            BaselinePassLayoutBuilder{}
                .constantBuffer(shader_bindings::kPassBindingConstants)
                .texture(shader_bindings::kPassBindingInput0)
                .texture(shader_bindings::kPassBindingInput1)
                .texture(shader_bindings::kPassBindingInput2)
                .texture(shader_bindings::kPassBindingInput3)
                .texture(shader_bindings::kPassBindingInput4)
                .sampler(shader_bindings::kPassBindingSampler)
                .build(),
            kTemporalAAConstantBufferSize);
        m_depth_copy.initialize(context,
            BaselinePassLayoutBuilder{}
                .texture(shader_bindings::kPassBindingInput0)
                .sampler(shader_bindings::kPassBindingSampler)
                .build(),
            0);
        return true;
    }

    void BaselineTemporalAAPass::shutdown() {
        m_pass.shutdown();
        m_depth_copy.shutdown();
        for (UInt32 i = 0; i < 2u; ++i) {
            m_prev_depth[i] = nullptr;
            m_prev_depth_framebuffer[i] = nullptr;
        }
        m_prev_depth_extent = Vector2i(0, 0);
        m_prev_depth_index = 0;
        m_has_prev_frame = false;
        m_shader_library = nullptr;
        m_device = nullptr;
    }

    void BaselineTemporalAAPass::ensurePrevDepthTargets(const Vector2i& extent) {
        if ((m_prev_depth[0] && m_prev_depth[1] && m_prev_depth_extent == extent) ||
            extent.x <= 0 || extent.y <= 0) {
            return;
        }
        for (UInt32 i = 0; i < 2u; ++i) {
            GfxTextureDesc depth_desc;
            depth_desc.setDimension(GfxTextureDimension::Texture2D)
                .setFormat(GfxFormat::R32_FLOAT)
                .setWidth(static_cast<UInt32>(extent.x))
                .setHeight(static_cast<UInt32>(extent.y))
                .setIsRenderTarget(true)
                .enableAutomaticStateTracking(GfxResourceStates::RenderTarget)
                .setDebugName("TemporalAAPrevDepth");
            m_prev_depth[i] = create_ref<GfxTexture>(depth_desc, "TemporalAAPrevDepth");
            m_prev_depth[i]->initializeGpu(m_device);

            GfxFramebufferDesc fb_desc;
            fb_desc.addColorAttachment(m_prev_depth[i]);
            m_prev_depth_framebuffer[i] = create_ref<GfxFramebuffer>(fb_desc);
            m_prev_depth_framebuffer[i]->initializeGpu(m_device);
        }
        m_prev_depth_extent = extent;
        m_depth_copy.ensurePipeline(m_prev_depth_framebuffer[0]->getFramebufferInfo().getRHI(),
            "reference/baseline_temporal_aa_depth_copy.frag");
    }

    void BaselineTemporalAAPass::ensurePipelines(const cutie::FramebufferInfo& framebuffer_info) {
        m_pass.ensurePipeline(framebuffer_info,
            baseline::FindShader(m_shader_library, "reference/baseline_temporal_aa_pass.frag"));
    }

    void BaselineTemporalAAPass::render(const BaselineFrameContext& frame, RenderView& view,
                                        const GfxViewportState& viewport_state, const GfxTextureHandle& scene_color) {
        BaselineSceneTextures& textures = *frame.textures;
        ensurePrevDepthTargets(frame.extent);
        if (!m_pass.isReady() || !m_depth_copy.isReady()) {
            return;
        }

        textures.flipTemporalAA();
        const GfxTextureHandle& history_read = textures.getTemporalAAHistoryRead();
        const GfxTextureHandle& history_write = textures.getTemporalAAHistoryWrite();
        cutie::IFramebuffer* history_framebuffer = textures.getTemporalAAWriteFramebuffer();

        GfxCommandListHandle command_list = frame.command_list;
        command_list->setTextureState(scene_color->getRHI(), GfxAllSubresources, GfxResourceStates::ShaderResource);
        command_list->setTextureState(textures.getDepth()->getRHI(), GfxAllSubresources, GfxResourceStates::ShaderResource);
        command_list->setTextureState(textures.getVelocity()->getRHI(), GfxAllSubresources, GfxResourceStates::ShaderResource);
        command_list->setTextureState(history_read->getRHI(), GfxAllSubresources, GfxResourceStates::ShaderResource);
        command_list->setTextureState(history_write->getRHI(), GfxAllSubresources, GfxResourceStates::RenderTarget);

        m_prev_depth_index = (m_prev_depth_index + 1u) % 2u;
        const GfxTextureHandle& prev_depth_write = m_prev_depth[m_prev_depth_index];
        const GfxTextureHandle& prev_depth_read = m_prev_depth[(m_prev_depth_index + 1u) % 2u];
        command_list->setTextureState(prev_depth_write->getRHI(), GfxAllSubresources, GfxResourceStates::RenderTarget);
        command_list->setTextureState(prev_depth_read->getRHI(), GfxAllSubresources, GfxResourceStates::ShaderResource);
        RenderFrameCounters::Self().addBarrier(); command_list->commitBarriers();

        GfxBindingSetDesc copy_resources;
        copy_resources.addItem(GfxBindingSetItem::Texture_SRV(
            shader_bindings::kPassBindingInput0, textures.getDepth()->getRHIHandle().Get()));
        m_depth_copy.draw(m_prev_depth_framebuffer[m_prev_depth_index]->getRHI(), viewport_state, copy_resources);
        command_list->setTextureState(prev_depth_write->getRHI(), GfxAllSubresources, GfxResourceStates::ShaderResource);
        RenderFrameCounters::Self().addBarrier(); command_list->commitBarriers();

        const auto* taa_extension = view.getExtension<TaaViewExtension>();
        const Bool unjittered_valid = taa_extension && taa_extension->unjittered_valid;
        TemporalAAConstantsData constants{};
        if (unjittered_valid) {
            constants.params = Vector4f(
                taa_extension->jitter_ndc.x * 0.5f,
                -taa_extension->jitter_ndc.y * 0.5f,
                frame.temporal.history_reset ? 1.0f : 0.0f,
                frame.temporal.history_reset ? 0.0f : 0.9f);
        } else {
            constants.params = Vector4f(0.0f, 0.0f,
                frame.temporal.history_reset ? 1.0f : 0.0f,
                frame.temporal.history_reset ? 0.0f : 0.9f);
        }
        constants.prev_params = Vector4f(m_prev_jitter_uv.x, m_prev_jitter_uv.y, 0.0f, 0.0f);
        m_pass.writeConstants(&constants, sizeof(constants));

        GfxBindingSetDesc resources;
        resources.addItem(GfxBindingSetItem::Texture_SRV(
            shader_bindings::kPassBindingInput0, scene_color->getRHIHandle().Get()));
        resources.addItem(GfxBindingSetItem::Texture_SRV(
            shader_bindings::kPassBindingInput1, history_read->getRHIHandle().Get()));
        resources.addItem(GfxBindingSetItem::Texture_SRV(
            shader_bindings::kPassBindingInput2, textures.getDepth()->getRHIHandle().Get()));
        resources.addItem(GfxBindingSetItem::Texture_SRV(
            shader_bindings::kPassBindingInput3, textures.getVelocity()->getRHIHandle().Get()));
        resources.addItem(GfxBindingSetItem::Texture_SRV(
            shader_bindings::kPassBindingInput4, prev_depth_read->getRHIHandle().Get()));
        m_pass.draw(history_framebuffer, viewport_state, resources);

        command_list->setTextureState(history_write->getRHI(), GfxAllSubresources, GfxResourceStates::ShaderResource);
        RenderFrameCounters::Self().addBarrier(); command_list->commitBarriers();

        m_prev_jitter_uv = unjittered_valid
            ? Vector2f(taa_extension->jitter_ndc.x * 0.5f, -taa_extension->jitter_ndc.y * 0.5f)
            : Vector2f(0.0f, 0.0f);
        m_has_prev_frame = true;
    }

} // namespace dodoe
