#pragma once

#include "runtime\resource\asset\types\anim2d_clip_asset.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const Anim2DClipAsset& instance);

template<>
Anim2DClipAsset& Serializer::read(const Json& json_context, Anim2DClipAsset& instance);

} // namespace dodoe


