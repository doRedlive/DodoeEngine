// do@Redlive

#include "baseline_material_bindings.h"

#include "runtime/function/graphics/draw_command_list.h"
#include "runtime/function/render/material/material_system.h"
#include "runtime/function/render/texture/texture.h"
#include "runtime/function/render/render_service/shared_render_service.h"
#include "runtime/function/render/shader/shader_parameter.h"

namespace dodoe {

    void BaselineMaterialBindings::initialize(const BaselinePassContext& context) {
        m_device = context.device;
        m_sampler = context.sampler;
        auto* binding_layout_cache = context.shared_render_service->getBindingResourceCache();
        m_layout = binding_layout_cache->getOrCreate(
            GfxBindingLayoutDesc()
                .setVisibility(GfxShaderType::Pixel)
                .setRegisterSpaceIsDescriptorSet(true)
                .setRegisterSpace(static_cast<UInt32>(ShaderParameterSet::Material))
                .addItem(GfxBindingLayoutItem::Sampler(shader_bindings::kMaterialBindingSampler))
                .addItem(GfxBindingLayoutItem::Texture_SRV(shader_bindings::kMaterialBindingBaseColor))
                .addItem(GfxBindingLayoutItem::Texture_SRV(shader_bindings::kMaterialBindingMetallicRough))
                .addItem(GfxBindingLayoutItem::Texture_SRV(shader_bindings::kMaterialBindingNormal))
                .addItem(GfxBindingLayoutItem::Texture_SRV(shader_bindings::kMaterialBindingEmissive)));
    }

    void BaselineMaterialBindings::shutdown() {
        m_sets.clear();
        m_layout = nullptr;
        m_sampler = nullptr;
        m_device = nullptr;
    }

    cutie::BindingSetHandle BaselineMaterialBindings::getBindingSet(const MaterialInstance* instance,
                                                                    cutie::ITexture* fallback) {
        if (!fallback) {
            return {};
        }
        const auto it = m_sets.find(instance);
        if (it != m_sets.end() && it->second.revision == instance->revision) {
            return it->second.set;
        }
        GfxBindingSetDesc desc;
        desc.addItem(GfxBindingSetItem::Sampler(shader_bindings::kMaterialBindingSampler, m_sampler.Get()));
        for (UInt32 slot = 0; slot < 4u; ++slot) {
            cutie::ITexture* texture = fallback;
            if (slot < instance->textures.size() && instance->textures[slot]) {
                const GfxTextureHandle gpu_handle = instance->textures[slot]->getGpuHandle();
                if (gpu_handle && gpu_handle->isGpuReady()) {
                    texture = gpu_handle->getRHI();
                }
            }
            desc.addItem(GfxBindingSetItem::Texture_SRV(
                shader_bindings::kMaterialBindingBaseColor + slot, texture));
        }
        cutie::BindingSetHandle binding_set = m_device->createBindingSet(desc, m_layout.Get());
        if (!binding_set) {
            return {};
        }
        m_sets[instance] = Entry{instance->revision, binding_set};
        return binding_set;
    }

} // namespace dodoe
