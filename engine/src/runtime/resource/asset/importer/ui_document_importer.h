// do@Redlive

#pragma once

#include "runtime/resource/asset/importer/asset_importer.h"

namespace dodoe {

    class UIDocumentImporter final : public AssetImporter {
    public:
        [[nodiscard]] const char* getName() const override { return "UIDocumentImporter"; }
        [[nodiscard]] Scope<Asset> import(const ImportContext& ctx) override;
    };

} // namespace dodoe
