#pragma once

#include "runtime\function\world\components\rigidbody2d_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const Rigidbody2dComponent& instance);

template<>
Rigidbody2dComponent& Serializer::read(const Json& json_context, Rigidbody2dComponent& instance);

} // namespace dodoe


