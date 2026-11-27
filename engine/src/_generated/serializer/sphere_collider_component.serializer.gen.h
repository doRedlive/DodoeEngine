#pragma once

#include "runtime\function\world\components\sphere_collider_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const SphereColliderComponent& instance);

template<>
SphereColliderComponent& Serializer::read(const Json& json_context, SphereColliderComponent& instance);

} // namespace dodoe


