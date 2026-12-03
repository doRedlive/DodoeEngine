#pragma once

#include "runtime\function\world\components\ui_document_component.h"

#include "runtime/core/meta/serializer/serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const UIDocumentComponent& instance);

template<>
UIDocumentComponent& Serializer::read(const Json& json_context, UIDocumentComponent& instance);

} // namespace dodoe


