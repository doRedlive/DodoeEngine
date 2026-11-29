// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/function/graphics/gfx.h"

namespace dodoe {

    class BaselineSceneTextures {
        Vector2i m_extent{0, 0};

        GfxTextureHandle m_gbuffer_a{};
        GfxTextureHandle m_gbuffer_b{};
        GfxTextureHandle m_gbuffer_c{};
        GfxTextureHandle m_gbuffer_d{};
        GfxTextureHandle m_gbuffer_depth{};
        GfxTextureHandle m_velocity{};
        GfxFramebufferHandle m_gbuffer_framebuffer{};

        GfxTextureHandle m_scene_color{};
        GfxFramebufferHandle m_lighting_framebuffer{};
        GfxFramebufferHandle m_sprite_framebuffer{};

        GfxTextureHandle m_tone_map_color{};
        GfxFramebufferHandle m_tone_map_framebuffer{};

        GfxTextureHandle m_temporal_aa_history[2]{};
        GfxFramebufferHandle m_temporal_aa_framebuffer[2]{};
        UInt32 m_temporal_aa_index{0};

        DynamicArray<GfxTextureHandle> m_exposure_lods{};
        DynamicArray<GfxFramebufferHandle> m_exposure_lod_framebuffers{};
        GfxTextureHandle m_exposure_state[2]{};
        GfxFramebufferHandle m_exposure_state_framebuffer[2]{};
        UInt32 m_exposure_index{0};
        Bool m_exposure_reset{true};

        GfxTextureHandle m_pick_id{};
        GfxFramebufferHandle m_pick_framebuffer{};
    public:
        [[nodiscard]] Bool matches(const Vector2i& extent) const;
        Bool create(GfxDeviceHandle device, const Vector2i& extent);
        void release();

        [[nodiscard]] const Vector2i& getExtent() const { return m_extent; }

        [[nodiscard]] const GfxTextureHandle& getGbufferA() const { return m_gbuffer_a; }
        [[nodiscard]] const GfxTextureHandle& getGbufferB() const { return m_gbuffer_b; }
        [[nodiscard]] const GfxTextureHandle& getGbufferC() const { return m_gbuffer_c; }
        [[nodiscard]] const GfxTextureHandle& getGbufferD() const { return m_gbuffer_d; }
        [[nodiscard]] const GfxTextureHandle& getDepth() const { return m_gbuffer_depth; }
        [[nodiscard]] const GfxTextureHandle& getVelocity() const { return m_velocity; }
        [[nodiscard]] const GfxTextureHandle& getSceneColor() const { return m_scene_color; }
        [[nodiscard]] const GfxTextureHandle& getToneMapColor() const { return m_tone_map_color; }
        [[nodiscard]] const GfxTextureHandle& getPickId() const { return m_pick_id; }

        [[nodiscard]] cutie::IFramebuffer* getGbufferFramebuffer() const { return m_gbuffer_framebuffer->getRHI(); }
        [[nodiscard]] cutie::IFramebuffer* getSceneColorFramebuffer() const { return m_lighting_framebuffer->getRHI(); }
        [[nodiscard]] cutie::IFramebuffer* getSpriteFramebuffer() const { return m_sprite_framebuffer->getRHI(); }
        [[nodiscard]] cutie::IFramebuffer* getToneMapFramebuffer() const { return m_tone_map_framebuffer->getRHI(); }
        [[nodiscard]] cutie::IFramebuffer* getPickFramebuffer() const { return m_pick_framebuffer->getRHI(); }

        [[nodiscard]] const cutie::FramebufferInfo& getGbufferFramebufferInfo() const { return m_gbuffer_framebuffer->getFramebufferInfo().getRHI(); }
        [[nodiscard]] const cutie::FramebufferInfo& getSceneColorFramebufferInfo() const { return m_lighting_framebuffer->getFramebufferInfo().getRHI(); }
        [[nodiscard]] const cutie::FramebufferInfo& getSpriteFramebufferInfo() const { return m_sprite_framebuffer->getFramebufferInfo().getRHI(); }
        [[nodiscard]] const cutie::FramebufferInfo& getLdrFramebufferInfo() const { return m_tone_map_framebuffer->getFramebufferInfo().getRHI(); }
        [[nodiscard]] const cutie::FramebufferInfo& getPickFramebufferInfo() const { return m_pick_framebuffer->getFramebufferInfo().getRHI(); }

        void flipTemporalAA();
        [[nodiscard]] const GfxTextureHandle& getTemporalAAHistoryRead() const;
        [[nodiscard]] const GfxTextureHandle& getTemporalAAHistoryWrite() const;
        [[nodiscard]] cutie::IFramebuffer* getTemporalAAWriteFramebuffer() const;
        [[nodiscard]] const cutie::FramebufferInfo& getTemporalAAFramebufferInfo() const;

        [[nodiscard]] const DynamicArray<GfxTextureHandle>& getExposureLods() const { return m_exposure_lods; }
        [[nodiscard]] cutie::IFramebuffer* getExposureLodFramebuffer(Size_t level) const;
        void flipExposure();
        Bool consumeExposureReset();
        [[nodiscard]] const GfxTextureHandle& getExposureStateRead() const;
        [[nodiscard]] const GfxTextureHandle& getExposureStateWrite() const;
        [[nodiscard]] cutie::IFramebuffer* getExposureWriteFramebuffer() const;

    private:
        static GfxTextureHandle CreateColorTarget(GfxDeviceHandle device, UInt32 width, UInt32 height,
                                                  GfxFormat format, const char* name);
        static GfxTextureHandle CreateDepthTarget(GfxDeviceHandle device, UInt32 width, UInt32 height, const char* name);
        static GfxFramebufferHandle CreateFramebuffer(GfxDeviceHandle device,
                                                      const DynamicArray<GfxTextureHandle>& colors,
                                                      const GfxTextureHandle& depth = {});
        void createExposureChain(GfxDeviceHandle device, const Vector2i& extent);
    };

} // namespace dodoe
