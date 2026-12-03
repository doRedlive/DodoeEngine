// do@Redlive
#pragma once

#include "runtime/core/math/math.h"
#include "runtime/function/render/render_scene/sprite_scene_info.h"
#include "runtime/function/world/components/tilemap/tile_layer_component.h"
#include "runtime/function/world/components/tilemap/tilemap_component.h"

#include <algorithm>
#include <cmath>

namespace dodoe::tile_render {

    // Layer offsets are pixels in the engine's Y-up coordinate system.
    inline Matrix4f GridTransform(const TilemapComponent& map, const TileLayerComponent& layer,
                                  const Matrix4f& layer_world) {
        return Math::Translate(layer_world, Vector3f(
            static_cast<Float>(layer.offset_x) / map.getPixelsPerUnit(),
            static_cast<Float>(layer.offset_y) / map.getPixelsPerUnit(), 0.0f));
    }

    inline Bool BuildInstance(const TilemapComponent& map, const TileLayerComponent& layer,
                              const Tileset& tileset, UInt32 gid, UInt32 x, UInt32 y,
                              Int32 texture_width, Int32 texture_height,
                              const Matrix4f& layer_world, SpriteInstance& out) {
        const UInt32 tile_id = TileIdOfGid(gid);
        if (tile_id == 0 || tile_id < tileset.first_gid ||
            tile_id - tileset.first_gid >= tileset.tile_count || tileset.columns == 0 ||
            tileset.tile_width == 0 || tileset.tile_height == 0 ||
            map.tile_width == 0 || map.tile_height == 0 ||
            texture_width <= 0 || texture_height <= 0) return false;

        const UInt32 local_id = tile_id - tileset.first_gid;
        const UInt64 px = tileset.margin + static_cast<UInt64>(local_id % tileset.columns) *
            (static_cast<UInt64>(tileset.tile_width) + tileset.spacing);
        const UInt64 py = tileset.margin + static_cast<UInt64>(local_id / tileset.columns) *
            (static_cast<UInt64>(tileset.tile_height) + tileset.spacing);
        if (px + tileset.tile_width > static_cast<UInt64>(texture_width) ||
            py + tileset.tile_height > static_cast<UInt64>(texture_height)) return false;

        out = SpriteInstance{};
        if (gid & kTileFlipHorizontal) out.flags |= kSpriteFlagFlipX;
        if (gid & kTileFlipVertical) out.flags |= kSpriteFlagFlipY;
        const Bool diagonal = (gid & kTileFlipDiagonal) != 0;
        if (diagonal) out.flags |= kSpriteFlagFlipDiagonal;

        const Float ppu = map.getPixelsPerUnit();
        const Vector2f size = Vector2f(
            static_cast<Float>(diagonal ? tileset.tile_height : tileset.tile_width),
            static_cast<Float>(diagonal ? tileset.tile_width : tileset.tile_height)) / ppu;
        const Vector2f cell_origin = Vector2f(static_cast<Float>(x), static_cast<Float>(y)) * map.getCellSize();
        // Orthogonal Tiled layers anchor images at the bottom-left of a cell.
        const Matrix4f grid_world = GridTransform(map, layer, layer_world);
        const Vector3f center = Vector3f(grid_world * Vector4f(cell_origin + size * 0.5f, 0.0f, 1.0f));
        const Vector2f axis_x = Vector2f(layer_world[0]) * size.x;
        const Vector2f axis_y = Vector2f(layer_world[1]) * size.y;
        const Float sx = glm::length(axis_x);
        if (!std::isfinite(sx) || sx <= 1e-8f) return false;
        const Vector2f direction = axis_x / sx;

        out.position_x = center.x;
        out.position_y = center.y;
        out.position_z = center.z;
        out.scale_x = sx;
        out.scale_y = direction.x * axis_y.y - direction.y * axis_y.x;
        out.rotation = -std::atan2(direction.y, direction.x);
        // Preserve shear from a rotated child under a non-uniformly scaled parent.
        out.shape_param = glm::dot(direction, axis_y);
        if (std::abs(out.shape_param) > 1e-6f) out.flags |= kSpriteFlagShear;

        out.uv_min_x = static_cast<Float>(px) / texture_width;
        out.uv_max_x = static_cast<Float>(px + tileset.tile_width) / texture_width;
        out.uv_min_y = 1.0f - static_cast<Float>(py + tileset.tile_height) / texture_height;
        out.uv_max_y = 1.0f - static_cast<Float>(py) / texture_height;
        const Float opacity = std::isfinite(layer.opacity) ? layer.opacity : 0.0f;
        out.color = Color::to_rgba32(1.0f, 1.0f, 1.0f, std::clamp(opacity, 0.0f, 1.0f));
        out.sorting_key = MakeSpriteSortingKey(layer.sorting_layer, layer.order_in_layer);
        return true;
    }

    inline Vector3f InstanceExtents(const SpriteInstance& instance) {
        const Float c = std::cos(instance.rotation);
        const Float s = std::sin(instance.rotation);
        const Float shear = (instance.flags & kSpriteFlagShear) ? instance.shape_param : 0.0f;
        return Vector3f(
            (std::abs(c * instance.scale_x) + std::abs(c * shear + s * instance.scale_y)) * 0.5f,
            (std::abs(s * instance.scale_x) + std::abs(-s * shear + c * instance.scale_y)) * 0.5f,
            0.01f);
    }

} // namespace dodoe::tile_render
