#pragma once

#include "runtime\resource\res_type\entity_res.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const EntityRes& instance);

template<>
EntityRes& Serializer::read(const Json& json_context, EntityRes& instance);

} // namespace dodoe


