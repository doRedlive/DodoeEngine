#pragma once

#include "runtime\function\world\components\capsule_collider_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const CapsuleColliderComponent& instance);

template<>
CapsuleColliderComponent& Serializer::read(const Json& json_context, CapsuleColliderComponent& instance);

} // namespace dodoe


