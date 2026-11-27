#pragma once

#include "runtime\function\world\components\sky_light_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const SkyLightComponent& instance);

template<>
SkyLightComponent& Serializer::read(const Json& json_context, SkyLightComponent& instance);

} // namespace dodoe


