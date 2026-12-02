// do@Redlive

#pragma once

#include "dopch.h"

namespace dodoe {

    class DODOE_API TagManager {
    public:
        static constexpr Size_t LayerCount = 32;

    private:
        StaticArray<String, LayerCount> m_layers{};
        DynamicArray<String> m_tags{};
        String m_empty{};

    public:
        static TagManager& Self();

        void load();
        bool save();

        [[nodiscard]] const String& getLayerName(Size_t index) const { return index < 32 ? m_layers[index] : m_empty; }
        void setLayerName(Size_t index, const String& name);
        [[nodiscard]] const DynamicArray<String>& getTags() const { return m_tags; }
        void setTags(DynamicArray<String> tags);

    private:
        TagManager();
    };

} // dodoe
