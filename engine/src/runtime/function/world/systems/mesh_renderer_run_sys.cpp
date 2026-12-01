// do@Redlive

#include "mesh_renderer_run_sys.h"

#include "runtime/core/context/system_context.h"
#include "runtime/function/render/render_command_queue.h"
#include "runtime/function/render/render_pipeline/renderer.h"
#include "runtime/function/render/render_scene/static_mesh_render_object.h"
#include "runtime/function/render/mesh_draw/mesh.h"
#include "runtime/function/render/material/material.h"
#include "runtime/resource/resource_manager.h"
#include "runtime/resource/file/file_id.h"

#include "runtime/core/math/math.h"

#include <algorithm>
#include <cstring>

namespace dodoe {

    namespace {
        constexpr Size_t kMaxHierarchyDepth = 256;
        constexpr Size_t kSkinningSlotMatrices = 256;
    }

    MeshRendererRunSystem::~MeshRendererRunSystem() = default;

    SystemAccess MeshRendererRunSystem::getAccess() const {
        return SystemAccessBuilder{}
            .readsComponents<IDComponent, TransformComponent, MeshRendererComponent, HierarchyComponent, AnimationPoseComponent, ActiveComponent>()
            .build();
    }

    void MeshRendererRunSystem::update(Registry& reg, float dt) {
        (void)dt;
        if (!GetRenderSystem()) { return; }
        propagateHierarchyDirty(reg);

        auto mesh_view = reg.view<IDComponent, TransformComponent, MeshRendererComponent>();
        UnorderedSet<UUID> active_renderers{};

        for (auto entity : mesh_view) {
            if (!entity.activeInHierarchy()) {
                continue;
            }
            auto& id = entity.getComponent<IDComponent>();
            auto& transform = entity.getComponent<TransformComponent>();
            auto& mesh = entity.getComponent<MeshRendererComponent>();
            active_renderers.insert(id.id);

            syncRenderObject(entity);

            transform.dirty = false;
            if (entity.hasComponent<HierarchyComponent>()) {
                entity.getComponent<HierarchyComponent>().dirty = false;
            }
            id.dirty = false;
            mesh.dirty = false;
            if (entity.hasComponent<AnimationPoseComponent>()) {
                auto& pose = entity.getComponent<AnimationPoseComponent>();
                if (pose.dirty) {
                    mesh.skinning_matrices = pose.skinning_matrices;
                    pose.dirty = false;
                    if (!mesh.skinning_matrices.empty()) {
                        copySkinningToStaging(id.id, mesh.skinning_matrices);
                    }
                }
            }
        }

        if (!m_skinning_staging.empty()) {
            RenderCommandQueue::UpdateSkinning(m_skinning_staging);
        }

        pruneRemovedObjects(active_renderers);
    }

    UInt32 MeshRendererRunSystem::acquireSkinningSlot(const UUID& id) {
        const auto it = m_skinning_slots.find(id);
        if (it != m_skinning_slots.end()) {
            return it->second;
        }
        const UInt32 slot = m_next_skinning_slot++;
        m_skinning_slots.emplace(id, slot);

        const Size_t required = static_cast<Size_t>(m_next_skinning_slot) * kSkinningSlotMatrices;
        if (required > m_skinning_staging.size()) {
            m_skinning_staging.resize(required, Matrix4f(1.0f));
        }
        return slot;
    }

    void MeshRendererRunSystem::copySkinningToStaging(const UUID& id, const DynamicArray<Matrix4f>& matrices) {
        const auto it = m_skinning_slots.find(id);
        if (it == m_skinning_slots.end()) {
            return;
        }
        const Size_t base = static_cast<Size_t>(it->second) * kSkinningSlotMatrices;
        if (base + kSkinningSlotMatrices > m_skinning_staging.size()) {
            return;
        }
        const Size_t count = std::min(matrices.size(), kSkinningSlotMatrices);
        std::memcpy(m_skinning_staging.data() + base, matrices.data(), count * sizeof(Matrix4f));
    }

    bool MeshRendererRunSystem::syncRenderObject(Entity entity) {
        auto& id = entity.getComponent<IDComponent>();
        auto& mesh = entity.getComponent<MeshRendererComponent>();

        if (!needsRenderObjectSync(entity, m_submitted_objects)) {
            return false;
        }

        Mesh* resolved = mesh.mesh.get();
        if (!resolved && mesh.mesh.getObjectID().isValid()) {
            const ObjectID& ref = mesh.mesh.getObjectID();
            resolved = ResourceManager::Self().loadObject<Mesh>(ref.asset_id, ref.local_id);
        }
        if (!resolved && !mesh.mesh.getLegacyPath().empty()) {
            resolved = ResourceManager::Self().loadObjectByPath<Mesh>(FileID(mesh.mesh.getLegacyPath()));
        }
        if (!resolved) {
            RenderCommandQueue::RemovePrimitive(id.id);
            m_submitted_objects.erase(id.id);
            return true;
        }

        const String legacy_path = mesh.mesh.getLegacyPath();
        mesh.mesh = PPtr<Mesh>(resolved);
        if (!legacy_path.empty()) {
            mesh.mesh.setLegacyPath(legacy_path);
        }

        if (!mesh.skeleton.isValid()) {
            if (resolved->getSkeleton().isValid()) {
                mesh.skeleton = resolved->getSkeleton();
            } else if (mesh.skeleton.getObjectID().isValid()) {
                const ObjectID& skeleton_ref = mesh.skeleton.getObjectID();
                if (Skeleton* skeleton = ResourceManager::Self().loadObject<Skeleton>(skeleton_ref.asset_id, skeleton_ref.local_id)) {
                    mesh.skeleton = PPtr<Skeleton>(skeleton);
                }
            }
        }

        const UInt32 skinning_offset = resolved->isSkinned()
            ? acquireSkinningSlot(id.id) * static_cast<UInt32>(kSkinningSlotMatrices)
            : kInvalidSkinningOffset;

        auto render_object = buildRenderObject(mesh, skinning_offset);
        render_object->setUUID(id.id);
        render_object->setWorldTransform(buildWorldMatrix(entity));
        RenderCommandQueue::AddPrimitive(std::move(render_object));
        m_submitted_objects.insert(id.id);
        return true;
    }

    void MeshRendererRunSystem::pruneRemovedObjects(const UnorderedSet<UUID>& active_renderers) {
        for (auto it = m_submitted_objects.begin(); it != m_submitted_objects.end();) {
            if (active_renderers.find(*it) == active_renderers.end()) {
                RenderCommandQueue::RemovePrimitive(*it);
                it = m_submitted_objects.erase(it);
                continue;
            }
            ++it;
        }
    }

    bool MeshRendererRunSystem::needsRenderObjectSync(Entity entity, const UnorderedSet<UUID>& submitted) {
        const auto& id = entity.getComponent<IDComponent>();
        const auto& transform = entity.getComponent<TransformComponent>();
        const auto& mesh = entity.getComponent<MeshRendererComponent>();
        const bool hierarchy_dirty = entity.hasComponent<HierarchyComponent>() && entity.getComponent<HierarchyComponent>().dirty;

        Entity current = entity;
        while (current.valid() && current.hasComponent<HierarchyComponent>()) {
            Entity parent = current.getComponent<HierarchyComponent>().parent;
            if (!parent.valid()) {
                break;
            }
            if (parent.hasComponent<TransformComponent>() && parent.getComponent<TransformComponent>().dirty) {
                return true;
            }
            if (parent.hasComponent<HierarchyComponent>() && parent.getComponent<HierarchyComponent>().dirty) {
                return true;
            }
            current = parent;
        }

        const auto* render_object = GetRenderSystem()->getRenderScene()->findPrimitive(id.id);
        return submitted.find(id.id) == submitted.end() ||
            render_object == nullptr ||
            render_object->getRenderObjectType() != RenderObjectType::StaticMesh ||
            render_object->getMesh() != mesh.mesh.get() ||
            transform.dirty ||
            hierarchy_dirty ||
            id.dirty ||
            mesh.dirty;
    }

    void MeshRendererRunSystem::propagateHierarchyDirty(Registry& reg) {
        auto hier_view = reg.view<HierarchyComponent>();
        for (auto entity : hier_view) {
            if (!entity.valid()) {
                continue;
            }
            auto& hier = entity.getComponent<HierarchyComponent>();
            const bool transform_dirty = entity.hasComponent<TransformComponent>() &&
                entity.getComponent<TransformComponent>().dirty;
            if (!hier.dirty && !transform_dirty) {
                continue;
            }

            markSubtreeTransformDirty(hier.children, 0);

            if (entity.hasComponent<MeshRendererComponent>() ||
                entity.hasComponent<SpriteRendererComponent>() ||
                entity.hasComponent<RectRendererComponent>() ||
                entity.hasComponent<LineRendererComponent>() ||
                entity.hasComponent<FoliageRendererComponent>() ||
                entity.hasComponent<PointLightComponent>() ||
                entity.hasComponent<SpotLightComponent>() ||
                entity.hasComponent<DirectionalLightComponent>() ||
                entity.hasComponent<CameraComponent>()) {
                continue;
            }

            hier.dirty = false;
            if (entity.hasComponent<TransformComponent>()) {
                entity.getComponent<TransformComponent>().dirty = false;
            }
        }
    }

    void MeshRendererRunSystem::markSubtreeTransformDirty(const std::vector<Entity>& children, std::size_t depth) {
        if (depth >= kMaxHierarchyDepth) {
            return;
        }
        for (Entity child : children) {
            if (!child.valid()) {
                continue;
            }
            if (child.hasComponent<TransformComponent>()) {
                child.getComponent<TransformComponent>().dirty = true;
            }
            if (child.hasComponent<HierarchyComponent>()) {
                markSubtreeTransformDirty(child.getComponent<HierarchyComponent>().children, depth + 1);
            }
        }
    }

    Matrix4f MeshRendererRunSystem::buildWorldMatrix(Entity entity) {
        std::array<const TransformComponent*, kMaxHierarchyDepth> chain{};
        std::size_t depth = 0;
        Entity current = entity;
        while (current.valid() && current.hasComponent<TransformComponent>() && depth < kMaxHierarchyDepth) {
            chain[depth++] = &current.getComponent<TransformComponent>();
            if (!current.hasComponent<HierarchyComponent>()) {
                break;
            }
            current = current.getComponent<HierarchyComponent>().parent;
        }

        Matrix4f world(1.0f);
        for (std::size_t i = depth; i > 0; --i) {
            world = world * buildLocalMatrix(*chain[i - 1]);
        }
        return world;
    }

    Matrix4f MeshRendererRunSystem::buildLocalMatrix(const TransformComponent& transform) {
        Matrix4f world(1.0f);
        world = Math::Translate(world, transform.position);
        world = Math::Rotate(world, Math::Radians(transform.rotation.x), Vector3f(1.0f, 0.0f, 0.0f));
        world = Math::Rotate(world, Math::Radians(transform.rotation.y), Vector3f(0.0f, 1.0f, 0.0f));
        world = Math::Rotate(world, Math::Radians(transform.rotation.z), Vector3f(0.0f, 0.0f, 1.0f));
        world = Math::Scale(world, transform.scale);
        return world;
    }

    Scope<PrimitiveRenderObject> MeshRendererRunSystem::buildRenderObject(const MeshRendererComponent& mesh, const UInt32 skinning_offset) {
        auto render_object = create_scope<StaticMeshRenderObject>();
        render_object->setMesh(mesh.mesh.get(), mesh.section_index);
        render_object->setOverrideMaterials(mesh.override_materials);
        render_object->setMobility(mesh.mobility);
        render_object->setVisible(mesh.visible);
        render_object->setCastShadow(mesh.cast_shadow);
        render_object->setSkinningOffset(skinning_offset);

        auto resolveMaterial = [](const PPtr<Material>& material_ptr) -> Material* {
            if (Material* material = material_ptr.get()) {
                return material;
            }
            const ObjectID& object_id = material_ptr.getObjectID();
            if (object_id.isValid()) {
                return ResourceManager::Self().loadObject<Material>(object_id.asset_id, object_id.local_id);
            }
            if (!material_ptr.getLegacyPath().empty()) {
                return ResourceManager::Self().loadObjectByPath<Material>(FileID(material_ptr.getLegacyPath()));
            }
            return nullptr;
        };

        DynamicArray<PPtr<Material>> candidates{};
        for (const auto& override_material : mesh.override_materials) {
            candidates.push_back(override_material);
        }
        if (candidates.empty()) {
            const Mesh* resolved_mesh = mesh.mesh.get();
            if (resolved_mesh && !resolved_mesh->getLODData().empty()) {
                for (const auto& sub_mesh : resolved_mesh->getLODData()[0].sub_meshes) {
                    candidates.push_back(sub_mesh.material);
                }
            }
        }

        Bool transparent = false;
        Vector4f color_tint{1.0f, 1.0f, 1.0f, 1.0f};
        for (const auto& candidate : candidates) {
            Material* material = resolveMaterial(candidate);
            if (!material) {
                continue;
            }
            const Vector4f& color = material->getColor();
            if (color.a < 0.999f) {
                transparent = true;
                color_tint = color;
                break;
            }
        }

        render_object->setTransparent(transparent);
        render_object->setColorTint(color_tint);
        return render_object;
    }

} // dodoe
