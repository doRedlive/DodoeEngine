// do@Redlive

#include "baseline_post_process_pass.h"

#include "runtime/service/reference/baseline_binding_layouts.h"
#include "runtime/service/reference/baseline_scene_textures.h"

#include "runtime/function/render/shader/shader_library.h"
#include "runtime/function/render/render_frame/frame_telemetry.h"

namespace dodoe {

    Bool BaselinePostProcessPass::initialize(const BaselinePassContext& context) {
        m_tone_map.initialize(context,
            BaselinePassLayoutBuilder{}
                .texture(shader_bindings::kPassBindingInput0)
                .texture(shader_bindings::kPassBindingInput1)
                .sampler(shader_bindings::kPassBindingSampler)
                .build(),
            0);
        return true;
    }

    void BaselinePostProcessPass::shutdown() {
        m_tone_map.shutdown();
    }

    void BaselinePostProcessPass::ensurePipelines(const cutie::FramebufferInfo& framebuffer_info) {
        m_tone_map.ensurePipeline(framebuffer_info, "reference/baseline_tone_mapping_pass.frag");
    }

    void BaselinePostProcessPass::render(const BaselineFrameContext& frame, RenderView& view,
                                         const GfxViewportState& viewport_state,
                                         const GfxTextureHandle& hdr_color, const GfxTextureHandle& exposure_state) {
        if (!m_tone_map.isReady() || !hdr_color || !exposure_state || !frame.command_list) {
            return;
        }
        BaselineSceneTextures& textures = *frame.textures;
        GfxCommandListHandle command_list = frame.command_list;

        command_list->setTextureState(textures.getToneMapColor()->getRHI(), GfxAllSubresources, GfxResourceStates::RenderTarget);
        command_list->setTextureState(hdr_color->getRHI(), GfxAllSubresources, GfxResourceStates::ShaderResource);
        command_list->setTextureState(exposure_state->getRHI(), GfxAllSubresources, GfxResourceStates::ShaderResource);
        RenderFrameCounters::Self().addBarrier(); command_list->commitBarriers();
        command_list->clearTextureFloat(textures.getToneMapColor()->getRHI(), GfxAllSubresources, GfxColor(0.0f, 0.0f, 0.0f, 1.0f));

        GfxBindingSetDesc tone_map_resources;
        tone_map_resources.addItem(GfxBindingSetItem::Texture_SRV(
            shader_bindings::kPassBindingInput0, hdr_color->getRHIHandle().Get()));
        tone_map_resources.addItem(GfxBindingSetItem::Texture_SRV(
            shader_bindings::kPassBindingInput1, exposure_state->getRHIHandle().Get()));
        m_tone_map.draw(textures.getToneMapFramebuffer(), viewport_state, tone_map_resources);

        command_list->setTextureState(textures.getToneMapColor()->getRHI(), GfxAllSubresources, GfxResourceStates::ShaderResource);
        RenderFrameCounters::Self().addBarrier(); command_list->commitBarriers();
    }

} // namespace dodoe
