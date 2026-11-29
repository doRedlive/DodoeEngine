#include "material_system.h"

#include "runtime/function/graphics/draw_command_list.h"
#include "runtime/function/render/shader/shader_library.h"
#include "runtime/function/render/shader/shader_parameter.h"
#include "runtime/function/render/render_service/binding_layout_cache.h"
#include "runtime/function/render/render_service/binding_set_cache.h"
#include "runtime/function/render/texture/texture_manager.h"
#include "runtime/function/render/texture/texture.h"
#include "runtime/function/render/render_settings.h"
#include "runtime/core/math/math.h"

#include <cstring>

namespace dodoe {

    Size_t MaterialTemplateDesc::computeHash() const {
        Size_t h = 0;
        hash_combine(h, name);
        hash_combine(h, shader_name);
        for (const auto& def : param_defs) {
            hash_combine(h, def.name);
            hash_combine(h, static_cast<UInt8>(def.type));
        }
        for (const auto& [key, val] : permutation_defaults) {
            hash_combine(h, key);
            hash_combine(h, val);
        }
        return h;
    }

    Bool MaterialSystem::initialize(const MaterialSystemCreateInfo& info) {
        DO_PROFILE_SCOPE_CATEGORY("MaterialSystem::initialize", "startup");
        m_shader_library = info.shader_library;
        m_binding_layout_cache = info.binding_layout_cache;
        m_binding_set_cache = info.binding_set_cache;
        m_texture_manager = info.texture_manager;
        if (!m_shader_library || !m_binding_layout_cache || !m_binding_set_cache || !m_texture_manager) {
            DO_ERROR("MaterialSystem::initialize: required shader, binding, or texture service is unavailable");
            return false;
        }
        registerBuiltinTemplates();
        DO_INFO("MaterialSystem: initialized with {} builtin template(s)", m_templates.size());
        return true;
    }

    void MaterialSystem::registerBuiltinTemplates() {
        DO_PROFILE_SCOPE_CATEGORY("MaterialSystem::registerBuiltinTemplates", "startup");
        MaterialTemplateDesc gbuffer;
        gbuffer.name = "GBuffer";
        gbuffer.shader_name = "GBuffer";
        gbuffer.param_defs.push_back({"base_color_texture", "Base Color", MaterialParamType::Texture2D});
        gbuffer.param_defs.push_back({"metallic_roughness_texture", "Metallic Roughness", MaterialParamType::Texture2D});
        gbuffer.param_defs.push_back({"normal_texture", "Normal", MaterialParamType::Texture2D});
        gbuffer.param_defs.push_back({"emissive_texture", "Emissive", MaterialParamType::Texture2D});
        registerTemplate(gbuffer);
    }

    void MaterialSystem::shutdown() {
        DO_PROFILE_SCOPE_CATEGORY("MaterialSystem::shutdown", "shutdown");
        DO_INFO("MaterialSystem: releasing {} instance(s) and {} template(s)", m_instances.size(), m_templates.size());
        m_instances.clear();
        m_templates.clear();
        m_shader_library = nullptr;
        m_binding_layout_cache = nullptr;
        m_binding_set_cache = nullptr;
        m_texture_manager = nullptr;
        m_global_revision = 0;
    }

    Bool MaterialSystem::registerTemplate(const MaterialTemplateDesc& desc) {
        DO_PROFILE_SCOPE_CATEGORY("MaterialSystem::registerTemplate", "material");
        if (desc.name.empty()) {
            DO_ERROR("MaterialSystem::registerTemplate empty name");
            return false;
        }
        if (m_templates.contains(desc.name)) {
            DO_ERROR("MaterialSystem::registerTemplate duplicate name: {}", desc.name);
            return false;
        }

        MaterialTemplate tpl{};
        tpl.desc = desc;
        m_templates[desc.name] = std::move(tpl);
        ++m_global_revision;
        DO_INFO("MaterialSystem: registered template '{}' (shader='{}', parameters={})",
            desc.name, desc.shader_name, desc.param_defs.size());
        return true;
    }

    const MaterialTemplate* MaterialSystem::findTemplate(const String& name) const {
        auto it = m_templates.find(name);
        if (it != m_templates.end()) {
            return &it->second;
        }
        return nullptr;
    }

    const MaterialTemplate* MaterialSystem::findTemplateByShader(const String& shader_name) const {
        for (const auto& [name, tpl] : m_templates) {
            if (tpl.desc.shader_name == shader_name) {
                return &tpl;
            }
        }
        return nullptr;
    }

    Bool MaterialSystem::createInstance(const MaterialInstanceDesc& desc) {
        DO_PROFILE_SCOPE_CATEGORY("MaterialSystem::createInstance", "material");
        if (desc.name.empty()) {
            DO_ERROR("MaterialSystem::createInstance empty name");
            return false;
        }
        if (!m_templates.contains(desc.template_name)) {
            DO_ERROR("MaterialSystem::createInstance template not found: {}", desc.template_name);
            return false;
        }
        if (m_instances.contains(desc.name)) {
            DO_ERROR("MaterialSystem::createInstance duplicate name: {}", desc.name);
            return false;
        }

        MaterialInstance inst{};
        inst.desc = desc;
        inst.tpl = &m_templates[desc.template_name];
        m_instances[desc.name] = std::move(inst);
        ++m_global_revision;
        DO_INFO("MaterialSystem: created instance '{}' from template '{}'", desc.name, desc.template_name);
        return true;
    }

    const MaterialInstance* MaterialSystem::findInstance(const String& name) const {
        auto it = m_instances.find(name);
        if (it != m_instances.end()) {
            return &it->second;
        }
        return nullptr;
    }

    bool MaterialSystem::ParamsEqual(const UnorderedMap<String, MaterialParamValue>& a,
                                     const UnorderedMap<String, MaterialParamValue>& b) {
        if (a.size() != b.size()) {
            return false;
        }
        for (const auto& [name, value] : a) {
            const auto it = b.find(name);
            if (it == b.end() || std::memcmp(&value, &it->second, sizeof(MaterialParamValue)) != 0) {
                return false;
            }
        }
        return true;
    }

    void MaterialSystem::sweepInstancesWithPrefix(const String& prefix, const UnorderedSet<String>& keep) {
        for (auto it = m_instances.begin(); it != m_instances.end();) {
            if (!keep.contains(it->first) && it->first.starts_with(prefix)) {
                it = m_instances.erase(it);
            }
            else {
                ++it;
            }
        }
    }

    Bool MaterialSystem::resolveTemplate(const String& name) {
        DO_PROFILE_SCOPE_CATEGORY("MaterialSystem::resolveTemplate", "material");
        auto it = m_templates.find(name);
        if (it == m_templates.end()) {
            DO_ERROR("MaterialSystem::resolveTemplate not found: {}", name);
            return false;
        }

        if (it->second.resolved) {
            return true;
        }

        if (!m_shader_library) {
            DO_ERROR("MaterialSystem::resolveTemplate ShaderLibrary not set");
            return false;
        }

        auto& tpl = it->second;

        const String vs_name = tpl.desc.shader_name + "VS";
        String ps_name = tpl.desc.shader_name + "PS";

        const auto* vs_handle = m_shader_library->findShader(vs_name);
        const auto* ps_handle = m_shader_library->findShader(ps_name);
        if (!ps_handle) {
            ps_name = tpl.desc.shader_name + "NoBindlessPS";
            ps_handle = m_shader_library->findShader(ps_name);
        }

        if (!vs_handle) {
            DO_ERROR("MaterialSystem::resolveTemplate vertex shader not found: {}", vs_name);
            return false;
        }
        if (!ps_handle) {
            DO_ERROR("MaterialSystem::resolveTemplate pixel shader not found: {}", ps_name);
            return false;
        }

        tpl.vertex_shader = *vs_handle;
        tpl.pixel_shader = *ps_handle;

        if (m_binding_layout_cache) {
            GfxBindingLayoutDesc layout_desc{};
            layout_desc.setVisibility(GfxShaderType::All);

            UInt32 cb_slot = 0;
            UInt32 tex_slot = 0;
            UInt32 sampler_slot = 0;

            const auto* vs_refl = m_shader_library->getReflection(vs_name);
            const auto* ps_refl = m_shader_library->getReflection(ps_name);

            auto hasBinding = [&](UInt32 slot, cutie::ResourceType type) -> Bool {
                for (const auto& item : layout_desc.bindings) {
                    if (item.slot == slot && item.type == type) {
                        return true;
                    }
                }
                return false;
            };

            auto addReflection = [&](const ShaderReflectionData* refl) {
                if (!refl) return;
                for (const auto& cb : refl->constant_buffers) {
                    if (!hasBinding(cb.slot, GfxBindingLayoutItem::VolatileConstantBuffer(0).type)) {
                        layout_desc.addItem(GfxBindingLayoutItem::VolatileConstantBuffer(cb.slot));
                        cb_slot = std::max(cb_slot, cb.slot + 1);
                    }
                }
                for (const auto& tex : refl->textures) {
                    const auto item = ShaderResourceKindToBindingItem(tex.kind, tex.slot, tex.array_size);
                    if (!hasBinding(tex.slot, item.type)) {
                        layout_desc.addItem(item);
                        tex_slot = std::max(tex_slot, tex.slot + 1);
                    }
                }
                for (const auto& samp : refl->samplers) {
                    if (!hasBinding(samp.slot, GfxBindingLayoutItem::Sampler(0).type)) {
                        layout_desc.addItem(GfxBindingLayoutItem::Sampler(samp.slot));
                        sampler_slot = std::max(sampler_slot, samp.slot + 1);
                    }
                }
            };

            addReflection(vs_refl);
            addReflection(ps_refl);

            tpl.binding_layout = m_binding_layout_cache->getOrCreate(layout_desc);
        }

        tpl.resolved = true;
        ++tpl.revision;
        ++m_global_revision;
        DO_INFO("MaterialSystem: resolved template '{}' (binding layout={})", name,
            tpl.binding_layout ? "ready" : "none");
        return true;
    }

    Bool MaterialSystem::resolveInstance(const String& name) {
        DO_PROFILE_SCOPE_CATEGORY("MaterialSystem::resolveInstance", "material");
        auto it = m_instances.find(name);
        if (it == m_instances.end()) {
            DO_ERROR("MaterialSystem::resolveInstance not found: {}", name);
            return false;
        }

        if (it->second.resolved) {
            return true;
        }

        auto& inst = it->second;

        if (!inst.tpl->resolved) {
            if (!resolveTemplate(inst.tpl->desc.name)) {
                return false;
            }
        }

        const auto& param_defs = inst.tpl->desc.param_defs;

        UnorderedMap<String, MaterialParamValue> resolved_params;
        getResolvedParams(name, resolved_params);

        if (m_texture_manager) {
            inst.textures.clear();
            inst.texture_descriptor_indices.clear();
            inst.texture_binding_set = {};
            inst.gpu_ready = false;
            for (const auto& def : param_defs) {
                auto param_it = resolved_params.find(def.name);
                if (param_it == resolved_params.end()) {
                    continue;
                }
                if (def.type == MaterialParamType::Texture2D ||
                    def.type == MaterialParamType::TextureCube) {
                    resolveTextureSlot(inst, def, param_it->second);
                }
            }
        }

        if (const auto it = resolved_params.find("metallic"); it != resolved_params.end()) {
            inst.metallic = it->second.f[0];
        }
        if (const auto it = resolved_params.find("roughness"); it != resolved_params.end()) {
            inst.roughness = it->second.f[0];
        }
        if (const auto it = resolved_params.find("ao"); it != resolved_params.end()) {
            inst.ao = it->second.f[0];
        }
        if (const auto it = resolved_params.find("emissive"); it != resolved_params.end()) {
            inst.emissive = Vector3f(it->second.f[0], it->second.f[1], it->second.f[2]);
        }

        inst.resolved = true;
        ++inst.revision;
        ++m_global_revision;
        DO_INFO("MaterialSystem: resolved instance '{}' (textures={}, bindless={})",
            name, inst.textures.size(), RenderSettings::IsBindlessActive());
        return true;
    }

    void MaterialSystem::resolveAll() {
        DO_PROFILE_SCOPE_CATEGORY("MaterialSystem::resolveAll", "material");
        for (auto& [name, tpl] : m_templates) {
            resolveTemplate(name);
        }
        for (auto& [name, inst] : m_instances) {
            resolveInstance(name);
        }
        DO_INFO("MaterialSystem: resolved {} template(s) and {} instance(s)", m_templates.size(), m_instances.size());
    }

    void MaterialSystem::prepare() {
        DO_PROFILE_SCOPE_CATEGORY("MaterialSystem::prepare", "frame");

        for (auto& [name, instance] : m_instances) {
            if (!instance.resolved && !resolveInstance(name)) {
                instance.gpu_ready = false;
                continue;
            }

            Bool changed = false;
            if (!instance.sampler) {
                instance.sampler = GDrawCommandList.createSampler(GfxSamplerDesc());
                if (instance.sampler) {
                    changed = true;
                }
            }

            Bool resources_ready = instance.sampler != nullptr;
            if (instance.texture_descriptor_indices.size() != instance.textures.size()) {
                instance.texture_descriptor_indices.resize(instance.textures.size(), -1);
                changed = true;
            }
            for (Size_t i = 0; i < instance.textures.size(); ++i) {
                const Texture2D* texture = instance.textures[i];
                const GfxTextureHandle gpu_handle = texture ? texture->getGpuHandle() : GfxTextureHandle{};
                const DescriptorIndex descriptor_index = texture ? texture->getDescriptorIndex() : -1;
                if (!gpu_handle || !gpu_handle->isGpuReady()) {
                    resources_ready = false;
                }
                if (RenderSettings::IsBindlessActive() && descriptor_index < 0) {
                    resources_ready = false;
                }
                if (instance.texture_descriptor_indices[i] != descriptor_index) {
                    instance.texture_descriptor_indices[i] = descriptor_index;
                    changed = true;
                }
            }

            const GfxBindingSetHandle previous_binding_set = instance.texture_binding_set;
            buildTextureBindingSet(instance);
            if (previous_binding_set.get() != instance.texture_binding_set.get()) {
                changed = true;
            }
            if (!RenderSettings::IsBindlessActive() &&
                (!instance.texture_binding_set || !instance.texture_binding_set->isGpuReady())) {
                resources_ready = false;
            }
            if (instance.gpu_ready != resources_ready) {
                instance.gpu_ready = resources_ready;
                changed = true;
            }
            if (changed) {
                ++instance.revision;
                ++m_global_revision;
            }
        }
    }

    Bool MaterialSystem::getResolvedMaterial(
        const String& instance_name,
        const UnorderedMap<String, UInt32>& permutation_overrides,
        ResolvedMaterial& out_material) {
        DO_PROFILE_SCOPE_CATEGORY("MaterialSystem::getResolvedMaterial", "material");

        const auto* inst = findInstance(instance_name);
        if (!inst) {
            DO_ERROR("MaterialSystem::getResolvedMaterial instance not found: {}", instance_name);
            return false;
        }

        if (!inst->resolved) {
            DO_ERROR("MaterialSystem::getResolvedMaterial instance not resolved: {}", instance_name);
            return false;
        }

        const auto* tpl = inst->tpl;
        if (!tpl || !tpl->resolved) {
            DO_ERROR("MaterialSystem::getResolvedMaterial template not resolved for: {}", instance_name);
            return false;
        }

        out_material.vertex_shader = tpl->vertex_shader;
        out_material.pixel_shader = tpl->pixel_shader;
        out_material.binding_layout = tpl->binding_layout;
        out_material.rasterizer = tpl->desc.rasterizer;
        out_material.depth_stencil = tpl->desc.depth_stencil;
        out_material.blend = tpl->desc.blend;
        out_material.textures = inst->textures;
        out_material.sampler = inst->sampler;
        out_material.revision = tpl->revision ^ inst->revision;

        out_material.parameter_data.clear();

        return true;
    }

    void MaterialSystem::getResolvedParams(const String& instance_name,
                                           UnorderedMap<String, MaterialParamValue>& out_params) const {
        const auto* instance = findInstance(instance_name);
        if (!instance) {
            return;
        }

        const auto* tpl = instance->tpl;
        if (!tpl) {
            return;
        }

        for (const auto& def : tpl->desc.param_defs) {
            out_params[def.name] = def.default_value;
        }

        for (const auto& [name, value] : instance->desc.param_overrides) {
            out_params[name] = value;
        }
    }

    Bool MaterialSystem::resolveTextureSlot(MaterialInstance& instance,
                                            const MaterialParamDef& def,
                                            MaterialParamValue value) {
        DO_PROFILE_SCOPE_CATEGORY("MaterialSystem::resolveTextureSlot", "texture");
        if (!m_texture_manager) {
            return false;
        }

        if (Texture2D* tex = value.texture) {
            instance.textures.push_back(tex);
            instance.texture_descriptor_indices.push_back(tex->getDescriptorIndex());
            return true;
        }

        if (Texture2D* fallback = m_texture_manager->getFallback()) {
            instance.textures.push_back(fallback);
            instance.texture_descriptor_indices.push_back(fallback->getDescriptorIndex());
        } else {
            DO_WARN("MaterialSystem: fallback texture unavailable for parameter '{}'", def.name);
        }
        return true;
    }

    Bool MaterialSystem::buildConstantBufferData(const String& instance_name,
                                                  const ShaderCBReflection& cb_reflection,
                                                  DynamicArray<UInt8>& out_data) const {
        DO_PROFILE_SCOPE_CATEGORY("MaterialSystem::buildConstantBufferData", "material");
        UnorderedMap<String, MaterialParamValue> params;
        getResolvedParams(instance_name, params);

        out_data.resize(cb_reflection.size);
        std::memset(out_data.data(), 0, cb_reflection.size);

        for (const auto& var : cb_reflection.variables) {
            auto param_it = params.find(var.name);
            if (param_it == params.end()) {
                continue;
            }

            const auto& value = param_it->second;
            const Size_t copy_size = var.size < sizeof(MaterialParamValue)
                ? static_cast<Size_t>(var.size) : sizeof(MaterialParamValue);

            if (var.offset + copy_size > cb_reflection.size) {
                DO_ERROR("MaterialSystem::buildConstantBufferData offset out of bounds for {}", var.name);
                continue;
            }

            std::memcpy(out_data.data() + var.offset, value.f, copy_size);
        }

        return true;
    }

    const MaterialInstance* MaterialSystem::getOrCreateInstance(
        const String& name,
        const String& template_name,
        const UnorderedMap<String, MaterialParamValue>& param_overrides) {
        DO_PROFILE_SCOPE_CATEGORY("MaterialSystem::getOrCreateInstance", "material");
        if (name.empty() || template_name.empty()) {
            DO_ERROR("MaterialSystem::getOrCreateInstance: name and template name are required");
            return nullptr;
        }

        auto it = m_instances.find(name);
        if (it != m_instances.end()) {
            MaterialInstance& existing = it->second;
            if (existing.desc.template_name == template_name &&
                ParamsEqual(existing.desc.param_overrides, param_overrides)) {
                return &existing;
            }
            existing.desc.template_name = template_name;
            existing.desc.param_overrides = param_overrides;
            existing.resolved = false;
            existing.gpu_ready = false;
            if (!resolveInstance(name)) {
                return nullptr;
            }
            return findInstance(name);
        }

        MaterialInstanceDesc desc;
        desc.name = name;
        desc.template_name = template_name;
        desc.param_overrides = param_overrides;

        if (!createInstance(desc)) {
            return nullptr;
        }

        if (!resolveInstance(name)) {
            return nullptr;
        }

        return findInstance(name);
    }

    GfxBindingSetHandle MaterialSystem::getTextureBindingSet(const MaterialInstance* instance) const {
        if (!instance) {
            return {};
        }
        return instance->texture_binding_set;
    }

    void MaterialSystem::buildTextureBindingSet(MaterialInstance& instance) {
        instance.texture_binding_set = {};

        if (instance.textures.empty() || !instance.sampler ||
            !m_binding_layout_cache || !m_binding_set_cache) {
            return;
        }

        const auto* base_color = instance.textures[0];
        const auto* metallic_rough = instance.textures.size() > 1 ? instance.textures[1] : instance.textures[0];

        const GfxTextureHandle base_handle = base_color->getGpuHandle();
        const GfxTextureHandle metallic_handle = metallic_rough->getGpuHandle();
        if (!base_handle || !metallic_handle) {
            return;
        }

        const auto texture_layout = m_binding_layout_cache->getOrCreate(
            GfxBindingLayoutDesc()
                .setVisibility(GfxShaderType::Pixel)
                .setRegisterSpaceIsDescriptorSet(true)
                .setRegisterSpace(static_cast<UInt32>(ShaderParameterSet::Material))
                .addItem(GfxBindingLayoutItem::Sampler(shader_bindings::kMaterialBindingSampler))
                .addItem(GfxBindingLayoutItem::Texture_SRV(shader_bindings::kMaterialBindingBaseColor))
                .addItem(GfxBindingLayoutItem::Texture_SRV(shader_bindings::kMaterialBindingMetallicRough)));

        GfxLogicalBindingSetDesc set_desc;
        set_desc.addItem(GfxLogicalBindingItem::Sampler(shader_bindings::kMaterialBindingSampler, instance.sampler));
        set_desc.addItem(GfxLogicalBindingItem::Texture_SRV(shader_bindings::kMaterialBindingBaseColor, base_handle));
        set_desc.addItem(GfxLogicalBindingItem::Texture_SRV(shader_bindings::kMaterialBindingMetallicRough, metallic_handle));

        instance.texture_binding_set = m_binding_set_cache->getOrCreate(
            GDrawCommandList,
            set_desc,
            texture_layout,
            m_binding_layout_cache->getLayoutGeneration(texture_layout));
    }

    void MaterialSystem::invalidateForShader(const String& shader_name) {
        DO_PROFILE_SCOPE_CATEGORY("MaterialSystem::invalidateForShader", "material");
        for (auto& [name, tpl] : m_templates) {
            if (tpl.desc.shader_name == shader_name) {
                tpl.resolved = false;
                tpl.vertex_shader = nullptr;
                tpl.pixel_shader = nullptr;
                tpl.binding_layout = nullptr;
                tpl.revision++;
            }
        }

        for (auto& [name, inst] : m_instances) {
            if (inst.tpl && inst.tpl->desc.shader_name == shader_name) {
                inst.resolved = false;
                inst.gpu_ready = false;
                inst.revision++;
            }
        }

        ++m_global_revision;
        DO_INFO("MaterialSystem: invalidated materials for shader '{}'", shader_name);
    }

    void MaterialSystem::invalidateAll() {
        DO_PROFILE_SCOPE_CATEGORY("MaterialSystem::invalidateAll", "material");
        for (auto& [name, tpl] : m_templates) {
            tpl.resolved = false;
        }
        for (auto& [name, inst] : m_instances) {
            inst.resolved = false;
            inst.gpu_ready = false;
            inst.texture_binding_set = {};
            inst.revision++;
        }
        ++m_global_revision;
        DO_INFO("MaterialSystem: invalidated all material templates and instances");
    }

} // namespace dodoe
