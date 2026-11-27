#pragma once

#include "runtime\function\world\components\box_collider_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const BoxColliderComponent& instance);

template<>
BoxColliderComponent& Serializer::read(const Json& json_context, BoxColliderComponent& instance);

} // namespace dodoe


