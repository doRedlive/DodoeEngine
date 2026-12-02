// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/core/utils/json.h"

namespace dodoe {

    class DODOE_API ProjectSettings {
        Json m_document{};
        FsPath m_file_path{};
    public:
        static ProjectSettings& Self();

        void load(const FsPath& project_directory);
        bool save();

        [[nodiscard]] Json& getSection(const String& name);

    private:
        ProjectSettings();
    };

} // dodoe
