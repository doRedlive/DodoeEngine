#pragma once

#include "runtime\resource\asset\types\material_asset.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const MaterialAsset& instance);

template<>
MaterialAsset& Serializer::read(const Json& json_context, MaterialAsset& instance);

} // namespace dodoe


