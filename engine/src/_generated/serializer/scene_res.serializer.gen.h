#pragma once

#include "runtime\resource\res_type\scene_res.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const SceneRes& instance);

template<>
SceneRes& Serializer::read(const Json& json_context, SceneRes& instance);

} // namespace dodoe


