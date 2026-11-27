#pragma once

#include "runtime\function\world\components\sprite_renderer_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const SpriteRendererComponent& instance);

template<>
SpriteRendererComponent& Serializer::read(const Json& json_context, SpriteRendererComponent& instance);

} // namespace dodoe


