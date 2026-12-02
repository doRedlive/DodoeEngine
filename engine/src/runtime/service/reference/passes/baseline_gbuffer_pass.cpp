// do@Redlive

#include "baseline_gbuffer_pass.h"

#include "runtime/service/reference/baseline_shaders.h"
#include "runtime/function/render/shader/shader_library.h"
#include "runtime/function/render/shader/shader_parameter.h"
#include "runtime/function/render/render_service/shared_render_service.h"
#include "runtime/function/render/render_service/input_layout_cache.h"
#include "runtime/function/render/render_service/binding_layout_cache.h"
#include "runtime/function/render/render_scene/render_scene.h"
#include "runtime/function/render/render_scene/primitive_scene_info.h"
#include "runtime/function/render/mesh_draw/mesh_draw_types.h"
#include "runtime/function/render/mesh_draw/mesh_pass_type.h"
#include "runtime/function/render/mesh_draw/mesh_batch.h"
#include "runtime/function/render/material/material_system.h"
#include "runtime/function/render/render_settings.h"
#if defined(DODOE_DEBUG_ENABLED) && defined(DODOE_IMGUI_ENABLED)
#include "runtime/service/debug/debug_imgui.h"
#endif

namespace dodoe {

    namespace {
        constexpr UInt32 kVolatileConstantBufferVersions = 4096;
        constexpr UInt32 kSkinningPlaceholderMatrices = 256;
    }

    Bool BaselineGBufferPass::initialize(const BaselinePassContext& context) {
        m_device = context.device;
        m_command_list = context.command_list;
        m_shader_library = context.shader_library;
        m_shared_render_service = context.shared_render_service;

        if (!m_shared_render_service || !m_shader_library) {
            return true;
        }
        auto* binding_layout_cache = m_shared_render_service->getBindingLayoutCache();
        auto* input_layout_cache = m_shared_render_service->getInputLayoutCache();
        DO_ASSERT(binding_layout_cache != nullptr, "BaselineGBufferPass: binding layout cache is unavailable");
        DO_ASSERT(input_layout_cache != nullptr, "BaselineGBufferPass: input layout cache is unavailable");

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
        m_primitive_binding_layout = make_constant_layout(ShaderParameterSet::Primitive, shader_bindings::kPrimitiveBindingConstants);

        if (RenderSettings::IsBindlessActive()) {
            m_material_binding_layout = binding_layout_cache->getOrCreate(
                GfxBindingLayoutDesc()
                    .setVisibility(GfxShaderType::All)
                    .setRegisterSpaceIsDescriptorSet(true)
                    .setRegisterSpace(static_cast<UInt32>(ShaderParameterSet::Material))
                    .addItem(GfxBindingLayoutItem::Sampler(shader_bindings::kMaterialBindingSampler)));
            m_material_binding_set = create_ref<GfxBindingSet>(
                m_device->createBindingSet(
                    GfxBindingSetDesc().addItem(
                        GfxBindingSetItem::Sampler(shader_bindings::kMaterialBindingSampler, context.sampler.Get())),
                    m_material_binding_layout.Get()));
            if (auto* descriptor_table = m_shared_render_service->getDescriptorTable();
                descriptor_table && descriptor_table->getDescriptorTable()) {
                m_bindless_binding_set = create_ref<GfxBindingSet>(
                    cutie::BindingSetHandle(descriptor_table->getDescriptorTable()));
                m_bindless_binding_layout = descriptor_table->getDescriptorTable()->getLayout();
            }
        } else {
            m_material_bindings.initialize(context);
            m_material_binding_layout = m_material_bindings.getLayout();
        }

        m_input_layout = input_layout_cache->getOrCreate(BaselineMeshDrawer::LitVertexAttributes(),
            baseline::FindShader(m_shader_library, "reference/baseline_base_pass.vert"));

        GfxBufferDesc cb_desc;
        cb_desc.setByteSize(static_cast<UInt32>(sizeof(GlobalMeshShaderData)))
            .setIsConstantBuffer(true)
            .setIsVolatile(true)
            .setMaxVersions(kVolatileConstantBufferVersions)
            .setDebugName("BaselineGBufferGlobalCB");
        m_global_cb = m_device->createBuffer(cb_desc);
        cb_desc.setByteSize(static_cast<UInt32>(sizeof(BaselineViewShaderData)))
            .setDebugName("BaselineGBufferViewCB");
        m_view_cb = m_device->createBuffer(cb_desc);
        cb_desc.setByteSize(static_cast<UInt32>(sizeof(PrimitiveMeshDrawShaderData)))
            .setDebugName("BaselineGBufferPrimitiveCB");
        m_primitive_cb = m_device->createBuffer(cb_desc);
        m_skinning_placeholder = m_device->createBuffer(
            GfxBufferDesc()
                .setByteSize(kSkinningPlaceholderMatrices * sizeof(Matrix4f))
                .setStructStride(sizeof(Matrix4f))
                .enableAutomaticStateTracking(GfxResourceStates::ShaderResource)
                .setDebugName("BaselineGBufferSkinningPlaceholder"));

        m_global_binding_set = m_device->createBindingSet(
            GfxBindingSetDesc().addItem(
                GfxBindingSetItem::ConstantBuffer(shader_bindings::kGlobalBindingConstants, m_global_cb.Get())),
            m_global_binding_layout.Get());
        setSkinningBuffer(GfxBufferHandle{});
        m_primitive_binding_set = m_device->createBindingSet(
            GfxBindingSetDesc().addItem(
                GfxBindingSetItem::ConstantBuffer(shader_bindings::kPrimitiveBindingConstants, m_primitive_cb.Get())),
            m_primitive_binding_layout.Get());
        return true;
    }

    void BaselineGBufferPass::setSkinningBuffer(const GfxBufferHandle& buffer) {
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

    void BaselineGBufferPass::shutdown() {
        m_pipeline = nullptr;
        m_input_layout = nullptr;
        m_global_binding_layout = nullptr;
        m_view_binding_layout = nullptr;
        m_material_binding_layout = nullptr;
        m_primitive_binding_layout = nullptr;
        m_bindless_binding_layout = nullptr;
        m_global_cb = nullptr;
        m_view_cb = nullptr;
        m_primitive_cb = nullptr;
        m_skinning_placeholder = nullptr;
        m_bound_skinning_buffer = nullptr;
        m_global_binding_set = nullptr;
        m_view_binding_set = nullptr;
        m_primitive_binding_set = nullptr;
        m_material_binding_set = nullptr;
        m_bindless_binding_set = nullptr;
        m_material_bindings.shutdown();
        m_shader_library = nullptr;
        m_shared_render_service = nullptr;
        m_command_list = nullptr;
        m_device = nullptr;
    }

    void BaselineGBufferPass::ensurePipeline(const cutie::FramebufferInfo& framebuffer_info) {
        if (m_pipeline) {
            return;
        }
        if (!m_shader_library || !m_shared_render_service) {
            return;
        }
        const auto vertex_shader = baseline::FindShader(m_shader_library, "reference/baseline_base_pass.vert");
        const auto pixel_shader = RenderSettings::IsBindlessActive()
            ? baseline::FindShader(m_shader_library, "reference/baseline_gbuffer_pass.frag")
            : baseline::FindShader(m_shader_library, "reference/baseline_gbuffer_pass_nobindless.frag");
        if (!vertex_shader || !pixel_shader) {
            DO_ERROR("BaselineGBufferPass: gbuffer shaders are not loaded");
            return;
        }

        GfxGraphicsPipelineDesc pipeline_desc;
        pipeline_desc.setPrimType(GfxPrimitiveType::TriangleList);
        pipeline_desc.setVertexShader(vertex_shader.Get());
        pipeline_desc.setPixelShader(pixel_shader.Get());
        pipeline_desc.setInputLayout(m_input_layout.Get());
        pipeline_desc.addBindingLayout(m_global_binding_layout.Get());
        pipeline_desc.addBindingLayout(m_view_binding_layout.Get());
        pipeline_desc.addBindingLayout(m_material_binding_layout.Get());
        if (RenderSettings::IsBindlessActive() && m_bindless_binding_layout) {
            pipeline_desc.addBindingLayout(m_bindless_binding_layout.Get());
        }
        pipeline_desc.addBindingLayout(m_primitive_binding_layout.Get());

        GfxDepthStencilState depth_stencil_state;
        depth_stencil_state.enableDepthTest().enableDepthWrite().setDepthFunc(GfxComparisonFunc::Greater).disableStencil();
        GfxRasterState raster_state;
        raster_state.setCullBack().setFrontCounterClockwise(true);
        GfxRenderState render_state;
        render_state.setDepthStencilState(depth_stencil_state)
            .setRasterState(raster_state);
        pipeline_desc.setRenderState(render_state);

        m_pipeline = m_device->createGraphicsPipeline(pipeline_desc, framebuffer_info);
        DO_INFO("BaselineGBufferPass: render pipeline created");
    }

    void BaselineGBufferPass::prepareView(RenderView& view, RenderViewFamily& view_family) {
        auto& mesh_ext = view.getOrCreateExtension<MeshViewExtension>();
        mesh_ext.frame_time_data = Vector4f(view_family.getTimeSeconds(), view_family.getDeltaSeconds(), 0.0f, 0.0f);
        PrimitiveSceneInfo::BeginMotionFrame();

        UInt64 selected_uuid = 0;
#if defined(DODOE_DEBUG_ENABLED) && defined(DODOE_IMGUI_ENABLED)
        if (Entity selected_entity = DebugImGui::GetSelectedEntity(); selected_entity.valid()) {
            selected_uuid = static_cast<UInt64>(selected_entity.uuid());
        }
#endif

        Size_t total_instance_count = 0;
        for (const auto* primitive : mesh_ext.visible_primitives) {
            total_instance_count += primitive ? primitive->getInstanceCount() : 1;
        }
        mesh_ext.instance_scene_data.clear();
        mesh_ext.instance_scene_data.reserve(total_instance_count);
        for (const auto* primitive : mesh_ext.visible_primitives) {
            if (primitive) {
                primitive->advanceMotionFrame();
                const Bool is_selected = selected_uuid != 0 &&
                    primitive->getId().value() == selected_uuid;
                for (const auto& inst_data : primitive->getInstanceSceneData()) {
                    mesh_ext.instance_scene_data.push_back(inst_data);
                    if (is_selected) {
                        mesh_ext.instance_scene_data.back().color_tint.a = 0.0f;
                    }
                }
            } else {
                mesh_ext.instance_scene_data.push_back(InstanceSceneData{});
            }
        }
        mesh_ext.primitive_mesh_pass_relevance.clear();
        mesh_ext.primitive_mesh_pass_relevance.reserve(mesh_ext.visible_primitives.size());
        for (const auto* primitive : mesh_ext.visible_primitives) {
            MeshPassRelevance relevance{};
            if (primitive && primitive->isVisible()) {
                for (UInt32 pass_index = 0; pass_index < static_cast<UInt32>(MeshPassType::Count); ++pass_index) {
                    const auto pass_type = static_cast<MeshPassType>(pass_index);
                    relevance.setRelevant(pass_type, primitive->hasRelevantBatch(pass_type));
                }
            }
            mesh_ext.primitive_mesh_pass_relevance.push_back(relevance);
        }
        mesh_ext.buildMeshPassPrimitiveIndices();
    }

    void BaselineGBufferPass::render(const BaselineFrameContext& frame, RenderView& view, RenderScene& scene,
                                     const GfxViewportState& viewport_state, cutie::IFramebuffer* framebuffer,
                                     const BaselineMeshDrawer& mesh_drawer) {
        if (!m_pipeline || !mesh_drawer.getInstanceBuffer()) {
            return;
        }
        const auto* mesh_ext = view.getExtension<MeshViewExtension>();
        if (!mesh_ext || mesh_ext->instance_scene_data.empty()) {
            return;
        }
        setSkinningBuffer(scene.getSkinningBuffer());

        const GlobalMeshShaderData global_data{mesh_ext->frame_time_data};
        m_command_list->writeBuffer(m_global_cb.Get(), &global_data, sizeof(global_data));
        BaselineViewShaderData view_data{};
        view_data.view_projection = view.getViewProjectionMatrix();
        view_data.unjittered_view_projection = view.getUnjitteredViewProjection();
        view_data.prev_view_projection = frame.temporal.has_previous_view
            ? frame.temporal.previous_unjittered_view_projection : view_data.unjittered_view_projection;
        m_command_list->writeBuffer(m_view_cb.Get(), &view_data, sizeof(view_data));

        const Bool bindless = RenderSettings::IsBindlessActive();
        if (bindless && (!m_material_binding_set || !m_bindless_binding_set)) {
            if (!m_material_warning_logged) {
                m_material_warning_logged = true;
                DO_WARN("BaselineGBufferPass: bindless descriptor table is unavailable, primitives skipped");
            }
            return;
        }

        cutie::ITexture* fallback_texture = nullptr;
        if (!bindless) {
            const GfxTextureHandle fallback_handle = scene.getTextureManager()->getFallback()->getGpuHandle();
            if (fallback_handle->isGpuReady()) {
                fallback_texture = fallback_handle->getRHI();
            }
        }

        mesh_drawer.forEachBatch(view, MeshPassType::Opaque, nullptr,
            [&](const PrimitiveSceneInfo&, const MeshBatch& batch, const MeshBatchElement& element, UInt64 instance_offset) {
            const auto* material_instance = batch.getMaterialInstance();
            if (!material_instance) {
                return;
            }
            cutie::IBindingSet* material_set = nullptr;
            if (bindless) {
                material_set = m_bindless_binding_set->getRHI();
            } else {
                const auto binding_set = m_material_bindings.getBindingSet(material_instance, fallback_texture);
                if (!binding_set) {
                    if (!m_material_warning_logged) {
                        m_material_warning_logged = true;
                        DO_WARN("BaselineGBufferPass: material has no resolvable texture binding set, primitive skipped");
                    }
                    return;
                }
                material_set = binding_set.Get();
            }

            PrimitiveMeshDrawShaderData shader_data{};
            const auto& descriptor_indices = material_instance->texture_descriptor_indices;
            shader_data.draw_data.x = descriptor_indices.empty() ? -1 : descriptor_indices[0];
            shader_data.draw_data.y = descriptor_indices.size() > 1 ? descriptor_indices[1] : -1;
            shader_data.draw_data.z = descriptor_indices.size() > 1 ? 1 : 0;
            shader_data.draw_data.w = descriptor_indices.size() > 2
                ? static_cast<Int32>(descriptor_indices[2]) : -1;
            shader_data.material_data.x = material_instance->metallic;
            shader_data.material_data.y = material_instance->roughness;
            shader_data.material_data.z = material_instance->ao;
            shader_data.emissive_data = Vector4f(
                material_instance->emissive.x, material_instance->emissive.y, material_instance->emissive.z,
                descriptor_indices.size() > 3
                    ? static_cast<Float>(descriptor_indices[3]) + 1.0f : 0.0f);
            m_command_list->writeBuffer(m_primitive_cb.Get(), &shader_data, sizeof(shader_data));

            if (bindless) {
                mesh_drawer.draw(m_pipeline, framebuffer, viewport_state, element, instance_offset,
                    m_global_binding_set.Get(), m_view_binding_set.Get(), m_material_binding_set->getRHI(),
                    material_set, m_primitive_binding_set.Get());
            } else {
                mesh_drawer.draw(m_pipeline, framebuffer, viewport_state, element, instance_offset,
                    m_global_binding_set.Get(), m_view_binding_set.Get(), material_set,
                    m_primitive_binding_set.Get());
            }
        });
    }

} // namespace dodoe
