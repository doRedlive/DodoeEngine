#pragma once

#include "runtime\function\world\components\tilemap\tilemap_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const TilemapComponent& instance);

template<>
TilemapComponent& Serializer::read(const Json& json_context, TilemapComponent& instance);

} // namespace dodoe


