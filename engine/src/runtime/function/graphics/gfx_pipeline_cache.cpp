// do@Redlive

#include "gfx_pipeline_cache.h"

#include "draw_command_list.h"

namespace dodoe {

    void GfxPipelineCache::initialize(const GfxDeviceHandle& device) {
        DO_PROFILE_SCOPE_CATEGORY("GfxPipelineCache::initialize", "startup");
        m_device = device;
        DO_ASSERT(m_device != nullptr, "GfxPipelineCache requires a valid device");
    }

    void GfxPipelineCache::shutdown() {
        DO_PROFILE_SCOPE_CATEGORY("GfxPipelineCache::shutdown", "shutdown");
        std::lock_guard<std::mutex> lock(m_mutex);
        DO_INFO("GfxPipelineCache: releasing {} graphics pipeline(s)", m_pipelines.size());
        m_pipelines.clear();
        m_device = nullptr;
    }

    GfxGraphicsPipelineHandle GfxPipelineCache::resolveGraphicsPipeline(
        const GfxGraphicsPipelineDesc& pipeline_desc,
        const GfxFramebufferInfo& framebuffer_info,
        DrawCommandList& command_list) const
    {
        DO_ASSERT(m_device != nullptr, "GfxPipelineCache device is null");

        GfxGraphicsPipelineDesc effective_desc = pipeline_desc;
        if (framebuffer_info.getSampleCount() > 1) {
            GfxRasterState raster_state = effective_desc.renderState.rasterState;
            raster_state.enableMultisample();
            raster_state.setForcedSampleCount(static_cast<UInt8>(framebuffer_info.getSampleCount()));
            effective_desc.renderState.setRasterState(raster_state);
        }

        const auto cache_key = BuildCacheKey(effective_desc, framebuffer_info);
        std::lock_guard<std::mutex> lock(m_mutex);
        const auto cache_it = m_pipelines.find(cache_key);
        if (cache_it != m_pipelines.end()) {
            if (!cache_it->second->isGpuReady()) {
                command_list.requestRealize(cache_it->second);
            }
            return cache_it->second;
        }

        auto handle = command_list.createGraphicsPipeline(effective_desc, framebuffer_info);
        if (!handle) {
            DO_ERROR("GfxPipelineCache: failed to create graphics pipeline");
            return {};
        }
        m_pipelines.emplace(cache_key, handle);
        return handle;
    }

    void GfxPipelineCache::clear() {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_pipelines.clear();
    }

    Size_t GfxPipelineCache::size() const {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_pipelines.size();
    }

    GfxPipelineCacheKey GfxPipelineCache::BuildCacheKey(
        const GfxGraphicsPipelineDesc& pipeline_desc,
        const GfxFramebufferInfo& framebuffer_info)
    {
        GfxPipelineCacheKey key{};
        key.primitive_type = pipeline_desc.primType;
        key.patch_control_points = pipeline_desc.patchControlPoints;
        key.input_layout = pipeline_desc.inputLayout.Get();
        key.vertex_shader = pipeline_desc.VS.Get();
        key.hull_shader = pipeline_desc.HS.Get();
        key.domain_shader = pipeline_desc.DS.Get();
        key.geometry_shader = pipeline_desc.GS.Get();
        key.pixel_shader = pipeline_desc.PS.Get();
        key.binding_layouts.reserve(pipeline_desc.bindingLayouts.size());
        for (const auto& binding_layout : pipeline_desc.bindingLayouts) {
            key.binding_layouts.push_back(binding_layout.Get());
        }
        key.render_state = pipeline_desc.renderState;
        key.shading_rate_state = pipeline_desc.shadingRateState;
        key.framebuffer_info = framebuffer_info;
        return key;
    }

} // dodoe
