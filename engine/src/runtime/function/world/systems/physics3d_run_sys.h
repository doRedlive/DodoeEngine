// do@Redlive

#pragma once

#include "dopch.h"

#include "system.h"
#include "runtime/function/physics/physics3d_backend.h"

namespace dodoe {

    class Physics3dRunSystem : public System {
    public:
        ~Physics3dRunSystem() override;

        [[nodiscard]] SystemAccess getAccess() const override;
        void start(Registry& reg) override;
        void update(Registry& reg, float dt) override;
        void finalize(Registry& reg) override;

        [[nodiscard]] UInt64 getBodyHandle(Registry& reg, const Entity& entity) const;
        void takeCollisionEvents(Registry& reg, DynamicArray<CollisionEvent>& out_events);
        void raycast(Registry& reg, const Vector3f& origin, const Vector3f& direction, float max_distance,
                     DynamicArray<RaycastHit3d>& out_hits) const;
        void overlapBox(Registry& reg, const Vector3f& center, const Vector3f& half_extents, const Quaternion& rotation,
                        DynamicArray<UInt32>& out_entities) const;
        void overlapSphere(Registry& reg, const Vector3f& center, float radius,
                           DynamicArray<UInt32>& out_entities) const;
        void setDebugDraw(bool enabled);
        void getStats(Registry& reg, PhysicsStats& out_stats) const;

    private:
        Physics3DBackend m_backend{};
    };

} // dodoe
