// do@Redlive

#pragma once

#include "dopch.h"

#include "system.h"
#include "runtime/function/world/entity.h"
#include "runtime/function/world/components.h"

namespace dodoe {

    class SpriteRendererRunSystem : public System {
        UnorderedSet<UUID> m_submitted_sprites{};
        UnorderedMap<UUID, UInt32> m_transform_revisions{};
        UnorderedMap<UUID, UInt32> m_sorting_keys{};
        UnorderedMap<UUID, Float> m_depths{};

    public:
        ~SpriteRendererRunSystem() override;

        [[nodiscard]] SystemAccess getAccess() const override;

        void update(Registry& reg, float dt) override;

    private:
        bool syncSpriteRenderer(Entity entity);
        void pruneRemovedSprites(const UnorderedSet<UUID>& active_sprites);
        bool needsSync(Entity entity) const;
        Vector2f computeSpriteNaturalSize(const Sprite* sprite) const;
    };

} // dodoe
