#pragma once

#include "runtime\function\world\components\mesh_renderer_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const MeshRendererComponent& instance);

template<>
MeshRendererComponent& Serializer::read(const Json& json_context, MeshRendererComponent& instance);

} // namespace dodoe


