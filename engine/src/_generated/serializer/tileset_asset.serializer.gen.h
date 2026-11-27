#pragma once

#include "runtime\resource\asset\types\tileset_asset.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const TilesetAsset& instance);

template<>
TilesetAsset& Serializer::read(const Json& json_context, TilesetAsset& instance);

} // namespace dodoe


