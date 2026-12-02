#pragma once

#include "system.h"

namespace dodoe {

    struct TransformComponent;

    class TransformUpdateRunSystem final : public System {
    public:
        ~TransformUpdateRunSystem() override;

        void update(Registry& reg, float dt) override;
        [[nodiscard]] SystemAccess getAccess() const override;

    private:
        static constexpr Size_t kMaxHierarchyDepth = 256;

        UInt32 m_world_revision{0};
        UInt32 m_debug_frame{0};
        bool m_initialized{false};

        static Matrix4f buildLocalMatrix(const TransformComponent& transform);
        void updateRoot(Registry& reg, Entity root);
        void validateCache(Registry& reg);
    };

} // namespace dodoe
