// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/math/math.h"

REFLECTION_TYPE(Rigidbody2DComponent)

namespace dodoe {
    STRUCT(Rigidbody2DComponent, WhiteListFields, ScriptBind) {
        REFLECTION_BODY(Rigidbody2DComponent)

        enum class BodyType {
            Static = 0,
            Dynamic = 1,
            Kinematic = 2
        };

        META(Enable)
        BodyType type{ BodyType::Static };
        META(Enable)
        float gravity_scale{1.0f};
        META(Enable)
        float linear_drag{0.0f};
        META(Enable)
        float angular_drag{0.05f};
        META(Enable)
        bool fixed_rotation{ false };
    };

} // dodoe
