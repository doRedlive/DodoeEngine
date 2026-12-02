// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/function/world/registry.h"
#include "runtime/function/world/entity.h"
#include "runtime/function/world/components.h"
#include "physics2d_world.h"

namespace dodoe {

    class Scene;

    struct Collision2DEvent {
        UInt32 entity_a{0};
        UInt32 entity_b{0};
        Vector2f point{};
        Vector2f normal{};
        float relative_speed{0.0f};
        bool is_sensor{false};
        Contact2DPhase phase{Contact2DPhase::Begin};
    };

    struct RaycastHit2D {
        UInt32 entity{0};
        Vector2f point{};
        Vector2f normal{};
        float fraction{0.0f};
    };

    struct Body2dSnapshot {
        Rigidbody2DComponent::BodyType type{};
        float gravity_scale{};
        float linear_drag{};
        float angular_drag{};
        bool fixed_rotation{};
        bool operator==(const Body2dSnapshot& other) const {
            return type == other.type
                && gravity_scale == other.gravity_scale
                && linear_drag == other.linear_drag
                && angular_drag == other.angular_drag
                && fixed_rotation == other.fixed_rotation;
        }
    };

    struct Transform2dSnapshot {
        Vector3f position{};
        Vector3f rotation{};
        bool operator==(const Transform2dSnapshot& other) const {
            return position == other.position
                && rotation == other.rotation;
        }
    };

    struct BoxShape2dSnapshot {
        Vector2f offset{};
        Vector2f size{};
        float density{};
        float friction{};
        float restitution{};
        float restitution_threshold{};
        bool is_sensor{};
        UInt32 layer{};
        UInt32 mask{};
        bool operator==(const BoxShape2dSnapshot& other) const {
            return offset == other.offset
                && size == other.size
                && density == other.density
                && friction == other.friction
                && restitution == other.restitution
                && restitution_threshold == other.restitution_threshold
                && is_sensor == other.is_sensor
                && layer == other.layer
                && mask == other.mask;
        }
    };

    struct CircleShape2dSnapshot {
        Vector2f offset{};
        float radius{};
        float density{};
        float friction{};
        float restitution{};
        float restitution_threshold{};
        bool is_sensor{};
        UInt32 layer{};
        UInt32 mask{};
        bool operator==(const CircleShape2dSnapshot& other) const {
            return offset == other.offset
                && radius == other.radius
                && density == other.density
                && friction == other.friction
                && restitution == other.restitution
                && restitution_threshold == other.restitution_threshold
                && is_sensor == other.is_sensor
                && layer == other.layer
                && mask == other.mask;
        }
    };

    struct CapsuleShape2dSnapshot {
        Vector2f offset{};
        Vector2f size{};
        float radius{};
        float density{};
        float friction{};
        float restitution{};
        float restitution_threshold{};
        bool is_sensor{};
        UInt32 layer{};
        UInt32 mask{};
        bool operator==(const CapsuleShape2dSnapshot& other) const {
            return offset == other.offset
                && size == other.size
                && radius == other.radius
                && density == other.density
                && friction == other.friction
                && restitution == other.restitution
                && restitution_threshold == other.restitution_threshold
                && is_sensor == other.is_sensor
                && layer == other.layer
                && mask == other.mask;
        }
    };

    struct EdgeShape2dSnapshot {
        Vector2f offset{};
        DynamicArray<Vector2f> points{};
        float friction{};
        float restitution{};
        bool is_sensor{};
        UInt32 layer{};
        UInt32 mask{};
        bool operator==(const EdgeShape2dSnapshot& other) const {
            if (points.size() != other.points.size()) return false;
            for (Size_t i = 0; i < points.size(); ++i) {
                if (points[i] != other.points[i]) return false;
            }
            return offset == other.offset
                && friction == other.friction
                && restitution == other.restitution
                && is_sensor == other.is_sensor
                && layer == other.layer
                && mask == other.mask;
        }
    };

    struct PolygonShape2dSnapshot {
        Vector2f offset{};
        DynamicArray<Vector2f> points{};
        float density{};
        float friction{};
        float restitution{};
        float restitution_threshold{};
        bool is_sensor{};
        UInt32 layer{};
        UInt32 mask{};
        bool operator==(const PolygonShape2dSnapshot& other) const {
            if (points.size() != other.points.size()) return false;
            for (Size_t i = 0; i < points.size(); ++i) {
                if (points[i] != other.points[i]) return false;
            }
            return offset == other.offset
                && density == other.density
                && friction == other.friction
                && restitution == other.restitution
                && restitution_threshold == other.restitution_threshold
                && is_sensor == other.is_sensor
                && layer == other.layer
                && mask == other.mask;
        }
    };

    struct DistanceJoint2dSnapshot {
        UUID target_entity{};
        Vector2f local_anchor_a{};
        Vector2f local_anchor_b{};
        float length{};
        float frequency{};
        float damping_ratio{};
        bool operator==(const DistanceJoint2dSnapshot& other) const {
            return target_entity == other.target_entity
                && local_anchor_a == other.local_anchor_a
                && local_anchor_b == other.local_anchor_b
                && length == other.length
                && frequency == other.frequency
                && damping_ratio == other.damping_ratio;
        }
    };

    struct RevoluteJoint2dSnapshot {
        UUID target_entity{};
        Vector2f local_anchor_a{};
        Vector2f local_anchor_b{};
        bool enable_limit{};
        float lower_angle{};
        float upper_angle{};
        bool enable_motor{};
        float motor_speed{};
        float max_motor_torque{};
        bool operator==(const RevoluteJoint2dSnapshot& other) const {
            return target_entity == other.target_entity
                && local_anchor_a == other.local_anchor_a
                && local_anchor_b == other.local_anchor_b
                && enable_limit == other.enable_limit
                && lower_angle == other.lower_angle
                && upper_angle == other.upper_angle
                && enable_motor == other.enable_motor
                && motor_speed == other.motor_speed
                && max_motor_torque == other.max_motor_torque;
        }
    };

    struct FixedJoint2dSnapshot {
        UUID target_entity{};
        Vector2f local_anchor_a{};
        Vector2f local_anchor_b{};
        float frequency{};
        float damping_ratio{};
        bool operator==(const FixedJoint2dSnapshot& other) const {
            return target_entity == other.target_entity
                && local_anchor_a == other.local_anchor_a
                && local_anchor_b == other.local_anchor_b
                && frequency == other.frequency
                && damping_ratio == other.damping_ratio;
        }
    };

    struct SliderJoint2dSnapshot {
        UUID target_entity{};
        Vector2f local_anchor_a{};
        Vector2f local_anchor_b{};
        Vector2f axis{};
        bool enable_limit{};
        float lower_translation{};
        float upper_translation{};
        bool enable_motor{};
        float motor_speed{};
        float max_motor_force{};
        bool operator==(const SliderJoint2dSnapshot& other) const {
            return target_entity == other.target_entity
                && local_anchor_a == other.local_anchor_a
                && local_anchor_b == other.local_anchor_b
                && axis == other.axis
                && enable_limit == other.enable_limit
                && lower_translation == other.lower_translation
                && upper_translation == other.upper_translation
                && enable_motor == other.enable_motor
                && motor_speed == other.motor_speed
                && max_motor_force == other.max_motor_force;
        }
    };

    struct WheelJoint2dSnapshot {
        UUID target_entity{};
        Vector2f local_anchor_a{};
        Vector2f local_anchor_b{};
        Vector2f axis{};
        float frequency{};
        float damping_ratio{};
        bool enable_limit{};
        float lower_translation{};
        float upper_translation{};
        bool enable_motor{};
        float motor_speed{};
        float max_motor_torque{};
        bool operator==(const WheelJoint2dSnapshot& other) const {
            return target_entity == other.target_entity
                && local_anchor_a == other.local_anchor_a
                && local_anchor_b == other.local_anchor_b
                && axis == other.axis
                && frequency == other.frequency
                && damping_ratio == other.damping_ratio
                && enable_limit == other.enable_limit
                && lower_translation == other.lower_translation
                && upper_translation == other.upper_translation
                && enable_motor == other.enable_motor
                && motor_speed == other.motor_speed
                && max_motor_torque == other.max_motor_torque;
        }
    };

    class Physics2DBackend {
    public:
        void attach(Registry& reg);
        void detach(Registry& reg);
        void sync(Registry& reg);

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
        struct State {
            Scene* scene_context{ nullptr };
            UnorderedMap<UInt32, b2BodyId> body_umap{};
            UnorderedMap<UInt32, b2ShapeId> box_shape_umap{};
            UnorderedMap<UInt32, b2ShapeId> capsule_shape_umap{};
            UnorderedMap<UInt32, b2ShapeId> circle_shape_umap{};
            UnorderedMap<UInt32, b2ShapeId> edge_shape_umap{};
            UnorderedMap<UInt32, b2ChainId> edge_chain_umap{};
            UnorderedMap<UInt32, b2ShapeId> polygon_shape_umap{};
            UnorderedMap<UInt32, b2JointId> distance_joint_umap{};
            UnorderedMap<UInt32, b2JointId> fixed_joint_umap{};
            UnorderedMap<UInt32, b2JointId> revolute_joint_umap{};
            UnorderedMap<UInt32, b2JointId> slider_joint_umap{};
            UnorderedMap<UInt32, b2JointId> wheel_joint_umap{};
            UnorderedMap<UInt32, Vector2f> scale_umap{};
            UnorderedMap<UInt32, Transform2dSnapshot> last_transform_umap{};
            UnorderedMap<UInt32, Body2dSnapshot> body_snapshot_umap{};
            UnorderedMap<UInt32, BoxShape2dSnapshot> box_snapshot_umap{};
            UnorderedMap<UInt32, CapsuleShape2dSnapshot> capsule_snapshot_umap{};
            UnorderedMap<UInt32, CircleShape2dSnapshot> circle_snapshot_umap{};
            UnorderedMap<UInt32, EdgeShape2dSnapshot> edge_snapshot_umap{};
            UnorderedMap<UInt32, PolygonShape2dSnapshot> polygon_snapshot_umap{};
            UnorderedMap<UInt32, DistanceJoint2dSnapshot> distance_joint_snapshot_umap{};
            UnorderedMap<UInt32, FixedJoint2dSnapshot> fixed_joint_snapshot_umap{};
            UnorderedMap<UInt32, RevoluteJoint2dSnapshot> revolute_joint_snapshot_umap{};
            UnorderedMap<UInt32, SliderJoint2dSnapshot> slider_joint_snapshot_umap{};
            UnorderedMap<UInt32, WheelJoint2dSnapshot> wheel_joint_snapshot_umap{};
            DynamicArray<Collision2DEvent> collision_events{};
            entt::connection rb2d_construct{};
            entt::connection rb2d_destroy{};
            entt::connection box_construct{};
            entt::connection box_destroy{};
            entt::connection capsule_construct{};
            entt::connection capsule_destroy{};
            entt::connection circle_construct{};
            entt::connection circle_destroy{};
            entt::connection edge_construct{};
            entt::connection edge_destroy{};
            entt::connection polygon_construct{};
            entt::connection polygon_destroy{};
            entt::connection distance_joint_construct{};
            entt::connection distance_joint_destroy{};
            entt::connection fixed_joint_construct{};
            entt::connection fixed_joint_destroy{};
            entt::connection revolute_joint_construct{};
            entt::connection revolute_joint_destroy{};
            entt::connection slider_joint_construct{};
            entt::connection slider_joint_destroy{};
            entt::connection wheel_joint_construct{};
            entt::connection wheel_joint_destroy{};
        };

        State& getRegistryState(entt::registry& registry);

        void onConstructRigidbody2d(entt::registry& registry, entt::entity entity);
        void onDestroyRigidbody2d(entt::registry& registry, entt::entity entity);
        void onConstructBoxCollider2d(entt::registry& registry, entt::entity entity);
        void onDestroyBoxCollider2d(entt::registry& registry, entt::entity entity);
        void onConstructCapsuleCollider2d(entt::registry& registry, entt::entity entity);
        void onDestroyCapsuleCollider2d(entt::registry& registry, entt::entity entity);
        void onConstructCircleCollider2d(entt::registry& registry, entt::entity entity);
        void onDestroyCircleCollider2d(entt::registry& registry, entt::entity entity);
        void onConstructEdgeCollider2d(entt::registry& registry, entt::entity entity);
        void onDestroyEdgeCollider2d(entt::registry& registry, entt::entity entity);
        void onConstructPolygonCollider2d(entt::registry& registry, entt::entity entity);
        void onDestroyPolygonCollider2d(entt::registry& registry, entt::entity entity);
        void onConstructDistanceJoint2d(entt::registry& registry, entt::entity entity);
        void onDestroyDistanceJoint2d(entt::registry& registry, entt::entity entity);
        void onConstructFixedJoint2d(entt::registry& registry, entt::entity entity);
        void onDestroyFixedJoint2d(entt::registry& registry, entt::entity entity);
        void onConstructRevoluteJoint2d(entt::registry& registry, entt::entity entity);
        void onDestroyRevoluteJoint2d(entt::registry& registry, entt::entity entity);
        void onConstructSliderJoint2d(entt::registry& registry, entt::entity entity);
        void onDestroySliderJoint2d(entt::registry& registry, entt::entity entity);
        void onConstructWheelJoint2d(entt::registry& registry, entt::entity entity);
        void onDestroyWheelJoint2d(entt::registry& registry, entt::entity entity);

        b2BodyId createBody(State& state, entt::registry& registry, entt::entity entity);
        void destroyBody(State& state, entt::entity entity);
        b2BodyId findJointTargetBody(State& state, const UUID target_entity_uuid) const;
        void destroyBoxShape(State& state, entt::entity entity);
        void destroyCapsuleShape(State& state, entt::entity entity);
        void destroyCircleShape(State& state, entt::entity entity);
        void destroyEdgeShape(State& state, entt::entity entity);
        void destroyPolygonShape(State& state, entt::entity entity);
        void destroyShapes(State& state, entt::entity entity);
        void createBoxShape(State& state, entt::registry& registry, entt::entity entity);
        void createCapsuleShape(State& state, entt::registry& registry, entt::entity entity);
        void createCircleShape(State& state, entt::registry& registry, entt::entity entity);
        void createEdgeShape(State& state, entt::registry& registry, entt::entity entity);
        void createPolygonShape(State& state, entt::registry& registry, entt::entity entity);
        void createDistanceJoint(State& state, entt::registry& registry, entt::entity entity);
        void createFixedJoint(State& state, entt::registry& registry, entt::entity entity);
        void createRevoluteJoint(State& state, entt::registry& registry, entt::entity entity);
        void createSliderJoint(State& state, entt::registry& registry, entt::entity entity);
        void createWheelJoint(State& state, entt::registry& registry, entt::entity entity);
        void destroyDistanceJoint(State& state, entt::entity entity);
        void destroyFixedJoint(State& state, entt::entity entity);
        void destroyRevoluteJoint(State& state, entt::entity entity);
        void destroySliderJoint(State& state, entt::entity entity);
        void destroyWheelJoint(State& state, entt::entity entity);
        void rebuildShapes(State& state, entt::registry& registry, entt::entity entity);
        void applyRequests(State& state, entt::registry& registry);
        void updateRuntimeParams(State& state, entt::registry& registry);
        void updateJoints(State& state, entt::registry& registry);
        void syncTransform(State& state, entt::registry& registry);
        void processCollisionEvents(State& state, entt::registry& registry);

        static b2BodyType RigidbodyTypeToBox2dType(Rigidbody2DComponent::BodyType type);
        static UInt32 ShapeToEntity(const b2ShapeId shape_id);
        static bool IsSensorEntity(entt::registry& registry, UInt32 entity_key);

        UnorderedMap<entt::registry*, State> m_registry_state_umap{};
    };

} // dodoe
