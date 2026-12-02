// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/math/math.h"
#include "runtime/core/utils/uuid.h"

REFLECTION_TYPE(DistanceJoint2DComponent)
REFLECTION_TYPE(FixedJoint2DComponent)
REFLECTION_TYPE(RevoluteJoint2DComponent)
REFLECTION_TYPE(SliderJoint2DComponent)
REFLECTION_TYPE(WheelJoint2DComponent)

namespace dodoe {

    STRUCT(DistanceJoint2DComponent, WhiteListFields, ScriptBind) {
        REFLECTION_BODY(DistanceJoint2DComponent)

        META(Enable)
        UUID target_entity{};
        META(Enable)
        Vector2f local_anchor_a{ 0.0f, 0.0f };
        META(Enable)
        Vector2f local_anchor_b{ 0.0f, 0.0f };
        META(Enable)
        float length{ 1.0f };
        META(Enable)
        float frequency{ 0.0f };
        META(Enable)
        float damping_ratio{ 0.0f };

        DistanceJoint2DComponent() = default;
    };

    STRUCT(FixedJoint2DComponent, WhiteListFields, ScriptBind) {
        REFLECTION_BODY(FixedJoint2DComponent)

        META(Enable)
        UUID target_entity{};
        META(Enable)
        Vector2f local_anchor_a{ 0.0f, 0.0f };
        META(Enable)
        Vector2f local_anchor_b{ 0.0f, 0.0f };
        META(Enable)
        float frequency{ 0.0f };
        META(Enable)
        float damping_ratio{ 0.0f };

        FixedJoint2DComponent() = default;
    };

    STRUCT(RevoluteJoint2DComponent, WhiteListFields, ScriptBind) {
        REFLECTION_BODY(RevoluteJoint2DComponent)

        META(Enable)
        UUID target_entity{};
        META(Enable)
        Vector2f local_anchor_a{ 0.0f, 0.0f };
        META(Enable)
        Vector2f local_anchor_b{ 0.0f, 0.0f };
        META(Enable)
        bool enable_limit{ false };
        META(Enable)
        float lower_angle{ 0.0f };
        META(Enable)
        float upper_angle{ 0.0f };
        META(Enable)
        bool enable_motor{ false };
        META(Enable)
        float motor_speed{ 0.0f };
        META(Enable)
        float max_motor_torque{ 0.0f };

        RevoluteJoint2DComponent() = default;
    };

    STRUCT(SliderJoint2DComponent, WhiteListFields, ScriptBind) {
        REFLECTION_BODY(SliderJoint2DComponent)

        META(Enable)
        UUID target_entity{};
        META(Enable)
        Vector2f local_anchor_a{ 0.0f, 0.0f };
        META(Enable)
        Vector2f local_anchor_b{ 0.0f, 0.0f };
        META(Enable)
        Vector2f axis{ 1.0f, 0.0f };
        META(Enable)
        bool enable_limit{ false };
        META(Enable)
        float lower_translation{ 0.0f };
        META(Enable)
        float upper_translation{ 0.0f };
        META(Enable)
        bool enable_motor{ false };
        META(Enable)
        float motor_speed{ 0.0f };
        META(Enable)
        float max_motor_force{ 0.0f };

        SliderJoint2DComponent() = default;
    };

    STRUCT(WheelJoint2DComponent, WhiteListFields, ScriptBind) {
        REFLECTION_BODY(WheelJoint2DComponent)

        META(Enable)
        UUID target_entity{};
        META(Enable)
        Vector2f local_anchor_a{ 0.0f, 0.0f };
        META(Enable)
        Vector2f local_anchor_b{ 0.0f, 0.0f };
        META(Enable)
        Vector2f axis{ 0.0f, 1.0f };
        META(Enable)
        float frequency{ 4.0f };
        META(Enable)
        float damping_ratio{ 0.5f };
        META(Enable)
        bool enable_limit{ false };
        META(Enable)
        float lower_translation{ 0.0f };
        META(Enable)
        float upper_translation{ 0.0f };
        META(Enable)
        bool enable_motor{ false };
        META(Enable)
        float motor_speed{ 0.0f };
        META(Enable)
        float max_motor_torque{ 0.0f };

        WheelJoint2DComponent() = default;
    };

} // dodoe
