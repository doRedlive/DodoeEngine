// do@Redlive

#include "project_settings.h"

#include <fstream>

namespace dodoe {

    ProjectSettings& ProjectSettings::Self() {
        static ProjectSettings settings;
        return settings;
    }

    ProjectSettings::ProjectSettings() {
        m_document = Json::object();
    }

    void ProjectSettings::load(const FsPath& project_directory) {
        m_file_path = project_directory / "ProjectSettings" / "ProjectSettings.json";
        m_document = Json::object();

        if (!std::filesystem::exists(m_file_path)) {
            return;
        }

        try {
            std::ifstream fin(m_file_path);
            if (!fin.is_open()) {
                return;
            }
            fin >> m_document;
        } catch (const Json::exception& e) {
            DO_ERROR("Failed to parse ProjectSettings.json {}: {}", m_file_path.string(), e.what());
            m_document = Json::object();
        }

        if (!m_document.is_object()) {
            m_document = Json::object();
        }
    }

    bool ProjectSettings::save() {
        if (m_file_path.empty()) {
            DO_ERROR("ProjectSettings::Save called before Load");
            return false;
        }

        std::error_code ec;
        std::filesystem::create_directories(m_file_path.parent_path(), ec);

        std::ofstream fout(m_file_path);
        if (!fout.is_open()) {
            DO_ERROR("Failed to open ProjectSettings.json for writing: {}", m_file_path.string());
            return false;
        }
        fout << m_document.dump(4);
        return true;
    }

    Json& ProjectSettings::getSection(const String& name) {
        Json& section = m_document[name];
        if (!section.is_object()) {
            section = Json::object();
        }
        return section;
    }

} // dodoe
