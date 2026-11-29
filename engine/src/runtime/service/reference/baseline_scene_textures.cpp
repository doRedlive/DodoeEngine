// do@Redlive

#include "baseline_scene_textures.h"

#include "runtime/core/math/math.h"

namespace dodoe {

    Bool BaselineSceneTextures::matches(const Vector2i& extent) const {
        return m_gbuffer_framebuffer && m_gbuffer_framebuffer->isGpuReady() &&
            m_extent == extent &&
            m_velocity && m_velocity->isGpuReady() &&
            m_scene_color && m_scene_color->isGpuReady() &&
            m_temporal_aa_history[0] && m_temporal_aa_history[0]->isGpuReady() &&
            m_temporal_aa_history[1] && m_temporal_aa_history[1]->isGpuReady() &&
            !m_exposure_lods.empty() && !m_exposure_lod_framebuffers.empty() &&
            m_exposure_state[0] && m_exposure_state[0]->isGpuReady() &&
            m_exposure_state[1] && m_exposure_state[1]->isGpuReady() &&
            m_pick_id && m_pick_id->isGpuReady() &&
            m_pick_framebuffer && m_pick_framebuffer->isGpuReady();
    }

    GfxTextureHandle BaselineSceneTextures::CreateColorTarget(GfxDeviceHandle device, UInt32 width, UInt32 height,
                                                              GfxFormat format, const char* name) {
        GfxTextureDesc desc;
        desc.setDimension(GfxTextureDimension::Texture2D)
            .setFormat(format)
            .setWidth(width)
            .setHeight(height)
            .setIsRenderTarget(true)
            .enableAutomaticStateTracking(GfxResourceStates::RenderTarget)
            .setDebugName(name);
        auto texture = create_ref<GfxTexture>(desc, name);
        texture->initializeGpu(device);
        return texture;
    }

    GfxTextureHandle BaselineSceneTextures::CreateDepthTarget(GfxDeviceHandle device, UInt32 width, UInt32 height,
                                                              const char* name) {
        GfxTextureDesc desc;
        desc.setDimension(GfxTextureDimension::Texture2D)
            .setFormat(GfxFormat::D32)
            .setWidth(width)
            .setHeight(height)
            .setIsRenderTarget(true)
            .enableAutomaticStateTracking(GfxResourceStates::DepthWrite)
            .setDebugName(name);
        auto texture = create_ref<GfxTexture>(desc, name);
        texture->initializeGpu(device);
        return texture;
    }

    GfxFramebufferHandle BaselineSceneTextures::CreateFramebuffer(GfxDeviceHandle device,
                                                                  const DynamicArray<GfxTextureHandle>& colors,
                                                                  const GfxTextureHandle& depth) {
        GfxFramebufferDesc desc;
        for (const auto& color : colors) {
            desc.addColorAttachment(color);
        }
        if (depth) {
            desc.setDepthAttachment(depth);
        }
        auto framebuffer = create_ref<GfxFramebuffer>(desc);
        framebuffer->initializeGpu(device);
        return framebuffer;
    }

    void BaselineSceneTextures::createExposureChain(GfxDeviceHandle device, const Vector2i& extent) {
        m_exposure_lods.clear();
        m_exposure_lod_framebuffers.clear();
        Vector2i size(Math::Max(extent.x / 4, 1), Math::Max(extent.y / 4, 1));
        const Vector2i min_size(1, 1);
        while (true) {
            GfxTextureHandle lod = CreateColorTarget(device,
                static_cast<UInt32>(size.x), static_cast<UInt32>(size.y),
                GfxFormat::R32_FLOAT, "ExposureLod");
            m_exposure_lods.push_back(std::move(lod));
            m_exposure_lod_framebuffers.push_back(CreateFramebuffer(device, {m_exposure_lods.back()}));
            if (size.x <= 1 && size.y <= 1) {
                break;
            }
            size = Math::Max(size / 2, min_size);
        }
        for (UInt32 i = 0; i < 2u; ++i) {
            m_exposure_state[i] = CreateColorTarget(device, 1, 1, GfxFormat::R32_FLOAT, "ExposureState");
            m_exposure_state_framebuffer[i] = CreateFramebuffer(device, {m_exposure_state[i]});
        }
        m_exposure_index = 0;
        m_exposure_reset = true;
    }

    Bool BaselineSceneTextures::create(GfxDeviceHandle device, const Vector2i& extent) {
        if (extent.x <= 0 || extent.y <= 0) {
            return false;
        }
        release();

        const UInt32 width = static_cast<UInt32>(extent.x);
        const UInt32 height = static_cast<UInt32>(extent.y);

        m_gbuffer_a = CreateColorTarget(device, width, height, GfxFormat::RGBA8_UNORM, "BaselineGBufferA");
        m_gbuffer_b = CreateColorTarget(device, width, height, GfxFormat::RGBA8_UNORM, "BaselineGBufferB");
        m_gbuffer_c = CreateColorTarget(device, width, height, GfxFormat::RGBA8_UNORM, "BaselineGBufferC");
        m_gbuffer_d = CreateColorTarget(device, width, height, GfxFormat::RGBA8_UNORM, "BaselineGBufferD");
        m_gbuffer_depth = CreateDepthTarget(device, width, height, "BaselineGBufferDepth");
        m_velocity = CreateColorTarget(device, width, height, GfxFormat::RG16_FLOAT, "SceneVelocity");
        m_scene_color = CreateColorTarget(device, width, height, GfxFormat::RGBA16_FLOAT, "BaselineSceneColor");
        m_gbuffer_framebuffer = CreateFramebuffer(device,
            {m_scene_color, m_gbuffer_a, m_gbuffer_b, m_gbuffer_c, m_gbuffer_d, m_velocity}, m_gbuffer_depth);

        m_lighting_framebuffer = CreateFramebuffer(device, {m_scene_color});
        m_sprite_framebuffer = CreateFramebuffer(device, {m_scene_color}, m_gbuffer_depth);

        m_tone_map_color = CreateColorTarget(device, width, height, GfxFormat::RGBA8_UNORM, "BaselineToneMapColor");
        m_tone_map_framebuffer = CreateFramebuffer(device, {m_tone_map_color});

        for (UInt32 i = 0; i < 2u; ++i) {
            m_temporal_aa_history[i] = CreateColorTarget(device, width, height, GfxFormat::RGBA16_FLOAT, "TemporalAAHistory");
            m_temporal_aa_framebuffer[i] = CreateFramebuffer(device, {m_temporal_aa_history[i]});
        }
        m_temporal_aa_index = 0;

        createExposureChain(device, extent);

        m_pick_id = CreateColorTarget(device, width, height, GfxFormat::R32_UINT, "BaselinePickId");
        m_pick_framebuffer = CreateFramebuffer(device, {m_pick_id}, m_gbuffer_depth);

        m_extent = extent;
        return m_gbuffer_framebuffer->isGpuReady();
    }

    void BaselineSceneTextures::release() {
        m_gbuffer_a = nullptr;
        m_gbuffer_b = nullptr;
        m_gbuffer_c = nullptr;
        m_gbuffer_d = nullptr;
        m_gbuffer_depth = nullptr;
        m_velocity = nullptr;
        m_gbuffer_framebuffer = nullptr;
        m_scene_color = nullptr;
        m_lighting_framebuffer = nullptr;
        m_sprite_framebuffer = nullptr;
        m_tone_map_color = nullptr;
        m_tone_map_framebuffer = nullptr;
        m_exposure_lods.clear();
        m_exposure_lod_framebuffers.clear();
        m_pick_id = nullptr;
        m_pick_framebuffer = nullptr;
        for (UInt32 i = 0; i < 2u; ++i) {
            m_temporal_aa_history[i] = nullptr;
            m_temporal_aa_framebuffer[i] = nullptr;
            m_exposure_state[i] = nullptr;
            m_exposure_state_framebuffer[i] = nullptr;
        }
        m_extent = Vector2i(0, 0);
    }

    void BaselineSceneTextures::flipTemporalAA() {
        m_temporal_aa_index = (m_temporal_aa_index + 1u) % 2u;
    }

    const GfxTextureHandle& BaselineSceneTextures::getTemporalAAHistoryRead() const {
        return m_temporal_aa_history[(m_temporal_aa_index + 1u) % 2u];
    }

    const GfxTextureHandle& BaselineSceneTextures::getTemporalAAHistoryWrite() const {
        return m_temporal_aa_history[m_temporal_aa_index];
    }

    cutie::IFramebuffer* BaselineSceneTextures::getTemporalAAWriteFramebuffer() const {
        return m_temporal_aa_framebuffer[m_temporal_aa_index]->getRHI();
    }

    const cutie::FramebufferInfo& BaselineSceneTextures::getTemporalAAFramebufferInfo() const {
        return m_temporal_aa_framebuffer[0]->getFramebufferInfo().getRHI();
    }

    cutie::IFramebuffer* BaselineSceneTextures::getExposureLodFramebuffer(Size_t level) const {
        return level < m_exposure_lod_framebuffers.size()
            ? m_exposure_lod_framebuffers[level]->getRHI() : nullptr;
    }

    void BaselineSceneTextures::flipExposure() {
        m_exposure_index = (m_exposure_index + 1u) % 2u;
    }

    Bool BaselineSceneTextures::consumeExposureReset() {
        const Bool reset = m_exposure_reset;
        m_exposure_reset = false;
        return reset;
    }

    const GfxTextureHandle& BaselineSceneTextures::getExposureStateRead() const {
        return m_exposure_state[(m_exposure_index + 1u) % 2u];
    }

    const GfxTextureHandle& BaselineSceneTextures::getExposureStateWrite() const {
        return m_exposure_state[m_exposure_index];
    }

    cutie::IFramebuffer* BaselineSceneTextures::getExposureWriteFramebuffer() const {
        return m_exposure_state_framebuffer[m_exposure_index]->getRHI();
    }

} // namespace dodoe
