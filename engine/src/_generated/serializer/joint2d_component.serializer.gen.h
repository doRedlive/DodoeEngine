#pragma once

#include "runtime\function\world\components\joint2d_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const DistanceJoint2dComponent& instance);

template<>
DistanceJoint2dComponent& Serializer::read(const Json& json_context, DistanceJoint2dComponent& instance);
template<>
Json Serializer::write(const RevoluteJoint2dComponent& instance);

template<>
RevoluteJoint2dComponent& Serializer::read(const Json& json_context, RevoluteJoint2dComponent& instance);

} // namespace dodoe


