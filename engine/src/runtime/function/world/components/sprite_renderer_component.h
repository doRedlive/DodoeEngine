// do->GreenMuffin

#pragma once

#include "dopch.h"

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/uuid.h"
#include "runtime/core/utils/util.h"
#include "runtime/core/object/pptr.h"
#include "runtime/function/render/pixel2d/sprite.h"

REFLECTION_TYPE(SpriteRendererComponent)

namespace dodoe {

    STRUCT(SpriteRendererComponent, WhiteListFields, ScriptBind) {
        REFLECTION_BODY(SpriteRendererComponent)

        META(Enable)
        PPtr<Sprite> sprite{};
        META(Enable)
        bool flip{ false };
        META(Enable)
        Vector2f pivot{0.0f, 0.0f};
        META(Enable)
        float depth{0.0f};
        META(Enable)
        Color color{ };
        META(Enable)
        Int32 sorting_layer{0};
        META(Enable)
        Int32 order_in_layer{0};

        bool dirty{ true };

        SpriteRendererComponent() = default;
    };

} // dodoe
