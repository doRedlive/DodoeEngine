// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/core/utils/json.h"

namespace dodoe {

    class DODOE_API ProjectSettings {
    public:
        static ProjectSettings& Self();

        void Load(const FsPath& project_directory);
        bool Save();

        [[nodiscard]] Json& Section(const String& name);

    private:
        ProjectSettings();

        Json m_document{};
        FsPath m_file_path{};
    };

} // dodoe
