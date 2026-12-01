// do@Redlive
#pragma once

#include "dopch.h"

#include "system.h"
#include "../components.h"

namespace dodoe {

    class CameraRunSystem : public System {
    public:
        ~CameraRunSystem() override;
        [[nodiscard]] SystemAccess getAccess() const override;
        void update(Registry& reg, float dt) override;
    };

} // dodoe
