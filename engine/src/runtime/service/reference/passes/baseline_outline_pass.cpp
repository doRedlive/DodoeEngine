// do@Redlive

#include "baseline_outline_pass.h"

#include "runtime/service/reference/baseline_binding_layouts.h"
#include "runtime/service/reference/baseline_scene_textures.h"

#include "runtime/function/render/shader/shader_library.h"

namespace dodoe {

    Bool BaselineOutlinePass::initialize(const BaselinePassContext& context) {
        m_pass.initialize(context,
            BaselinePassLayoutBuilder{}
                .texture(shader_bindings::kPassBindingInput0)
                .sampler(shader_bindings::kPassBindingSampler)
                .build(),
            0);
        return true;
    }

    void BaselineOutlinePass::shutdown() {
        m_pass.shutdown();
    }

    void BaselineOutlinePass::ensurePipeline(const cutie::FramebufferInfo& framebuffer_info) {
        m_pass.ensurePipeline(framebuffer_info, "reference/baseline_outline_pass.frag", false, true);
    }

    void BaselineOutlinePass::render(const BaselineFrameContext& frame, const GfxViewportState& viewport_state) {
        if (!m_pass.isReady()) {
            return;
        }
        const BaselineSceneTextures& textures = *frame.textures;
        GfxBindingSetDesc resources;
        resources.addItem(GfxBindingSetItem::Texture_SRV(
            shader_bindings::kPassBindingInput0, textures.getGbufferD()->getRHIHandle().Get()));
        m_pass.draw(textures.getSceneColorFramebuffer(), viewport_state, resources);
    }

} // namespace dodoe
