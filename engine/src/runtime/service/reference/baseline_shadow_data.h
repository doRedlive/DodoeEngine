// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/function/graphics/gfx.h"
#include "runtime/function/render/render_pipeline/shadow/shadow_system.h"
#include "runtime/function/render/render_scene/render_id.h"

namespace dodoe {

    struct BaselineShadowResult {
        RenderId light_id{};
        GfxTextureHandle shadow_map{};
        StaticArray<Matrix4f, kShadowCascadeCount> cascade_view_projections{
            Matrix4f(1.0f), Matrix4f(1.0f), Matrix4f(1.0f), Matrix4f(1.0f)};
        Vector4f cascade_split_depths{0.0f};
        Vector4f shadow_params{0.0025f, 0.0f, 0.0f, 2.0f};
        Bool has_shadow{false};
    };

} // namespace dodoe
