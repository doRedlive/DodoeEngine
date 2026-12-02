// do@Redlive

#include "tag_manager.h"

#include "runtime/core/project/project_settings.h"


namespace dodoe {

    namespace {
        constexpr std::array<const char*, 6> kDefaultLayers = {
            "Default", "TransparentFX", "Ignore Raycast", "", "Water", "UI"
        };

        constexpr std::array<const char*, 7> kDefaultTags = {
            "Untagged", "Respawn", "Finish", "EditorOnly", "MainCamera", "Player", "GameController"
        };
    }

    TagManager& TagManager::Self() {
        static TagManager manager;
        return manager;
    }

    TagManager::TagManager() {
        for (Size_t i = 0; i < LayerCount; ++i) {
            m_layers[i] = (i < kDefaultLayers.size()) ? String{kDefaultLayers[i]} : String{};
        }
        for (const char* tag : kDefaultTags) {
            m_tags.push_back(String{tag});
        }
    }

    void TagManager::load() {
        for (Size_t i = 0; i < LayerCount; ++i) {
            m_layers[i] = (i < kDefaultLayers.size()) ? String{kDefaultLayers[i]} : String{};
        }
        m_tags.clear();
        for (const char* tag : kDefaultTags) {
            m_tags.push_back(String{tag});
        }

        const Json& section = ProjectSettings::Self().getSection("TagManager");

        if (section.contains("layers") && section["layers"].is_array()) {
            const auto& layers = section["layers"];
            const Size_t count = std::min(layers.size(), LayerCount);
            for (Size_t i = 0; i < count; ++i) {
                if (layers[i].is_string()) {
                    m_layers[i] = layers[i].get<String>();
                }
            }
        }

        if (section.contains("tags") && section["tags"].is_array()) {
            m_tags.clear();
            for (const auto& tag : section["tags"]) {
                if (tag.is_string()) {
                    m_tags.push_back(tag.get<String>());
                }
            }
        }
    }

    bool TagManager::save() {
        Json& section = ProjectSettings::Self().getSection("TagManager");

        Json layers = Json::array();
        for (const auto& layer : m_layers) {
            layers.push_back(layer);
        }
        section["layers"] = layers;

        Json tags = Json::array();
        for (const auto& tag : m_tags) {
            tags.push_back(tag);
        }
        section["tags"] = tags;

        return ProjectSettings::Self().save();
    }

    void TagManager::setLayerName(Size_t index, const String& name) {
        if (index >= LayerCount) {
            return;
        }
        m_layers[index] = name;
    }

    void TagManager::setTags(DynamicArray<String> tags) {
        m_tags = std::move(tags);
    }

} // dodoe
