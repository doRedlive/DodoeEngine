// do@Redlive

#include "baseline_pick_pass.h"

#include "runtime/service/reference/baseline_mesh_drawer.h"
#include "runtime/service/reference/baseline_scene_textures.h"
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
#include "runtime/function/render/render_frame/frame_telemetry.h"
#if defined(DODOE_DEBUG_ENABLED) && defined(DODOE_IMGUI_ENABLED)
#include "runtime/service/debug/debug_imgui.h"
#endif

namespace dodoe {

    namespace {
        constexpr UInt32 kVolatileConstantBufferVersions = 256;

        constexpr Size_t kMeshVertexStride = sizeof(Vector3f) + sizeof(UInt32) + sizeof(Vector2f) + sizeof(UInt32) * 4 + sizeof(Vector4f);
        constexpr Size_t kMeshInstanceStride = sizeof(InstanceSceneData);

        DynamicArray<GfxVertexAttributeDesc> BuildPickVertexAttributes() {
            return {
                GfxVertexAttributeDesc().setName("a_Position").setFormat(GfxFormat::RGB32_FLOAT).setOffset(0).setElementStride(kMeshVertexStride),
                GfxVertexAttributeDesc().setName("a_Normal").setFormat(GfxFormat::RGBA8_SNORM).setOffset(sizeof(Vector3f)).setElementStride(kMeshVertexStride),
                GfxVertexAttributeDesc().setName("a_UV").setFormat(GfxFormat::RG32_FLOAT).setOffset(sizeof(Vector3f) + sizeof(UInt32)).setElementStride(kMeshVertexStride),
                GfxVertexAttributeDesc().setName("TEXCOORD3").setFormat(GfxFormat::RGBA32_FLOAT).setBufferIndex(1).setOffset(0).setElementStride(kMeshInstanceStride).setIsInstanced(true),
                GfxVertexAttributeDesc().setName("TEXCOORD4").setFormat(GfxFormat::RGBA32_FLOAT).setBufferIndex(1).setOffset(sizeof(Vector4f)).setElementStride(kMeshInstanceStride).setIsInstanced(true),
                GfxVertexAttributeDesc().setName("TEXCOORD5").setFormat(GfxFormat::RGBA32_FLOAT).setBufferIndex(1).setOffset(sizeof(Vector4f) * 2).setElementStride(kMeshInstanceStride).setIsInstanced(true),
                GfxVertexAttributeDesc().setName("TEXCOORD6").setFormat(GfxFormat::RGBA32_FLOAT).setBufferIndex(1).setOffset(sizeof(Vector4f) * 3).setElementStride(kMeshInstanceStride).setIsInstanced(true),
            };
        }
    }

    Bool BaselinePickPass::initialize(const BaselinePassContext& context) {
        m_device = context.device;
        m_command_list = context.command_list;
        m_shader_library = context.shader_library;
        m_shared_render_service = context.shared_render_service;

        if (!m_shared_render_service || !m_shader_library) {
            return true;
        }
        auto* binding_layout_cache = m_shared_render_service->getBindingLayoutCache();
        auto* input_layout_cache = m_shared_render_service->getInputLayoutCache();
        DO_ASSERT(binding_layout_cache != nullptr, "BaselinePickPass: binding layout cache is unavailable");
        DO_ASSERT(input_layout_cache != nullptr, "BaselinePickPass: input layout cache is unavailable");

        const auto make_constant_layout = [binding_layout_cache](ShaderParameterSet set, UInt32 binding) {
            return binding_layout_cache->getOrCreate(
                GfxBindingLayoutDesc()
                    .setVisibility(GfxShaderType::Vertex)
                    .setRegisterSpaceIsDescriptorSet(true)
                    .setRegisterSpace(static_cast<UInt32>(set))
                    .addItem(GfxBindingLayoutItem::VolatileConstantBuffer(binding)));
        };
        m_view_binding_layout = make_constant_layout(ShaderParameterSet::View, shader_bindings::kViewBindingConstants);
        m_primitive_binding_layout = make_constant_layout(ShaderParameterSet::Primitive, shader_bindings::kPrimitiveBindingConstants);

        m_input_layout = input_layout_cache->getOrCreate(BuildPickVertexAttributes(),
            baseline::FindShader(m_shader_library, "reference/baseline_pick_pass.vert"));

        GfxBufferDesc cb_desc;
        cb_desc.setByteSize(static_cast<UInt32>(sizeof(ViewMeshShaderData)))
            .setIsConstantBuffer(true)
            .setIsVolatile(true)
            .setMaxVersions(kVolatileConstantBufferVersions)
            .setDebugName("BaselinePickViewCB");
        m_view_cb = m_device->createBuffer(cb_desc);
        cb_desc.setByteSize(static_cast<UInt32>(sizeof(PrimitiveMeshDrawShaderData)))
            .setDebugName("BaselinePickPrimitiveCB");
        m_primitive_cb = m_device->createBuffer(cb_desc);

        m_view_binding_set = m_device->createBindingSet(
            GfxBindingSetDesc().addItem(
                GfxBindingSetItem::ConstantBuffer(shader_bindings::kViewBindingConstants, m_view_cb.Get())),
            m_view_binding_layout.Get());
        m_primitive_binding_set = m_device->createBindingSet(
            GfxBindingSetDesc().addItem(
                GfxBindingSetItem::ConstantBuffer(shader_bindings::kPrimitiveBindingConstants, m_primitive_cb.Get())),
            m_primitive_binding_layout.Get());

        GfxTextureDesc pick_staging_desc;
        pick_staging_desc.setDimension(GfxTextureDimension::Texture2D)
            .setFormat(GfxFormat::R32_UINT)
            .setWidth(1)
            .setHeight(1);
        m_pick_staging = m_device->createStagingTexture(pick_staging_desc, GfxCpuAccessMode::Read);
        return true;
    }

    void BaselinePickPass::shutdown() {
        m_pipeline = nullptr;
        m_input_layout = nullptr;
        m_view_binding_layout = nullptr;
        m_primitive_binding_layout = nullptr;
        m_view_cb = nullptr;
        m_primitive_cb = nullptr;
        m_view_binding_set = nullptr;
        m_primitive_binding_set = nullptr;
        m_pick_staging = nullptr;
        m_pick_ids.clear();
        m_pick_requested = false;
        m_pick_copied = false;
        m_shader_library = nullptr;
        m_shared_render_service = nullptr;
        m_command_list = nullptr;
        m_device = nullptr;
    }

    void BaselinePickPass::requestPick(Int32 x, Int32 y) {
        m_pick_x = x;
        m_pick_y = y;
        m_pick_requested = true;
    }

    void BaselinePickPass::ensurePipeline(const cutie::FramebufferInfo& framebuffer_info) {
        if (m_pipeline || !m_shader_library) {
            return;
        }
        const auto vertex_shader = baseline::FindShader(m_shader_library, "reference/baseline_pick_pass.vert");
        const auto pixel_shader = baseline::FindShader(m_shader_library, "reference/baseline_pick_pass.frag");
        if (!vertex_shader || !pixel_shader) {
            if (!m_warning_logged) {
                m_warning_logged = true;
                DO_WARN("BaselinePickPass: pick shaders are not loaded");
            }
            return;
        }

        GfxGraphicsPipelineDesc pipeline_desc;
        pipeline_desc.setPrimType(GfxPrimitiveType::TriangleList);
        pipeline_desc.setVertexShader(vertex_shader.Get());
        pipeline_desc.setPixelShader(pixel_shader.Get());
        pipeline_desc.setInputLayout(m_input_layout.Get());
        pipeline_desc.addBindingLayout(m_view_binding_layout.Get());
        pipeline_desc.addBindingLayout(m_primitive_binding_layout.Get());

        GfxDepthStencilState depth_stencil_state;
        depth_stencil_state.enableDepthTest().disableDepthWrite().setDepthFunc(GfxComparisonFunc::GreaterOrEqual).disableStencil();
        GfxRasterState raster_state;
        raster_state.setCullNone();
        GfxRenderState render_state;
        render_state.setDepthStencilState(depth_stencil_state)
            .setRasterState(raster_state);
        pipeline_desc.setRenderState(render_state);

        m_pipeline = m_device->createGraphicsPipeline(pipeline_desc, framebuffer_info);
        DO_INFO("BaselinePickPass: pick pipeline created");
    }

    void BaselinePickPass::render(const BaselineFrameContext& frame, RenderView& view,
                                  const GfxViewportState& viewport_state, const BaselineMeshDrawer& mesh_drawer) {
        m_pick_copied = false;
        m_pick_ids.clear();
        if (!m_pick_requested || !m_pipeline || !mesh_drawer.getInstanceBuffer() || !frame.command_list) {
            return;
        }
        if (m_pick_x < 0 || m_pick_y < 0 || m_pick_x >= frame.extent.x || m_pick_y >= frame.extent.y) {
            m_pick_requested = false;
            return;
        }
        const BaselineSceneTextures& textures = *frame.textures;
        GfxCommandListHandle command_list = frame.command_list;

        command_list->beginMarker("Baseline.Pick");
        command_list->setTextureState(textures.getPickId()->getRHI(), GfxAllSubresources, GfxResourceStates::RenderTarget);
        command_list->setTextureState(textures.getDepth()->getRHI(), GfxAllSubresources, GfxResourceStates::DepthRead);
        RenderFrameCounters::Self().addBarrier(); command_list->commitBarriers();
        command_list->clearTextureUInt(textures.getPickId()->getRHI(), GfxAllSubresources, 0);

        const ViewMeshShaderData view_data{view.getViewProjectionMatrix()};
        m_command_list->writeBuffer(m_view_cb.Get(), &view_data, sizeof(view_data));

        UInt32 slot = 0;
        RenderId drawn_primitive{};
        Bool has_drawn_primitive = false;
        mesh_drawer.forEachBatch(view, MeshPassType::Opaque, nullptr,
            [&](const PrimitiveSceneInfo& primitive, const MeshBatch& batch, const MeshBatchElement& element, UInt64 instance_offset) {
                if (has_drawn_primitive && drawn_primitive == primitive.getId()) {
                    return;
                }
                if (!batch.getMaterialInstance()) {
                    return;
                }
                drawn_primitive = primitive.getId();
                has_drawn_primitive = true;
                ++slot;
                PrimitiveMeshDrawShaderData shader_data{};
                shader_data.draw_data.w = static_cast<Int32>(slot);
                m_command_list->writeBuffer(m_primitive_cb.Get(), &shader_data, sizeof(shader_data));
                m_pick_ids.push_back(primitive.getId().value());
                mesh_drawer.draw(m_pipeline, textures.getPickFramebuffer(), viewport_state, element, instance_offset,
                    m_view_binding_set.Get(), m_primitive_binding_set.Get());
            });

        if (slot > 0) {
            command_list->setTextureState(textures.getPickId()->getRHI(), GfxAllSubresources, GfxResourceStates::CopySource);
            RenderFrameCounters::Self().addBarrier(); command_list->commitBarriers();
            const GfxTextureSlice src_slice = GfxTextureSlice()
                .setOrigin(static_cast<UInt32>(m_pick_x), static_cast<UInt32>(m_pick_y))
                .setSize(1, 1);
            command_list->copyTexture(m_pick_staging.Get(), GfxTextureSlice().setSize(1, 1),
                textures.getPickId()->getRHI(), src_slice);
            m_pick_copied = true;
        } else {
            m_pick_requested = false;
        }
        command_list->endMarker();
    }

    void BaselinePickPass::resolve() {
#if defined(DODOE_DEBUG_ENABLED) && defined(DODOE_IMGUI_ENABLED)
        if (!m_pick_copied || !m_device) {
            return;
        }
        m_pick_copied = false;
        m_pick_requested = false;
        Size_t row_pitch = 0;
        if (void* data = m_device->mapStagingTexture(m_pick_staging.Get(),
                GfxTextureSlice().setSize(1, 1), GfxCpuAccessMode::Read, &row_pitch)) {
            const UInt32 slot = *static_cast<const UInt32*>(data);
            m_device->unmapStagingTexture(m_pick_staging.Get());
            UInt64 picked_uuid = 0;
            if (slot != 0 && static_cast<Size_t>(slot - 1) < m_pick_ids.size()) {
                picked_uuid = m_pick_ids[slot - 1];
            }
            DebugImGui::SubmitPickResult(picked_uuid);
        }
#else
        m_pick_copied = false;
        m_pick_requested = false;
#endif
    }

} // namespace dodoe
