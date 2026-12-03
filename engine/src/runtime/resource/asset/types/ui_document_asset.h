// do@Redlive

#pragma once

#include "dopch.h"
#include "runtime/resource/asset/asset.h"
#include "runtime/core/utils/json.h"

namespace dodoe {

    class UIDocumentAsset final : public Asset {
        Json m_document{};

    public:
        static constexpr AssetType kStaticType = AssetType::UIDocument;

        UIDocumentAsset() { m_meta.type = AssetType::UIDocument; }

        [[nodiscard]] Bool loadFromSource(const String& absolute_source_path) override;
        void unloadRuntime() override { m_document = Json{}; }
        [[nodiscard]] Bool isReadOnly() const override { return true; }
        [[nodiscard]] const Json& getDocument() const { return m_document; }
    };

} // namespace dodoe
