// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/function/graphics/gfx.h"

namespace dodoe {

    class DrawCommandList;

    class RenderGraphFramebufferPool {
        struct AttachmentRef {
            const void* texture_ptr{nullptr};
            UInt32 mip{0};
            UInt32 layer{0};

            [[nodiscard]] Bool operator==(const AttachmentRef&) const = default;
        };

        struct Key {
            DynamicArray<AttachmentRef> color_refs{};
            AttachmentRef depth_ref{};
            UInt32 sample_count{1};

            [[nodiscard]] Size_t computeHash() const;
            [[nodiscard]] Bool operator==(const Key&) const = default;
        };

        struct Entry {
            Key key{};
            GfxFramebufferHandle framebuffer{};
        };

        UnorderedMap<Size_t, DynamicArray<Entry>> m_entries{};

    public:
        RenderGraphFramebufferPool() = default;

        GfxFramebufferHandle acquire(DrawCommandList& command_list, const GfxFramebufferDesc& desc);
        void invalidateTexture(const void* texture_ptr);
        void reset();

        [[nodiscard]] Size_t size() const;
    };

} // dodoe
