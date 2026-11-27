#pragma once

#include "runtime\function\world\components\line_renderer_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const LineRendererComponent& instance);

template<>
LineRendererComponent& Serializer::read(const Json& json_context, LineRendererComponent& instance);

} // namespace dodoe


