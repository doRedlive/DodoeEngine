// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/function/render/render_scene/ui_scene_info.h"

namespace dodoe {

    class UIRenderBatch {
    private:
        [[nodiscard]] static Bool IntersectRects(const Rect& lhs, const Rect& rhs, Rect& result);
        static void FitBorders(Float& first, Float& second, Float extent);

        DynamicArray<UISceneInfo> m_infos{};
        DynamicArray<Rect> m_clip_stack{};

    public:
        void addQuad(UISceneInfo info);
        void addNineSlice(UISceneInfo info, const NineSliceMargins& margins);

        void pushClipRect(const Rect& clip);
        void popClipRect() { if (!m_clip_stack.empty()) m_clip_stack.pop_back(); }

        void clear() { m_infos.clear(); m_clip_stack.clear(); }

        [[nodiscard]] const DynamicArray<UISceneInfo>& getInfos() const { return m_infos; }
        [[nodiscard]] Size_t getCount() const { return m_infos.size(); }

        void submit();
    };

} // namespace dodoe
