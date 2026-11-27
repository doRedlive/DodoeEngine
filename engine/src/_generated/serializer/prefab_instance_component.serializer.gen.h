#pragma once

#include "runtime\function\world\components\prefab_instance_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const PrefabInstanceComponent& instance);

template<>
PrefabInstanceComponent& Serializer::read(const Json& json_context, PrefabInstanceComponent& instance);

} // namespace dodoe


