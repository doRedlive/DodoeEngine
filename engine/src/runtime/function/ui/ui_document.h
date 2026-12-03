// do@Redlive

#pragma once

#include "dopch.h"
#include "runtime/core/object/object.h"
#include "runtime/core/utils/json.h"

namespace dodoe {

    class DODOE_API UIDocument final : public Object {
        Json m_document{};

    public:
        UIDocument() = default;
        explicit UIDocument(const ObjectID& id)
            : Object(id) {}

        [[nodiscard]] const char* getObjectTypeName() const override { return "UIDocument"; }
        [[nodiscard]] const Json& getDocument() const { return m_document; }
        void setDocument(const Json& document) { m_document = document; }
    };

} // namespace dodoe
