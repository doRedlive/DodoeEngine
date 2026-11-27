#pragma once

#include "runtime\function\world\components\audio_source_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const AudioSourceComponent& instance);

template<>
AudioSourceComponent& Serializer::read(const Json& json_context, AudioSourceComponent& instance);

} // namespace dodoe


