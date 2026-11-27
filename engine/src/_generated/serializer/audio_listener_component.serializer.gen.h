#pragma once

#include "runtime\function\world\components\audio_listener_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const AudioListenerComponent& instance);

template<>
AudioListenerComponent& Serializer::read(const Json& json_context, AudioListenerComponent& instance);

} // namespace dodoe


