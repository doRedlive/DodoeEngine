// do@Redlive

#pragma once

#include "dopch.h"

#include "baseline_pass.h"
#include "baseline_common.h"

namespace dodoe {

    class BaselineSceneTextures;

    struct BaselineTemporalState {
        Matrix4f previous_unjittered_view_projection{1.0f};
        Matrix4f current_unjittered_view_projection{1.0f};
        Bool has_previous_view{false};
        Bool camera_cut{false};
        Bool history_reset{false};

        void beginFrame(const Matrix4f& unjittered_view_projection, Bool targets_recreated,
                        Bool temporal_aa_active, Bool temporal_aa_was_active) {
            camera_cut = has_previous_view &&
                baseline::DetectCameraCut(previous_unjittered_view_projection, unjittered_view_projection);
            history_reset = targets_recreated || camera_cut || (temporal_aa_active && !temporal_aa_was_active);
            current_unjittered_view_projection = unjittered_view_projection;
            has_previous_view = true;
        }

        void endFrame() {
            previous_unjittered_view_projection = current_unjittered_view_projection;
        }

        void reset() {
            previous_unjittered_view_projection = Matrix4f(1.0f);
            current_unjittered_view_projection = Matrix4f(1.0f);
            has_previous_view = false;
            camera_cut = false;
            history_reset = true;
        }
    };

    struct BaselineFrameContext : BaselinePassContext {
        BaselineSceneTextures* textures{nullptr};
        BaselineTemporalState temporal{};
        Vector2i extent{0, 0};
        Float delta_seconds{0.0f};
    };

} // namespace dodoe
