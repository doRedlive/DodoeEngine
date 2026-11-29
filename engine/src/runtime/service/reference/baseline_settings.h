// do@Redlive

#pragma once

#include "dopch.h"

namespace dodoe {

    enum class BaselineAntialiasingMode : UInt32 {
        None = 0,
        TAA,
    };

    struct BaselineSettings {
        BaselineAntialiasingMode antialiasing{BaselineAntialiasingMode::TAA};
        Bool auto_exposure{true};
        Float exposure_compensation{0.0f};
        Float exposure_min_ev{-10.0f};
        Float exposure_max_ev{20.0f};
        Float exposure_speed_up{3.0f};
        Float exposure_speed_down{1.0f};
        Float contact_shadow_length{0.25f};
        Float contact_shadow_thickness{0.05f};
        UInt32 contact_shadow_steps{8};

        [[nodiscard]] Bool IsTaaEnabled() const { return antialiasing == BaselineAntialiasingMode::TAA; }
    };

    inline BaselineSettings& GetBaselineSettings() {
        static BaselineSettings settings;
        return settings;
    }

} // namespace dodoe
