#pragma once

#include "runtime\function\world\components\collider2d_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const BoxCollider2dComponent& instance);

template<>
BoxCollider2dComponent& Serializer::read(const Json& json_context, BoxCollider2dComponent& instance);
template<>
Json Serializer::write(const CircleCollider2dComponent& instance);

template<>
CircleCollider2dComponent& Serializer::read(const Json& json_context, CircleCollider2dComponent& instance);

} // namespace dodoe


