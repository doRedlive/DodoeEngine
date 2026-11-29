// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/function/graphics/gfx.h"

#include "baseline_pass.h"

namespace dodoe {

    struct MaterialInstance;

    class BaselineMaterialBindings {
    public:
        void initialize(const BaselinePassContext& context);
        void shutdown();

        [[nodiscard]] const GfxBindingLayoutHandle& getLayout() const { return m_layout; }

        [[nodiscard]] cutie::BindingSetHandle getBindingSet(const MaterialInstance* instance, cutie::ITexture* fallback);

    private:
        struct Entry {
            UInt64 revision{0};
            cutie::BindingSetHandle set{};
        };

        GfxDeviceHandle m_device{};
        GfxSamplerHandle m_sampler{};
        GfxBindingLayoutHandle m_layout{};
        UnorderedMap<const MaterialInstance*, Entry> m_sets{};
    };

} // namespace dodoe
