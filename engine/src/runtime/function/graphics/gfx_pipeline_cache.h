// do@Redlive

#pragma once

#include "dopch.h"

#include <mutex>

#include "gfx.h"
#include "gfx_pipeline_key.h"

namespace dodoe {

    class DrawCommandList;

    class GfxPipelineCache {
        GfxDeviceHandle m_device{};
        mutable std::mutex m_mutex{};
        mutable UnorderedMap<GfxPipelineCacheKey, GfxGraphicsPipelineHandle, GfxPipelineCacheKeyHash> m_pipelines{};

        [[nodiscard]] static GfxPipelineCacheKey BuildCacheKey(
            const GfxGraphicsPipelineDesc& pipeline_desc,
            const GfxFramebufferInfo& framebuffer_info);

    public:
        void initialize(const GfxDeviceHandle& device);
        void shutdown();

        [[nodiscard]] GfxGraphicsPipelineHandle resolveGraphicsPipeline(
            const GfxGraphicsPipelineDesc& pipeline_desc,
            const GfxFramebufferInfo& framebuffer_info,
            DrawCommandList& command_list) const;

        void clear();
        [[nodiscard]] Size_t size() const;
    };

} // dodoe
