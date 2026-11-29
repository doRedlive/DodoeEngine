// do@Redlive

#include "baseline_shadow_pass.h"

#include "runtime/function/render/shader/shader_library.h"
#include "runtime/function/render/shader/shader_parameter.h"
#include "runtime/function/render/render_service/shared_render_service.h"
#include "runtime/function/render/render_service/input_layout_cache.h"
#include "runtime/function/render/render_service/binding_layout_cache.h"
#include "runtime/function/render/render_view/render_view.h"
#include "runtime/function/render/render_scene/render_scene.h"
#include "runtime/function/render/render_scene/light_scene_info.h"
#include "runtime/function/render/mesh_draw/mesh_draw_types.h"
#include "runtime/function/render/mesh_draw/mesh_pass_type.h"
#include "runtime/function/render/mesh_draw/mesh_batch.h"
#include "runtime/function/render/render_pipeline/shadow/shadow_system.h"
#include "runtime/function/render/render_pipeline/render_pipeline_pass_utils.h"
#include "runtime/service/reference/baseline_mesh_drawer.h"
#include "runtime/service/reference/baseline_shaders.h"

namespace dodoe {

    namespace {
        constexpr UInt32 kVolatileConstantBufferVersions = 4096;
        constexpr UInt32 kSkinningPlaceholderMatrices = 256;
    }

    Bool BaselineShadowPass::initialize(const BaselinePassContext& context) {
        m_device = context.device;
        m_command_list = context.command_list;
        m_shader_library = context.shader_library;
        m_shared_render_service = context.shared_render_service;

        if (!m_shared_render_service || !m_shader_library) {
            return true;
        }
        auto* binding_layout_cache = m_shared_render_service->getBindingLayoutCache();
        auto* input_layout_cache = m_shared_render_service->getInputLayoutCache();
        DO_ASSERT(binding_layout_cache != nullptr, "BaselineShadowPass: binding layout cache is unavailable");
        DO_ASSERT(input_layout_cache != nullptr, "BaselineShadowPass: input layout cache is unavailable");

        const auto make_constant_layout = [binding_layout_cache](ShaderParameterSet set, UInt32 binding) {
            return binding_layout_cache->getOrCreate(
                GfxBindingLayoutDesc()
                    .setVisibility(GfxShaderType::All)
                    .setRegisterSpaceIsDescriptorSet(true)
                    .setRegisterSpace(static_cast<UInt32>(set))
                    .addItem(GfxBindingLayoutItem::VolatileConstantBuffer(binding)));
        };
        m_global_binding_layout = make_constant_layout(ShaderParameterSet::Global, shader_bindings::kGlobalBindingConstants);
        m_view_binding_layout = binding_layout_cache->getOrCreate(
            GfxBindingLayoutDesc()
                .setVisibility(GfxShaderType::All)
                .setRegisterSpaceIsDescriptorSet(true)
                .setRegisterSpace(static_cast<UInt32>(ShaderParameterSet::View))
                .addItem(GfxBindingLayoutItem::VolatileConstantBuffer(shader_bindings::kViewBindingConstants))
                .addItem(GfxBindingLayoutItem::StructuredBuffer_SRV(shader_bindings::kViewBindingSkinning)));

        m_input_layout = input_layout_cache->getOrCreate(BaselineMeshDrawer::ShadowVertexAttributes(),
            baseline::FindShader(m_shader_library, "reference/baseline_shadow_pass.vert"));

        GfxBufferDesc cb_desc;
        cb_desc.setByteSize(static_cast<UInt32>(sizeof(GlobalMeshShaderData)))
            .setIsConstantBuffer(true)
            .setIsVolatile(true)
            .setMaxVersions(kVolatileConstantBufferVersions)
            .setDebugName("BaselineShadowGlobalCB");
        m_global_cb = m_device->createBuffer(cb_desc);
        cb_desc.setByteSize(static_cast<UInt32>(sizeof(ViewMeshShaderData)))
            .setDebugName("BaselineShadowViewCB");
        m_view_cb = m_device->createBuffer(cb_desc);
        m_skinning_placeholder = m_device->createBuffer(
            GfxBufferDesc()
                .setByteSize(kSkinningPlaceholderMatrices * sizeof(Matrix4f))
                .setStructStride(sizeof(Matrix4f))
                .enableAutomaticStateTracking(GfxResourceStates::ShaderResource)
                .setDebugName("BaselineShadowSkinningPlaceholder"));

        m_global_binding_set = m_device->createBindingSet(
            GfxBindingSetDesc().addItem(
                GfxBindingSetItem::ConstantBuffer(shader_bindings::kGlobalBindingConstants, m_global_cb.Get())),
            m_global_binding_layout.Get());
        setSkinningBuffer(GfxBufferHandle{});
        return true;
    }

    void BaselineShadowPass::setSkinningBuffer(const GfxBufferHandle& buffer) {
        cutie::IBuffer* resolved = buffer != nullptr ? buffer->getRHI() : m_skinning_placeholder.Get();
        if (!resolved || resolved == m_bound_skinning_buffer) {
            return;
        }
        m_bound_skinning_buffer = resolved;
        m_view_binding_set = m_device->createBindingSet(
            GfxBindingSetDesc()
                .addItem(GfxBindingSetItem::ConstantBuffer(shader_bindings::kViewBindingConstants, m_view_cb.Get()))
                .addItem(GfxBindingSetItem::StructuredBuffer_SRV(shader_bindings::kViewBindingSkinning, resolved)),
            m_view_binding_layout.Get());
    }

    void BaselineShadowPass::shutdown() {
        m_pipeline = nullptr;
        m_input_layout = nullptr;
        m_global_binding_layout = nullptr;
        m_view_binding_layout = nullptr;
        m_global_cb = nullptr;
        m_view_cb = nullptr;
        m_skinning_placeholder = nullptr;
        m_bound_skinning_buffer = nullptr;
        m_global_binding_set = nullptr;
        m_view_binding_set = nullptr;
        m_light_targets.clear();
        m_shader_library = nullptr;
        m_shared_render_service = nullptr;
        m_command_list = nullptr;
        m_device = nullptr;
    }

    Bool BaselineShadowPass::ensureLightTarget(UInt32 index) {
        if (index < m_light_targets.size() && m_light_targets[index].depth &&
            m_light_targets[index].depth->isGpuReady() &&
            m_light_targets[index].framebuffer && m_light_targets[index].framebuffer->isGpuReady()) {
            return true;
        }

        GfxTextureDesc desc;
        desc.setDimension(GfxTextureDimension::Texture2D)
            .setFormat(GfxFormat::D32)
            .setWidth(kShadowMapSize)
            .setHeight(kShadowMapSize)
            .setIsRenderTarget(true)
            .enableAutomaticStateTracking(GfxResourceStates::DepthWrite)
            .setDebugName("BaselineShadowMap");
        ShadowLightTarget target{};
        target.depth = create_ref<GfxTexture>(desc, "BaselineShadowMap");
        target.depth->initializeGpu(m_device);

        GfxFramebufferDesc fb_desc;
        fb_desc.setDepthAttachment(target.depth);
        target.framebuffer = create_ref<GfxFramebuffer>(fb_desc);
        target.framebuffer->initializeGpu(m_device);
        if (!target.depth->isGpuReady() || !target.framebuffer->isGpuReady()) {
            return false;
        }
        if (index < m_light_targets.size()) {
            m_light_targets[index] = target;
        } else {
            m_light_targets.resize(index);
            m_light_targets.push_back(target);
        }
        return true;
    }

    void BaselineShadowPass::ensurePipeline() {
        if (m_pipeline) {
            return;
        }
        if (!m_shader_library || !m_shared_render_service || !m_device) {
            return;
        }
        if (!ensureLightTarget(0)) {
            return;
        }
        const auto vertex_shader = baseline::FindShader(m_shader_library, "reference/baseline_shadow_pass.vert");
        const auto pixel_shader = baseline::FindShader(m_shader_library, "reference/baseline_shadow_pass.frag");
        if (!vertex_shader || !pixel_shader) {
            DO_ERROR("BaselineShadowPass: shadow shaders are not loaded");
            return;
        }

        GfxGraphicsPipelineDesc pipeline_desc;
        pipeline_desc.setPrimType(GfxPrimitiveType::TriangleList);
        pipeline_desc.setVertexShader(vertex_shader.Get());
        pipeline_desc.setPixelShader(pixel_shader.Get());
        pipeline_desc.setInputLayout(m_input_layout.Get());
        pipeline_desc.addBindingLayout(m_global_binding_layout.Get());
        pipeline_desc.addBindingLayout(m_view_binding_layout.Get());

        GfxDepthStencilState depth_stencil_state;
        depth_stencil_state.enableDepthTest().enableDepthWrite().setDepthFunc(GfxComparisonFunc::Less).disableStencil();
        GfxRasterState raster_state;
        raster_state.setCullNone().setDepthBiasClamp(0.0f).setDepthBias(6).setSlopeScaleDepthBias(1.5f);
        GfxRenderState render_state;
        render_state.setDepthStencilState(depth_stencil_state)
            .setRasterState(raster_state);
        pipeline_desc.setRenderState(render_state);

        m_pipeline = m_device->createGraphicsPipeline(pipeline_desc,
            m_light_targets[0].framebuffer->getFramebufferInfo().getRHI());
        DO_INFO("BaselineShadowPass: render pipeline created");
    }

    DynamicArray<BaselineShadowResult> BaselineShadowPass::render(const BaselineFrameContext& frame, RenderView& view,
                                                                  RenderScene& scene, const BaselineMeshDrawer& mesh_drawer) {
        DynamicArray<BaselineShadowResult> results{};
        if (!m_pipeline || m_light_targets.empty() || !m_light_targets[0].depth->isGpuReady() ||
            !mesh_drawer.getInstanceBuffer()) {
            return results;
        }

        const auto* mesh_ext = view.getExtension<MeshViewExtension>();
        if (!mesh_ext || mesh_ext->instance_scene_data.empty()) {
            return results;
        }
        setSkinningBuffer(scene.getSkinningBuffer());
        const GlobalMeshShaderData global_data{mesh_ext->frame_time_data};
        m_command_list->writeBuffer(m_global_cb.Get(), &global_data, sizeof(global_data));

        UInt32 target_index = 0;
        for (const auto& light_info : scene.getLightSceneInfos()) {
            if (light_info.getLightType() != LightType::Directional ||
                !light_info.isEnabled() || !light_info.castsShadow()) {
                continue;
            }
            if (target_index >= kMaxDirectionalShadowLights) {
                DO_WARN("BaselineShadowPass: directional shadow light count exceeds {}, extra lights are unshadowed",
                        kMaxDirectionalShadowLights);
                break;
            }
            if (!ensureLightTarget(target_index)) {
                ++target_index;
                continue;
            }
            const ShadowViewData shadow_data = ShadowSystem::BuildLightFrameData(view, scene, light_info);
            if (!shadow_data.has_shadow) {
                ++target_index;
                continue;
            }
            const ShadowLightTarget& target = m_light_targets[target_index];

            BaselineShadowResult result{};
            result.light_id = light_info.getId();
            result.has_shadow = true;
            result.cascade_view_projections = shadow_data.cascade_view_projections;
            result.cascade_split_depths = shadow_data.cascade_split_depths;
            result.shadow_params = shadow_data.shadow_params;
            result.shadow_map = target.depth;
            results.push_back(result);

            m_command_list->beginMarker("Baseline.ShadowCascade");
            m_command_list->setTextureState(target.depth->getRHI(), GfxAllSubresources, GfxResourceStates::DepthWrite);
            RenderFrameCounters::Self().addBarrier(); m_command_list->commitBarriers();
            m_command_list->clearDepthStencilTexture(target.depth->getRHI(), GfxAllSubresources, true, 1.0f, false, 0);

            const Float quad_size = static_cast<Float>(kShadowMapSize / 2u);
            for (UInt32 cascade = 0; cascade < kShadowCascadeCount; ++cascade) {
                const Float x0 = static_cast<Float>(cascade % 2u) * quad_size;
                const Float y0 = static_cast<Float>(cascade / 2u) * quad_size;
                const auto cascade_viewport = GfxViewportState().addViewportAndScissorRect(
                    GfxViewport(x0, x0 + quad_size, y0, y0 + quad_size, 0.0f, 1.0f));
                const ViewMeshShaderData view_data{result.cascade_view_projections[cascade]};
                m_command_list->writeBuffer(m_view_cb.Get(), &view_data, sizeof(view_data));
                const auto cascade_planes = rendering_pipeline_utils::ExtractViewFrustumPlanes(
                    result.cascade_view_projections[cascade]);

                mesh_drawer.forEachBatch(view, MeshPassType::Shadow, &cascade_planes,
                    [&](const PrimitiveSceneInfo&, const MeshBatch&, const MeshBatchElement& element, UInt64 instance_offset) {
                        mesh_drawer.draw(m_pipeline, target.framebuffer->getRHI(), cascade_viewport, element,
                            instance_offset, m_global_binding_set.Get(), m_view_binding_set.Get());
                    });
            }

            m_command_list->setTextureState(target.depth->getRHI(), GfxAllSubresources, GfxResourceStates::ShaderResource);
            RenderFrameCounters::Self().addBarrier(); m_command_list->commitBarriers();
            m_command_list->endMarker();
            ++target_index;
        }
        return results;
    }

} // namespace dodoe
