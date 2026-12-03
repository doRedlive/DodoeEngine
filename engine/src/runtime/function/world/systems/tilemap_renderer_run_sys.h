// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/function/world/systems/system.h"
#include "runtime/function/world/components.h"
#include <chrono>

namespace dodoe {

    class TilemapRendererRunSystem : public System {
        UnorderedSet<UUID> m_submitted_chunks{};
        UnorderedMap<UUID, UInt64> m_chunk_signatures{};
        UnorderedMap<UUID, std::chrono::steady_clock::time_point> m_resource_retry_after{};

    public:
        ~TilemapRendererRunSystem() override;

        [[nodiscard]] SystemAccess getAccess() const override;
        void update(Registry& reg, float dt) override;

    private:
        void syncTilemap(Entity entity, UnorderedSet<UUID>& active_chunks);
        void pruneRemovedChunks(const UnorderedSet<UUID>& active_chunks);
        static UUID MakeChunkUuid(UUID tilemap_uuid, UUID layer_uuid, UInt32 chunk_x, UInt32 chunk_y);
    };

} // dodoe
