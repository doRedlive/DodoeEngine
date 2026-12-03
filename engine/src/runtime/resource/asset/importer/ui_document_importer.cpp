// do@Redlive

#include "ui_document_importer.h"

#include "runtime/resource/asset/types/ui_document_asset.h"
#include "runtime/resource/file/file_system.h"

namespace dodoe {

    Scope<Asset> UIDocumentImporter::import(const ImportContext& ctx) {
        auto document = create_scope<UIDocumentAsset>();
        document->setName(FileSystem::PathToNameNoExt(ctx.source_path));
        if (!document->loadFromSource(ctx.absolute_source_path)) {
            return nullptr;
        }
        document->setLoadState(AssetLoadState::Loaded);
        return document;
    }

} // namespace dodoe
