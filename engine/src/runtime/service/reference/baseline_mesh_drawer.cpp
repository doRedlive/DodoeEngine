// do@Redlive

#include "baseline_mesh_drawer.h"

#include "runtime/function/render/render_scene/primitive_scene_info.h"
#include "runtime/core/math/math.h"

namespace dodoe {

    namespace {
        constexpr UInt32 kInitialInstanceCapacity = 256;

        constexpr Size_t kMeshVertexStride = sizeof(Vector3f) + sizeof(UInt32) + sizeof(Vector2f) + sizeof(UInt32) * 4 + sizeof(Vector4f);
        constexpr Size_t kMeshBoneIdsOffset = sizeof(Vector3f) + sizeof(UInt32) + sizeof(Vector2f);
        constexpr Size_t kMeshBoneWeightsOffset = kMeshBoneIdsOffset + sizeof(UInt32) * 4;
        constexpr Size_t kMeshInstanceStride = sizeof(InstanceSceneData);
        constexpr Size_t kSkinningOffsetOffset = sizeof(Matrix4f) * 2 + sizeof(Vector4f) * 2;
    }

    DynamicArray<GfxVertexAttributeDesc> BaselineMeshDrawer::LitVertexAttributes() {
        return {
            GfxVertexAttributeDesc().setName("a_Position").setFormat(GfxFormat::RGB32_FLOAT).setOffset(0).setElementStride(kMeshVertexStride),
            GfxVertexAttributeDesc().setName("a_Normal").setFormat(GfxFormat::RGBA8_SNORM).setOffset(sizeof(Vector3f)).setElementStride(kMeshVertexStride),
            GfxVertexAttributeDesc().setName("a_UV").setFormat(GfxFormat::RG32_FLOAT).setOffset(sizeof(Vector3f) + sizeof(UInt32)).setElementStride(kMeshVertexStride),
            GfxVertexAttributeDesc().setName("TEXCOORD3").setFormat(GfxFormat::RGBA32_FLOAT).setBufferIndex(1).setOffset(0).setElementStride(kMeshInstanceStride).setIsInstanced(true),
            GfxVertexAttributeDesc().setName("TEXCOORD4").setFormat(GfxFormat::RGBA32_FLOAT).setBufferIndex(1).setOffset(sizeof(Vector4f)).setElementStride(kMeshInstanceStride).setIsInstanced(true),
            GfxVertexAttributeDesc().setName("TEXCOORD5").setFormat(GfxFormat::RGBA32_FLOAT).setBufferIndex(1).setOffset(sizeof(Vector4f) * 2).setElementStride(kMeshInstanceStride).setIsInstanced(true),
            GfxVertexAttributeDesc().setName("TEXCOORD6").setFormat(GfxFormat::RGBA32_FLOAT).setBufferIndex(1).setOffset(sizeof(Vector4f) * 3).setElementStride(kMeshInstanceStride).setIsInstanced(true),
            GfxVertexAttributeDesc().setName("a_InstanceColorTint").setFormat(GfxFormat::RGBA32_FLOAT).setBufferIndex(1).setOffset(sizeof(Matrix4f)).setElementStride(kMeshInstanceStride).setIsInstanced(true),
            GfxVertexAttributeDesc().setName("a_InstanceParams").setFormat(GfxFormat::RGBA32_FLOAT).setBufferIndex(1).setOffset(sizeof(Matrix4f) + sizeof(Vector4f)).setElementStride(kMeshInstanceStride).setIsInstanced(true),
            GfxVertexAttributeDesc().setName("TEXCOORD9").setFormat(GfxFormat::RGBA32_FLOAT).setBufferIndex(1).setOffset(sizeof(Matrix4f) + sizeof(Vector4f) * 2).setElementStride(kMeshInstanceStride).setIsInstanced(true),
            GfxVertexAttributeDesc().setName("TEXCOORD10").setFormat(GfxFormat::RGBA32_FLOAT).setBufferIndex(1).setOffset(sizeof(Matrix4f) + sizeof(Vector4f) * 3).setElementStride(kMeshInstanceStride).setIsInstanced(true),
            GfxVertexAttributeDesc().setName("TEXCOORD11").setFormat(GfxFormat::RGBA32_FLOAT).setBufferIndex(1).setOffset(sizeof(Matrix4f) * 2).setElementStride(kMeshInstanceStride).setIsInstanced(true),
            GfxVertexAttributeDesc().setName("TEXCOORD12").setFormat(GfxFormat::RGBA32_FLOAT).setBufferIndex(1).setOffset(sizeof(Matrix4f) * 2 + sizeof(Vector4f)).setElementStride(kMeshInstanceStride).setIsInstanced(true),
            GfxVertexAttributeDesc().setName("TEXCOORD13").setFormat(GfxFormat::R32_UINT).setBufferIndex(1).setOffset(kSkinningOffsetOffset).setElementStride(kMeshInstanceStride).setIsInstanced(true),
            GfxVertexAttributeDesc().setName("a_BoneIds").setFormat(GfxFormat::RGBA32_UINT).setOffset(kMeshBoneIdsOffset).setElementStride(kMeshVertexStride),
            GfxVertexAttributeDesc().setName("a_BoneWeights").setFormat(GfxFormat::RGBA32_FLOAT).setOffset(kMeshBoneWeightsOffset).setElementStride(kMeshVertexStride),
        };
    }

    DynamicArray<GfxVertexAttributeDesc> BaselineMeshDrawer::ShadowVertexAttributes() {
        return {
            GfxVertexAttributeDesc().setName("a_Position").setFormat(GfxFormat::RGB32_FLOAT).setOffset(0).setElementStride(kMeshVertexStride),
            GfxVertexAttributeDesc().setName("a_Normal").setFormat(GfxFormat::RGBA8_SNORM).setOffset(sizeof(Vector3f)).setElementStride(kMeshVertexStride),
            GfxVertexAttributeDesc().setName("a_UV").setFormat(GfxFormat::RG32_FLOAT).setOffset(sizeof(Vector3f) + sizeof(UInt32)).setElementStride(kMeshVertexStride),
            GfxVertexAttributeDesc().setName("TEXCOORD3").setFormat(GfxFormat::RGBA32_FLOAT).setBufferIndex(1).setOffset(0).setElementStride(kMeshInstanceStride).setIsInstanced(true),
            GfxVertexAttributeDesc().setName("TEXCOORD4").setFormat(GfxFormat::RGBA32_FLOAT).setBufferIndex(1).setOffset(sizeof(Vector4f)).setElementStride(kMeshInstanceStride).setIsInstanced(true),
            GfxVertexAttributeDesc().setName("TEXCOORD5").setFormat(GfxFormat::RGBA32_FLOAT).setBufferIndex(1).setOffset(sizeof(Vector4f) * 2).setElementStride(kMeshInstanceStride).setIsInstanced(true),
            GfxVertexAttributeDesc().setName("TEXCOORD6").setFormat(GfxFormat::RGBA32_FLOAT).setBufferIndex(1).setOffset(sizeof(Vector4f) * 3).setElementStride(kMeshInstanceStride).setIsInstanced(true),
            GfxVertexAttributeDesc().setName("a_InstanceColorTint").setFormat(GfxFormat::RGBA32_FLOAT).setBufferIndex(1).setOffset(sizeof(Matrix4f)).setElementStride(kMeshInstanceStride).setIsInstanced(true),
            GfxVertexAttributeDesc().setName("a_InstanceParams").setFormat(GfxFormat::RGBA32_FLOAT).setBufferIndex(1).setOffset(sizeof(Matrix4f) + sizeof(Vector4f)).setElementStride(kMeshInstanceStride).setIsInstanced(true),
            GfxVertexAttributeDesc().setName("TEXCOORD9").setFormat(GfxFormat::R32_UINT).setBufferIndex(1).setOffset(kSkinningOffsetOffset).setElementStride(kMeshInstanceStride).setIsInstanced(true),
            GfxVertexAttributeDesc().setName("a_BoneIds").setFormat(GfxFormat::RGBA32_UINT).setOffset(kMeshBoneIdsOffset).setElementStride(kMeshVertexStride),
            GfxVertexAttributeDesc().setName("a_BoneWeights").setFormat(GfxFormat::RGBA32_FLOAT).setOffset(kMeshBoneWeightsOffset).setElementStride(kMeshVertexStride),
        };
    }

    Bool BaselineMeshDrawer::IntersectsFrustum(const PrimitiveSceneInfo& primitive,
                                               const StaticArray<Vector4f, 6>& frustum_planes) {
        const Vector3f local_center = (primitive.getBoundsMin() + primitive.getBoundsMax()) * 0.5f;
        const Vector3f local_extents = (primitive.getBoundsMax() - primitive.getBoundsMin()) * 0.5f;
        const Matrix4f& world_transform = primitive.getWorldTransform();
        const Vector3f world_center = Vector3f(world_transform * Vector4f(local_center, 1.0f));
        const Matrix3f linear = Matrix3f(world_transform);
        const Matrix3f abs_linear(Math::Abs(linear[0]), Math::Abs(linear[1]), Math::Abs(linear[2]));
        const Vector3f world_extents = abs_linear * local_extents;
        return rendering_pipeline_utils::IntersectsAABBFrustum(frustum_planes, world_center, world_extents);
    }

    void BaselineMeshDrawer::initialize(const BaselinePassContext& context) {
        m_device = context.device;
        m_command_list = context.command_list;
    }

    void BaselineMeshDrawer::shutdown() {
        m_instance_buffer = nullptr;
        m_instance_capacity = 0;
        m_shadow_instance_buffer = nullptr;
        m_shadow_instance_capacity = 0;
        m_command_list = nullptr;
        m_device = nullptr;
    }

    void BaselineMeshDrawer::ensureInstanceCapacity(UInt32 instance_count) {
        if (instance_count <= m_instance_capacity) {
            return;
        }
        UInt32 capacity = m_instance_capacity > 0 ? m_instance_capacity : kInitialInstanceCapacity;
        while (capacity < instance_count) {
            capacity *= 2;
        }
        GfxBufferDesc desc;
        desc.setByteSize(static_cast<UInt64>(capacity) * sizeof(InstanceSceneData))
            .setIsVertexBuffer(true)
            .enableAutomaticStateTracking(GfxResourceStates::CopyDest)
            .setDebugName("BaselineMeshInstances");
        m_instance_buffer = m_device->createBuffer(desc);
        m_instance_capacity = capacity;
    }

    void BaselineMeshDrawer::uploadInstances(RenderView& view) {
        const auto* mesh_ext = view.getExtension<MeshViewExtension>();
        if (!mesh_ext || mesh_ext->instance_scene_data.empty()) {
            return;
        }
        ensureInstanceCapacity(static_cast<UInt32>(mesh_ext->instance_scene_data.size()));
        m_command_list->setBufferState(m_instance_buffer.Get(), GfxResourceStates::CopyDest);
        RenderFrameCounters::Self().addBarrier(); m_command_list->commitBarriers();
        m_command_list->writeBuffer(m_instance_buffer.Get(), mesh_ext->instance_scene_data.data(),
            mesh_ext->instance_scene_data.size() * sizeof(InstanceSceneData));
        m_command_list->setBufferState(m_instance_buffer.Get(), GfxResourceStates::VertexBuffer);
        RenderFrameCounters::Self().addBarrier(); m_command_list->commitBarriers();
    }

    void BaselineMeshDrawer::ensureShadowInstanceCapacity(const UInt32 instance_count) {
        if (instance_count <= m_shadow_instance_capacity) {
            return;
        }
        UInt32 capacity = m_shadow_instance_capacity > 0 ? m_shadow_instance_capacity : kInitialInstanceCapacity;
        while (capacity < instance_count) {
            capacity *= 2;
        }
        GfxBufferDesc desc;
        desc.setByteSize(static_cast<UInt64>(capacity) * sizeof(InstanceSceneData))
            .setIsVertexBuffer(true)
            .enableAutomaticStateTracking(GfxResourceStates::CopyDest)
            .setDebugName("BaselineShadowInstances");
        m_shadow_instance_buffer = m_device->createBuffer(desc);
        m_shadow_instance_capacity = capacity;
    }

    Bool BaselineMeshDrawer::uploadShadowCasterInstances(const ShadowViewData& shadow_data) {
        if (shadow_data.shadow_caster_instance_data.empty() || !m_command_list || !m_device) {
            return false;
        }
        ensureShadowInstanceCapacity(static_cast<UInt32>(shadow_data.shadow_caster_instance_data.size()));
        if (!m_shadow_instance_buffer) {
            return false;
        }
        m_command_list->setBufferState(m_shadow_instance_buffer.Get(), GfxResourceStates::CopyDest);
        RenderFrameCounters::Self().addBarrier(); m_command_list->commitBarriers();
        m_command_list->writeBuffer(m_shadow_instance_buffer.Get(), shadow_data.shadow_caster_instance_data.data(),
            shadow_data.shadow_caster_instance_data.size() * sizeof(InstanceSceneData));
        m_command_list->setBufferState(m_shadow_instance_buffer.Get(), GfxResourceStates::VertexBuffer);
        RenderFrameCounters::Self().addBarrier(); m_command_list->commitBarriers();
        return true;
    }

} // namespace dodoe
