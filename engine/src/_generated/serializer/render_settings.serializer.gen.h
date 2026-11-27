#pragma once

#include "runtime\function\render\render_settings.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const RenderSettingsInitInfo& instance);

template<>
RenderSettingsInitInfo& Serializer::read(const Json& json_context, RenderSettingsInitInfo& instance);

} // namespace dodoe


