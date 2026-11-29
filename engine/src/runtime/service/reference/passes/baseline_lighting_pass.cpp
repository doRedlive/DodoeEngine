// do@Redlive

#include "baseline_lighting_pass.h"

#include "runtime/service/reference/baseline_binding_layouts.h"
#include "runtime/service/reference/baseline_scene_textures.h"

#include "runtime/function/render/shader/shader_library.h"
#include "runtime/function/render/render_scene/render_scene.h"
#include "runtime/function/render/texture/texture_manager.h"

namespace dodoe {

    namespace {
        constexpr UInt32 kShadowMapSlot = shader_bindings::kPassBindingInput3;
        constexpr UInt32 kSkyboxSlot = shader_bindings::kPassBindingInput4;
        constexpr UInt32 kBrdfLutSlot = shader_bindings::kPassBindingInput5;
        constexpr UInt32 kSceneDepthSlot = shader_bindings::kPassBindingInput7;
    }

    Bool BaselineLightingPass::initialize(const BaselinePassContext& context) {
        m_pass.initialize(context,
            BaselinePassLayoutBuilder{}
                .constantBuffer(shader_bindings::kPassBindingConstants)
                .texture(shader_bindings::kPassBindingInput0)
                .texture(shader_bindings::kPassBindingInput1)
                .texture(shader_bindings::kPassBindingInput2)
                .texture(kShadowMapSlot)
                .texture(kSkyboxSlot)
                .texture(kBrdfLutSlot)
                .texture(kSceneDepthSlot)
                .sampler(shader_bindings::kPassBindingSampler)
                .build(),
            sizeof(BaselineLightShaderData));
        return true;
    }

    void BaselineLightingPass::shutdown() {
        m_pass.shutdown();
    }

    void BaselineLightingPass::ensurePipeline(const cutie::FramebufferInfo& framebuffer_info) {
        m_pass.ensurePipeline(framebuffer_info, "reference/baseline_deferred_light_pass.frag", true);
    }

    void BaselineLightingPass::render(const BaselineFrameContext& frame, RenderScene& scene,
                                      const GfxViewportState& viewport_state, cutie::IFramebuffer* framebuffer,
                                      const BaselineFrameLights& lights) {
        if (!m_pass.isReady() || lights.lights.empty()) {
            return;
        }
        const BaselineSceneTextures& textures = *frame.textures;
        const auto* texture_manager = scene.getTextureManager();
        const GfxTextureHandle fallback_shadow_texture = texture_manager->getFallback()->getGpuHandle();
        const GfxTextureHandle brdf_lut_handle = texture_manager->getBrdfLut()->getGpuHandle();

        for (Size_t i = 0; i < lights.lights.size(); ++i) {
            const GfxTextureHandle& shadow_map = lights.shadow_maps[i] && lights.shadow_maps[i]->isGpuReady()
                ? lights.shadow_maps[i] : fallback_shadow_texture;
            GfxBindingSetDesc resources;
            resources.addItem(GfxBindingSetItem::Texture_SRV(shader_bindings::kPassBindingInput0, textures.getGbufferA()->getRHIHandle().Get()));
            resources.addItem(GfxBindingSetItem::Texture_SRV(shader_bindings::kPassBindingInput1, textures.getGbufferB()->getRHIHandle().Get()));
            resources.addItem(GfxBindingSetItem::Texture_SRV(shader_bindings::kPassBindingInput2, textures.getGbufferC()->getRHIHandle().Get()));
            resources.addItem(GfxBindingSetItem::Texture_SRV(
                kShadowMapSlot, shadow_map ? shadow_map->getRHIHandle().Get() : nullptr,
                GfxFormat::UNKNOWN, GfxAllSubresources, GfxTextureDimension::Texture2D));
            resources.addItem(GfxBindingSetItem::Texture_SRV(
                kSkyboxSlot, lights.skybox_texture ? lights.skybox_texture->getRHIHandle().Get() : nullptr,
                GfxFormat::UNKNOWN, GfxAllSubresources, GfxTextureDimension::TextureCube));
            resources.addItem(GfxBindingSetItem::Texture_SRV(
                kBrdfLutSlot, brdf_lut_handle ? brdf_lut_handle->getRHIHandle().Get() : nullptr));
            resources.addItem(GfxBindingSetItem::Texture_SRV(kSceneDepthSlot, textures.getDepth()->getRHIHandle().Get()));

            m_pass.writeConstants(&lights.lights[i], sizeof(BaselineLightShaderData));
            m_pass.draw(framebuffer, viewport_state, resources);
        }
    }

} // namespace dodoe
