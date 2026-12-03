// do@Redlive

#include "ui_document_asset.h"

namespace dodoe {

    Bool UIDocumentAsset::loadFromSource(const String& absolute_source_path) {
        std::ifstream file(absolute_source_path.c_str());
        if (!file.is_open()) {
            return false;
        }

        try {
            file >> m_document;
        } catch (const Json::exception&) {
            return false;
        }

        if (!m_document.is_object() || !m_document.contains("root")) {
            m_document = Json{};
            return false;
        }

        m_meta.source_path = absolute_source_path;
        return true;
    }

} // namespace dodoe
