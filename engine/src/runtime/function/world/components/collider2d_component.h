// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/core/meta/reflection/reflection.h"

REFLECTION_TYPE(BoxCollider2DComponent)
REFLECTION_TYPE(CapsuleCollider2DComponent)
REFLECTION_TYPE(CircleCollider2DComponent)
REFLECTION_TYPE(EdgeCollider2DComponent)
REFLECTION_TYPE(PolygonCollider2DComponent)

namespace dodoe {

    STRUCT(BoxCollider2DComponent, WhiteListFields, ScriptBind) {
        REFLECTION_BODY(BoxCollider2DComponent)

        META(Enable)
        Vector2f offset{ 0.0f,0.0f };
        META(Enable)
        Vector2f size{ 1.0f, 1.0f };

        META(Enable)
        bool is_sensor{ false };

        META(Enable)
        uint32_t layer{ 1 };
        META(Enable)
        uint32_t mask{ 0xFFFFFFFF };

        META(Enable)
        float density{ 1.0f };
        META(Enable)
        float friction{ 0.5f };
        META(Enable)
        float restitution{ 0.0f };
        META(Enable)
        float restitution_threshold{ 0.5f };

        BoxCollider2DComponent() = default;
    };

    STRUCT(CircleCollider2DComponent, WhiteListFields, ScriptBind) {
        REFLECTION_BODY(CircleCollider2DComponent)

        META(Enable)
        Vector2f offset{ 0.0f, 0.0f };
        META(Enable)
        float radius{ 1.0f };

        META(Enable)
        bool is_sensor{ false };

        META(Enable)
        uint32_t layer{ 1 };
        META(Enable)
        uint32_t mask{ 0xFFFFFFFF };

        META(Enable)
        float density{ 1.0f };
        META(Enable)
        float friction{ 0.5f };
        META(Enable)
        float restitution{ 0.0f };
        META(Enable)
        float restitution_threshold{ 0.5f };

        CircleCollider2DComponent() = default;
    };

    STRUCT(CapsuleCollider2DComponent, WhiteListFields, ScriptBind) {
        REFLECTION_BODY(CapsuleCollider2DComponent)

        META(Enable)
        Vector2f offset{ 0.0f, 0.0f };
        META(Enable)
        Vector2f size{ 1.0f, 1.0f };
        META(Enable)
        float radius{ 0.5f };

        META(Enable)
        bool is_sensor{ false };

        META(Enable)
        uint32_t layer{ 1 };
        META(Enable)
        uint32_t mask{ 0xFFFFFFFF };

        META(Enable)
        float density{ 1.0f };
        META(Enable)
        float friction{ 0.5f };
        META(Enable)
        float restitution{ 0.0f };
        META(Enable)
        float restitution_threshold{ 0.5f };

        CapsuleCollider2DComponent() = default;
    };

    STRUCT(EdgeCollider2DComponent, WhiteListFields, ScriptBind) {
        REFLECTION_BODY(EdgeCollider2DComponent)

        META(Enable)
        Vector2f offset{ 0.0f, 0.0f };
        META(Enable)
        DynamicArray<Vector2f> points{ Vector2f{ -1.0f, 0.0f }, Vector2f{ 1.0f, 0.0f } };

        META(Enable)
        bool is_sensor{ false };

        META(Enable)
        uint32_t layer{ 1 };
        META(Enable)
        uint32_t mask{ 0xFFFFFFFF };

        META(Enable)
        float friction{ 0.5f };
        META(Enable)
        float restitution{ 0.0f };

        EdgeCollider2DComponent() = default;
    };

    STRUCT(PolygonCollider2DComponent, WhiteListFields, ScriptBind) {
        REFLECTION_BODY(PolygonCollider2DComponent)

        META(Enable)
        Vector2f offset{ 0.0f, 0.0f };
        META(Enable)
        DynamicArray<Vector2f> points{
            Vector2f{ -1.0f, -1.0f }, Vector2f{ 1.0f, -1.0f },
            Vector2f{ 1.0f, 1.0f }, Vector2f{ -1.0f, 1.0f }
        };

        META(Enable)
        bool is_sensor{ false };

        META(Enable)
        uint32_t layer{ 1 };
        META(Enable)
        uint32_t mask{ 0xFFFFFFFF };

        META(Enable)
        float density{ 1.0f };
        META(Enable)
        float friction{ 0.5f };
        META(Enable)
        float restitution{ 0.0f };
        META(Enable)
        float restitution_threshold{ 0.5f };

        PolygonCollider2DComponent() = default;
    };

} // dodoe
