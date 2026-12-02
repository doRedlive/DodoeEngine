// do@Redlive

#pragma once

#include "dopch.h"

#include "gfx.h"

namespace dodoe {

    struct GfxPipelineCacheKey {
        GfxPrimitiveType primitive_type{GfxPrimitiveType::TriangleList};
        UInt32 patch_control_points{0};
        GfxInputLayout* input_layout{nullptr};
        GfxShader* vertex_shader{nullptr};
        GfxShader* hull_shader{nullptr};
        GfxShader* domain_shader{nullptr};
        GfxShader* geometry_shader{nullptr};
        GfxShader* pixel_shader{nullptr};
        DynamicArray<GfxBindingLayout*> binding_layouts{};
        GfxRenderState render_state{};
        GfxVariableRateShadingState shading_rate_state{};
        GfxFramebufferInfo framebuffer_info{};

        [[nodiscard]] Bool operator==(const GfxPipelineCacheKey& other) const;
    };

    struct GfxPipelineCacheKeyHash {
        [[nodiscard]] Size_t operator()(const GfxPipelineCacheKey& key) const;
    };

} // dodoe
