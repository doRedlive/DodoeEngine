#pragma once

#include "runtime\function\world\components\rect_renderer_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const RectRendererComponent& instance);

template<>
RectRendererComponent& Serializer::read(const Json& json_context, RectRendererComponent& instance);

} // namespace dodoe


