// do@Redlive

#include "physics2d_run_sys.h"

namespace dodoe {

    Physics2DRunSystem::~Physics2DRunSystem() = default;

    SystemAccess Physics2DRunSystem::getAccess() const {
        return SystemAccessBuilder{}
            .readsComponents<Rigidbody2DComponent, BoxCollider2DComponent, CapsuleCollider2DComponent,
                             CircleCollider2DComponent, EdgeCollider2DComponent, PolygonCollider2DComponent,
                             DistanceJoint2DComponent, FixedJoint2DComponent, RevoluteJoint2DComponent,
                             SliderJoint2DComponent, WheelJoint2DComponent,
                             SetVelocity2DRequest, ApplyForce2DRequest, ApplyImpulse2DRequest,
                             ActiveComponent, HierarchyComponent>()
            .writesComponents<TransformComponent, SetVelocity2DRequest, ApplyForce2DRequest, ApplyImpulse2DRequest>()
            .hasStructuralChanges(true)
            .build();
    }

    void Physics2DRunSystem::start(Registry& reg) {
        m_backend.attach(reg);
    }

    void Physics2DRunSystem::update(Registry& reg, const float dt) {
        DO_PROFILE_SCOPE_CATEGORY("Physics2DRunSystem::update", "frame");
        (void)dt;
        m_backend.sync(reg);
    }

    void Physics2DRunSystem::finalize(Registry& reg) {
        m_backend.detach(reg);
    }

    b2BodyId Physics2DRunSystem::getBodyId(Registry& reg, const Entity& entity) const {
        return m_backend.getBodyId(reg, entity);
    }

    Vector2f Physics2DRunSystem::getBodyPosition(Registry& reg, const Entity& entity) const {
        return m_backend.getBodyPosition(reg, entity);
    }

    Vector2f Physics2DRunSystem::getBodyLinearVelocity(Registry& reg, const Entity& entity) const {
        return m_backend.getBodyLinearVelocity(reg, entity);
    }

    void Physics2DRunSystem::moveBodyPosition(Registry& reg, const Entity& entity, const Vector2f& position) {
        m_backend.moveBodyPosition(reg, entity, position);
    }

    void Physics2DRunSystem::takeCollisionEvents(Registry& reg, DynamicArray<Collision2DEvent>& out_events) {
        m_backend.takeCollisionEvents(reg, out_events);
    }

    void Physics2DRunSystem::raycast(Registry& reg, const Vector2f& origin, const Vector2f& direction, const float max_distance,
                                     const Query2DFilter& filter, DynamicArray<RaycastHit2D>& out_hits) const {
        m_backend.raycast(reg, origin, direction, max_distance, filter, out_hits);
    }

    void Physics2DRunSystem::boxCast(Registry& reg, const Vector2f& center, const Vector2f& half_size, const float angle,
                                     const Vector2f& direction, const float max_distance,
                                     const Query2DFilter& filter, DynamicArray<RaycastHit2D>& out_hits) const {
        m_backend.boxCast(reg, center, half_size, angle, direction, max_distance, filter, out_hits);
    }

    void Physics2DRunSystem::overlapAABB(Registry& reg, const Vector2f& center, const Vector2f& half_size,
                                         const Query2DFilter& filter, DynamicArray<UInt32>& out_entities) const {
        m_backend.overlapAABB(reg, center, half_size, filter, out_entities);
    }

    void Physics2DRunSystem::ignoreCollision(Registry& reg, const Entity& a, const Entity& b, const bool ignore) {
        m_backend.ignoreCollision(reg, a, b, ignore);
    }

    void Physics2DRunSystem::getColliderContacts(Registry& reg, const Entity& entity, DynamicArray<UInt32>& out_entities) const {
        m_backend.getColliderContacts(reg, entity, out_entities);
    }

    bool Physics2DRunSystem::colliderDistance(Registry& reg, const Entity& a, const Entity& b, float& out_distance) const {
        return m_backend.colliderDistance(reg, a, b, out_distance);
    }

} // dodoe
