// do@Redlive

#include "baseline_sky_pass.h"

#include "runtime/service/reference/baseline_binding_layouts.h"
#include "runtime/service/reference/baseline_scene_textures.h"

#include "runtime/function/render/shader/shader_library.h"
#include "runtime/function/render/render_view/render_view.h"
#include "runtime/core/math/math.h"

namespace dodoe {

    Bool BaselineSkyPass::initialize(const BaselinePassContext& context) {
        m_pass.initialize(context,
            BaselinePassLayoutBuilder{}
                .constantBuffer(shader_bindings::kPassBindingConstants)
                .texture(shader_bindings::kPassBindingInput0)
                .texture(shader_bindings::kPassBindingInput1)
                .sampler(shader_bindings::kPassBindingSampler)
                .build(),
            sizeof(Matrix4f));
        return true;
    }

    void BaselineSkyPass::shutdown() {
        m_pass.shutdown();
    }

    void BaselineSkyPass::ensurePipeline(const cutie::FramebufferInfo& framebuffer_info) {
        m_pass.ensurePipeline(framebuffer_info, "reference/baseline_sky_pass.frag", true);
    }

    void BaselineSkyPass::render(const BaselineFrameContext& frame, RenderView& view,
                                 const GfxViewportState& viewport_state, const GfxTextureHandle& skybox) {
        if (!m_pass.isReady() || !skybox) {
            return;
        }
        const BaselineSceneTextures& textures = *frame.textures;
        const Matrix4f inverse_view_projection = Math::Inverse(view.getViewProjectionMatrix());
        m_pass.writeConstants(&inverse_view_projection, sizeof(inverse_view_projection));

        GfxBindingSetDesc resources;
        resources.addItem(GfxBindingSetItem::Texture_SRV(
            shader_bindings::kPassBindingInput0, skybox->getRHIHandle().Get(),
            GfxFormat::UNKNOWN, GfxAllSubresources, GfxTextureDimension::TextureCube));
        resources.addItem(GfxBindingSetItem::Texture_SRV(
            shader_bindings::kPassBindingInput1, textures.getDepth()->getRHIHandle().Get()));
        m_pass.draw(textures.getSceneColorFramebuffer(), viewport_state, resources);
    }

} // namespace dodoe
