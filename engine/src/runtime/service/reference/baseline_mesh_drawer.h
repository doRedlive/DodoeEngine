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
#include "runtime/function/render/render_pipeline/render_culling_utils.h"
#include "runtime/function/render/render_pipeline/shadow/shadow_view_data.h"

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

        Bool uploadShadowCasterInstances(const ShadowViewData& shadow_data);

        [[nodiscard]] cutie::IBuffer* getInstanceBuffer() const { return m_instance_buffer.Get(); }

        template <typename TVisitor>
        void forEachBatch(RenderView& view, MeshPassType pass_type,
                          const StaticArray<Vector4f, 6>* frustum_planes, TVisitor&& visitor) const;

        template <typename TVisitor>
        void forEachShadowCaster(const ShadowViewData& shadow_data, UInt32 cascade, TVisitor&& visitor) const;

        template <typename... TBindingSets>
        void draw(const cutie::GraphicsPipelineHandle& pipeline, cutie::IFramebuffer* framebuffer,
                  const GfxViewportState& viewport, const MeshBatchElement& element,
                  UInt64 instance_offset, TBindingSets... binding_sets) const;

        template <typename... TBindingSets>
        void drawShadow(const cutie::GraphicsPipelineHandle& pipeline, cutie::IFramebuffer* framebuffer,
                        const GfxViewportState& viewport, const MeshBatchElement& element,
                        UInt64 instance_offset, TBindingSets... binding_sets) const;

    private:
        void ensureInstanceCapacity(UInt32 instance_count);
        void ensureShadowInstanceCapacity(UInt32 instance_count);

        template <typename... TBindingSets>
        void drawWithInstanceBuffer(cutie::IBuffer* instance_buffer,
                                    const cutie::GraphicsPipelineHandle& pipeline,
                                    cutie::IFramebuffer* framebuffer,
                                    const GfxViewportState& viewport,
                                    const MeshBatchElement& element,
                                    UInt64 instance_offset, TBindingSets... binding_sets) const;

        GfxDeviceHandle m_device{};
        GfxCommandListHandle m_command_list{};
        cutie::BufferHandle m_instance_buffer{};
        UInt32 m_instance_capacity{0};
        cutie::BufferHandle m_shadow_instance_buffer{};
        UInt32 m_shadow_instance_capacity{0};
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

    template <typename TVisitor>
    void BaselineMeshDrawer::forEachShadowCaster(const ShadowViewData& shadow_data, const UInt32 cascade,
                                                 TVisitor&& visitor) const {
        if (!m_shadow_instance_buffer ||
            shadow_data.shadow_caster_instance_data.empty() ||
            shadow_data.shadow_caster_primitive_indices.empty() ||
            cascade >= kShadowCascadeCount) {
            return;
        }
        const UInt8 cascade_bit = static_cast<UInt8>(1u << cascade);
        for (const UInt32 caster_index : shadow_data.shadow_caster_primitive_indices) {
            if (caster_index >= shadow_data.shadow_casters.size() ||
                caster_index >= shadow_data.shadow_caster_cascade_masks.size() ||
                caster_index >= shadow_data.shadow_caster_instance_offsets.size()) {
                continue;
            }
            if ((shadow_data.shadow_caster_cascade_masks[caster_index] & cascade_bit) == 0) {
                continue;
            }
            const auto* primitive = shadow_data.shadow_casters[caster_index];
            if (!primitive) {
                continue;
            }
            const UInt64 instance_offset =
                static_cast<UInt64>(shadow_data.shadow_caster_instance_offsets[caster_index]) * sizeof(InstanceSceneData);
            for (const auto& batch : primitive->getMeshBatches()) {
                if (!batch.isValid() || !batch.isRelevant(MeshPassType::Shadow) || batch.getElements().empty()) {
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
        drawWithInstanceBuffer(m_instance_buffer.Get(), pipeline, framebuffer, viewport, element,
            instance_offset, binding_sets...);
    }

    template <typename... TBindingSets>
    void BaselineMeshDrawer::drawShadow(const cutie::GraphicsPipelineHandle& pipeline, cutie::IFramebuffer* framebuffer,
                                        const GfxViewportState& viewport, const MeshBatchElement& element,
                                        UInt64 instance_offset, TBindingSets... binding_sets) const {
        drawWithInstanceBuffer(m_shadow_instance_buffer.Get(), pipeline, framebuffer, viewport, element,
            instance_offset, binding_sets...);
    }

    template <typename... TBindingSets>
    void BaselineMeshDrawer::drawWithInstanceBuffer(cutie::IBuffer* instance_buffer,
                                                    const cutie::GraphicsPipelineHandle& pipeline,
                                                    cutie::IFramebuffer* framebuffer,
                                                    const GfxViewportState& viewport,
                                                    const MeshBatchElement& element,
                                                    UInt64 instance_offset,
                                                    TBindingSets... binding_sets) const {
        GfxGraphicsState graphics_state;
        graphics_state.setPipeline(pipeline.Get());
        graphics_state.setFramebuffer(framebuffer);
        graphics_state.setViewport(viewport);
        (graphics_state.addBindingSet(binding_sets), ...);
        graphics_state.addVertexBuffer(
            GfxVertexBufferBinding().setBuffer(element.vertex_buffer->getRHI()).setSlot(0).setOffset(0));
        graphics_state.addVertexBuffer(
            GfxVertexBufferBinding().setBuffer(instance_buffer).setSlot(1).setOffset(instance_offset));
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
