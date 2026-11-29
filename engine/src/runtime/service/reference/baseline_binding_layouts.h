// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/function/graphics/gfx.h"

#include "runtime/function/render/shader/shader_parameter.h"

namespace dodoe {

    class BaselinePassLayoutBuilder {
    public:
        BaselinePassLayoutBuilder& constantBuffer(UInt32 slot) {
            m_desc.addItem(GfxBindingLayoutItem::VolatileConstantBuffer(slot));
            return *this;
        }

        BaselinePassLayoutBuilder& texture(UInt32 slot) {
            m_desc.addItem(GfxBindingLayoutItem::Texture_SRV(slot));
            return *this;
        }

        BaselinePassLayoutBuilder& sampler(UInt32 slot) {
            m_desc.addItem(GfxBindingLayoutItem::Sampler(slot));
            return *this;
        }

        BaselinePassLayoutBuilder& visibility(GfxShaderType value) {
            m_desc.setVisibility(value);
            return *this;
        }

        BaselinePassLayoutBuilder& parameterSet(ShaderParameterSet set) {
            m_desc.setRegisterSpaceIsDescriptorSet(true);
            m_desc.setRegisterSpace(static_cast<UInt32>(set));
            return *this;
        }

        [[nodiscard]] GfxBindingLayoutDesc build() const { return m_desc; }

    private:
        GfxBindingLayoutDesc m_desc{GfxBindingLayoutDesc()
            .setVisibility(GfxShaderType::Pixel)
            .setRegisterSpaceIsDescriptorSet(true)
            .setRegisterSpace(static_cast<UInt32>(ShaderParameterSet::Pass))};
    };

} // namespace dodoe
