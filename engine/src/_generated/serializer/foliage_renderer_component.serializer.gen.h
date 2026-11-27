#pragma once

#include "runtime\function\world\components\foliage_renderer_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const FoliageRendererInstance& instance);

template<>
FoliageRendererInstance& Serializer::read(const Json& json_context, FoliageRendererInstance& instance);
template<>
Json Serializer::write(const FoliageRendererComponent& instance);

template<>
FoliageRendererComponent& Serializer::read(const Json& json_context, FoliageRendererComponent& instance);

} // namespace dodoe


