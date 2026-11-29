// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/function/render/shader/shader_library.h"

namespace dodoe::baseline {

    inline GfxShaderHandle FindShader(const ShaderLibrary* library, const char* name) {
        if (!library) {
            return {};
        }
        const auto* shader = library->findShader(name);
        return shader ? *shader : GfxShaderHandle{};
    }

} // namespace dodoe::baseline
