#pragma once

#include "runtime\function\world\components\active_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const ActiveComponent& instance);

template<>
ActiveComponent& Serializer::read(const Json& json_context, ActiveComponent& instance);

} // namespace dodoe


