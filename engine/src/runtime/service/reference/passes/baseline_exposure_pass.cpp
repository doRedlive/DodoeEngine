// do@Redlive

#include "baseline_exposure_pass.h"

#include "runtime/service/reference/baseline_settings.h"
#include "runtime/service/reference/baseline_binding_layouts.h"
#include "runtime/service/reference/baseline_scene_textures.h"

#include "runtime/function/render/shader/shader_library.h"
#include "runtime/function/render/render_frame/frame_telemetry.h"
#include "runtime/core/math/math.h"

namespace dodoe {

    namespace {
        constexpr UInt64 kDownsampleConstantBufferSize = sizeof(Vector4f);

        struct ExposureAdaptConstants {
            Vector4f params;
            Vector4f mode;
        };

        constexpr UInt64 kAdaptConstantBufferSize = sizeof(ExposureAdaptConstants);
    }

    Bool BaselineExposurePass::initialize(const BaselinePassContext& context) {
        m_downsample.initialize(context,
            BaselinePassLayoutBuilder{}
                .constantBuffer(shader_bindings::kPassBindingConstants)
                .texture(shader_bindings::kPassBindingInput0)
                .sampler(shader_bindings::kPassBindingSampler)
                .build(),
            kDownsampleConstantBufferSize);
        m_adapt.initialize(context,
            BaselinePassLayoutBuilder{}
                .constantBuffer(shader_bindings::kPassBindingConstants)
                .texture(shader_bindings::kPassBindingInput0)
                .texture(shader_bindings::kPassBindingInput1)
                .sampler(shader_bindings::kPassBindingSampler)
                .build(),
            kAdaptConstantBufferSize);
        return true;
    }

    void BaselineExposurePass::shutdown() {
        m_downsample.shutdown();
        m_adapt.shutdown();
    }

    void BaselineExposurePass::ensurePipelines() {
        GfxFramebufferInfo framebuffer_info;
        framebuffer_info.addColorFormat(GfxFormat::R32_FLOAT);
        m_downsample.ensurePipeline(framebuffer_info.getRHI(), "reference/baseline_exposure_downsample_pass.frag");
        m_adapt.ensurePipeline(framebuffer_info.getRHI(), "reference/baseline_exposure_adapt_pass.frag");
    }

    void BaselineExposurePass::render(const BaselineFrameContext& frame, const GfxTextureHandle& hdr_input) {
        if (!m_downsample.isReady() || !m_adapt.isReady() || !hdr_input || !frame.command_list) {
            return;
        }
        BaselineSceneTextures& textures = *frame.textures;
        const DynamicArray<GfxTextureHandle>& lods = textures.getExposureLods();
        if (lods.empty()) {
            return;
        }

        GfxCommandListHandle command_list = frame.command_list;
        const BaselineSettings& settings = GetBaselineSettings();
        const Float min_luminance = Math::Pow(2.0f, settings.exposure_min_ev);
        const Float max_luminance = Math::Pow(2.0f, settings.exposure_max_ev);

        for (Size_t level = 0; level < lods.size(); ++level) {
            const GfxTextureHandle& target = lods[level];
            const GfxTextureHandle& source = level == 0 ? hdr_input : lods[level - 1];
            command_list->setTextureState(target->getRHI(), GfxAllSubresources, GfxResourceStates::RenderTarget);
            command_list->setTextureState(source->getRHI(), GfxAllSubresources, GfxResourceStates::ShaderResource);
            RenderFrameCounters::Self().addBarrier(); command_list->commitBarriers();

            const Vector4f params(level == 0 ? 1.0f : 0.0f, min_luminance, max_luminance, 0.0f);
            m_downsample.writeConstants(&params, sizeof(params));

            GfxBindingSetDesc resources;
            resources.addItem(GfxBindingSetItem::Texture_SRV(
                shader_bindings::kPassBindingInput0, source->getRHIHandle().Get()));
            const auto viewport_state = GfxViewportState().addViewportAndScissorRect(
                GfxViewport(0.0f, static_cast<Float>(target->getWidth()),
                            0.0f, static_cast<Float>(target->getHeight()), 0.0f, 1.0f));
            m_downsample.draw(textures.getExposureLodFramebuffer(level), viewport_state, resources);
        }

        textures.flipExposure();
        const GfxTextureHandle& state_read = textures.getExposureStateRead();
        const GfxTextureHandle& state_write = textures.getExposureStateWrite();

        command_list->setTextureState(state_write->getRHI(), GfxAllSubresources, GfxResourceStates::RenderTarget);
        if (textures.consumeExposureReset()) {
            command_list->setTextureState(state_read->getRHI(), GfxAllSubresources, GfxResourceStates::RenderTarget);
            RenderFrameCounters::Self().addBarrier(); command_list->commitBarriers();
            command_list->clearTextureFloat(state_write->getRHI(), GfxAllSubresources, GfxColor(1.0f, 0.0f, 0.0f, 1.0f));
            command_list->clearTextureFloat(state_read->getRHI(), GfxAllSubresources, GfxColor(1.0f, 0.0f, 0.0f, 1.0f));
        }
        command_list->setTextureState(state_read->getRHI(), GfxAllSubresources, GfxResourceStates::ShaderResource);
        RenderFrameCounters::Self().addBarrier(); command_list->commitBarriers();

        const ExposureAdaptConstants adapt_constants{
            Vector4f(
                Math::Pow(2.0f, settings.exposure_compensation),
                settings.exposure_min_ev,
                settings.exposure_max_ev,
                Math::Max(frame.delta_seconds, 1e-4f)),
            Vector4f(
                settings.exposure_speed_up,
                settings.exposure_speed_down,
                settings.auto_exposure ? 0.0f : 1.0f,
                settings.exposure_compensation)};
        m_adapt.writeConstants(&adapt_constants, sizeof(adapt_constants));

        GfxBindingSetDesc resources;
        resources.addItem(GfxBindingSetItem::Texture_SRV(
            shader_bindings::kPassBindingInput0, state_read->getRHIHandle().Get()));
        resources.addItem(GfxBindingSetItem::Texture_SRV(
            shader_bindings::kPassBindingInput1, lods.back()->getRHIHandle().Get()));
        const auto adapt_viewport = GfxViewportState().addViewportAndScissorRect(
            GfxViewport(0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f));
        m_adapt.draw(textures.getExposureWriteFramebuffer(), adapt_viewport, resources);

        command_list->setTextureState(state_write->getRHI(), GfxAllSubresources, GfxResourceStates::ShaderResource);
        RenderFrameCounters::Self().addBarrier(); command_list->commitBarriers();
    }

} // namespace dodoe
