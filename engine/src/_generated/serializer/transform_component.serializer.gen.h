#pragma once

#include "runtime\function\world\components\transform_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const TransformComponent& instance);

template<>
TransformComponent& Serializer::read(const Json& json_context, TransformComponent& instance);

} // namespace dodoe


