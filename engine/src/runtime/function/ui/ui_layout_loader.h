// do@Redlive

#pragma once

#include "dopch.h"

#include "ui_element.h"
#include "runtime/core/utils/json.h"

namespace dodoe {

    class UIPresetManager;
    class Texture2D;

    class UILayoutLoader {
    public:
        [[nodiscard]] static Scope<UIElement> LoadFromJson(const Json& json);
        [[nodiscard]] static Scope<UIElement> LoadFromJson(const Json& json, UIPresetManager* preset_manager);
        [[nodiscard]] static Scope<UIElement> LoadFromFile(const String& filePath);
        [[nodiscard]] static Scope<UIElement> LoadFromFile(const String& filePath, UIPresetManager* preset_manager);

    private:
        [[nodiscard]] static const Json* findProperty(const Json& node, const char* key, const char* legacy_key = nullptr);
        [[nodiscard]] static Texture2D* loadTextureAsset(const Json& reference);
        [[nodiscard]] static Scope<UIElement> ParseElement(const Json& node, UIPresetManager* preset_manager);
        [[nodiscard]] static Scope<UIElement> CreateElementByType(const String& type);
    };

} // namespace dodoe
