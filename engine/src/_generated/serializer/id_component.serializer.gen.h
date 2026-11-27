#pragma once

#include "runtime\function\world\components\id_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const IDComponent& instance);

template<>
IDComponent& Serializer::read(const Json& json_context, IDComponent& instance);

} // namespace dodoe


