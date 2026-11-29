// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/function/graphics/gfx.h"

namespace dodoe {

    class ShaderLibrary;
    class SharedRenderService;

    struct BaselinePassContext {
        GfxDeviceHandle device{};
        GfxCommandListHandle command_list{};
        const ShaderLibrary* shader_library{nullptr};
        SharedRenderService* shared_render_service{nullptr};
        GfxSamplerHandle sampler{};
    };

    class BaselineRenderPass {
    public:
        virtual ~BaselineRenderPass() = default;

        virtual Bool initialize(const BaselinePassContext& context) = 0;
        virtual void shutdown() = 0;
    };

} // namespace dodoe
