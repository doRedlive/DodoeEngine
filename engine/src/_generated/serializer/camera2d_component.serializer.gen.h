#pragma once

#include "runtime\function\world\components\camera2d_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const Camera2dComponent& instance);

template<>
Camera2dComponent& Serializer::read(const Json& json_context, Camera2dComponent& instance);

} // namespace dodoe


