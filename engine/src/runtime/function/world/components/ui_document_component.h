#pragma once

#include "dopch.h"
#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/object/pptr.h"
#include "runtime/function/ui/ui_document.h"

REFLECTION_TYPE(UIDocumentComponent)

namespace dodoe {

    STRUCT(UIDocumentComponent, WhiteListFields) {
        REFLECTION_BODY(UIDocumentComponent)

        META(Enable)
        PPtr<UIDocument> document{};
    };

} // namespace dodoe
