#pragma once

#include "runtime\function\world\components\light_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const DirectionalLightComponent& instance);

template<>
DirectionalLightComponent& Serializer::read(const Json& json_context, DirectionalLightComponent& instance);
template<>
Json Serializer::write(const PointLightComponent& instance);

template<>
PointLightComponent& Serializer::read(const Json& json_context, PointLightComponent& instance);
template<>
Json Serializer::write(const SpotLightComponent& instance);

template<>
SpotLightComponent& Serializer::read(const Json& json_context, SpotLightComponent& instance);

} // namespace dodoe


