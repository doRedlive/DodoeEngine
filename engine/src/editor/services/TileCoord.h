// do@Redlive
#pragma once
#include "dopch.h"

#include "runtime/core/math/math.h"

namespace dodoe {
    struct TilemapComponent;
    struct TileLayerComponent;
    class Entity;
}

namespace cakery {

class TileCoord {
public:
    static dodoe::Matrix4f gridToWorld(dodoe::Entity tilemap, dodoe::Entity layer);
    static bool worldToCell(const dodoe::TilemapComponent& tm,
                            const dodoe::Matrix4f& mapWorld,
                            const dodoe::Vector3f& worldPos,
                            int& outX, int& outY,
                            const dodoe::TileLayerComponent* layer = nullptr);

    static dodoe::Vector3f cellToWorld(const dodoe::TilemapComponent& tm,
                                        const dodoe::Matrix4f& mapWorld,
                                        int x, int y);
};

} // namespace cakery
