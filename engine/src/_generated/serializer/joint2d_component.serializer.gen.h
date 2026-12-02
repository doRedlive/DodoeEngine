#pragma once

#include "runtime\function\world\components\joint2d_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const DistanceJoint2DComponent& instance);

template<>
DistanceJoint2DComponent& Serializer::read(const Json& json_context, DistanceJoint2DComponent& instance);
template<>
Json Serializer::write(const FixedJoint2DComponent& instance);

template<>
FixedJoint2DComponent& Serializer::read(const Json& json_context, FixedJoint2DComponent& instance);
template<>
Json Serializer::write(const RevoluteJoint2DComponent& instance);

template<>
RevoluteJoint2DComponent& Serializer::read(const Json& json_context, RevoluteJoint2DComponent& instance);
template<>
Json Serializer::write(const SliderJoint2DComponent& instance);

template<>
SliderJoint2DComponent& Serializer::read(const Json& json_context, SliderJoint2DComponent& instance);
template<>
Json Serializer::write(const WheelJoint2DComponent& instance);

template<>
WheelJoint2DComponent& Serializer::read(const Json& json_context, WheelJoint2DComponent& instance);

} // namespace dodoe


