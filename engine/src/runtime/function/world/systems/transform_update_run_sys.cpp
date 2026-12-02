#include "transform_update_run_sys.h"

#include "runtime/core/math/math.h"
#include "runtime/function/world/components.h"
#include "runtime/function/world/scene.h"

#include <algorithm>

namespace dodoe {

    TransformUpdateRunSystem::~TransformUpdateRunSystem() = default;

    SystemAccess TransformUpdateRunSystem::getAccess() const {
        return SystemAccessBuilder{}
            .readsComponents<TransformComponent, HierarchyComponent>()
            .writesComponents<TransformComponent, HierarchyComponent>()
            .build();
    }

    Matrix4f TransformUpdateRunSystem::buildLocalMatrix(const TransformComponent& transform) {
        Matrix4f local(1.0f);
        local = Math::Translate(local, transform.position);
        local = Math::Rotate(local, Math::Radians(transform.rotation.x), Vector3f(1.0f, 0.0f, 0.0f));
        local = Math::Rotate(local, Math::Radians(transform.rotation.y), Vector3f(0.0f, 1.0f, 0.0f));
        local = Math::Rotate(local, Math::Radians(transform.rotation.z), Vector3f(0.0f, 0.0f, 1.0f));
        local = Math::Scale(local, transform.scale);
        return local;
    }

    void TransformUpdateRunSystem::update(Registry& reg, float dt) {
        (void)dt;

        if (!m_initialized) {
            reg.markAllTransformsDirty();
            m_initialized = true;
        }

        const DynamicArray<Entity> dirty_entities = reg.dirtyTransformEntities();
        if (!dirty_entities.empty()) {
            DynamicArray<Entity> dirty_valid;
            dirty_valid.reserve(dirty_entities.size());
            for (const Entity entity : dirty_entities) {
                if (reg.valid(entity) && reg.all_of<TransformComponent>(entity)) {
                    dirty_valid.push_back(entity);
                }
            }

            DynamicArray<Entity> roots;
            roots.reserve(dirty_valid.size());
            for (const Entity entity : dirty_valid) {
                Entity root = entity;
                DynamicArray<Entity> ancestors;
                while (root.valid() && reg.all_of<HierarchyComponent>(root)) {
                    const Entity parent = root.getComponent<HierarchyComponent>().parent;
                    if (!parent.valid() || !reg.valid(parent) ||
                        !reg.all_of<TransformComponent>(parent) ||
                        std::find(dirty_valid.begin(), dirty_valid.end(), parent) == dirty_valid.end() ||
                        std::find(ancestors.begin(), ancestors.end(), parent) != ancestors.end()) {
                        break;
                    }
                    ancestors.push_back(parent);
                    root = parent;
                }
                if (std::find(roots.begin(), roots.end(), root) == roots.end()) {
                    roots.push_back(root);
                }
            }

            for (const Entity root : roots) {
                updateRoot(reg, root);
            }
        }
        reg.clearTransformDirtyQueue();

#if !defined(DODOE_SHIPPING) || !DODOE_SHIPPING
        ++m_debug_frame;
        if (m_debug_frame >= 60) {
            m_debug_frame = 0;
            validateCache(reg);
        }
#endif
    }

    void TransformUpdateRunSystem::updateRoot(Registry& reg, const Entity root) {
        if (!reg.valid(root) || !reg.all_of<TransformComponent>(root)) {
            return;
        }

        struct WorkItem {
            Entity entity{};
            Matrix4f parent_world{1.0f};
            UInt32 parent_revision{0};
            Size_t depth{0};
        };

        Matrix4f parent_world(1.0f);
        UInt32 parent_revision = 0;
        Size_t parent_depth = 0;

        if (root.hasComponent<HierarchyComponent>()) {
            const Entity parent = root.getComponent<HierarchyComponent>().parent;
            if (parent.valid() && reg.valid(parent) && reg.all_of<TransformComponent>(parent)) {
                const auto& parent_transform = parent.getComponent<TransformComponent>();
                parent_world = parent_transform.world_matrix;
                parent_revision = parent_transform.world_revision;
                parent_depth = 1;
            }
        }

        DynamicArray<WorkItem> pending;
        DynamicArray<Entity> visited;
        pending.push_back(WorkItem{root, parent_world, parent_revision, parent_depth});

        for (Size_t cursor = 0; cursor < pending.size(); ++cursor) {
            WorkItem item = pending[cursor];
            if (!reg.valid(item.entity) || !reg.all_of<TransformComponent>(item.entity) ||
                std::find(visited.begin(), visited.end(), item.entity) != visited.end()) {
                continue;
            }
            visited.push_back(item.entity);
            if (item.depth > kMaxHierarchyDepth) {
                DO_WARN("Transform hierarchy depth exceeded {}", kMaxHierarchyDepth);
                continue;
            }

            auto& transform = item.entity.getComponent<TransformComponent>();
            transform.world_matrix = item.parent_world * buildLocalMatrix(transform);
            transform.parent_world_revision = item.parent_revision;

            ++m_world_revision;
            if (m_world_revision == 0) {
                m_world_revision = 1;
            }
            transform.world_revision = m_world_revision;
            transform.dirty = false;

            if (!item.entity.hasComponent<HierarchyComponent>()) {
                continue;
            }
            auto& hierarchy = item.entity.getComponent<HierarchyComponent>();
            hierarchy.dirty = false;
            for (const Entity child : hierarchy.children) {
                if (!child.valid() || !reg.valid(child)) {
                    continue;
                }
                pending.push_back(WorkItem{child, transform.world_matrix, transform.world_revision, item.depth + 1});
            }
        }
    }

    void TransformUpdateRunSystem::validateCache(Registry& reg) {
        auto view = reg.view<TransformComponent>();
        for (const Entity entity : view) {
            if (!reg.valid(entity)) {
                continue;
            }

            const TransformComponent* chain[kMaxHierarchyDepth]{};
            Size_t depth = 0;
            Entity current = entity;
            DynamicArray<Entity> visited;
            while (reg.valid(current) && reg.all_of<TransformComponent>(current) &&
                   depth < kMaxHierarchyDepth &&
                   std::find(visited.begin(), visited.end(), current) == visited.end()) {
                visited.push_back(current);
                chain[depth++] = &reg.get<TransformComponent>(current);
                if (!current.hasComponent<HierarchyComponent>()) {
                    break;
                }
                const Entity parent = current.getComponent<HierarchyComponent>().parent;
                if (!parent.valid()) {
                    break;
                }
                current = parent;
            }

            Matrix4f expected(1.0f);
            for (Size_t index = depth; index > 0; --index) {
                expected = expected * buildLocalMatrix(*chain[index - 1]);
            }
            const auto& actual = entity.getComponent<TransformComponent>().world_matrix;
            if (expected != actual) {
                DO_WARN("Transform world matrix cache mismatch for entity {}", static_cast<UInt32>(entity));
                reg.markTransformDirty(entity);
                break;
            }
        }
    }

} // namespace dodoe
