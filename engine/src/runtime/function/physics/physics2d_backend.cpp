// do@Redlive

#include "physics2d_backend.h"

#include "runtime/function/world/scene.h"
#include "runtime/core/math/math.h"
#include "runtime/core/context/system_context.h"

#include <cmath>
#include <limits>

namespace dodoe {

    namespace {
        struct ColliderFilter2D {
            UInt32 layer{ 1 };
            UInt32 mask{ 0xFFFFFFFFu };
        };

        ColliderFilter2D ReadColliderFilter2D(const entt::registry& registry, const entt::entity entity) {
            ColliderFilter2D filter{};
            if (const auto* c = registry.try_get<BoxCollider2DComponent>(entity)) {
                filter.layer = c->layer; filter.mask = c->mask;
            } else if (const auto* c = registry.try_get<CapsuleCollider2DComponent>(entity)) {
                filter.layer = c->layer; filter.mask = c->mask;
            } else if (const auto* c = registry.try_get<CircleCollider2DComponent>(entity)) {
                filter.layer = c->layer; filter.mask = c->mask;
            } else if (const auto* c = registry.try_get<EdgeCollider2DComponent>(entity)) {
                filter.layer = c->layer; filter.mask = c->mask;
            } else if (const auto* c = registry.try_get<PolygonCollider2DComponent>(entity)) {
                filter.layer = c->layer; filter.mask = c->mask;
            }
            return filter;
        }

        bool IsSensor2D(const entt::registry& registry, const entt::entity entity) {
            if (const auto* c = registry.try_get<BoxCollider2DComponent>(entity)) return c->is_sensor;
            if (const auto* c = registry.try_get<CapsuleCollider2DComponent>(entity)) return c->is_sensor;
            if (const auto* c = registry.try_get<CircleCollider2DComponent>(entity)) return c->is_sensor;
            if (const auto* c = registry.try_get<EdgeCollider2DComponent>(entity)) return c->is_sensor;
            if (const auto* c = registry.try_get<PolygonCollider2DComponent>(entity)) return c->is_sensor;
            return false;
        }

        DynamicArray<b2Vec2> ScalePoints(const DynamicArray<Vector2f>& points, const TransformComponent& transform, const Vector2f& offset) {
            DynamicArray<b2Vec2> scaled{};
            scaled.reserve(points.size());
            for (const auto& point : points) {
                scaled.push_back({
                    (offset.x + point.x) * transform.scale.x,
                    (offset.y + point.y) * transform.scale.y
                });
            }
            return scaled;
        }

        void FillPolygonShapeDef(b2ShapeDef& shape_def, bool is_sensor, UInt32 layer, UInt32 mask,
                                 float density, float friction, float restitution, UInt32 entity_key) {
            shape_def.density = density;
            shape_def.isSensor = is_sensor;
            shape_def.userData = reinterpret_cast<void*>(static_cast<uintptr_t>(entity_key));
            shape_def.filter.categoryBits = layer;
            shape_def.filter.maskBits = mask;
            if (is_sensor) {
                shape_def.enableSensorEvents = true;
            } else {
                shape_def.enableContactEvents = true;
                shape_def.enableHitEvents = true;
            }
            shape_def.material.friction = friction;
            shape_def.material.restitution = restitution;
        }
    }

    void Physics2DBackend::attach(Registry& reg) {
        auto& state = getRegistryState(reg.raw());
        if (state.rb2d_construct) {
            return;
        }

        auto& raw_reg = reg.raw();
        state.scene_context = reg.scene_context;
        state.rb2d_construct = raw_reg.on_construct<Rigidbody2DComponent>().connect<&Physics2DBackend::onConstructRigidbody2d>(*this);
        state.rb2d_destroy = raw_reg.on_destroy<Rigidbody2DComponent>().connect<&Physics2DBackend::onDestroyRigidbody2d>(*this);
        state.box_construct = raw_reg.on_construct<BoxCollider2DComponent>().connect<&Physics2DBackend::onConstructBoxCollider2d>(*this);
        state.box_destroy = raw_reg.on_destroy<BoxCollider2DComponent>().connect<&Physics2DBackend::onDestroyBoxCollider2d>(*this);
        state.capsule_construct = raw_reg.on_construct<CapsuleCollider2DComponent>().connect<&Physics2DBackend::onConstructCapsuleCollider2d>(*this);
        state.capsule_destroy = raw_reg.on_destroy<CapsuleCollider2DComponent>().connect<&Physics2DBackend::onDestroyCapsuleCollider2d>(*this);
        state.circle_construct = raw_reg.on_construct<CircleCollider2DComponent>().connect<&Physics2DBackend::onConstructCircleCollider2d>(*this);
        state.circle_destroy = raw_reg.on_destroy<CircleCollider2DComponent>().connect<&Physics2DBackend::onDestroyCircleCollider2d>(*this);
        state.edge_construct = raw_reg.on_construct<EdgeCollider2DComponent>().connect<&Physics2DBackend::onConstructEdgeCollider2d>(*this);
        state.edge_destroy = raw_reg.on_destroy<EdgeCollider2DComponent>().connect<&Physics2DBackend::onDestroyEdgeCollider2d>(*this);
        state.polygon_construct = raw_reg.on_construct<PolygonCollider2DComponent>().connect<&Physics2DBackend::onConstructPolygonCollider2d>(*this);
        state.polygon_destroy = raw_reg.on_destroy<PolygonCollider2DComponent>().connect<&Physics2DBackend::onDestroyPolygonCollider2d>(*this);
        state.distance_joint_construct = raw_reg.on_construct<DistanceJoint2DComponent>().connect<&Physics2DBackend::onConstructDistanceJoint2d>(*this);
        state.distance_joint_destroy = raw_reg.on_destroy<DistanceJoint2DComponent>().connect<&Physics2DBackend::onDestroyDistanceJoint2d>(*this);
        state.fixed_joint_construct = raw_reg.on_construct<FixedJoint2DComponent>().connect<&Physics2DBackend::onConstructFixedJoint2d>(*this);
        state.fixed_joint_destroy = raw_reg.on_destroy<FixedJoint2DComponent>().connect<&Physics2DBackend::onDestroyFixedJoint2d>(*this);
        state.revolute_joint_construct = raw_reg.on_construct<RevoluteJoint2DComponent>().connect<&Physics2DBackend::onConstructRevoluteJoint2d>(*this);
        state.revolute_joint_destroy = raw_reg.on_destroy<RevoluteJoint2DComponent>().connect<&Physics2DBackend::onDestroyRevoluteJoint2d>(*this);
        state.slider_joint_construct = raw_reg.on_construct<SliderJoint2DComponent>().connect<&Physics2DBackend::onConstructSliderJoint2d>(*this);
        state.slider_joint_destroy = raw_reg.on_destroy<SliderJoint2DComponent>().connect<&Physics2DBackend::onDestroySliderJoint2d>(*this);
        state.wheel_joint_construct = raw_reg.on_construct<WheelJoint2DComponent>().connect<&Physics2DBackend::onConstructWheelJoint2d>(*this);
        state.wheel_joint_destroy = raw_reg.on_destroy<WheelJoint2DComponent>().connect<&Physics2DBackend::onDestroyWheelJoint2d>(*this);

        auto view = reg.view<Rigidbody2DComponent, TransformComponent>();
        for (auto entity : view) {
            const entt::entity handle = GetEntityHandle_Help(entity);
            const UInt32 key = static_cast<UInt32>(handle);
            if (state.body_umap.contains(key)) {
                continue;
            }
            if (!B2_IS_NON_NULL(createBody(state, raw_reg, handle))) {
                continue;
            }
            rebuildShapes(state, raw_reg, handle);
        }

        for (auto entity : raw_reg.view<DistanceJoint2DComponent>()) {
            createDistanceJoint(state, raw_reg, entity);
        }
        for (auto entity : raw_reg.view<FixedJoint2DComponent>()) {
            createFixedJoint(state, raw_reg, entity);
        }
        for (auto entity : raw_reg.view<RevoluteJoint2DComponent>()) {
            createRevoluteJoint(state, raw_reg, entity);
        }
        for (auto entity : raw_reg.view<SliderJoint2DComponent>()) {
            createSliderJoint(state, raw_reg, entity);
        }
        for (auto entity : raw_reg.view<WheelJoint2DComponent>()) {
            createWheelJoint(state, raw_reg, entity);
        }
    }

    void Physics2DBackend::detach(Registry& reg) {
        const auto it = m_registry_state_umap.find(&reg.raw());
        if (it == m_registry_state_umap.end()) {
            return;
        }

        for (auto& [_, body_id] : it->second.body_umap) {
            if (B2_IS_NON_NULL(body_id)) {
                b2DestroyBody(body_id);
            }
        }
        for (auto& [_, joint_id] : it->second.distance_joint_umap) {
            if (B2_IS_NON_NULL(joint_id)) {
                b2DestroyJoint(joint_id);
            }
        }
        for (auto& [_, joint_id] : it->second.fixed_joint_umap) {
            if (B2_IS_NON_NULL(joint_id)) {
                b2DestroyJoint(joint_id);
            }
        }
        for (auto& [_, joint_id] : it->second.revolute_joint_umap) {
            if (B2_IS_NON_NULL(joint_id)) {
                b2DestroyJoint(joint_id);
            }
        }
        for (auto& [_, joint_id] : it->second.slider_joint_umap) {
            if (B2_IS_NON_NULL(joint_id)) {
                b2DestroyJoint(joint_id);
            }
        }
        for (auto& [_, joint_id] : it->second.wheel_joint_umap) {
            if (B2_IS_NON_NULL(joint_id)) {
                b2DestroyJoint(joint_id);
            }
        }
        it->second.rb2d_construct.release();
        it->second.rb2d_destroy.release();
        it->second.box_construct.release();
        it->second.box_destroy.release();
        it->second.capsule_construct.release();
        it->second.capsule_destroy.release();
        it->second.circle_construct.release();
        it->second.circle_destroy.release();
        it->second.edge_construct.release();
        it->second.edge_destroy.release();
        it->second.polygon_construct.release();
        it->second.polygon_destroy.release();
        it->second.distance_joint_construct.release();
        it->second.distance_joint_destroy.release();
        it->second.fixed_joint_construct.release();
        it->second.fixed_joint_destroy.release();
        it->second.revolute_joint_construct.release();
        it->second.revolute_joint_destroy.release();
        it->second.slider_joint_construct.release();
        it->second.slider_joint_destroy.release();
        it->second.wheel_joint_construct.release();
        it->second.wheel_joint_destroy.release();
        m_registry_state_umap.erase(it);
    }

    void Physics2DBackend::sync(Registry& reg) {
        auto& state = getRegistryState(reg.raw());
        updateRuntimeParams(state, reg.raw());
        updateJoints(state, reg.raw());
        applyRequests(state, reg.raw());

        syncTransform(state, reg.raw());
        processCollisionEvents(state, reg.raw());
    }

    b2BodyId Physics2DBackend::getBodyId(Registry& reg, const Entity& entity) const {
        const auto it = m_registry_state_umap.find(&reg.raw());
        if (it == m_registry_state_umap.end()) {
            return b2_nullBodyId;
        }

        const UInt32 key = static_cast<UInt32>(GetEntityHandle_Help(entity));
        if (auto body_it = it->second.body_umap.find(key); body_it != it->second.body_umap.end()) {
            return body_it->second;
        }
        return b2_nullBodyId;
    }

    Vector2f Physics2DBackend::getBodyPosition(Registry& reg, const Entity& entity) const {
        if (!entity.valid()) return {};
        const b2BodyId body_id = getBodyId(reg, entity);
        if (B2_IS_NON_NULL(body_id)) {
            const b2Vec2 p = b2Body_GetPosition(body_id);
            return { p.x, p.y };
        }
        const entt::entity ent = entity.handle();
        if (reg.raw().all_of<TransformComponent>(ent)) {
            const auto& tc = reg.raw().get<TransformComponent>(ent);
            return { tc.position.x, tc.position.y };
        }
        return {};
    }

    Vector2f Physics2DBackend::getBodyLinearVelocity(Registry& reg, const Entity& entity) const {
        if (!entity.valid()) return {};
        const b2BodyId body_id = getBodyId(reg, entity);
        if (!B2_IS_NON_NULL(body_id)) return {};
        const b2Vec2 v = b2Body_GetLinearVelocity(body_id);
        return { v.x, v.y };
    }

    void Physics2DBackend::moveBodyPosition(Registry& reg, const Entity& entity, const Vector2f& position) {
        if (!entity.valid()) return;
        const entt::entity ent = entity.handle();
        if (reg.raw().all_of<TransformComponent>(ent)) {
            auto& tc = reg.raw().get<TransformComponent>(ent);
            tc.position.x = position.x;
            tc.position.y = position.y;
        }
        const b2BodyId body_id = getBodyId(reg, entity);
        if (B2_IS_NON_NULL(body_id)) {
            const b2Rot rot = b2Body_GetRotation(body_id);
            b2Body_SetTransform(body_id, { position.x, position.y }, rot);
        }
    }

    void Physics2DBackend::takeCollisionEvents(Registry& reg, DynamicArray<Collision2DEvent>& out_events) {
        out_events.clear();
        const auto it = m_registry_state_umap.find(&reg.raw());
        if (it == m_registry_state_umap.end() || it->second.collision_events.empty()) {
            return;
        }
        out_events.swap(it->second.collision_events);
    }

    void Physics2DBackend::raycast(Registry& reg, const Vector2f& origin, const Vector2f& direction, const float max_distance,
                                   const Query2DFilter& filter, DynamicArray<RaycastHit2D>& out_hits) const {
        out_hits.clear();
        const auto* world_2d = GetPhysicsSystem()->getWorld2d();
        if (!world_2d) return;

        DynamicArray<Raycast2DHit> raw_hits{};
        world_2d->raycast(origin, direction, max_distance, filter, raw_hits);

        auto& raw_reg = reg.raw();
        for (const auto& raw_hit : raw_hits) {
            const UInt32 entity = ShapeToEntity(raw_hit.shape);
            if (entity == 0) continue;
            const entt::entity ent_key = static_cast<entt::entity>(entity);
            const ColliderFilter2D collider = ReadColliderFilter2D(raw_reg, ent_key);
            if ((collider.layer & filter.mask) == 0) continue;
            if ((filter.layer & collider.mask) == 0) continue;
            RaycastHit2D hit;
            hit.entity = entity;
            hit.point = raw_hit.point;
            hit.normal = raw_hit.normal;
            hit.fraction = raw_hit.fraction;
            out_hits.push_back(hit);
        }
    }

    void Physics2DBackend::overlapAABB(Registry& reg, const Vector2f& center, const Vector2f& half_size,
                                       const Query2DFilter& filter, DynamicArray<UInt32>& out_entities) const {
        out_entities.clear();
        const auto* world_2d = GetPhysicsSystem()->getWorld2d();
        if (!world_2d) return;

        DynamicArray<b2ShapeId> raw_shapes{};
        world_2d->overlapAABB(center, half_size, filter, raw_shapes);

        auto& raw_reg = reg.raw();
        for (const auto& shape : raw_shapes) {
            const UInt32 entity = ShapeToEntity(shape);
            if (entity == 0) continue;
            const entt::entity ent_key = static_cast<entt::entity>(entity);
            const ColliderFilter2D collider = ReadColliderFilter2D(raw_reg, ent_key);
            if ((collider.layer & filter.mask) == 0) continue;
            if ((filter.layer & collider.mask) == 0) continue;
            out_entities.push_back(entity);
        }
    }

    void Physics2DBackend::boxCast(Registry& reg, const Vector2f& center, const Vector2f& half_size, const float angle,
                                   const Vector2f& direction, const float max_distance,
                                   const Query2DFilter& filter, DynamicArray<RaycastHit2D>& out_hits) const {
        out_hits.clear();
        const auto* world_2d = GetPhysicsSystem()->getWorld2d();
        if (!world_2d) return;
        const b2WorldId world_id = world_2d->getWorldId();
        if (!B2_IS_NON_NULL(world_id)) return;

        const b2Rot rot = b2MakeRot(angle);
        const float hx = half_size.x;
        const float hy = half_size.y;
        const b2Vec2 box_points[4] = { { -hx, -hy }, { hx, -hy }, { hx, hy }, { -hx, hy } };
        const b2ShapeProxy proxy = b2MakeOffsetProxy(box_points, 4, 0.0f, { center.x, center.y }, rot);
        const b2Vec2 translation = { direction.x * max_distance, direction.y * max_distance };
        const b2QueryFilter qf = { filter.layer, filter.mask };

        struct Context { const Registry* reg; const Query2DFilter* filter; DynamicArray<RaycastHit2D>* out; }
            ctx{ &reg, &filter, &out_hits };
        b2World_CastShape(world_id, &proxy, translation, qf,
            [](b2ShapeId shape, b2Vec2 point, b2Vec2 normal, float fraction, void* user) -> float {
                auto* c = static_cast<Context*>(user);
                const UInt32 ent = ShapeToEntity(shape);
                if (ent == 0) return -1.0f;
                auto& raw_reg = c->reg->raw();
                const entt::entity ent_key = static_cast<entt::entity>(ent);
                const ColliderFilter2D collider = ReadColliderFilter2D(raw_reg, ent_key);
                if ((collider.layer & c->filter->mask) == 0) return -1.0f;
                if ((c->filter->layer & collider.mask) == 0) return -1.0f;
                RaycastHit2D h;
                h.entity = ent;
                h.point = { point.x, point.y };
                h.normal = { normal.x, normal.y };
                h.fraction = fraction;
                c->out->push_back(h);
                return -1.0f;
            }, &ctx);
    }

    void Physics2DBackend::ignoreCollision(Registry& reg, const Entity& a, const Entity& b, const bool ignore) {
        if (!a.valid() || !b.valid()) return;
        b2BodyId ba = getBodyId(reg, a);
        b2BodyId bb = getBodyId(reg, b);
        if (!B2_IS_NON_NULL(ba) || !B2_IS_NON_NULL(bb)) return;

        b2ShapeId shapes_a[8]{};
        b2ShapeId shapes_b[8]{};
        const int count_a = b2Body_GetShapes(ba, shapes_a, 8);
        const int count_b = b2Body_GetShapes(bb, shapes_b, 8);
        for (int i = 0; i < count_a; ++i) {
            b2Filter filter = b2Shape_GetFilter(shapes_a[i]);
            filter.groupIndex = ignore ? -1 : 0;
            b2Shape_SetFilter(shapes_a[i], filter);
        }
        for (int j = 0; j < count_b; ++j) {
            b2Filter filter = b2Shape_GetFilter(shapes_b[j]);
            filter.groupIndex = ignore ? -1 : 0;
            b2Shape_SetFilter(shapes_b[j], filter);
        }
    }

    void Physics2DBackend::getColliderContacts(Registry& reg, const Entity& entity, DynamicArray<UInt32>& out_entities) const {
        out_entities.clear();
        if (!entity.valid()) return;
        b2BodyId body = getBodyId(reg, entity);
        if (!B2_IS_NON_NULL(body)) return;

        UnorderedSet<UInt32> uniq{};
        b2ShapeId shapes[8]{};
        const int shape_count = b2Body_GetShapes(body, shapes, 8);
        b2ContactData contacts[64]{};
        for (int s = 0; s < shape_count; ++s) {
            const int count = b2Shape_GetContactData(shapes[s], contacts, 64);
            for (int i = 0; i < count; ++i) {
                const UInt32 ea = ShapeToEntity(contacts[i].shapeIdA);
                const UInt32 eb = ShapeToEntity(contacts[i].shapeIdB);
                if (ea && ea != ShapeToEntity(shapes[s])) uniq.insert(ea);
                if (eb && eb != ShapeToEntity(shapes[s])) uniq.insert(eb);
            }
        }
        out_entities.reserve(uniq.size());
        for (UInt32 e : uniq) out_entities.push_back(e);
    }

    bool Physics2DBackend::colliderDistance(Registry& reg, const Entity& a, const Entity& b, float& out_distance) const {
        out_distance = 0.0f;
        if (!a.valid() || !b.valid()) return false;
        b2BodyId ba = getBodyId(reg, a);
        b2BodyId bb = getBodyId(reg, b);
        if (!B2_IS_NON_NULL(ba) || !B2_IS_NON_NULL(bb)) return false;

        float best = std::numeric_limits<float>::max();
        bool ok = false;
        b2ShapeId shapes_a[8]{};
        b2ShapeId shapes_b[8]{};
        const int count_a = b2Body_GetShapes(ba, shapes_a, 8);
        const int count_b = b2Body_GetShapes(bb, shapes_b, 8);
        for (int i = 0; i < count_a; ++i) {
            const b2AABB aabb_a = b2Shape_GetAABB(shapes_a[i]);
            for (int j = 0; j < count_b; ++j) {
                const b2AABB aabb_b = b2Shape_GetAABB(shapes_b[j]);
                const float dx = std::max(std::max(aabb_a.lowerBound.x - aabb_b.upperBound.x, aabb_b.lowerBound.x - aabb_a.upperBound.x), 0.0f);
                const float dy = std::max(std::max(aabb_a.lowerBound.y - aabb_b.upperBound.y, aabb_b.lowerBound.y - aabb_a.upperBound.y), 0.0f);
                const float dist = std::sqrt(dx * dx + dy * dy);
                if (dist < best) { best = dist; ok = true; }
            }
        }
        if (ok) out_distance = best;
        return ok;
    }

    Physics2DBackend::State& Physics2DBackend::getRegistryState(entt::registry& registry) {
        return m_registry_state_umap[&registry];
    }

    void Physics2DBackend::onConstructRigidbody2d(entt::registry& registry, const entt::entity entity) {
        auto& state = getRegistryState(registry);
        const UInt32 key = static_cast<UInt32>(entity);
        if (state.body_umap.contains(key)) {
            return;
        }
        if (!registry.all_of<TransformComponent>(entity)) {
            return;
        }
        if (!B2_IS_NON_NULL(createBody(state, registry, entity))) {
            return;
        }
        rebuildShapes(state, registry, entity);
    }

    void Physics2DBackend::onDestroyRigidbody2d(entt::registry& registry, const entt::entity entity) {
        const auto it = m_registry_state_umap.find(&registry);
        if (it == m_registry_state_umap.end()) {
            return;
        }
        destroyBody(it->second, entity);
    }

    void Physics2DBackend::onConstructBoxCollider2d(entt::registry& registry, const entt::entity entity) {
        const auto it = m_registry_state_umap.find(&registry);
        if (it == m_registry_state_umap.end()) {
            return;
        }
        const UInt32 key = static_cast<UInt32>(entity);
        auto& state = it->second;
        if (!state.body_umap.contains(key) || state.box_shape_umap.contains(key)) {
            return;
        }
        createBoxShape(state, registry, entity);
    }

    void Physics2DBackend::onDestroyBoxCollider2d(entt::registry& registry, const entt::entity entity) {
        const auto it = m_registry_state_umap.find(&registry);
        if (it == m_registry_state_umap.end()) {
            return;
        }
        destroyBoxShape(it->second, entity);
    }

    void Physics2DBackend::onConstructCircleCollider2d(entt::registry& registry, const entt::entity entity) {
        const auto it = m_registry_state_umap.find(&registry);
        if (it == m_registry_state_umap.end()) {
            return;
        }
        const UInt32 key = static_cast<UInt32>(entity);
        auto& state = it->second;
        if (!state.body_umap.contains(key) || state.circle_shape_umap.contains(key)) {
            return;
        }
        createCircleShape(state, registry, entity);
    }

    void Physics2DBackend::onDestroyCircleCollider2d(entt::registry& registry, const entt::entity entity) {
        const auto it = m_registry_state_umap.find(&registry);
        if (it == m_registry_state_umap.end()) {
            return;
        }
        destroyCircleShape(it->second, entity);
    }

    void Physics2DBackend::onConstructCapsuleCollider2d(entt::registry& registry, const entt::entity entity) {
        const auto it = m_registry_state_umap.find(&registry);
        if (it == m_registry_state_umap.end()) {
            return;
        }
        const UInt32 key = static_cast<UInt32>(entity);
        auto& state = it->second;
        if (!state.body_umap.contains(key) || state.capsule_shape_umap.contains(key)) {
            return;
        }
        createCapsuleShape(state, registry, entity);
    }

    void Physics2DBackend::onDestroyCapsuleCollider2d(entt::registry& registry, const entt::entity entity) {
        const auto it = m_registry_state_umap.find(&registry);
        if (it == m_registry_state_umap.end()) {
            return;
        }
        destroyCapsuleShape(it->second, entity);
    }

    void Physics2DBackend::onConstructEdgeCollider2d(entt::registry& registry, const entt::entity entity) {
        const auto it = m_registry_state_umap.find(&registry);
        if (it == m_registry_state_umap.end()) {
            return;
        }
        const UInt32 key = static_cast<UInt32>(entity);
        auto& state = it->second;
        if (!state.body_umap.contains(key) || state.edge_shape_umap.contains(key)) {
            return;
        }
        createEdgeShape(state, registry, entity);
    }

    void Physics2DBackend::onDestroyEdgeCollider2d(entt::registry& registry, const entt::entity entity) {
        const auto it = m_registry_state_umap.find(&registry);
        if (it == m_registry_state_umap.end()) {
            return;
        }
        destroyEdgeShape(it->second, entity);
    }

    void Physics2DBackend::onConstructPolygonCollider2d(entt::registry& registry, const entt::entity entity) {
        const auto it = m_registry_state_umap.find(&registry);
        if (it == m_registry_state_umap.end()) {
            return;
        }
        const UInt32 key = static_cast<UInt32>(entity);
        auto& state = it->second;
        if (!state.body_umap.contains(key) || state.polygon_shape_umap.contains(key)) {
            return;
        }
        createPolygonShape(state, registry, entity);
    }

    void Physics2DBackend::onDestroyPolygonCollider2d(entt::registry& registry, const entt::entity entity) {
        const auto it = m_registry_state_umap.find(&registry);
        if (it == m_registry_state_umap.end()) {
            return;
        }
        destroyPolygonShape(it->second, entity);
    }

    void Physics2DBackend::onConstructDistanceJoint2d(entt::registry& registry, const entt::entity entity) {
        const auto it = m_registry_state_umap.find(&registry);
        if (it == m_registry_state_umap.end()) {
            return;
        }
        const UInt32 key = static_cast<UInt32>(entity);
        auto& state = it->second;
        if (state.distance_joint_umap.contains(key)) {
            return;
        }
        createDistanceJoint(state, registry, entity);
    }

    void Physics2DBackend::onDestroyDistanceJoint2d(entt::registry& registry, const entt::entity entity) {
        const auto it = m_registry_state_umap.find(&registry);
        if (it == m_registry_state_umap.end()) {
            return;
        }
        destroyDistanceJoint(it->second, entity);
    }

    void Physics2DBackend::onConstructFixedJoint2d(entt::registry& registry, const entt::entity entity) {
        const auto it = m_registry_state_umap.find(&registry);
        if (it == m_registry_state_umap.end()) {
            return;
        }
        const UInt32 key = static_cast<UInt32>(entity);
        auto& state = it->second;
        if (state.fixed_joint_umap.contains(key)) {
            return;
        }
        createFixedJoint(state, registry, entity);
    }

    void Physics2DBackend::onDestroyFixedJoint2d(entt::registry& registry, const entt::entity entity) {
        const auto it = m_registry_state_umap.find(&registry);
        if (it == m_registry_state_umap.end()) {
            return;
        }
        destroyFixedJoint(it->second, entity);
    }

    void Physics2DBackend::onConstructSliderJoint2d(entt::registry& registry, const entt::entity entity) {
        const auto it = m_registry_state_umap.find(&registry);
        if (it == m_registry_state_umap.end()) {
            return;
        }
        const UInt32 key = static_cast<UInt32>(entity);
        auto& state = it->second;
        if (state.slider_joint_umap.contains(key)) {
            return;
        }
        createSliderJoint(state, registry, entity);
    }

    void Physics2DBackend::onDestroySliderJoint2d(entt::registry& registry, const entt::entity entity) {
        const auto it = m_registry_state_umap.find(&registry);
        if (it == m_registry_state_umap.end()) {
            return;
        }
        destroySliderJoint(it->second, entity);
    }

    void Physics2DBackend::onConstructWheelJoint2d(entt::registry& registry, const entt::entity entity) {
        const auto it = m_registry_state_umap.find(&registry);
        if (it == m_registry_state_umap.end()) {
            return;
        }
        const UInt32 key = static_cast<UInt32>(entity);
        auto& state = it->second;
        if (state.wheel_joint_umap.contains(key)) {
            return;
        }
        createWheelJoint(state, registry, entity);
    }

    void Physics2DBackend::onDestroyWheelJoint2d(entt::registry& registry, const entt::entity entity) {
        const auto it = m_registry_state_umap.find(&registry);
        if (it == m_registry_state_umap.end()) {
            return;
        }
        destroyWheelJoint(it->second, entity);
    }

    void Physics2DBackend::onConstructRevoluteJoint2d(entt::registry& registry, const entt::entity entity) {
        const auto it = m_registry_state_umap.find(&registry);
        if (it == m_registry_state_umap.end()) {
            return;
        }
        const UInt32 key = static_cast<UInt32>(entity);
        auto& state = it->second;
        if (state.revolute_joint_umap.contains(key)) {
            return;
        }
        createRevoluteJoint(state, registry, entity);
    }

    void Physics2DBackend::onDestroyRevoluteJoint2d(entt::registry& registry, const entt::entity entity) {
        const auto it = m_registry_state_umap.find(&registry);
        if (it == m_registry_state_umap.end()) {
            return;
        }
        destroyRevoluteJoint(it->second, entity);
    }

    b2BodyId Physics2DBackend::createBody(State& state, entt::registry& registry, const entt::entity entity) {
        const auto* world_2d = GetPhysicsSystem()->getWorld2d();
        if (!world_2d) {
            return b2_nullBodyId;
        }

        auto& transform = registry.get<TransformComponent>(entity);
        auto& rb2d = registry.get<Rigidbody2DComponent>(entity);

        b2BodyDef body_def = b2DefaultBodyDef();
        body_def.type = RigidbodyTypeToBox2dType(rb2d.type);
        body_def.position = { transform.position.x, transform.position.y };
        body_def.rotation = b2MakeRot(Math::Radians(transform.rotation.z));
        body_def.gravityScale = rb2d.gravity_scale;

        b2BodyId body_id = b2CreateBody(world_2d->getWorldId(), &body_def);
        if (!B2_IS_NON_NULL(body_id)) {
            DO_ERROR("Created b2body failed!");
            return b2_nullBodyId;
        }

        b2Body_SetFixedRotation(body_id, rb2d.fixed_rotation);
        b2Body_SetLinearDamping(body_id, rb2d.linear_drag);
        b2Body_SetAngularDamping(body_id, rb2d.angular_drag);

        const UInt32 key = static_cast<UInt32>(entity);
        state.body_umap[key] = body_id;
        state.scale_umap[key] = { transform.scale.x, transform.scale.y };
        state.last_transform_umap[key] = { transform.position, transform.rotation };
        state.body_snapshot_umap[key] = { rb2d.type, rb2d.gravity_scale, rb2d.linear_drag, rb2d.angular_drag, rb2d.fixed_rotation };
        return body_id;
    }

    void Physics2DBackend::destroyBody(State& state, const entt::entity entity) {
        const UInt32 key = static_cast<UInt32>(entity);
        const auto body_it = state.body_umap.find(key);
        if (body_it != state.body_umap.end()) {
            const auto destroy_joints_of = [&body_it](auto& umap) {
                for (auto it = umap.begin(); it != umap.end();) {
                    const b2JointId joint_id = it->second;
                    if (B2_IS_NON_NULL(joint_id) && b2Joint_IsValid(joint_id)
                        && (B2_ID_EQUALS(b2Joint_GetBodyA(joint_id), body_it->second)
                            || B2_ID_EQUALS(b2Joint_GetBodyB(joint_id), body_it->second))) {
                        b2DestroyJoint(joint_id);
                        it = umap.erase(it);
                    } else {
                        ++it;
                    }
                }
            };
            destroy_joints_of(state.distance_joint_umap);
            destroy_joints_of(state.fixed_joint_umap);
            destroy_joints_of(state.revolute_joint_umap);
            destroy_joints_of(state.slider_joint_umap);
            destroy_joints_of(state.wheel_joint_umap);
            b2DestroyBody(body_it->second);
            state.body_umap.erase(body_it);
        }
        state.distance_joint_snapshot_umap.erase(key);
        state.fixed_joint_snapshot_umap.erase(key);
        state.revolute_joint_snapshot_umap.erase(key);
        state.slider_joint_snapshot_umap.erase(key);
        state.wheel_joint_snapshot_umap.erase(key);
        state.box_shape_umap.erase(key);
        state.capsule_shape_umap.erase(key);
        state.circle_shape_umap.erase(key);
        state.edge_shape_umap.erase(key);
        state.edge_chain_umap.erase(key);
        state.polygon_shape_umap.erase(key);
        state.scale_umap.erase(key);
        state.last_transform_umap.erase(key);
        state.body_snapshot_umap.erase(key);
        state.box_snapshot_umap.erase(key);
        state.capsule_snapshot_umap.erase(key);
        state.circle_snapshot_umap.erase(key);
        state.edge_snapshot_umap.erase(key);
        state.polygon_snapshot_umap.erase(key);
    }

    void Physics2DBackend::destroyBoxShape(State& state, const entt::entity entity) {
        const UInt32 key = static_cast<UInt32>(entity);
        if (auto it = state.box_shape_umap.find(key); it != state.box_shape_umap.end()) {
            if (B2_IS_NON_NULL(it->second)) {
                b2DestroyShape(it->second, true);
            }
            state.box_shape_umap.erase(it);
        }
    }

    void Physics2DBackend::destroyCircleShape(State& state, const entt::entity entity) {
        const UInt32 key = static_cast<UInt32>(entity);
        if (auto it = state.circle_shape_umap.find(key); it != state.circle_shape_umap.end()) {
            if (B2_IS_NON_NULL(it->second)) {
                b2DestroyShape(it->second, true);
            }
            state.circle_shape_umap.erase(it);
        }
    }

    void Physics2DBackend::destroyCapsuleShape(State& state, const entt::entity entity) {
        const UInt32 key = static_cast<UInt32>(entity);
        if (auto it = state.capsule_shape_umap.find(key); it != state.capsule_shape_umap.end()) {
            if (B2_IS_NON_NULL(it->second)) {
                b2DestroyShape(it->second, true);
            }
            state.capsule_shape_umap.erase(it);
        }
    }

    void Physics2DBackend::destroyEdgeShape(State& state, const entt::entity entity) {
        const UInt32 key = static_cast<UInt32>(entity);
        if (auto it = state.edge_chain_umap.find(key); it != state.edge_chain_umap.end()) {
            if (B2_IS_NON_NULL(it->second)) {
                b2DestroyChain(it->second);
            }
            state.edge_chain_umap.erase(it);
            state.edge_shape_umap.erase(key);
            return;
        }
        if (auto it = state.edge_shape_umap.find(key); it != state.edge_shape_umap.end()) {
            if (B2_IS_NON_NULL(it->second)) {
                b2DestroyShape(it->second, true);
            }
            state.edge_shape_umap.erase(it);
        }
    }

    void Physics2DBackend::destroyPolygonShape(State& state, const entt::entity entity) {
        const UInt32 key = static_cast<UInt32>(entity);
        if (auto it = state.polygon_shape_umap.find(key); it != state.polygon_shape_umap.end()) {
            if (B2_IS_NON_NULL(it->second)) {
                b2DestroyShape(it->second, true);
            }
            state.polygon_shape_umap.erase(it);
        }
    }

    void Physics2DBackend::destroyShapes(State& state, const entt::entity entity) {
        destroyBoxShape(state, entity);
        destroyCapsuleShape(state, entity);
        destroyCircleShape(state, entity);
        destroyEdgeShape(state, entity);
        destroyPolygonShape(state, entity);
    }

    void Physics2DBackend::createBoxShape(State& state, entt::registry& registry, const entt::entity entity) {
        const UInt32 key = static_cast<UInt32>(entity);
        const auto body_it = state.body_umap.find(key);
        if (body_it == state.body_umap.end()) {
            return;
        }

        auto& transform = registry.get<TransformComponent>(entity);
        auto& bc2d = registry.get<BoxCollider2DComponent>(entity);

        const float half_width = std::abs(bc2d.size.x * transform.scale.x) * 0.5f;
        const float half_height = std::abs(bc2d.size.y * transform.scale.y) * 0.5f;
        if (half_width <= FLT_EPSILON || half_height <= FLT_EPSILON) {
            return;
        }

        b2ShapeDef shape_def = b2DefaultShapeDef();
        shape_def.density = bc2d.density;
        shape_def.isSensor = bc2d.is_sensor;
        shape_def.userData = reinterpret_cast<void*>(static_cast<uintptr_t>(key));
        shape_def.filter.categoryBits = bc2d.layer;
        shape_def.filter.maskBits = bc2d.mask;
        if (bc2d.is_sensor) {
            shape_def.enableSensorEvents = true;
        } else {
            shape_def.enableContactEvents = true;
            shape_def.enableHitEvents = true;
        }
        shape_def.material.friction = bc2d.friction;
        shape_def.material.restitution = bc2d.restitution;

        b2Polygon box = b2MakeOffsetBox(half_width, half_height,
            { bc2d.offset.x * transform.scale.x, bc2d.offset.y * transform.scale.y }, b2Rot_identity);
        b2ShapeId shape_id = b2CreatePolygonShape(body_it->second, &shape_def, &box);
        if (B2_IS_NON_NULL(shape_id)) {
            state.box_shape_umap[key] = shape_id;
        }
        state.box_snapshot_umap[key] = { bc2d.offset, bc2d.size, bc2d.density, bc2d.friction, bc2d.restitution, bc2d.restitution_threshold, bc2d.is_sensor, bc2d.layer, bc2d.mask };
    }

    void Physics2DBackend::createCapsuleShape(State& state, entt::registry& registry, const entt::entity entity) {
        const UInt32 key = static_cast<UInt32>(entity);
        const auto body_it = state.body_umap.find(key);
        if (body_it == state.body_umap.end()) {
            return;
        }

        auto& transform = registry.get<TransformComponent>(entity);
        auto& cc2d = registry.get<CapsuleCollider2DComponent>(entity);

        const float half_width = std::abs(cc2d.size.x * transform.scale.x) * 0.5f;
        const float half_height = std::abs(cc2d.size.y * transform.scale.y) * 0.5f;
        if (half_width <= FLT_EPSILON || half_height <= FLT_EPSILON) {
            return;
        }
        const float radius = std::min(std::abs(cc2d.radius) * transform.scale.x, std::min(half_width, half_height));

        b2ShapeDef shape_def = b2DefaultShapeDef();
        shape_def.density = cc2d.density;
        shape_def.isSensor = cc2d.is_sensor;
        shape_def.userData = reinterpret_cast<void*>(static_cast<uintptr_t>(key));
        shape_def.filter.categoryBits = cc2d.layer;
        shape_def.filter.maskBits = cc2d.mask;
        if (cc2d.is_sensor) {
            shape_def.enableSensorEvents = true;
        } else {
            shape_def.enableContactEvents = true;
            shape_def.enableHitEvents = true;
        }
        shape_def.material.friction = cc2d.friction;
        shape_def.material.restitution = cc2d.restitution;

        const b2Vec2 center = { cc2d.offset.x * transform.scale.x, cc2d.offset.y * transform.scale.y };
        b2Polygon capsule = b2MakeOffsetRoundedBox(half_width, half_height, center, b2Rot_identity, radius);
        b2ShapeId shape_id = b2CreatePolygonShape(body_it->second, &shape_def, &capsule);
        if (B2_IS_NON_NULL(shape_id)) {
            state.capsule_shape_umap[key] = shape_id;
        }
        state.capsule_snapshot_umap[key] = { cc2d.offset, cc2d.size, cc2d.radius, cc2d.density, cc2d.friction, cc2d.restitution, cc2d.restitution_threshold, cc2d.is_sensor, cc2d.layer, cc2d.mask };
    }

    void Physics2DBackend::createCircleShape(State& state, entt::registry& registry, const entt::entity entity) {
        const UInt32 key = static_cast<UInt32>(entity);
        const auto body_it = state.body_umap.find(key);
        if (body_it == state.body_umap.end()) {
            return;
        }

        auto& transform = registry.get<TransformComponent>(entity);
        auto& cc2d = registry.get<CircleCollider2DComponent>(entity);

        const float radius = std::abs(cc2d.radius * transform.scale.x);
        if (radius <= FLT_EPSILON) {
            return;
        }

        b2ShapeDef shape_def = b2DefaultShapeDef();
        shape_def.density = cc2d.density;
        shape_def.isSensor = cc2d.is_sensor;
        shape_def.userData = reinterpret_cast<void*>(static_cast<uintptr_t>(key));
        shape_def.filter.categoryBits = cc2d.layer;
        shape_def.filter.maskBits = cc2d.mask;
        if (cc2d.is_sensor) {
            shape_def.enableSensorEvents = true;
        } else {
            shape_def.enableContactEvents = true;
            shape_def.enableHitEvents = true;
        }
        shape_def.material.friction = cc2d.friction;
        shape_def.material.restitution = cc2d.restitution;

        const b2Circle circle{ { cc2d.offset.x, cc2d.offset.y }, radius };
        b2ShapeId shape_id = b2CreateCircleShape(body_it->second, &shape_def, &circle);
        if (B2_IS_NON_NULL(shape_id)) {
            state.circle_shape_umap[key] = shape_id;
        }
        state.circle_snapshot_umap[key] = { cc2d.offset, cc2d.radius, cc2d.density, cc2d.friction, cc2d.restitution, cc2d.restitution_threshold, cc2d.is_sensor, cc2d.layer, cc2d.mask };
    }

    void Physics2DBackend::createEdgeShape(State& state, entt::registry& registry, const entt::entity entity) {
        const UInt32 key = static_cast<UInt32>(entity);
        const auto body_it = state.body_umap.find(key);
        if (body_it == state.body_umap.end()) {
            return;
        }

        auto& transform = registry.get<TransformComponent>(entity);
        auto& ec2d = registry.get<EdgeCollider2DComponent>(entity);
        if (ec2d.points.size() < 2) {
            return;
        }

        const DynamicArray<b2Vec2> scaled = ScalePoints(ec2d.points, transform, ec2d.offset);

        b2ShapeDef shape_def = b2DefaultShapeDef();
        FillPolygonShapeDef(shape_def, ec2d.is_sensor, ec2d.layer, ec2d.mask, 0.0f, ec2d.friction, ec2d.restitution, key);

        // box2d v3：单段用 b2CreateSegmentShape，完整链(>=4 点)用 b2CreateChain
        if (scaled.size() >= 4) {
            b2ChainDef chain_def = b2DefaultChainDef();
            chain_def.points = scaled.data();
            chain_def.count = static_cast<int>(scaled.size());
            chain_def.userData = shape_def.userData;
            chain_def.filter = shape_def.filter;
            const b2SurfaceMaterial material{
                .friction = ec2d.friction,
                .restitution = ec2d.restitution
            };
            chain_def.materials = &material;
            chain_def.materialCount = 1;
            const b2ChainId chain_id = b2CreateChain(body_it->second, &chain_def);
            if (B2_IS_NON_NULL(chain_id)) {
                state.edge_chain_umap[key] = chain_id;
                b2ShapeId segment_ids[64]{};
                const int segment_count = b2Chain_GetSegments(chain_id, segment_ids, 64);
                for (int s = 0; s < segment_count; ++s) {
                    b2Shape_SetUserData(segment_ids[s], shape_def.userData);
                }
            }
        } else {
            for (Size_t i = 0; i + 1 < scaled.size(); ++i) {
                const b2Segment segment{ scaled[i], scaled[i + 1] };
                const b2ShapeId segment_id = b2CreateSegmentShape(body_it->second, &shape_def, &segment);
                if (B2_IS_NON_NULL(segment_id) && i == 0) {
                    state.edge_shape_umap[key] = segment_id;
                }
            }
        }
        state.edge_snapshot_umap[key] = { ec2d.offset, ec2d.points, ec2d.friction, ec2d.restitution, ec2d.is_sensor, ec2d.layer, ec2d.mask };
    }

    void Physics2DBackend::createPolygonShape(State& state, entt::registry& registry, const entt::entity entity) {
        const UInt32 key = static_cast<UInt32>(entity);
        const auto body_it = state.body_umap.find(key);
        if (body_it == state.body_umap.end()) {
            return;
        }

        auto& transform = registry.get<TransformComponent>(entity);
        auto& pc2d = registry.get<PolygonCollider2DComponent>(entity);
        if (pc2d.points.size() < 3) {
            return;
        }

        const DynamicArray<b2Vec2> scaled = ScalePoints(pc2d.points, transform, pc2d.offset);

        const b2Hull hull = b2ComputeHull(scaled.data(), static_cast<int>(scaled.size()));
        if (!b2ValidateHull(&hull)) {
            DO_ERROR("PolygonCollider2D: degenerate polygon on entity {}", key);
            return;
        }

        b2ShapeDef shape_def = b2DefaultShapeDef();
        FillPolygonShapeDef(shape_def, pc2d.is_sensor, pc2d.layer, pc2d.mask, pc2d.density, pc2d.friction, pc2d.restitution, key);

        const b2Polygon polygon = b2MakeOffsetPolygon(&hull,
            { pc2d.offset.x * transform.scale.x, pc2d.offset.y * transform.scale.y }, b2Rot_identity);
        b2ShapeId shape_id = b2CreatePolygonShape(body_it->second, &shape_def, &polygon);
        if (B2_IS_NON_NULL(shape_id)) {
            state.polygon_shape_umap[key] = shape_id;
        }
        state.polygon_snapshot_umap[key] = { pc2d.offset, pc2d.points, pc2d.density, pc2d.friction, pc2d.restitution, pc2d.restitution_threshold, pc2d.is_sensor, pc2d.layer, pc2d.mask };
    }

    b2BodyId Physics2DBackend::findJointTargetBody(State& state, const UUID target_entity_uuid) const {
        if (!state.scene_context || !target_entity_uuid.isValid()) {
            return b2_nullBodyId;
        }
        const Entity target_entity = state.scene_context->tryGetEntityByUUID(target_entity_uuid);
        if (!target_entity.valid()) {
            return b2_nullBodyId;
        }
        const UInt32 target_key = static_cast<UInt32>(GetEntityHandle_Help(target_entity));
        if (auto body_it = state.body_umap.find(target_key); body_it != state.body_umap.end()) {
            return body_it->second;
        }
        return b2_nullBodyId;
    }

    void Physics2DBackend::createDistanceJoint(State& state, entt::registry& registry, const entt::entity entity) {
        const UInt32 key = static_cast<UInt32>(entity);
        const auto body_a_it = state.body_umap.find(key);
        if (body_a_it == state.body_umap.end()) {
            return;
        }

        auto& joint = registry.get<DistanceJoint2DComponent>(entity);
        const b2BodyId body_b = findJointTargetBody(state, joint.target_entity);
        if (!B2_IS_NON_NULL(body_b)) {
            return;
        }

        const auto* world_2d = GetPhysicsSystem()->getWorld2d();
        if (!world_2d) {
            return;
        }

        b2DistanceJointDef joint_def = b2DefaultDistanceJointDef();
        joint_def.bodyIdA = body_a_it->second;
        joint_def.bodyIdB = body_b;
        joint_def.localAnchorA = { joint.local_anchor_a.x, joint.local_anchor_a.y };
        joint_def.localAnchorB = { joint.local_anchor_b.x, joint.local_anchor_b.y };
        joint_def.length = joint.length;
        joint_def.enableSpring = joint.frequency > 0.0f;
        joint_def.hertz = joint.frequency;
        joint_def.dampingRatio = joint.damping_ratio;

        const b2JointId joint_id = b2CreateDistanceJoint(world_2d->getWorldId(), &joint_def);
        if (B2_IS_NON_NULL(joint_id)) {
            state.distance_joint_umap[key] = joint_id;
        }
        state.distance_joint_snapshot_umap[key] = {
            joint.target_entity, joint.local_anchor_a, joint.local_anchor_b,
            joint.length, joint.frequency, joint.damping_ratio
        };
    }

    void Physics2DBackend::createRevoluteJoint(State& state, entt::registry& registry, const entt::entity entity) {
        const UInt32 key = static_cast<UInt32>(entity);
        const auto body_a_it = state.body_umap.find(key);
        if (body_a_it == state.body_umap.end()) {
            return;
        }

        auto& joint = registry.get<RevoluteJoint2DComponent>(entity);
        const b2BodyId body_b = findJointTargetBody(state, joint.target_entity);
        if (!B2_IS_NON_NULL(body_b)) {
            return;
        }

        const auto* world_2d = GetPhysicsSystem()->getWorld2d();
        if (!world_2d) {
            return;
        }

        b2RevoluteJointDef joint_def = b2DefaultRevoluteJointDef();
        joint_def.bodyIdA = body_a_it->second;
        joint_def.bodyIdB = body_b;
        joint_def.localAnchorA = { joint.local_anchor_a.x, joint.local_anchor_a.y };
        joint_def.localAnchorB = { joint.local_anchor_b.x, joint.local_anchor_b.y };
        joint_def.enableLimit = joint.enable_limit;
        joint_def.lowerAngle = joint.lower_angle;
        joint_def.upperAngle = joint.upper_angle;
        joint_def.enableMotor = joint.enable_motor;
        joint_def.motorSpeed = joint.motor_speed;
        joint_def.maxMotorTorque = joint.max_motor_torque;

        const b2JointId joint_id = b2CreateRevoluteJoint(world_2d->getWorldId(), &joint_def);
        if (B2_IS_NON_NULL(joint_id)) {
            state.revolute_joint_umap[key] = joint_id;
        }
        state.revolute_joint_snapshot_umap[key] = {
            joint.target_entity, joint.local_anchor_a, joint.local_anchor_b,
            joint.enable_limit, joint.lower_angle, joint.upper_angle,
            joint.enable_motor, joint.motor_speed, joint.max_motor_torque
        };
    }

    void Physics2DBackend::destroyDistanceJoint(State& state, const entt::entity entity) {
        const UInt32 key = static_cast<UInt32>(entity);
        if (auto it = state.distance_joint_umap.find(key); it != state.distance_joint_umap.end()) {
            if (B2_IS_NON_NULL(it->second) && b2Joint_IsValid(it->second)) {
                b2DestroyJoint(it->second);
            }
            state.distance_joint_umap.erase(it);
        }
        state.distance_joint_snapshot_umap.erase(key);
    }

    void Physics2DBackend::destroyRevoluteJoint(State& state, const entt::entity entity) {
        const UInt32 key = static_cast<UInt32>(entity);
        if (auto it = state.revolute_joint_umap.find(key); it != state.revolute_joint_umap.end()) {
            if (B2_IS_NON_NULL(it->second) && b2Joint_IsValid(it->second)) {
                b2DestroyJoint(it->second);
            }
            state.revolute_joint_umap.erase(it);
        }
        state.revolute_joint_snapshot_umap.erase(key);
    }

    void Physics2DBackend::createFixedJoint(State& state, entt::registry& registry, const entt::entity entity) {
        const UInt32 key = static_cast<UInt32>(entity);
        const auto body_a_it = state.body_umap.find(key);
        if (body_a_it == state.body_umap.end()) {
            return;
        }

        auto& joint = registry.get<FixedJoint2DComponent>(entity);
        const b2BodyId body_b = findJointTargetBody(state, joint.target_entity);
        if (!B2_IS_NON_NULL(body_b)) {
            return;
        }

        const auto* world_2d = GetPhysicsSystem()->getWorld2d();
        if (!world_2d) {
            return;
        }

        b2WeldJointDef joint_def = b2DefaultWeldJointDef();
        joint_def.bodyIdA = body_a_it->second;
        joint_def.bodyIdB = body_b;
        joint_def.localAnchorA = { joint.local_anchor_a.x, joint.local_anchor_a.y };
        joint_def.localAnchorB = { joint.local_anchor_b.x, joint.local_anchor_b.y };
        joint_def.linearHertz = joint.frequency;
        joint_def.angularHertz = joint.frequency;
        joint_def.linearDampingRatio = joint.damping_ratio;
        joint_def.angularDampingRatio = joint.damping_ratio;

        const b2JointId joint_id = b2CreateWeldJoint(world_2d->getWorldId(), &joint_def);
        if (B2_IS_NON_NULL(joint_id)) {
            state.fixed_joint_umap[key] = joint_id;
        }
        state.fixed_joint_snapshot_umap[key] = {
            joint.target_entity, joint.local_anchor_a, joint.local_anchor_b,
            joint.frequency, joint.damping_ratio
        };
    }

    void Physics2DBackend::destroyFixedJoint(State& state, const entt::entity entity) {
        const UInt32 key = static_cast<UInt32>(entity);
        if (auto it = state.fixed_joint_umap.find(key); it != state.fixed_joint_umap.end()) {
            if (B2_IS_NON_NULL(it->second) && b2Joint_IsValid(it->second)) {
                b2DestroyJoint(it->second);
            }
            state.fixed_joint_umap.erase(it);
        }
        state.fixed_joint_snapshot_umap.erase(key);
    }

    void Physics2DBackend::createSliderJoint(State& state, entt::registry& registry, const entt::entity entity) {
        const UInt32 key = static_cast<UInt32>(entity);
        const auto body_a_it = state.body_umap.find(key);
        if (body_a_it == state.body_umap.end()) {
            return;
        }

        auto& joint = registry.get<SliderJoint2DComponent>(entity);
        const b2BodyId body_b = findJointTargetBody(state, joint.target_entity);
        if (!B2_IS_NON_NULL(body_b)) {
            return;
        }

        const auto* world_2d = GetPhysicsSystem()->getWorld2d();
        if (!world_2d) {
            return;
        }

        b2PrismaticJointDef joint_def = b2DefaultPrismaticJointDef();
        joint_def.bodyIdA = body_a_it->second;
        joint_def.bodyIdB = body_b;
        joint_def.localAnchorA = { joint.local_anchor_a.x, joint.local_anchor_a.y };
        joint_def.localAnchorB = { joint.local_anchor_b.x, joint.local_anchor_b.y };
        joint_def.localAxisA = b2Normalize({ joint.axis.x, joint.axis.y });
        joint_def.enableLimit = joint.enable_limit;
        joint_def.lowerTranslation = joint.lower_translation;
        joint_def.upperTranslation = joint.upper_translation;
        joint_def.enableMotor = joint.enable_motor;
        joint_def.motorSpeed = joint.motor_speed;
        joint_def.maxMotorForce = joint.max_motor_force;

        const b2JointId joint_id = b2CreatePrismaticJoint(world_2d->getWorldId(), &joint_def);
        if (B2_IS_NON_NULL(joint_id)) {
            state.slider_joint_umap[key] = joint_id;
        }
        state.slider_joint_snapshot_umap[key] = {
            joint.target_entity, joint.local_anchor_a, joint.local_anchor_b, joint.axis,
            joint.enable_limit, joint.lower_translation, joint.upper_translation,
            joint.enable_motor, joint.motor_speed, joint.max_motor_force
        };
    }

    void Physics2DBackend::destroySliderJoint(State& state, const entt::entity entity) {
        const UInt32 key = static_cast<UInt32>(entity);
        if (auto it = state.slider_joint_umap.find(key); it != state.slider_joint_umap.end()) {
            if (B2_IS_NON_NULL(it->second) && b2Joint_IsValid(it->second)) {
                b2DestroyJoint(it->second);
            }
            state.slider_joint_umap.erase(it);
        }
        state.slider_joint_snapshot_umap.erase(key);
    }

    void Physics2DBackend::createWheelJoint(State& state, entt::registry& registry, const entt::entity entity) {
        const UInt32 key = static_cast<UInt32>(entity);
        const auto body_a_it = state.body_umap.find(key);
        if (body_a_it == state.body_umap.end()) {
            return;
        }

        auto& joint = registry.get<WheelJoint2DComponent>(entity);
        const b2BodyId body_b = findJointTargetBody(state, joint.target_entity);
        if (!B2_IS_NON_NULL(body_b)) {
            return;
        }

        const auto* world_2d = GetPhysicsSystem()->getWorld2d();
        if (!world_2d) {
            return;
        }

        b2WheelJointDef joint_def = b2DefaultWheelJointDef();
        joint_def.bodyIdA = body_a_it->second;
        joint_def.bodyIdB = body_b;
        joint_def.localAnchorA = { joint.local_anchor_a.x, joint.local_anchor_a.y };
        joint_def.localAnchorB = { joint.local_anchor_b.x, joint.local_anchor_b.y };
        joint_def.localAxisA = b2Normalize({ joint.axis.x, joint.axis.y });
        joint_def.enableSpring = joint.frequency > 0.0f;
        joint_def.hertz = joint.frequency;
        joint_def.dampingRatio = joint.damping_ratio;
        joint_def.enableLimit = joint.enable_limit;
        joint_def.lowerTranslation = joint.lower_translation;
        joint_def.upperTranslation = joint.upper_translation;
        joint_def.enableMotor = joint.enable_motor;
        joint_def.motorSpeed = joint.motor_speed;
        joint_def.maxMotorTorque = joint.max_motor_torque;

        const b2JointId joint_id = b2CreateWheelJoint(world_2d->getWorldId(), &joint_def);
        if (B2_IS_NON_NULL(joint_id)) {
            state.wheel_joint_umap[key] = joint_id;
        }
        state.wheel_joint_snapshot_umap[key] = {
            joint.target_entity, joint.local_anchor_a, joint.local_anchor_b, joint.axis,
            joint.frequency, joint.damping_ratio,
            joint.enable_limit, joint.lower_translation, joint.upper_translation,
            joint.enable_motor, joint.motor_speed, joint.max_motor_torque
        };
    }

    void Physics2DBackend::destroyWheelJoint(State& state, const entt::entity entity) {
        const UInt32 key = static_cast<UInt32>(entity);
        if (auto it = state.wheel_joint_umap.find(key); it != state.wheel_joint_umap.end()) {
            if (B2_IS_NON_NULL(it->second) && b2Joint_IsValid(it->second)) {
                b2DestroyJoint(it->second);
            }
            state.wheel_joint_umap.erase(it);
        }
        state.wheel_joint_snapshot_umap.erase(key);
    }

    void Physics2DBackend::rebuildShapes(State& state, entt::registry& registry, const entt::entity entity) {
        destroyShapes(state, entity);
        if (registry.all_of<BoxCollider2DComponent>(entity)) {
            createBoxShape(state, registry, entity);
        }
        if (registry.all_of<CapsuleCollider2DComponent>(entity)) {
            createCapsuleShape(state, registry, entity);
        }
        if (registry.all_of<CircleCollider2DComponent>(entity)) {
            createCircleShape(state, registry, entity);
        }
        if (registry.all_of<EdgeCollider2DComponent>(entity)) {
            createEdgeShape(state, registry, entity);
        }
        if (registry.all_of<PolygonCollider2DComponent>(entity)) {
            createPolygonShape(state, registry, entity);
        }
    }

    void Physics2DBackend::updateRuntimeParams(State& state, entt::registry& registry) {
        for (auto entity : registry.view<Rigidbody2DComponent>()) {
            const UInt32 key = static_cast<UInt32>(entity);
            const auto body_it = state.body_umap.find(key);
            if (body_it == state.body_umap.end()) {
                continue;
            }

            auto& rb2d = registry.get<Rigidbody2DComponent>(entity);

            const bool hierarchy_active = Entity::activeInHierarchy(registry, entity);
            if (b2Body_IsEnabled(body_it->second) != hierarchy_active) {
                if (hierarchy_active) {
                    b2Body_Enable(body_it->second);
                } else {
                    b2Body_Disable(body_it->second);
                }
            }

            const Body2dSnapshot snapshot{ rb2d.type, rb2d.gravity_scale, rb2d.linear_drag, rb2d.angular_drag, rb2d.fixed_rotation };
            const auto snap_it = state.body_snapshot_umap.find(key);
            if (snap_it != state.body_snapshot_umap.end() && snap_it->second == snapshot) {
                continue;
            }

            const b2BodyType body_type = RigidbodyTypeToBox2dType(rb2d.type);
            if (b2Body_GetType(body_it->second) != body_type) {
                b2Body_SetType(body_it->second, body_type);
            }
            b2Body_SetGravityScale(body_it->second, rb2d.gravity_scale);
            b2Body_SetLinearDamping(body_it->second, rb2d.linear_drag);
            b2Body_SetAngularDamping(body_it->second, rb2d.angular_drag);
            b2Body_SetFixedRotation(body_it->second, rb2d.fixed_rotation);
            state.body_snapshot_umap[key] = snapshot;
        }

        for (auto entity : registry.view<BoxCollider2DComponent>()) {
            const UInt32 key = static_cast<UInt32>(entity);
            if (!state.body_umap.contains(key)) {
                continue;
            }

            auto& bc2d = registry.get<BoxCollider2DComponent>(entity);
            const BoxShape2dSnapshot snapshot{
                bc2d.offset, bc2d.size, bc2d.density, bc2d.friction,
                bc2d.restitution, bc2d.restitution_threshold, bc2d.is_sensor, bc2d.layer, bc2d.mask
            };
            const auto snap_it = state.box_snapshot_umap.find(key);
            if (snap_it != state.box_snapshot_umap.end() && snap_it->second == snapshot) {
                continue;
            }

            destroyBoxShape(state, entity);
            createBoxShape(state, registry, entity);
            state.box_snapshot_umap[key] = snapshot;
        }

        for (auto entity : registry.view<CircleCollider2DComponent>()) {
            const UInt32 key = static_cast<UInt32>(entity);
            if (!state.body_umap.contains(key)) {
                continue;
            }

            auto& cc2d = registry.get<CircleCollider2DComponent>(entity);
            const CircleShape2dSnapshot snapshot{
                cc2d.offset, cc2d.radius, cc2d.density, cc2d.friction,
                cc2d.restitution, cc2d.restitution_threshold, cc2d.is_sensor, cc2d.layer, cc2d.mask
            };
            const auto snap_it = state.circle_snapshot_umap.find(key);
            if (snap_it != state.circle_snapshot_umap.end() && snap_it->second == snapshot) {
                continue;
            }

            destroyCircleShape(state, entity);
            createCircleShape(state, registry, entity);
            state.circle_snapshot_umap[key] = snapshot;
        }

        for (auto entity : registry.view<CapsuleCollider2DComponent>()) {
            const UInt32 key = static_cast<UInt32>(entity);
            if (!state.body_umap.contains(key)) {
                continue;
            }

            auto& cap2d = registry.get<CapsuleCollider2DComponent>(entity);
            const CapsuleShape2dSnapshot snapshot{
                cap2d.offset, cap2d.size, cap2d.radius, cap2d.density, cap2d.friction,
                cap2d.restitution, cap2d.restitution_threshold, cap2d.is_sensor, cap2d.layer, cap2d.mask
            };
            const auto snap_it = state.capsule_snapshot_umap.find(key);
            if (snap_it != state.capsule_snapshot_umap.end() && snap_it->second == snapshot) {
                continue;
            }

            destroyCapsuleShape(state, entity);
            createCapsuleShape(state, registry, entity);
            state.capsule_snapshot_umap[key] = snapshot;
        }

        for (auto entity : registry.view<EdgeCollider2DComponent>()) {
            const UInt32 key = static_cast<UInt32>(entity);
            if (!state.body_umap.contains(key)) {
                continue;
            }

            auto& ec2d = registry.get<EdgeCollider2DComponent>(entity);
            const EdgeShape2dSnapshot snapshot{
                ec2d.offset, ec2d.points, ec2d.friction, ec2d.restitution, ec2d.is_sensor, ec2d.layer, ec2d.mask
            };
            const auto snap_it = state.edge_snapshot_umap.find(key);
            if (snap_it != state.edge_snapshot_umap.end() && snap_it->second == snapshot) {
                continue;
            }

            destroyEdgeShape(state, entity);
            createEdgeShape(state, registry, entity);
            state.edge_snapshot_umap[key] = snapshot;
        }

        for (auto entity : registry.view<PolygonCollider2DComponent>()) {
            const UInt32 key = static_cast<UInt32>(entity);
            if (!state.body_umap.contains(key)) {
                continue;
            }

            auto& pc2d = registry.get<PolygonCollider2DComponent>(entity);
            const PolygonShape2dSnapshot snapshot{
                pc2d.offset, pc2d.points, pc2d.density, pc2d.friction,
                pc2d.restitution, pc2d.restitution_threshold, pc2d.is_sensor, pc2d.layer, pc2d.mask
            };
            const auto snap_it = state.polygon_snapshot_umap.find(key);
            if (snap_it != state.polygon_snapshot_umap.end() && snap_it->second == snapshot) {
                continue;
            }

            destroyPolygonShape(state, entity);
            createPolygonShape(state, registry, entity);
            state.polygon_snapshot_umap[key] = snapshot;
        }
    }

    void Physics2DBackend::updateJoints(State& state, entt::registry& registry) {
        for (auto entity : registry.view<DistanceJoint2DComponent>()) {
            const UInt32 key = static_cast<UInt32>(entity);
            auto& joint = registry.get<DistanceJoint2DComponent>(entity);
            const DistanceJoint2dSnapshot snapshot{
                joint.target_entity, joint.local_anchor_a, joint.local_anchor_b,
                joint.length, joint.frequency, joint.damping_ratio
            };
            const auto snap_it = state.distance_joint_snapshot_umap.find(key);
            if (snap_it != state.distance_joint_snapshot_umap.end() && snap_it->second == snapshot) {
                continue;
            }

            destroyDistanceJoint(state, entity);
            createDistanceJoint(state, registry, entity);
        }

        for (auto entity : registry.view<FixedJoint2DComponent>()) {
            const UInt32 key = static_cast<UInt32>(entity);
            auto& joint = registry.get<FixedJoint2DComponent>(entity);
            const FixedJoint2dSnapshot snapshot{
                joint.target_entity, joint.local_anchor_a, joint.local_anchor_b,
                joint.frequency, joint.damping_ratio
            };
            const auto snap_it = state.fixed_joint_snapshot_umap.find(key);
            if (snap_it != state.fixed_joint_snapshot_umap.end() && snap_it->second == snapshot) {
                continue;
            }

            destroyFixedJoint(state, entity);
            createFixedJoint(state, registry, entity);
        }

        for (auto entity : registry.view<RevoluteJoint2DComponent>()) {
            const UInt32 key = static_cast<UInt32>(entity);
            auto& joint = registry.get<RevoluteJoint2DComponent>(entity);
            const RevoluteJoint2dSnapshot snapshot{
                joint.target_entity, joint.local_anchor_a, joint.local_anchor_b,
                joint.enable_limit, joint.lower_angle, joint.upper_angle,
                joint.enable_motor, joint.motor_speed, joint.max_motor_torque
            };
            const auto snap_it = state.revolute_joint_snapshot_umap.find(key);
            if (snap_it != state.revolute_joint_snapshot_umap.end() && snap_it->second == snapshot) {
                continue;
            }

            destroyRevoluteJoint(state, entity);
            createRevoluteJoint(state, registry, entity);
        }

        for (auto entity : registry.view<SliderJoint2DComponent>()) {
            const UInt32 key = static_cast<UInt32>(entity);
            auto& joint = registry.get<SliderJoint2DComponent>(entity);
            const SliderJoint2dSnapshot snapshot{
                joint.target_entity, joint.local_anchor_a, joint.local_anchor_b, joint.axis,
                joint.enable_limit, joint.lower_translation, joint.upper_translation,
                joint.enable_motor, joint.motor_speed, joint.max_motor_force
            };
            const auto snap_it = state.slider_joint_snapshot_umap.find(key);
            if (snap_it != state.slider_joint_snapshot_umap.end() && snap_it->second == snapshot) {
                continue;
            }

            destroySliderJoint(state, entity);
            createSliderJoint(state, registry, entity);
        }

        for (auto entity : registry.view<WheelJoint2DComponent>()) {
            const UInt32 key = static_cast<UInt32>(entity);
            auto& joint = registry.get<WheelJoint2DComponent>(entity);
            const WheelJoint2dSnapshot snapshot{
                joint.target_entity, joint.local_anchor_a, joint.local_anchor_b, joint.axis,
                joint.frequency, joint.damping_ratio,
                joint.enable_limit, joint.lower_translation, joint.upper_translation,
                joint.enable_motor, joint.motor_speed, joint.max_motor_torque
            };
            const auto snap_it = state.wheel_joint_snapshot_umap.find(key);
            if (snap_it != state.wheel_joint_snapshot_umap.end() && snap_it->second == snapshot) {
                continue;
            }

            destroyWheelJoint(state, entity);
            createWheelJoint(state, registry, entity);
        }
    }

    void Physics2DBackend::applyRequests(State& state, entt::registry& registry) {
        for (auto entity : registry.view<Rigidbody2DComponent, SetVelocity2DRequest>()) {
            const UInt32 key = static_cast<UInt32>(entity);
            const auto body_it = state.body_umap.find(key);
            if (body_it == state.body_umap.end()) {
                continue;
            }
            const auto& request = registry.get<SetVelocity2DRequest>(entity);
            b2Body_SetLinearVelocity(body_it->second, { request.velocity.x, request.velocity.y });
        }
        registry.clear<SetVelocity2DRequest>();

        for (auto entity : registry.view<Rigidbody2DComponent, ApplyForce2DRequest>()) {
            const UInt32 key = static_cast<UInt32>(entity);
            const auto body_it = state.body_umap.find(key);
            if (body_it == state.body_umap.end()) {
                continue;
            }
            const auto& request = registry.get<ApplyForce2DRequest>(entity);
            b2Body_ApplyForceToCenter(body_it->second, { request.force.x, request.force.y }, true);
        }
        registry.clear<ApplyForce2DRequest>();

        for (auto entity : registry.view<Rigidbody2DComponent, ApplyImpulse2DRequest>()) {
            const UInt32 key = static_cast<UInt32>(entity);
            const auto body_it = state.body_umap.find(key);
            if (body_it == state.body_umap.end()) {
                continue;
            }
            const auto& request = registry.get<ApplyImpulse2DRequest>(entity);
            b2Body_ApplyLinearImpulseToCenter(body_it->second, { request.impulse.x, request.impulse.y }, true);
        }
        registry.clear<ApplyImpulse2DRequest>();
    }

    void Physics2DBackend::syncTransform(State& state, entt::registry& registry) {
        for (auto entity : registry.view<Rigidbody2DComponent, TransformComponent>()) {
            const UInt32 key = static_cast<UInt32>(entity);
            const auto body_it = state.body_umap.find(key);
            if (body_it == state.body_umap.end()) {
                continue;
            }

            auto& transform = registry.get<TransformComponent>(entity);

            const auto scale_it = state.scale_umap.find(key);
            const Vector3f& scale = transform.scale;
            if (scale_it == state.scale_umap.end()
                || scale_it->second.x != scale.x || scale_it->second.y != scale.y) {
                state.scale_umap[key] = { scale.x, scale.y };
                rebuildShapes(state, registry, entity);
            }

            const Transform2dSnapshot current{ transform.position, transform.rotation };
            const auto last_it = state.last_transform_umap.find(key);
            if (last_it != state.last_transform_umap.end() && !(last_it->second == current)) {
                const b2Rot rotation = b2MakeRot(Math::Radians(transform.rotation.z));
                b2Body_SetTransform(body_it->second, { transform.position.x, transform.position.y }, rotation);
                state.last_transform_umap[key] = current;
                continue;
            }

            const b2Vec2 position = b2Body_GetPosition(body_it->second);
            const b2Rot rotation = b2Body_GetRotation(body_it->second);
            const float rotation_z = Math::Degrees(b2Rot_GetAngle(rotation));
            const bool moved = transform.position.x != position.x
                || transform.position.y != position.y
                || transform.rotation.z != rotation_z;
            if (moved) {
                transform.setPosition(Vector3f(position.x, position.y, transform.position.z));
                transform.setRotation(Vector3f(transform.rotation.x, transform.rotation.y, rotation_z));
            }
            state.last_transform_umap[key] = { transform.position, transform.rotation };
        }
    }

    void Physics2DBackend::processCollisionEvents(State& state, entt::registry& registry) {
        auto* world_2d = GetPhysicsSystem()->getWorld2d();
        if (!world_2d) {
            return;
        }

        DynamicArray<Contact2DEvent> raw_events{};
        world_2d->takeContactEvents(raw_events);

        state.collision_events.clear();
        for (const auto& raw_event : raw_events) {
            const UInt32 entity_a = ShapeToEntity(raw_event.shape_a);
            const UInt32 entity_b = ShapeToEntity(raw_event.shape_b);
            if (entity_a == 0 || entity_b == 0) {
                continue;
            }

            Collision2DEvent collision_event;
            collision_event.entity_a = entity_a;
            collision_event.entity_b = entity_b;
            collision_event.point = { raw_event.point.x, raw_event.point.y };
            collision_event.normal = { raw_event.normal.x, raw_event.normal.y };
            collision_event.relative_speed = raw_event.relative_speed;
            collision_event.is_sensor = IsSensorEntity(registry, entity_a) || IsSensorEntity(registry, entity_b);
            collision_event.phase = raw_event.phase;
            state.collision_events.push_back(collision_event);
        }
    }

    UInt32 Physics2DBackend::ShapeToEntity(const b2ShapeId shape_id) {
        if (!b2Shape_IsValid(shape_id)) {
            return 0;
        }
        return static_cast<UInt32>(reinterpret_cast<uintptr_t>(b2Shape_GetUserData(shape_id)));
    }

    bool Physics2DBackend::IsSensorEntity(entt::registry& registry, const UInt32 entity_key) {
        const entt::entity entity = static_cast<entt::entity>(entity_key);
        return IsSensor2D(registry, entity);
    }

    b2BodyType Physics2DBackend::RigidbodyTypeToBox2dType(const Rigidbody2DComponent::BodyType type) {
        switch (type) {
            case Rigidbody2DComponent::BodyType::Static: return b2_staticBody;
            case Rigidbody2DComponent::BodyType::Dynamic: return b2_dynamicBody;
            case Rigidbody2DComponent::BodyType::Kinematic: return b2_kinematicBody;
            default: return b2_staticBody;
        }
    }

} // dodoe
