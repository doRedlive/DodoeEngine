// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/function/graphics/gfx.h"
#include <mutex>

namespace dodoe {

    class GfxContext;
    class DrawCommandList;

    enum class BindingSetFrequency : UInt8 {
        Global,
        Material,
        Pass,
        Draw,
    };

    struct BindingResourceCacheCreateInfo {
        GfxContext* gfx_context{nullptr};
    };

    // Deduplicates the GPU objects that describe how a draw reads its data:
    // descriptor set layouts, descriptor sets, and vertex input layouts.
    //
    // All three are created from a description and own nothing beyond the object
    // itself, so they share one table and one lifetime. The lookup key is an
    // implementation detail of this class and is never exposed.
    class BindingResourceCache : public Managed<BindingResourceCache, BindingResourceCacheCreateInfo> {
        friend class Managed<BindingResourceCache, BindingResourceCacheCreateInfo>;

        struct LayoutEntry {
            Size_t hash{0};
            GfxBindingLayoutDesc desc{};
            GfxBindingLayoutHandle layout{};
        };

        struct SetEntry {
            GfxBindingLayoutHandle layout{};
            GfxLogicalBindingSetDesc desc{};
            GfxBindingSetHandle binding_set{};
        };

        struct InputLayoutEntry {
            Size_t hash{0};
            GfxShaderHandle shader{};
            DynamicArray<GfxVertexAttributeDesc> attributes{};
            GfxInputLayoutHandle layout{};
        };

        GfxContext* m_gfx_context{nullptr};
        mutable std::mutex m_mutex{};
        UnorderedMap<Size_t, DynamicArray<LayoutEntry>> m_layouts{};
        UnorderedMap<Size_t, DynamicArray<SetEntry>> m_binding_sets{};
        UnorderedMap<Size_t, DynamicArray<InputLayoutEntry>> m_input_layouts{};

    public:
        GfxBindingLayoutHandle getOrCreate(const GfxBindingLayoutDesc& desc);

        GfxBindingSetHandle getOrCreate(DrawCommandList& command_list,
                                        const GfxLogicalBindingSetDesc& desc,
                                        GfxBindingLayoutHandle layout);

        GfxInputLayoutHandle getOrCreate(const DynamicArray<GfxVertexAttributeDesc>& attributes,
                                         GfxShaderHandle vertex_shader);

        void invalidateForResource(const void* resource_ptr);
        void invalidateForLayout(GfxBindingLayoutHandle layout);
        void clear();

        [[nodiscard]] Size_t size() const;

    private:
        Bool initialize(const BindingResourceCacheCreateInfo& info);
        void shutdown();
    };

} // namespace dodoe
