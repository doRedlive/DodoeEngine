// do@Redlive

#include "render_graph_framebuffer_pool.h"

#include "runtime/core/math/math.h"
#include "runtime/function/graphics/draw_command_list.h"

namespace dodoe {

    Size_t RenderGraphFramebufferPool::Key::computeHash() const {
        Size_t h = 0;
        for (const auto& ref : color_refs) {
            hash_combine(h, ref.texture_ptr);
            hash_combine(h, ref.mip);
            hash_combine(h, ref.layer);
        }
        hash_combine(h, depth_ref.texture_ptr);
        hash_combine(h, depth_ref.mip);
        hash_combine(h, depth_ref.layer);
        hash_combine(h, sample_count);
        return h;
    }

    GfxFramebufferHandle RenderGraphFramebufferPool::acquire(DrawCommandList& command_list,
                                                            const GfxFramebufferDesc& desc) {
        DO_PROFILE_SCOPE_CATEGORY("RenderGraphFramebufferPool::acquire", "resource-cache");

        Key key{};
        for (const auto& color : desc.colors()) {
            key.color_refs.push_back({color.get(), 0, 0});
        }
        if (desc.depth()) {
            key.depth_ref = {desc.depth().get(), 0, 0};
        }
        const GfxTextureHandle first = !desc.colors().empty() ? desc.colors().front() : desc.depth();
        if (first) {
            key.sample_count = first->getDesc().sampleCount;
        }

        auto& bucket = m_entries[key.computeHash()];
        for (auto& entry : bucket) {
            if (entry.key == key) {
                if (!entry.framebuffer) {
                    entry.framebuffer = command_list.createFramebuffer(desc);
                } else if (!entry.framebuffer->isGpuReady()) {
                    command_list.requestRealize(entry.framebuffer);
                }
                return entry.framebuffer;
            }
        }

        auto framebuffer = command_list.createFramebuffer(desc);
        bucket.push_back({key, framebuffer});
        return framebuffer;
    }

    void RenderGraphFramebufferPool::invalidateTexture(const void* texture_ptr) {
        DO_PROFILE_SCOPE_CATEGORY("RenderGraphFramebufferPool::invalidateTexture", "resource-cache");
        for (auto it = m_entries.begin(); it != m_entries.end();) {
            auto& bucket = it->second;
            for (Size_t i = 0; i < bucket.size();) {
                const Key& key = bucket[i].key;
                Bool references_texture = key.depth_ref.texture_ptr == texture_ptr;
                for (const auto& ref : key.color_refs) {
                    if (ref.texture_ptr == texture_ptr) {
                        references_texture = true;
                        break;
                    }
                }
                if (references_texture) {
                    bucket[i] = std::move(bucket.back());
                    bucket.pop_back();
                } else {
                    ++i;
                }
            }
            if (bucket.empty()) {
                it = m_entries.erase(it);
            } else {
                ++it;
            }
        }
    }

    void RenderGraphFramebufferPool::reset() {
        DO_PROFILE_SCOPE_CATEGORY("RenderGraphFramebufferPool::reset", "resource-cache");
        m_entries.clear();
    }

    Size_t RenderGraphFramebufferPool::size() const {
        Size_t count = 0;
        for (const auto& [hash, bucket] : m_entries) {
            (void)hash;
            count += bucket.size();
        }
        return count;
    }

} // dodoe
