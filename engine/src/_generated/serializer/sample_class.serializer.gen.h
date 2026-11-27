#pragma once

#include "runtime\core\meta\sample\sample_class.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const SampleClass& instance);

template<>
SampleClass& Serializer::read(const Json& json_context, SampleClass& instance);

} // namespace dodoe


