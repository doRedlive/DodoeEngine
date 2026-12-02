// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/function/graphics/draw_command_list.h"

namespace dodoe {

    class SubmissionExecutor {
    public:
        [[nodiscard]] static Bool PrepareResources(DrawCommandList& commands, GfxDeviceHandle device);
        static void Replay(DrawCommandList& commands, GfxCommandList& target);
        static Bool PrepareAndReplay(DrawCommandList& commands, GfxDeviceHandle device, GfxCommandList& target);
    };

} // namespace dodoe
