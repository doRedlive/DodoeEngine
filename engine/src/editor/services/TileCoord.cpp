// do@Redlive

#include "dopch.h"

#include "TileCoord.h"

#include "runtime/function/world/components/tilemap/tilemap_component.h"
#include "runtime/function/render/pixel2d/tile_render_geometry.h"
#include "runtime/function/world/entity.h"
#include "runtime/function/world/components/transform_component.h"
#include <cmath>

namespace cakery {

dodoe::Matrix4f TileCoord::gridToWorld(dodoe::Entity tilemap, dodoe::Entity layer)
{
    const auto& map = tilemap.getComponent<dodoe::TilemapComponent>();
    const dodoe::Matrix4f world = tilemap.hasComponent<dodoe::TransformComponent>()
        ? tilemap.getComponent<dodoe::TransformComponent>().world_matrix : dodoe::Matrix4f(1.0f);
    if (!layer.valid() || !layer.hasComponent<dodoe::TileLayerComponent>()) return world;
    const auto& layerWorld = layer.hasComponent<dodoe::TransformComponent>()
        ? layer.getComponent<dodoe::TransformComponent>().world_matrix : world;
    return dodoe::tile_render::GridTransform(map, layer.getComponent<dodoe::TileLayerComponent>(), layerWorld);
}

bool TileCoord::worldToCell(const dodoe::TilemapComponent& tm,
                             const dodoe::Matrix4f& mapWorld,
                             const dodoe::Vector3f& worldPos,
                             int& outX, int& outY, const dodoe::TileLayerComponent* layer)
{
    if (tm.tile_width == 0 || tm.tile_height == 0 || std::abs(glm::determinant(mapWorld)) < 1e-8f) return false;
    dodoe::Vector3f localPos = dodoe::Vector3f(glm::inverse(mapWorld) * dodoe::Vector4f(worldPos, 1.0f));

    const auto cellSize = tm.getCellSize();
    const float cellX = localPos.x / cellSize.x;
    const float cellY = localPos.y / cellSize.y;
    const auto width = layer ? layer->layer_width : tm.map_width;
    const auto height = layer ? layer->layer_height : tm.map_height;
    if (!std::isfinite(cellX) || !std::isfinite(cellY) || cellX < 0.0f || cellY < 0.0f ||
        cellX >= width || cellY >= height) return false;

    outX = static_cast<int>(std::floor(cellX));
    outY = static_cast<int>(std::floor(cellY));

    if (outX < 0 || outY < 0 ||
        static_cast<dodoe::UInt32>(outX) >= width ||
        static_cast<dodoe::UInt32>(outY) >= height) {
        return false;
    }

    return true;
}

dodoe::Vector3f TileCoord::cellToWorld(const dodoe::TilemapComponent& tm,
                                        const dodoe::Matrix4f& mapWorld,
                                        int x, int y)
{
    const auto cellSize = tm.getCellSize();
    dodoe::Vector3f localPos{
        (static_cast<float>(x) + 0.5f) * cellSize.x,
        (static_cast<float>(y) + 0.5f) * cellSize.y,
        0.0f
    };

    return dodoe::Vector3f(mapWorld * dodoe::Vector4f(localPos, 1.0f));
}

} // namespace cakery
