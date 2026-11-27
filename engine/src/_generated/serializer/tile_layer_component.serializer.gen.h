#pragma once

#include "runtime\function\world\components\tilemap\tile_layer_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const TileLayerComponent& instance);

template<>
TileLayerComponent& Serializer::read(const Json& json_context, TileLayerComponent& instance);

} // namespace dodoe


