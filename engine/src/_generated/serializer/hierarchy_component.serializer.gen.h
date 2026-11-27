#pragma once

#include "runtime\function\world\components\hierarchy_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const HierarchyComponent& instance);

template<>
HierarchyComponent& Serializer::read(const Json& json_context, HierarchyComponent& instance);

} // namespace dodoe


