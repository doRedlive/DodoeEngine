// do@Redlive

#pragma once

#include "dopch.h"

#include <atomic>
#include <cstdlib>
#include <cstring>

namespace dodoe {

    enum class BaselineDebugView : UInt32 {
        Off = 0,
        SceneColor,
        TaaOutput,
        ToneMap,
        GBufferA,
        GBufferB,
        GBufferC,
        GBufferD,
        Velocity,
        Depth,
        ShadowMap,
        ExposureState,
    };

    inline BaselineDebugView ParseBaselineDebugView(const char* name) {
        struct Entry {
            const char* name;
            BaselineDebugView view;
        };
        static constexpr Entry kEntries[] = {
            {"SceneColor", BaselineDebugView::SceneColor},
            {"TaaOutput", BaselineDebugView::TaaOutput},
            {"ToneMap", BaselineDebugView::ToneMap},
            {"GBufferA", BaselineDebugView::GBufferA},
            {"GBufferB", BaselineDebugView::GBufferB},
            {"GBufferC", BaselineDebugView::GBufferC},
            {"GBufferD", BaselineDebugView::GBufferD},
            {"Velocity", BaselineDebugView::Velocity},
            {"Depth", BaselineDebugView::Depth},
            {"ShadowMap", BaselineDebugView::ShadowMap},
            {"ExposureState", BaselineDebugView::ExposureState},
        };
        if (name) {
            for (const auto& entry : kEntries) {
                if (std::strcmp(entry.name, name) == 0) {
                    return entry.view;
                }
            }
        }
        return BaselineDebugView::Off;
    }

    inline std::atomic<UInt32>& BaselineDebugViewSlot() {
        static std::atomic<UInt32> view{static_cast<UInt32>(
            ParseBaselineDebugView(std::getenv("DODOE_BASELINE_DEBUG_VIEW")))};
        return view;
    }

    inline void SetBaselineDebugView(BaselineDebugView view) {
        BaselineDebugViewSlot().store(static_cast<UInt32>(view), std::memory_order_relaxed);
    }

    inline BaselineDebugView GetBaselineDebugView() {
        return static_cast<BaselineDebugView>(BaselineDebugViewSlot().load(std::memory_order_relaxed));
    }

} // namespace dodoe
