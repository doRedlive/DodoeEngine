#include <gtest/gtest.h>
#include "services/TileCoord.h"
#include "runtime/function/render/pixel2d/tile_render_geometry.h"

TEST(TileCoord, TransformedGridRoundTripsThroughCellCenters) {
    dodoe::TilemapComponent map;
    map.map_width = 35;
    map.map_height = 25;
    map.pixels_per_unit = 16;
    dodoe::TileLayerComponent layer;
    layer.offset_x = -16;
    layer.offset_y = -32;
    auto world = dodoe::Math::Translate(dodoe::Matrix4f(1), dodoe::Vector3f(560, 20, 2));
    world = dodoe::Math::Rotate(world, dodoe::Math::Radians(30.0f), dodoe::Vector3f(0, 0, 1));
    world = dodoe::Math::Scale(world, dodoe::Vector3f(-2, 3, 1));
    const auto grid = dodoe::tile_render::GridTransform(map, layer, world);
    int x = -1, y = -1;
    const auto point = cakery::TileCoord::cellToWorld(map, grid, 12, 9);
    ASSERT_TRUE(cakery::TileCoord::worldToCell(map, grid, point, x, y));
    EXPECT_EQ(x, 12);
    EXPECT_EQ(y, 9);
    const auto outside = cakery::TileCoord::cellToWorld(map, grid, -1, 0);
    EXPECT_FALSE(cakery::TileCoord::worldToCell(map, grid, outside, x, y));
}

TEST(TileCoord, RejectsSingularTransformsAndUsesLayerDimensions) {
    dodoe::TilemapComponent map;
    map.map_width = map.map_height = 1;
    dodoe::TileLayerComponent layer;
    layer.layer_width = layer.layer_height = 2;
    int x, y;
    EXPECT_FALSE(cakery::TileCoord::worldToCell(map, dodoe::Matrix4f(0), dodoe::Vector3f(8, 8, 0), x, y));
    EXPECT_TRUE(cakery::TileCoord::worldToCell(map, dodoe::Matrix4f(1), dodoe::Vector3f(24, 24, 0), x, y, &layer));
    EXPECT_EQ(x, 1);
    EXPECT_EQ(y, 1);
}
