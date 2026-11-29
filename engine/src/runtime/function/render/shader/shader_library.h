// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/function/graphics/gfx_context.h"
#include "runtime/function/render/render_settings.h"
#include "runtime/function/render/shader/shader_manifest.h"
#include "runtime/function/render/shader/shader_reflection.h"

namespace dodoe {

    struct ShaderLibraryCreateInfo {
        GfxContext* gfx_context{nullptr};
    };

    class ShaderLibrary : public Managed<ShaderLibrary, ShaderLibraryCreateInfo> {
        friend class Managed<ShaderLibrary, ShaderLibraryCreateInfo>;
        UnorderedMap<String, GfxShaderHandle> m_shaders{};
        UnorderedMap<String, ShaderReflectionData> m_reflections{};
        ShaderManifest m_manifest{};

    public:
        void reset();

        const GfxShaderHandle* findShader(const String& name) const;
        const ShaderReflectionData* getReflection(const String& name) const;
        const ShaderManifest& getManifest() const { return m_manifest; }

        GfxShaderHandle getLitVertexShader() const { return findShaderValue("LitVS"); }
        GfxShaderHandle getGpuSceneVertexShader() const { return findShaderValue("LitGpuSceneVS"); }
        GfxShaderHandle getGBufferPixelShader() const {
            if (RenderSettings::IsBindlessActive()) {
                return findShaderValue("GBufferPS");
            }
            return findShaderValue("GBufferNoBindlessPS");
        }
        GfxShaderHandle getShadowVertexShader() const { return findShaderValue("ShadowVS"); }
        GfxShaderHandle getShadowPixelShader() const { return findShaderValue("ShadowPS"); }
        GfxShaderHandle getFullscreenVertexShader() const { return findShaderValue("FullscreenVS"); }
        GfxShaderHandle getSkyboxVertexShaderDepthTest() const { return findShaderValue("SkyboxVSDepthTest"); }
        GfxShaderHandle getSkyboxPixelShader() const { return findShaderValue("SkyboxPS"); }
        GfxShaderHandle getSkyboxPixelShaderDepthTest() const { return findShaderValue("SkyboxPSDepthTest"); }
        GfxShaderHandle getForwardLitPixelShader() const {
            if (RenderSettings::IsBindlessActive()) {
                return findShaderValue("ForwardLitPS");
            }
            return findShaderValue("ForwardLitNoBindlessPS");
        }
        GfxShaderHandle getForwardLitPixelShaderNoBindless() const { return findShaderValue("ForwardLitNoBindlessPS"); }
        GfxShaderHandle getDeferredLightPixelShader() const { return findShaderValue("DeferredLightPS"); }
        GfxShaderHandle getBaselineDeferredLightPixelShader() const { return findShaderValue("BaselineDeferredLightPS"); }
        GfxShaderHandle getBaselineGBufferPixelShader() const {
            if (RenderSettings::IsBindlessActive()) {
                return findShaderValue("BaselineGBufferPS");
            }
            return findShaderValue("BaselineGBufferNoBindlessPS");
        }
        GfxShaderHandle getBaselineSkyPixelShader() const { return findShaderValue("BaselineSkyPS"); }
        GfxShaderHandle getBaselineToneMappingPixelShader() const { return findShaderValue("BaselineToneMappingPS"); }
        GfxShaderHandle getBaselineTemporalAAPixelShader() const { return findShaderValue("BaselineTemporalAAPS"); }
        GfxShaderHandle getExposureDownsamplePixelShader() const { return findShaderValue("ExposureDownsamplePS"); }
        GfxShaderHandle getExposureAdaptPixelShader() const { return findShaderValue("ExposureAdaptPS"); }
        GfxShaderHandle getBaselineSpritePixelShader() const { return findShaderValue("BaselineSpritePS"); }
        GfxShaderHandle getBaselineSpritePixelShaderTraditional() const { return findShaderValue("BaselineSpriteTraditionalPS"); }
        GfxShaderHandle getToneMappingPixelShader() const { return findShaderValue("ToneMappingPS"); }
        GfxShaderHandle getTemporalAAPixelShader() const { return findShaderValue("TemporalAAPS"); }
        GfxShaderHandle getTemporalAADepthCopyPixelShader() const { return findShaderValue("TemporalAADepthCopyPS"); }
        GfxShaderHandle getColorGradingPixelShader() const { return findShaderValue("ColorGradingPS"); }
        GfxShaderHandle getFxaaPixelShader() const { return findShaderValue("FxaaPS"); }
        GfxShaderHandle getOutlinePixelShader() const { return findShaderValue("OutlinePS"); }
        GfxShaderHandle getPickVertexShader() const { return findShaderValue("PickVS"); }
        GfxShaderHandle getPickPixelShader() const { return findShaderValue("PickPS"); }
        GfxShaderHandle getPresentPixelShader() const { return findShaderValue("PresentPS"); }
        GfxShaderHandle getPresent2DPixelShader() const { return findShaderValue("Present2DPS"); }
        GfxShaderHandle getBaselineVertexShader() const { return findShaderValue("BaselineVS"); }
        GfxShaderHandle getBaselinePixelShader() const { return findShaderValue("BaselinePS"); }
        GfxShaderHandle getImGuiVertexShader() const { return findShaderValue("ImGuiVS"); }
        GfxShaderHandle getImGuiPixelShader() const { return findShaderValue("ImGuiPS"); }
        GfxShaderHandle getSpriteVertexShader() const { return findShaderValue("SpriteVS"); }
        GfxShaderHandle getSpritePixelShader() const { return findShaderValue("SpritePS"); }
        GfxShaderHandle getSpritePixelShaderTraditional() const { return findShaderValue("SpriteTraditionalPS"); }
        GfxShaderHandle getTestVertexShader() const { return findShaderValue("TestVS"); }
        GfxShaderHandle getTestPixelShader() const { return findShaderValue("TestPS"); }
        GfxShaderHandle getGpuCullingComputeShader() const { return findShaderValue("GpuCullingCS"); }
        GfxShaderHandle getBucketCountComputeShader() const { return findShaderValue("BucketCountCS"); }
        GfxShaderHandle getBucketScanComputeShader() const { return findShaderValue("BucketScanCS"); }
        GfxShaderHandle getBucketFillComputeShader() const { return findShaderValue("BucketFillCS"); }
        GfxShaderHandle getBatchExpandComputeShader() const { return findShaderValue("BatchExpandCS"); }
        GfxShaderHandle getGizmoVertexShader() const { return findShaderValue("GizmoVS"); }
        GfxShaderHandle getGizmoPixelShader() const { return findShaderValue("GizmoPS"); }
        GfxShaderHandle getEditorGridPixelShader() const { return findShaderValue("EditorGridPS"); }
        GfxShaderHandle getUIVertexShader() const { return findShaderValue("UIVS"); }
        GfxShaderHandle getUIPixelShader() const {
            if (RenderSettings::IsBindlessActive()) {
                return findShaderValue("UIPS");
            }
            return findShaderValue("UIPSArray");
        }
        GfxShaderHandle getUIPixelShaderBindless() const { return findShaderValue("UIPS"); }
        GfxShaderHandle getUIPixelShaderArray() const { return findShaderValue("UIPSArray"); }

    private:
        Bool initialize(const ShaderLibraryCreateInfo& info);
        void shutdown();

        GfxShaderHandle findShaderValue(const String& name) const {
            const auto* shader = findShader(name);
            return shader ? *shader : GfxShaderHandle{};
        }
    };

} // namespace dodoe
