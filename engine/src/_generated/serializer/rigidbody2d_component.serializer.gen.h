#pragma once

#include "runtime\function\world\components\rigidbody2d_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const Rigidbody2DComponent& instance);

template<>
Rigidbody2DComponent& Serializer::read(const Json& json_context, Rigidbody2DComponent& instance);

} // namespace dodoe


