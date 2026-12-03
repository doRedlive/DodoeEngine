// do@Redlive

#include "ui_label.h"
#include "ui_render_batch.h"
#include "runtime/core/utils/util.h"
#include <algorithm>

namespace dodoe {

    const char* UILabel::getGlyphPattern(UInt8 character) {
        if (character >= 'a' && character <= 'z') character -= 'a' - 'A';
        switch (character) {
        case 'A': return "01110" "10001" "10001" "11111" "10001" "10001" "10001";
        case 'B': return "11110" "10001" "10001" "11110" "10001" "10001" "11110";
        case 'C': return "01111" "10000" "10000" "10000" "10000" "10000" "01111";
        case 'D': return "11110" "10001" "10001" "10001" "10001" "10001" "11110";
        case 'E': return "11111" "10000" "10000" "11110" "10000" "10000" "11111";
        case 'F': return "11111" "10000" "10000" "11110" "10000" "10000" "10000";
        case 'G': return "01111" "10000" "10000" "10111" "10001" "10001" "01111";
        case 'H': return "10001" "10001" "10001" "11111" "10001" "10001" "10001";
        case 'I': return "11111" "00100" "00100" "00100" "00100" "00100" "11111";
        case 'J': return "00111" "00010" "00010" "00010" "10010" "10010" "01100";
        case 'K': return "10001" "10010" "10100" "11000" "10100" "10010" "10001";
        case 'L': return "10000" "10000" "10000" "10000" "10000" "10000" "11111";
        case 'M': return "10001" "11011" "10101" "10101" "10001" "10001" "10001";
        case 'N': return "10001" "11001" "10101" "10011" "10001" "10001" "10001";
        case 'O': return "01110" "10001" "10001" "10001" "10001" "10001" "01110";
        case 'P': return "11110" "10001" "10001" "11110" "10000" "10000" "10000";
        case 'Q': return "01110" "10001" "10001" "10001" "10101" "10010" "01101";
        case 'R': return "11110" "10001" "10001" "11110" "10100" "10010" "10001";
        case 'S': return "01111" "10000" "10000" "01110" "00001" "00001" "11110";
        case 'T': return "11111" "00100" "00100" "00100" "00100" "00100" "00100";
        case 'U': return "10001" "10001" "10001" "10001" "10001" "10001" "01110";
        case 'V': return "10001" "10001" "10001" "10001" "10001" "01010" "00100";
        case 'W': return "10001" "10001" "10001" "10101" "10101" "10101" "01010";
        case 'X': return "10001" "10001" "01010" "00100" "01010" "10001" "10001";
        case 'Y': return "10001" "10001" "01010" "00100" "00100" "00100" "00100";
        case 'Z': return "11111" "00001" "00010" "00100" "01000" "10000" "11111";
        case '0': return "01110" "10001" "10011" "10101" "11001" "10001" "01110";
        case '1': return "00100" "01100" "00100" "00100" "00100" "00100" "01110";
        case '2': return "01110" "10001" "00001" "00010" "00100" "01000" "11111";
        case '3': return "11110" "00001" "00001" "01110" "00001" "00001" "11110";
        case '4': return "00010" "00110" "01010" "10010" "11111" "00010" "00010";
        case '5': return "11111" "10000" "10000" "11110" "00001" "00001" "11110";
        case '6': return "01110" "10000" "10000" "11110" "10001" "10001" "01110";
        case '7': return "11111" "00001" "00010" "00100" "01000" "01000" "01000";
        case '8': return "01110" "10001" "10001" "01110" "10001" "10001" "01110";
        case '9': return "01110" "10001" "10001" "01111" "00001" "00001" "01110";
        case ':': return "00000" "00100" "00100" "00000" "00100" "00100" "00000";
        case '.': return "00000" "00000" "00000" "00000" "00000" "00110" "00110";
        case ',': return "00000" "00000" "00000" "00000" "00110" "00100" "01000";
        case '!': return "00100" "00100" "00100" "00100" "00100" "00000" "00100";
        case '?': return "01110" "10001" "00001" "00010" "00100" "00000" "00100";
        case '-': return "00000" "00000" "00000" "11111" "00000" "00000" "00000";
        case '+': return "00000" "00100" "00100" "11111" "00100" "00100" "00000";
        case '/': return "00001" "00010" "00010" "00100" "01000" "01000" "10000";
        case '%': return "11001" "11010" "00100" "01000" "10110" "00110" "00000";
        case '_': return "00000" "00000" "00000" "00000" "00000" "00000" "11111";
        case ' ': return "00000" "00000" "00000" "00000" "00000" "00000" "00000";
        default: return "01110" "10001" "00001" "00010" "00100" "00000" "00100";
        }
    }

    void UILabel::onLayout() {
        if (m_text.empty()) return;

        const Vector2f size = getSize();
        if (size.x != 0.0f || size.y != 0.0f) return;

        const Float pixel_size = static_cast<Float>(std::max(m_font_size, 1)) / 7.0f;
        const Float advance = pixel_size * 6.0f;
        const Float line_height = static_cast<Float>(std::max(m_font_size, 1)) * std::max(m_line_spacing, 0.1f);
        Float line_width = 0.0f;
        Float max_line_width = 0.0f;
        Size_t line_count = 1;
        for (const char value : m_text) {
            if (value == '\n') {
                max_line_width = std::max(max_line_width, line_width);
                line_width = 0.0f;
                ++line_count;
            } else if (value != '\r') {
                line_width += value == '\t' ? advance * 4.0f : advance;
            }
        }
        max_line_width = std::max(max_line_width, line_width);
        const Float measured_height = static_cast<Float>(std::max(m_font_size, 1)) +
            static_cast<Float>(line_count - 1) * line_height;
        setSize({max_line_width, measured_height});
    }

    void UILabel::onCollectRenderData(UIRenderBatch& batch) {
        if (!isVisible() || m_text.empty()) return;

        const Rect screen_rect = getScreenRect();
        const Float glyph_size = static_cast<Float>(std::max(m_font_size, 1)) / 7.0f;
        const Float advance = glyph_size * 6.0f;
        const Float line_height = static_cast<Float>(std::max(m_font_size, 1)) * std::max(m_line_spacing, 0.1f);
        const UInt32 color = getColor().to_rgba32();

        DynamicArray<String> lines;
        Size_t line_start = 0;
        for (Size_t i = 0; i <= m_text.size(); ++i) {
            if (i == m_text.size() || m_text[i] == '\n') {
                lines.emplace_back(m_text.substr(line_start, i - line_start));
                line_start = i + 1;
            }
        }
        if (lines.empty()) lines.emplace_back();

        Float block_height = static_cast<Float>(std::max(m_font_size, 1)) +
            static_cast<Float>(lines.size() - 1) * line_height;
        Float top = screen_rect.pos.y;
        if (m_alignment == TextAnchor::MiddleCenter || m_alignment == TextAnchor::MiddleLeft ||
            m_alignment == TextAnchor::MiddleRight) {
            top += (screen_rect.size.y - block_height) * 0.5f;
        } else if (m_alignment == TextAnchor::LowerCenter || m_alignment == TextAnchor::LowerLeft ||
                   m_alignment == TextAnchor::LowerRight) {
            top += screen_rect.size.y - block_height;
        }

        for (Size_t line_index = 0; line_index < lines.size(); ++line_index) {
            const String& line = lines[line_index];
            Float line_width = 0.0f;
            for (const char value : line) {
                if (value != '\r') line_width += value == '\t' ? advance * 4.0f : advance;
            }

            Float left = screen_rect.pos.x;
            if (m_alignment == TextAnchor::UpperCenter || m_alignment == TextAnchor::MiddleCenter ||
                m_alignment == TextAnchor::LowerCenter) {
                left += (screen_rect.size.x - line_width) * 0.5f;
            } else if (m_alignment == TextAnchor::UpperRight || m_alignment == TextAnchor::MiddleRight ||
                       m_alignment == TextAnchor::LowerRight) {
                left += screen_rect.size.x - line_width;
            }

            const Float line_top = top + static_cast<Float>(line_index) * line_height;
            Float cursor_x = left;
            for (const char value : line) {
                if (value == '\r') continue;
                if (value == '\t') {
                    cursor_x += advance * 4.0f;
                    continue;
                }

                const char* pattern = getGlyphPattern(static_cast<UInt8>(value));
                for (Size_t row = 0; row < 7; ++row) {
                    Size_t column = 0;
                    while (column < 5) {
                        while (column < 5 && pattern[row * 5 + column] != '1') ++column;
                        const Size_t run_start = column;
                        while (column < 5 && pattern[row * 5 + column] == '1') ++column;
                        if (run_start == column) continue;

                        UISceneInfo info;
                        info.setPosition({cursor_x + static_cast<Float>(run_start) * glyph_size,
                                          line_top + static_cast<Float>(row) * glyph_size});
                        info.setSize({static_cast<Float>(column - run_start) * glyph_size, glyph_size});
                        info.setColor(color);
                        info.setDepth(getDepth());
                        batch.addQuad(std::move(info));
                    }
                }
                cursor_x += advance;
            }
        }

        UIElement::onCollectRenderData(batch);
    }

} // namespace dodoe
