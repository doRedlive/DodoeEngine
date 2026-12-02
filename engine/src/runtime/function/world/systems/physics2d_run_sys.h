// do@Redlive

#pragma once

#include "dopch.h"

#include "system.h"
#include "runtime/function/physics/physics2d_backend.h"

namespace dodoe {

    class Physics2DRunSystem : public System {
    public:
        ~Physics2DRunSystem() override;

        [[nodiscard]] SystemAccess getAccess() const override;
        void start(Registry& reg) override;
        void update(Registry& reg, float dt) override;
        void finalize(Registry& reg) override;

        [[nodiscard]] b2BodyId getBodyId(Registry& reg, const Entity& entity) const;
        [[nodiscard]] Vector2f getBodyPosition(Registry& reg, const Entity& entity) const;
        [[nodiscard]] Vector2f getBodyLinearVelocity(Registry& reg, const Entity& entity) const;
        void moveBodyPosition(Registry& reg, const Entity& entity, const Vector2f& position);
        void takeCollisionEvents(Registry& reg, DynamicArray<Collision2DEvent>& out_events);
        void raycast(Registry& reg, const Vector2f& origin, const Vector2f& direction, float max_distance,
                     const Query2DFilter& filter, DynamicArray<RaycastHit2D>& out_hits) const;
        void boxCast(Registry& reg, const Vector2f& center, const Vector2f& half_size, float angle,
                     const Vector2f& direction, float max_distance,
                     const Query2DFilter& filter, DynamicArray<RaycastHit2D>& out_hits) const;
        void overlapAABB(Registry& reg, const Vector2f& center, const Vector2f& half_size,
                         const Query2DFilter& filter, DynamicArray<UInt32>& out_entities) const;
        void ignoreCollision(Registry& reg, const Entity& a, const Entity& b, bool ignore);
        void getColliderContacts(Registry& reg, const Entity& entity, DynamicArray<UInt32>& out_entities) const;
        bool colliderDistance(Registry& reg, const Entity& a, const Entity& b, float& out_distance) const;

    private:
        Physics2DBackend m_backend{};
    };

} // dodoe
