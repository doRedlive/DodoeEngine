#pragma once

#include "runtime\core\application.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const ApplicationSpecification& instance);

template<>
ApplicationSpecification& Serializer::read(const Json& json_context, ApplicationSpecification& instance);

} // namespace dodoe


