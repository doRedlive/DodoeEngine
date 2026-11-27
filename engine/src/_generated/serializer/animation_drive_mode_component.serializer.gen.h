#pragma once

#include "runtime\function\world\components\animation_drive_mode_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const AnimationDriveModeComponent& instance);

template<>
AnimationDriveModeComponent& Serializer::read(const Json& json_context, AnimationDriveModeComponent& instance);

} // namespace dodoe


