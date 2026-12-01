// do@Redlive

#pragma once

#include "dopch.h"

#include "system.h"
#include "../components.h"

namespace dodoe {

    class SkyLightRunSystem : public System {
        UnorderedSet<UUID> m_submitted{};

    public:
        ~SkyLightRunSystem() override;
        [[nodiscard]] SystemAccess getAccess() const override;
        void update(Registry& reg, float dt) override;

    private:
        bool syncSkyLight(Entity entity);
        void pruneRemoved(const UnorderedSet<UUID>& active);
        bool loadCubemap(TextureCubemap* cubemap);
    };

} // dodoe
