// do@Redlive

#include "physics3d_run_sys.h"

namespace dodoe {

    Physics3dRunSystem::~Physics3dRunSystem() = default;

    SystemAccess Physics3dRunSystem::getAccess() const {
        return SystemAccessBuilder{}
            .readsComponents<RigidbodyComponent, BoxColliderComponent, SphereColliderComponent, CapsuleColliderComponent,
                             SetVelocityRequest, ApplyForceRequest, ApplyImpulseRequest, TeleportRequest,
                             AnimationPoseComponent, AnimationDriveModeComponent, BoneAttachmentComponent, MeshRendererComponent,
                             ActiveComponent, HierarchyComponent>()
            .writesComponents<TransformComponent, SetVelocityRequest, ApplyForceRequest, ApplyImpulseRequest, TeleportRequest>()
            .hasStructuralChanges(true)
            .build();
    }

    void Physics3dRunSystem::start(Registry& reg) {
        m_backend.attach(reg);
    }

    void Physics3dRunSystem::update(Registry& reg, const float dt) {
        DO_PROFILE_SCOPE_CATEGORY("Physics3dRunSystem::update", "frame");
        (void)dt;
        m_backend.sync(reg);
    }

    void Physics3dRunSystem::finalize(Registry& reg) {
        m_backend.detach(reg);
    }

    UInt64 Physics3dRunSystem::getBodyHandle(Registry& reg, const Entity& entity) const {
        return m_backend.getBodyHandle(reg, entity);
    }

    void Physics3dRunSystem::takeCollisionEvents(Registry& reg, DynamicArray<CollisionEvent>& out_events) {
        m_backend.takeCollisionEvents(reg, out_events);
    }

    void Physics3dRunSystem::raycast(Registry& reg, const Vector3f& origin, const Vector3f& direction, const float max_distance,
                                     DynamicArray<RaycastHit3d>& out_hits) const {
        m_backend.raycast(reg, origin, direction, max_distance, out_hits);
    }

    void Physics3dRunSystem::overlapBox(Registry& reg, const Vector3f& center, const Vector3f& half_extents, const Quaternion& rotation,
                                        DynamicArray<UInt32>& out_entities) const {
        m_backend.overlapBox(reg, center, half_extents, rotation, out_entities);
    }

    void Physics3dRunSystem::overlapSphere(Registry& reg, const Vector3f& center, const float radius,
                                           DynamicArray<UInt32>& out_entities) const {
        m_backend.overlapSphere(reg, center, radius, out_entities);
    }

    void Physics3dRunSystem::setDebugDraw(const bool enabled) {
        m_backend.setDebugDraw(enabled);
    }

    void Physics3dRunSystem::getStats(Registry& reg, PhysicsStats& out_stats) const {
        m_backend.getStats(reg, out_stats);
    }

} // dodoe
