#pragma once

#include "runtime\function\world\components\bone_attachment_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const BoneAttachmentComponent& instance);

template<>
BoneAttachmentComponent& Serializer::read(const Json& json_context, BoneAttachmentComponent& instance);

} // namespace dodoe


