#pragma once

#include "runtime\function\world\components\tag_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const TagComponent& instance);

template<>
TagComponent& Serializer::read(const Json& json_context, TagComponent& instance);

} // namespace dodoe


