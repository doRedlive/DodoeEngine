// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/core/context/system_context.h"
#include "runtime/core/debug/debugger.h"
#include "runtime/function/world/entity.h"

#include "editor_selection.h"

#include <atomic>

#if defined(DODOE_DEBUG_ENABLED) && defined(DODOE_IMGUI_ENABLED)

namespace dodoe {

    class DebugImGui {
    public:
        static void RegisterDebugPanel();
        static void UnregisterDebugPanel();

        // Entity currently selected in the debug hierarchy panel (invalid when nothing is selected).
        static Entity GetSelectedEntity() { return EditorSelection::Primary(); }

        static void RequestViewportPick(Int32 x, Int32 y);
        static Bool ConsumePickRequest(Int32& out_x, Int32& out_y);
        static void SubmitPickResult(UInt64 entity_uuid);
        static Bool ConsumePickResult(UInt64& out_entity_uuid);

    private:
        static void OnImGuiRender();

        static void ApplyPickedEntity(UInt64 entity_uuid);

        static void RenderDebuggerPanel();
        static void RenderToolActions();

        static Bool s_registered;
        static std::atomic<Int32> s_pick_x;
        static std::atomic<Int32> s_pick_y;
        static std::atomic<UInt32> s_pick_requested;
        static std::atomic<UInt64> s_pick_result;
        static std::atomic<UInt32> s_pick_result_valid;
    };

} // dodoe

#endif//DODOE_DEBUG_ENABLED && DODOE_IMGUI_ENABLED
