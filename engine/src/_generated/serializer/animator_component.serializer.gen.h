#pragma once

#include "runtime\function\world\components\animator_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const AnimatorComponent& instance);

template<>
AnimatorComponent& Serializer::read(const Json& json_context, AnimatorComponent& instance);

} // namespace dodoe


