#pragma once

#include "runtime\function\world\components\camera_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const CameraComponent& instance);

template<>
CameraComponent& Serializer::read(const Json& json_context, CameraComponent& instance);

} // namespace dodoe


