// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/function/graphics/gfx.h"

#include "baseline_pass.h"
#include "runtime/function/render/mesh_draw/mesh_batch.h"
#include "runtime/function/render/mesh_draw/mesh_draw_types.h"
#include "runtime/function/render/render_frame/frame_telemetry.h"
#include "runtime/function/render/render_view/mesh_view_extension.h"
#include "runtime/function/render/render_view/render_view.h"
#include "runtime/function/render/render_scene/primitive_scene_info.h"
#include "runtime/function/render/render_pipeline/render_pipeline_pass_utils.h"

namespace dodoe {

    class RenderView;
    class PrimitiveSceneInfo;

    class BaselineMeshDrawer {
    public:
        [[nodiscard]] static DynamicArray<GfxVertexAttributeDesc> LitVertexAttributes();
        [[nodiscard]] static DynamicArray<GfxVertexAttributeDesc> ShadowVertexAttributes();
        [[nodiscard]] static Bool IntersectsFrustum(const PrimitiveSceneInfo& primitive,
                                                     const StaticArray<Vector4f, 6>& frustum_planes);

        void initialize(const BaselinePassContext& context);
        void shutdown();
        void uploadInstances(RenderView& view);

        [[nodiscard]] cutie::IBuffer* getInstanceBuffer() const { return m_instance_buffer.Get(); }

        template <typename TVisitor>
        void forEachBatch(RenderView& view, MeshPassType pass_type,
                          const StaticArray<Vector4f, 6>* frustum_planes, TVisitor&& visitor) const;

        template <typename... TBindingSets>
        void draw(const cutie::GraphicsPipelineHandle& pipeline, cutie::IFramebuffer* framebuffer,
                  const GfxViewportState& viewport, const MeshBatchElement& element,
                  UInt64 instance_offset, TBindingSets... binding_sets) const;

    private:
        void ensureInstanceCapacity(UInt32 instance_count);

        GfxDeviceHandle m_device{};
        GfxCommandListHandle m_command_list{};
        cutie::BufferHandle m_instance_buffer{};
        UInt32 m_instance_capacity{0};
    };

    template <typename TVisitor>
    void BaselineMeshDrawer::forEachBatch(RenderView& view, MeshPassType pass_type,
                                          const StaticArray<Vector4f, 6>* frustum_planes,
                                          TVisitor&& visitor) const {
        const auto* mesh_ext = view.getExtension<MeshViewExtension>();
        if (!mesh_ext || mesh_ext->instance_scene_data.empty() || !m_instance_buffer) {
            return;
        }
        const auto& primitive_indices = mesh_ext->getMeshPassPrimitiveIndices(pass_type);
        if (primitive_indices.empty()) {
            return;
        }

        DynamicArray<UInt32> instance_prefix(mesh_ext->visible_primitives.size() + 1, 0);
        for (Size_t i = 0; i < mesh_ext->visible_primitives.size(); ++i) {
            const auto* primitive = mesh_ext->visible_primitives[i];
            instance_prefix[i + 1] = instance_prefix[i] + (primitive ? primitive->getInstanceCount() : 0);
        }

        for (const UInt32 primitive_index : primitive_indices) {
            if (primitive_index >= mesh_ext->visible_primitives.size()) {
                continue;
            }
            const auto* primitive = mesh_ext->visible_primitives[primitive_index];
            if (!primitive) {
                continue;
            }
            if (frustum_planes && !IntersectsFrustum(*primitive, *frustum_planes)) {
                continue;
            }
            const UInt64 instance_offset = static_cast<UInt64>(instance_prefix[primitive_index]) * sizeof(InstanceSceneData);
            for (const auto& batch : primitive->getMeshBatches()) {
                if (!batch.isValid() || !batch.isRelevant(pass_type) || batch.getElements().empty()) {
                    continue;
                }
                const auto& element = batch.getElements()[0];
                if (!element.isValid() || !element.vertex_buffer || !element.index_buffer ||
                    !element.vertex_buffer->isGpuReady() || !element.index_buffer->isGpuReady()) {
                    continue;
                }
                visitor(*primitive, batch, element, instance_offset);
            }
        }
    }

    template <typename... TBindingSets>
    void BaselineMeshDrawer::draw(const cutie::GraphicsPipelineHandle& pipeline, cutie::IFramebuffer* framebuffer,
                                  const GfxViewportState& viewport, const MeshBatchElement& element,
                                  UInt64 instance_offset, TBindingSets... binding_sets) const {
        GfxGraphicsState graphics_state;
        graphics_state.setPipeline(pipeline.Get());
        graphics_state.setFramebuffer(framebuffer);
        graphics_state.setViewport(viewport);
        (graphics_state.addBindingSet(binding_sets), ...);
        graphics_state.addVertexBuffer(
            GfxVertexBufferBinding().setBuffer(element.vertex_buffer->getRHI()).setSlot(0).setOffset(0));
        graphics_state.addVertexBuffer(
            GfxVertexBufferBinding().setBuffer(m_instance_buffer.Get()).setSlot(1).setOffset(instance_offset));
        graphics_state.setIndexBuffer(
            GfxIndexBufferBinding()
                .setBuffer(element.index_buffer->getRHI())
                .setFormat(GfxFormat::R32_UINT)
                .setOffset(0));
        m_command_list->setGraphicsState(graphics_state);
        RenderFrameCounters::Self().addDrawCall(element.instance_count);
        m_command_list->drawIndexed(GfxDrawArguments()
            .setVertexCount(element.index_count)
            .setInstanceCount(element.instance_count)
            .setStartIndexLocation(element.index_offset)
            .setStartVertexLocation(element.vertex_offset));
    }

} // namespace dodoe
