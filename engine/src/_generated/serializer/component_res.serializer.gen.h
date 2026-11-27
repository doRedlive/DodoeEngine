#pragma once

#include "runtime\resource\res_type\component_res.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const ComponentRes& instance);

template<>
ComponentRes& Serializer::read(const Json& json_context, ComponentRes& instance);

} // namespace dodoe


