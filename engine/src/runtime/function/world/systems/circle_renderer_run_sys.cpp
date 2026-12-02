// do@Redlive

#include "circle_renderer_run_sys.h"

#include <algorithm>
#include <cmath>

#include "runtime/core/context/system_context.h"
#include "runtime/function/render/render_command_queue.h"
#include "runtime/function/render/render_pipeline/renderer.h"
#include "runtime/function/render/render_scene/sprite_render_object.h"

#include "runtime/core/math/math.h"

namespace dodoe {

    CircleRendererRunSystem::~CircleRendererRunSystem() = default;

    SystemAccess CircleRendererRunSystem::getAccess() const {
        return SystemAccessBuilder{}
            .readsComponents<IDComponent, TransformComponent, CircleRendererComponent, ActiveComponent, HierarchyComponent>()
            .build();
    }

    void CircleRendererRunSystem::update(Registry& reg, Float dt) {
        (void)dt;

        auto view = reg.view<IDComponent, TransformComponent, CircleRendererComponent>();
        UnorderedSet<UUID> active{};

        for (auto entity : view) {
            if (!entity.activeInHierarchy()) {
                continue;
            }
            auto& id = entity.getComponent<IDComponent>();
            active.insert(id.id);
            syncCircle(entity);

            auto& t = entity.getComponent<TransformComponent>();
            auto& cc = entity.getComponent<CircleRendererComponent>();
            t.dirty = false;
            id.dirty = false;
            cc.dirty = false;
        }

        pruneRemoved(active);
    }

    Bool CircleRendererRunSystem::syncCircle(Entity entity) {
        auto& id = entity.getComponent<IDComponent>();
        auto& transform = entity.getComponent<TransformComponent>();
        auto& circle = entity.getComponent<CircleRendererComponent>();

        if (!needsSync(entity)) {
            return false;
        }

        UInt32 flags = kSpriteFlagShapeCircle;
        Float shape_param = 0.0f;
        if (circle.thickness > 0.0f) {
            flags |= kSpriteFlagOutline;
            if (circle.radius > 1e-6f) {
                shape_param = std::min(circle.thickness / circle.radius, 1.0f);
            }
        }

        auto sprite_object = create_scope<SpriteRenderObject>();
        sprite_object->setUUID(id.id);
        sprite_object->setColor(circle.color.to_rgba32());
        sprite_object->setUVRect(0.0f, 0.0f, 1.0f, 1.0f);
        sprite_object->setVisible(true);
        sprite_object->setFlags(flags);
        sprite_object->setShapeParam(shape_param);
        sprite_object->setWorldTransform(buildWorldMatrix(transform, circle));

        RenderCommandQueue::AddSprite(std::move(sprite_object));
        m_submitted.insert(id.id);
        return true;
    }

    void CircleRendererRunSystem::pruneRemoved(const UnorderedSet<UUID>& active) {
        for (auto it = m_submitted.begin(); it != m_submitted.end();) {
            if (active.find(*it) == active.end()) {
                RenderCommandQueue::RemoveSprite(*it);
                it = m_submitted.erase(it);
                continue;
            }
            ++it;
        }
    }

    Bool CircleRendererRunSystem::needsSync(Entity entity) const {
        const auto& id = entity.getComponent<IDComponent>();
        const auto& transform = entity.getComponent<TransformComponent>();
        const auto& circle = entity.getComponent<CircleRendererComponent>();

        return m_submitted.find(id.id) == m_submitted.end() ||
            transform.dirty ||
            id.dirty ||
            circle.dirty;
    }

    Matrix4f CircleRendererRunSystem::buildWorldMatrix(const TransformComponent& transform, const CircleRendererComponent& circle) const {
        const Float diameter = circle.radius * 2.0f;
        Matrix4f world(1.0f);
        world = Math::Translate(world, Vector3f(transform.position.x, transform.position.y, transform.position.z));
        world = Math::Rotate(world, Math::Radians(transform.rotation.z), Vector3f(0.0f, 0.0f, 1.0f));
        world = Math::Scale(world, Vector3f(diameter * transform.scale.x, diameter * transform.scale.y, 1.0f));
        return world;
    }

} // dodoe
