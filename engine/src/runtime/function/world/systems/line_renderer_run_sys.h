// do@Redlive

#pragma once

#include "dopch.h"

#include "system.h"
#include "runtime/function/world/entity.h"
#include "runtime/function/world/components.h"

namespace dodoe {

    class LineRendererRunSystem : public System {
        UnorderedSet<UUID> m_submitted{};
        UnorderedMap<UUID, UInt32> m_transform_revisions{};

    public:
        ~LineRendererRunSystem() override;

        [[nodiscard]] SystemAccess getAccess() const override;
        void update(Registry& reg, Float dt) override;

    private:
        Bool syncLine(Entity entity);
        void pruneRemoved(const UnorderedSet<UUID>& active);
        Bool needsSync(Entity entity) const;
        Matrix4f buildWorldMatrix(const TransformComponent& transform, const LineRendererComponent& line) const;
    };

} // dodoe
