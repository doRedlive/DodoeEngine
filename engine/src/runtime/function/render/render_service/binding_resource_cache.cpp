// do@Redlive

#include "binding_resource_cache.h"

#include "runtime/function/graphics/draw_command_list.h"
#include "runtime/function/graphics/gfx_context.h"

namespace dodoe {

    namespace {

        Size_t HashBindingLayoutDesc(const GfxBindingLayoutDesc& desc) {
            Size_t h = 0;
            hash_combine(h, static_cast<Size_t>(desc.visibility));
            hash_combine(h, static_cast<Size_t>(desc.registerSpace));
            hash_combine(h, static_cast<Bool>(desc.registerSpaceIsDescriptorSet));
            hash_combine(h, desc.bindingOffsets.shaderResource);
            hash_combine(h, desc.bindingOffsets.sampler);
            hash_combine(h, desc.bindingOffsets.constantBuffer);
            hash_combine(h, desc.bindingOffsets.unorderedAccess);
            hash_combine(h, desc.bindings.size());
            for (Size_t i = 0; i < desc.bindings.size(); ++i) {
                hash_combine(h, static_cast<Size_t>(desc.bindings[i].type));
                hash_combine(h, static_cast<Size_t>(desc.bindings[i].slot));
                hash_combine(h, static_cast<Size_t>(desc.bindings[i].size));
            }
            return h;
        }

        Bool EqualBindingLayout(const GfxBindingLayoutDesc& a, const GfxBindingLayoutDesc& b) {
            if (a.visibility != b.visibility || a.registerSpace != b.registerSpace ||
                a.registerSpaceIsDescriptorSet != b.registerSpaceIsDescriptorSet ||
                a.bindingOffsets.shaderResource != b.bindingOffsets.shaderResource ||
                a.bindingOffsets.sampler != b.bindingOffsets.sampler ||
                a.bindingOffsets.constantBuffer != b.bindingOffsets.constantBuffer ||
                a.bindingOffsets.unorderedAccess != b.bindingOffsets.unorderedAccess ||
                a.bindings.size() != b.bindings.size()) return false;
            for (Size_t i = 0; i < a.bindings.size(); ++i)
                if (a.bindings[i].type != b.bindings[i].type || a.bindings[i].slot != b.bindings[i].slot ||
                    a.bindings[i].size != b.bindings[i].size) return false;
            return true;
        }

        void HashLogicalBindingItem(Size_t& h, const GfxLogicalBindingItem& item) {
            hash_combine(h, static_cast<Size_t>(item.type));
            hash_combine(h, static_cast<Size_t>(item.slot));
            hash_combine(h, static_cast<Size_t>(item.array_element));
            hash_combine(h, reinterpret_cast<Size_t>(item.texture.get()));
            hash_combine(h, reinterpret_cast<Size_t>(item.buffer.get()));
            hash_combine(h, reinterpret_cast<Size_t>(item.sampler.Get()));
            hash_combine(h, static_cast<Size_t>(item.format));
            hash_combine(h, static_cast<Size_t>(item.dimension));
            hash_combine(h, static_cast<Size_t>(item.raw_data[0]));
            hash_combine(h, static_cast<Size_t>(item.raw_data[1]));
        }

        Bool EqualLogicalBindingSet(const GfxLogicalBindingSetDesc& a, const GfxLogicalBindingSetDesc& b) {
            if (a.bindings.size() != b.bindings.size()) return false;
            for (Size_t i = 0; i < a.bindings.size(); ++i) {
                const auto& lhs = a.bindings[i];
                const auto& rhs = b.bindings[i];
                if (lhs.type != rhs.type || lhs.slot != rhs.slot || lhs.array_element != rhs.array_element ||
                    lhs.texture.get() != rhs.texture.get() || lhs.buffer.get() != rhs.buffer.get() ||
                    lhs.sampler.Get() != rhs.sampler.Get() || lhs.format != rhs.format ||
                    lhs.dimension != rhs.dimension ||
                    lhs.raw_data[0] != rhs.raw_data[0] || lhs.raw_data[1] != rhs.raw_data[1]) {
                    return false;
                }
            }
            return true;
        }

        Size_t HashInputLayout(const DynamicArray<GfxVertexAttributeDesc>& attributes, GfxShaderHandle vertex_shader) {
            Size_t h = reinterpret_cast<Size_t>(vertex_shader.Get());
            hash_combine(h, attributes.size());
            for (const auto& attr : attributes) {
                hash_combine(h, std::hash<std::string>{}(attr.name));
                hash_combine(h, static_cast<Size_t>(attr.format));
                hash_combine(h, static_cast<Size_t>(attr.arraySize));
                hash_combine(h, static_cast<Size_t>(attr.bufferIndex));
                hash_combine(h, static_cast<Size_t>(attr.offset));
                hash_combine(h, static_cast<Size_t>(attr.elementStride));
                hash_combine(h, static_cast<Size_t>(attr.isInstanced));
            }
            return h;
        }

        Bool EqualInputLayout(const DynamicArray<GfxVertexAttributeDesc>& a,
                              const DynamicArray<GfxVertexAttributeDesc>& b) {
            if (a.size() != b.size()) return false;
            for (Size_t i = 0; i < a.size(); ++i) {
                if (a[i].name != b[i].name || a[i].format != b[i].format ||
                    a[i].arraySize != b[i].arraySize || a[i].bufferIndex != b[i].bufferIndex ||
                    a[i].offset != b[i].offset || a[i].elementStride != b[i].elementStride ||
                    a[i].isInstanced != b[i].isInstanced) {
                    return false;
                }
            }
            return true;
        }

    } // namespace

    Bool BindingResourceCache::initialize(const BindingResourceCacheCreateInfo& info) {
        DO_PROFILE_SCOPE_CATEGORY("BindingResourceCache::initialize", "startup");
        m_gfx_context = info.gfx_context;
        DO_ASSERT(m_gfx_context != nullptr, "BindingResourceCache requires gfx_context");
        if (!m_gfx_context) {
            DO_ERROR("BindingResourceCache::initialize: graphics context is unavailable");
        }
        return m_gfx_context != nullptr;
    }

    void BindingResourceCache::shutdown() {
        std::lock_guard<std::mutex> lock(m_mutex);
        DO_PROFILE_SCOPE_CATEGORY("BindingResourceCache::shutdown", "shutdown");
        DO_INFO("BindingResourceCache: releasing {} layout(s), {} binding set(s), {} input layout(s)",
                m_layouts.size(), m_binding_sets.size(), m_input_layouts.size());
        m_layouts.clear();
        m_binding_sets.clear();
        m_input_layouts.clear();
        m_gfx_context = nullptr;
    }

    GfxBindingLayoutHandle BindingResourceCache::getOrCreate(const GfxBindingLayoutDesc& desc) {
        DO_PROFILE_SCOPE_CATEGORY("BindingResourceCache::getOrCreateLayout", "resource-cache");
        const Size_t hash = HashBindingLayoutDesc(desc);
        std::lock_guard<std::mutex> lock(m_mutex);
        auto& bucket = m_layouts[hash];
        for (const auto& entry : bucket) {
            if (EqualBindingLayout(entry.desc, desc)) {
                return entry.layout;
            }
        }
        auto layout = m_gfx_context->getDevice()->createBindingLayout(desc);
        if (layout) {
            bucket.push_back({hash, desc, layout});
        }
        return layout;
    }

    GfxBindingSetHandle BindingResourceCache::getOrCreate(DrawCommandList& command_list,
                                                          const GfxLogicalBindingSetDesc& desc,
                                                          GfxBindingLayoutHandle layout) {
        std::lock_guard<std::mutex> lock(m_mutex);
        Size_t hash = reinterpret_cast<Size_t>(layout.Get());
        hash_combine(hash, desc.bindings.size());
        for (const auto& item : desc.bindings) {
            HashLogicalBindingItem(hash, item);
        }

        auto& bucket = m_binding_sets[hash];
        for (Size_t i = 0; i < bucket.size(); ++i) {
            SetEntry& entry = bucket[i];
            if (entry.layout != layout || !EqualLogicalBindingSet(entry.desc, desc)) {
                continue;
            }
            if (!entry.binding_set) {
                bucket[i] = std::move(bucket.back());
                bucket.pop_back();
                break;
            }
            if (!entry.binding_set->isGpuReady()) {
                command_list.requestRealize(entry.binding_set);
            }
            return entry.binding_set;
        }

        auto binding_set = command_list.createBindingSet(desc, layout);
        if (binding_set) {
            bucket.push_back({layout, desc, binding_set});
        }
        return binding_set;
    }

    GfxInputLayoutHandle BindingResourceCache::getOrCreate(
        const DynamicArray<GfxVertexAttributeDesc>& attributes,
        GfxShaderHandle vertex_shader)
    {
        DO_PROFILE_SCOPE_CATEGORY("BindingResourceCache::getOrCreateInputLayout", "resource-cache");
        const Size_t hash = HashInputLayout(attributes, vertex_shader);

        std::lock_guard<std::mutex> lock(m_mutex);
        auto& bucket = m_input_layouts[hash];
        for (const auto& entry : bucket) {
            if (entry.shader == vertex_shader && EqualInputLayout(entry.attributes, attributes)) {
                return entry.layout;
            }
        }

        DynamicArray<GfxVertexAttributeDesc> remapped = attributes;
        for (UInt32 index = 0; index < remapped.size(); ++index) {
            remapped[index].setName("TEXCOORD" + std::to_string(index));
        }

        auto input_layout = m_gfx_context->getDevice()->createInputLayout(
            remapped.data(),
            static_cast<UInt32>(remapped.size()),
            vertex_shader);
        if (input_layout) {
            bucket.push_back({hash, vertex_shader, attributes, input_layout});
        }
        return input_layout;
    }

    void BindingResourceCache::invalidateForResource(const void* resource_ptr) {
        std::lock_guard<std::mutex> lock(m_mutex);
        DO_PROFILE_SCOPE_CATEGORY("BindingResourceCache::invalidateForResource", "resource-cache");
        for (auto it = m_binding_sets.begin(); it != m_binding_sets.end();) {
            auto& bucket = it->second;
            for (Size_t i = 0; i < bucket.size();) {
                Bool references = false;
                for (const auto& item : bucket[i].desc.bindings) {
                    if (item.texture.get() == resource_ptr || item.buffer.get() == resource_ptr) {
                        references = true;
                        break;
                    }
                }
                if (references) {
                    bucket[i] = std::move(bucket.back());
                    bucket.pop_back();
                } else {
                    ++i;
                }
            }
            if (bucket.empty()) {
                it = m_binding_sets.erase(it);
            } else {
                ++it;
            }
        }
    }

    void BindingResourceCache::invalidateForLayout(GfxBindingLayoutHandle layout) {
        std::lock_guard<std::mutex> lock(m_mutex);
        DO_PROFILE_SCOPE_CATEGORY("BindingResourceCache::invalidateForLayout", "resource-cache");
        for (auto it = m_binding_sets.begin(); it != m_binding_sets.end();) {
            auto& bucket = it->second;
            for (Size_t i = 0; i < bucket.size();) {
                if (bucket[i].layout == layout) {
                    bucket[i] = std::move(bucket.back());
                    bucket.pop_back();
                } else {
                    ++i;
                }
            }
            if (bucket.empty()) {
                it = m_binding_sets.erase(it);
            } else {
                ++it;
            }
        }
    }

    void BindingResourceCache::clear() {
        std::lock_guard<std::mutex> lock(m_mutex);
        DO_PROFILE_SCOPE_CATEGORY("BindingResourceCache::clear", "resource-cache");
        m_layouts.clear();
        m_binding_sets.clear();
        m_input_layouts.clear();
    }

    Size_t BindingResourceCache::size() const {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_layouts.size() + m_binding_sets.size() + m_input_layouts.size();
    }

} // namespace dodoe
