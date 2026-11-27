#pragma once

#include "runtime\function\world\components\rigidbody_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const RigidbodyComponent& instance);

template<>
RigidbodyComponent& Serializer::read(const Json& json_context, RigidbodyComponent& instance);

} // namespace dodoe


