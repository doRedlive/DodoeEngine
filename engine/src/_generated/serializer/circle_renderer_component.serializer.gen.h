#pragma once

#include "runtime\function\world\components\circle_renderer_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const CircleRendererComponent& instance);

template<>
CircleRendererComponent& Serializer::read(const Json& json_context, CircleRendererComponent& instance);

} // namespace dodoe


