// do@Redlive

#include "ui_render_batch.h"
#include "runtime/function/render/render_command_queue.h"
#include "runtime/function/render/texture/texture.h"
#include <algorithm>

namespace dodoe {

    Bool UIRenderBatch::IntersectRects(const Rect& lhs, const Rect& rhs, Rect& result) {
        const Float left = std::max(lhs.pos.x, rhs.pos.x);
        const Float top = std::max(lhs.pos.y, rhs.pos.y);
        const Float right = std::min(lhs.pos.x + lhs.size.x, rhs.pos.x + rhs.size.x);
        const Float bottom = std::min(lhs.pos.y + lhs.size.y, rhs.pos.y + rhs.size.y);
        if (right <= left || bottom <= top) return false;
        result = Rect(left, top, right - left, bottom - top);
        return true;
    }

    void UIRenderBatch::FitBorders(Float& first, Float& second, Float extent) {
        first = std::max(first, 0.0f);
        second = std::max(second, 0.0f);
        const Float total = first + second;
        if (total > extent && total > 0.0f) {
            const Float scale = extent / total;
            first *= scale;
            second *= scale;
        }
    }

    void UIRenderBatch::addQuad(UISceneInfo info) {
        const Rect original(info.getPosition(), info.getSize());
        if (original.size.x <= 0.0f || original.size.y <= 0.0f) return;

        if (!m_clip_stack.empty()) {
            Rect visible;
            if (!IntersectRects(original, m_clip_stack.back(), visible)) return;

            const Vector2f uv_min = info.getUVMin();
            const Vector2f uv_max = info.getUVMax();
            const Float left = (visible.pos.x - original.pos.x) / original.size.x;
            const Float top = (visible.pos.y - original.pos.y) / original.size.y;
            const Float right = (visible.pos.x + visible.size.x - original.pos.x) / original.size.x;
            const Float bottom = (visible.pos.y + visible.size.y - original.pos.y) / original.size.y;
            info.setUV(
                {uv_min.x + (uv_max.x - uv_min.x) * left, uv_min.y + (uv_max.y - uv_min.y) * top},
                {uv_min.x + (uv_max.x - uv_min.x) * right, uv_min.y + (uv_max.y - uv_min.y) * bottom});
            info.setPosition(visible.pos);
            info.setSize(visible.size);
        }
        m_infos.push_back(std::move(info));
    }

    void UIRenderBatch::pushClipRect(const Rect& clip) {
        if (m_clip_stack.empty()) {
            m_clip_stack.push_back(clip);
            return;
        }
        Rect intersection;
        m_clip_stack.push_back(IntersectRects(m_clip_stack.back(), clip, intersection) ? intersection : Rect{});
    }

    void UIRenderBatch::addNineSlice(UISceneInfo info, const NineSliceMargins& margins) {
        const Float width = info.getSize().x;
        const Float height = info.getSize().y;
        const Float uv_width = info.getUVMax().x - info.getUVMin().x;
        const Float uv_height = info.getUVMax().y - info.getUVMin().y;
        Texture2D* texture = info.getTexture().get();
        if (!texture || width <= 0.0f || height <= 0.0f || uv_width <= 0.0f || uv_height <= 0.0f ||
            texture->getWidth() <= 0 || texture->getHeight() <= 0) {
            addQuad(std::move(info));
            return;
        }

        Float source_left = std::max(margins.left, 0.0f) / static_cast<Float>(texture->getWidth());
        Float source_right = std::max(margins.right, 0.0f) / static_cast<Float>(texture->getWidth());
        Float source_top = std::max(margins.top, 0.0f) / static_cast<Float>(texture->getHeight());
        Float source_bottom = std::max(margins.bottom, 0.0f) / static_cast<Float>(texture->getHeight());
        FitBorders(source_left, source_right, uv_width);
        FitBorders(source_top, source_bottom, uv_height);

        Float target_left = std::max(margins.left, 0.0f);
        Float target_right = std::max(margins.right, 0.0f);
        Float target_top = std::max(margins.top, 0.0f);
        Float target_bottom = std::max(margins.bottom, 0.0f);
        FitBorders(target_left, target_right, width);
        FitBorders(target_top, target_bottom, height);

        const Float x[4] = {info.getPosition().x, info.getPosition().x + target_left,
                            info.getPosition().x + width - target_right, info.getPosition().x + width};
        const Float y[4] = {info.getPosition().y, info.getPosition().y + target_top,
                            info.getPosition().y + height - target_bottom, info.getPosition().y + height};
        const Float u[4] = {info.getUVMin().x, info.getUVMin().x + source_left,
                            info.getUVMax().x - source_right, info.getUVMax().x};
        const Float v[4] = {info.getUVMin().y, info.getUVMin().y + source_top,
                            info.getUVMax().y - source_bottom, info.getUVMax().y};

        for (Size_t row = 0; row < 3; ++row) {
            for (Size_t column = 0; column < 3; ++column) {
                UISceneInfo slice = info;
                slice.setPosition({x[column], y[row]});
                slice.setSize({x[column + 1] - x[column], y[row + 1] - y[row]});
                slice.setUV({u[column], v[row]}, {u[column + 1], v[row + 1]});
                addQuad(std::move(slice));
            }
        }
    }

    void UIRenderBatch::submit() {
        std::stable_sort(m_infos.begin(), m_infos.end(),
            [](const UISceneInfo& a, const UISceneInfo& b) {
                return a.getDepth() < b.getDepth();
            });
        RenderCommandQueue::SubmitUI(std::move(m_infos));
        m_infos.clear();
    }

} // namespace dodoe
