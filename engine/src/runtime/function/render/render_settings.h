// do@Redlive

#pragma once

#include "dopch.h"

#include <atomic>

#include "runtime/core/meta/reflection/reflection.h"

REFLECTION_TYPE(RenderSettingsInitInfo)

namespace dodoe {

    enum class RenderBackendApiType {
        None = 0,

        OpenGL,
        Vulkan,
        D3D12,
    };

    enum class RenderingPipelineType {
        None = 0,

        Forward,
        ForwardPlus,
        Deferred,
        DeferredPlus,
        Only2D,
        OnlyGUI,
    };

    enum class AntialiasingMode {
        None = 0,
        MSAA,
        FXAA,
        TAA,
    };

    enum class PresentMode {
        VSync = 0,
        Mailbox,
        Immediate,
    };

    enum class CullingPath {
        CpuOnly = 0,
        GpuOnly,
        CpuThenGpuVerify,
    };

    STRUCT(RenderSettingsInitInfo, WhiteListFields) {
        REFLECTION_BODY(RenderSettingsInitInfo)

        META(Enable)
        RenderBackendApiType api{ RenderBackendApiType::D3D12 };
        META(Enable)
        RenderingPipelineType pipeline{ RenderingPipelineType::Deferred };
        META(Enable)
        Bool enable_single_thread{ false };
        META(Enable)
        Bool enable_baseline_renderer{ false };
        META(Enable)
        PresentMode present_mode{ PresentMode::Mailbox };
        META(Enable)
        AntialiasingMode aa_mode{ AntialiasingMode::TAA };
        META(Enable)
        UInt32 msaa_sample_count{ 4u };
        META(Enable)
        Bool windowless{ false };

        Bool create_default_view_target{ true };

        META(Enable)
        Bool enable_gpu_driven{ false };
        META(Enable)
        Bool enable_async_compute{ false };
        META(Enable)
        Bool enable_bindless{ false };
        META(Enable)
        CullingPath culling_path{ CullingPath::CpuOnly };
    };

    struct RenderDeviceCapabilities {
        Bool bindless_supported{false};
        Bool compute_queue_supported{false};
        Bool mesh_shader_supported{false};
        Bool ray_tracing_supported{false};
    };

    struct RenderFeatureSettings {
        Bool enable_gpu_driven{false};
        Bool enable_async_compute{false};
        Bool enable_bindless{false};
        CullingPath culling_path{CullingPath::CpuOnly};
    };

    struct ResolvedRenderFeatures {
        Bool gpu_driven_active{false};
        Bool async_compute_active{false};
        Bool bindless_active{false};
        String gpu_driven_fallback_reason{};
    };

    class RenderSettings {
    private:
        inline static RenderBackendApiType m_api{ RenderBackendApiType::None };
        inline static RenderingPipelineType m_pipeline{ RenderingPipelineType::None };
        inline static Bool m_enable_single_thread{ false };
        inline static Bool m_enable_baseline_renderer{ false };
        inline static PresentMode m_present_mode{ PresentMode::Mailbox };
        inline static Bool m_windowless{ false };
        inline static Bool m_create_default_view_target{ true };
        inline static Bool m_gpu_driven_supported{ false };
        inline static std::atomic<AntialiasingMode> m_aa_mode{ AntialiasingMode::None };
        inline static std::atomic<UInt32> m_msaa_sample_count{ 4u };

        inline static RenderDeviceCapabilities m_device_caps{};
        inline static RenderFeatureSettings m_feature_settings{};
        inline static ResolvedRenderFeatures m_resolved_features{};

        inline static Bool m_reversed_z{ true };
        inline static Bool m_auto_exposure_enabled{ true };
        inline static Float m_exposure_compensation{ 0.0f };
        inline static Float m_exposure_min_ev{ -10.0f };
        inline static Float m_exposure_max_ev{ 20.0f };
        inline static Float m_exposure_speed_up{ 3.0f };
        inline static Float m_exposure_speed_down{ 1.0f };
        inline static Float m_contact_shadow_length{ 0.25f };
        inline static Float m_contact_shadow_thickness{ 0.05f };
        inline static UInt32 m_contact_shadow_steps{ 8 };

    public:
        [[nodiscard]] static Bool Initialize(const RenderSettingsInitInfo& info);

        [[nodiscard]] static RenderBackendApiType GetRenderBackendApiType() { return m_api; }
        [[nodiscard]] static DODOE_API String GetRenderBackendApiTypeStr();
        [[nodiscard]] static RenderingPipelineType GetRenderingPipelineType() { return m_pipeline; }
        [[nodiscard]] static Bool IsSingleThread() { return m_enable_single_thread; }
        [[nodiscard]] static PresentMode GetPresentMode() { return m_present_mode; }
        [[nodiscard]] static Bool IsWindowless() { return m_windowless; }
        [[nodiscard]] static Bool IsCreateDefaultViewTarget() { return m_create_default_view_target; }
        [[nodiscard]] static Bool IsEnableBaselineRender() { return m_enable_baseline_renderer; }
        static void SetRenderPath(RenderingPipelineType pipeline, Bool baseline);

        [[nodiscard]] static Bool IsGpuDrivenSupported() { return m_gpu_driven_supported; }
        static void SetGpuDrivenSupported(const Bool supported) { m_gpu_driven_supported = supported; }

        [[nodiscard]] static Bool IsBindlessActive() { return m_resolved_features.bindless_active; }

        [[nodiscard]] static AntialiasingMode GetAntialiasingMode() { return m_aa_mode.load(std::memory_order_relaxed); }
        static DODOE_API void SetAntialiasingMode(AntialiasingMode mode);

        [[nodiscard]] static UInt32 GetMsaaSampleCountSetting() { return m_msaa_sample_count.load(std::memory_order_relaxed); }
        static DODOE_API void SetMsaaSampleCount(UInt32 sample_count);

        [[nodiscard]] static DODOE_API Bool IsTaaEnabled();
        [[nodiscard]] static DODOE_API Bool IsMsaaEnabled();
        [[nodiscard]] static DODOE_API Bool IsFxaaEnabled();

        [[nodiscard]] static UInt32 GetMsaaSampleCount() {
            if (!IsMsaaEnabled() || GetRenderBackendApiType() == RenderBackendApiType::OpenGL) {
                return 1u;
            }
            return GetMsaaSampleCountSetting();
        }

        [[nodiscard]] static const RenderDeviceCapabilities& GetDeviceCapabilities() { return m_device_caps; }
        static void SetDeviceCapabilities(const RenderDeviceCapabilities& caps) { m_device_caps = caps; }

        [[nodiscard]] static const RenderFeatureSettings& GetFeatureSettings() { return m_feature_settings; }

        [[nodiscard]] static const ResolvedRenderFeatures& GetResolvedFeatures() { return m_resolved_features; }

        static void ResolveFeatures(const RenderFeatureSettings& settings);
        static void ResolveFeatures(const RenderFeatureSettings& settings, const RenderDeviceCapabilities& device_caps);

        [[nodiscard]] static Bool IsReversedZ() { return m_reversed_z; }
        static void SetReversedZ(Bool enabled) { m_reversed_z = enabled; }

        [[nodiscard]] static Bool IsAutoExposureEnabled() { return m_auto_exposure_enabled; }
        static void SetAutoExposureEnabled(Bool enabled) { m_auto_exposure_enabled = enabled; }

        [[nodiscard]] static Float GetExposureCompensation() { return m_exposure_compensation; }
        static void SetExposureCompensation(Float value) { m_exposure_compensation = value; }

        [[nodiscard]] static Float GetExposureMinEv() { return m_exposure_min_ev; }
        static void SetExposureMinEv(Float value) { m_exposure_min_ev = value; }

        [[nodiscard]] static Float GetExposureMaxEv() { return m_exposure_max_ev; }
        static void SetExposureMaxEv(Float value) { m_exposure_max_ev = value; }

        [[nodiscard]] static Float GetExposureSpeedUp() { return m_exposure_speed_up; }
        static void SetExposureSpeedUp(Float value) { m_exposure_speed_up = value; }

        [[nodiscard]] static Float GetExposureSpeedDown() { return m_exposure_speed_down; }
        static void SetExposureSpeedDown(Float value) { m_exposure_speed_down = value; }

        [[nodiscard]] static Float GetContactShadowLength() { return m_contact_shadow_length; }
        static void SetContactShadowLength(Float value) { m_contact_shadow_length = value; }

        [[nodiscard]] static Float GetContactShadowThickness() { return m_contact_shadow_thickness; }
        static void SetContactShadowThickness(Float value) { m_contact_shadow_thickness = value; }

        [[nodiscard]] static UInt32 GetContactShadowSteps() { return m_contact_shadow_steps; }
        static void SetContactShadowSteps(UInt32 value) { m_contact_shadow_steps = value; }
    };

} // dodoe
