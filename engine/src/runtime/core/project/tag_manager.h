// do@Redlive

#pragma once

#include "dopch.h"

#include <array>

namespace dodoe {

    class DODOE_API TagManager {
    public:
        static TagManager& Self();

        void Load();
        bool Save();

        [[nodiscard]] const String& LayerName(std::size_t index) const { return index < 32 ? m_layers[index] : m_empty; }
        void SetLayerName(std::size_t index, const String& name);
        [[nodiscard]] const DynamicArray<String>& Tags() const { return m_tags; }
        void SetTags(DynamicArray<String> tags);

        static constexpr std::size_t LayerCount = 32;

    private:
        TagManager();

        std::array<String, LayerCount> m_layers{};
        DynamicArray<String> m_tags{};
        String m_empty{};
    };

} // dodoe
