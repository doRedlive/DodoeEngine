#include <gtest/gtest.h>

#include "runtime/function/render/pixel2d/tile_render_geometry.h"
#include "_generated/serializer/tilemap_component.serializer.gen.h"
#include "_generated/serializer/tile_layer_component.serializer.gen.h"

#include <limits>

namespace dodoe {
namespace {
    class TileGeometryTest : public ::testing::Test {
    protected:
        TilemapComponent map;
        TileLayerComponent layer;
        Tileset tileset;
        SpriteInstance instance;

        void SetUp() override {
            map.map_width = 35;
            map.map_height = 25;
            tileset.columns = 4;
            tileset.tile_count = 8;
        }

        bool build(UInt32 gid = 1, UInt32 x = 0, UInt32 y = 0,
                   const Matrix4f& world = Matrix4f(1.0f)) {
            return tile_render::BuildInstance(map, layer, tileset, gid, x, y, 64, 32, world, instance);
        }
    };

    TEST_F(TileGeometryTest, FirstCellUsesItsCenterAndMapWorldTransform) {
        ASSERT_TRUE(build(1, 0, 0, Math::Translate(Matrix4f(1.0f), Vector3f(560, 0, 2))));
        EXPECT_FLOAT_EQ(instance.position_x, 568.0f);
        EXPECT_FLOAT_EQ(instance.position_y, 8.0f);
        EXPECT_FLOAT_EQ(instance.position_z, 2.0f);
        EXPECT_FLOAT_EQ(instance.scale_x, 16.0f);
    }

    TEST_F(TileGeometryTest, PixelDensityAppliesToCellImageAndSignedOffsets) {
        map.pixels_per_unit = 16;
        layer.offset_x = -16;
        layer.offset_y = -32;
        ASSERT_TRUE(build());
        EXPECT_FLOAT_EQ(instance.position_x, -0.5f);
        EXPECT_FLOAT_EQ(instance.position_y, -1.5f);
        EXPECT_FLOAT_EQ(instance.scale_x, 1.0f);
        EXPECT_FLOAT_EQ(instance.scale_y, 1.0f);
        ASSERT_TRUE(build(1, 2, 3));
        EXPECT_FLOAT_EQ(instance.position_x, 1.5f);
        EXPECT_FLOAT_EQ(instance.position_y, 1.5f);
    }

    TEST_F(TileGeometryTest, TopLeftAtlasRowsConvertToUploadedTextureCoordinates) {
        ASSERT_TRUE(build(1));
        EXPECT_FLOAT_EQ(instance.uv_min_x, 0.0f);
        EXPECT_FLOAT_EQ(instance.uv_max_x, 0.25f);
        EXPECT_FLOAT_EQ(instance.uv_min_y, 0.5f);
        EXPECT_FLOAT_EQ(instance.uv_max_y, 1.0f);
        ASSERT_TRUE(build(5));
        EXPECT_FLOAT_EQ(instance.uv_min_y, 0.0f);
        EXPECT_FLOAT_EQ(instance.uv_max_y, 0.5f);
    }

    TEST_F(TileGeometryTest, MarginAndSpacingSelectOnlyTheRequestedCell) {
        tileset.columns = 2;
        tileset.tile_count = 4;
        tileset.margin = 2;
        tileset.spacing = 1;
        ASSERT_TRUE(tile_render::BuildInstance(map, layer, tileset, 4, 0, 0, 37, 37, Matrix4f(1), instance));
        EXPECT_FLOAT_EQ(instance.uv_min_x, 19.0f / 37.0f);
        EXPECT_FLOAT_EQ(instance.uv_max_x, 35.0f / 37.0f);
        EXPECT_NEAR(instance.uv_min_y, 2.0f / 37.0f, 1e-6f);
        EXPECT_NEAR(instance.uv_max_y, 18.0f / 37.0f, 1e-6f);
    }

    TEST_F(TileGeometryTest, LargeImagesKeepTheirSizeAndBottomLeftAnchor) {
        tileset.tile_width = 32;
        tileset.tile_height = 48;
        tileset.columns = tileset.tile_count = 1;
        ASSERT_TRUE(tile_render::BuildInstance(map, layer, tileset, 1, 1, 2, 32, 48, Matrix4f(1), instance));
        EXPECT_FLOAT_EQ(instance.scale_x, 32);
        EXPECT_FLOAT_EQ(instance.scale_y, 48);
        EXPECT_FLOAT_EQ(instance.position_x, 32);
        EXPECT_FLOAT_EQ(instance.position_y, 56);
        const auto extent = tile_render::InstanceExtents(instance);
        EXPECT_FLOAT_EQ(extent.x, 16);
        EXPECT_FLOAT_EQ(extent.y, 24);
        ASSERT_TRUE(tile_render::BuildInstance(map, layer, tileset, 1 | kTileFlipDiagonal,
                                             1, 2, 32, 48, Matrix4f(1), instance));
        EXPECT_FLOAT_EQ(instance.scale_x, 48);
        EXPECT_FLOAT_EQ(instance.scale_y, 32);
        EXPECT_FLOAT_EQ(instance.position_x, 40);
        EXPECT_FLOAT_EQ(instance.position_y, 48);
    }

    TEST_F(TileGeometryTest, AllEightFlipCombinationsStayWithinTheSameAtlasRegion) {
        for (UInt32 mask = 0; mask < 8; ++mask) {
            const UInt32 gid = 2 | ((mask & 1) ? kTileFlipHorizontal : 0) |
                ((mask & 2) ? kTileFlipVertical : 0) | ((mask & 4) ? kTileFlipDiagonal : 0);
            ASSERT_TRUE(build(gid));
            EXPECT_FLOAT_EQ(instance.uv_min_x, 0.25f);
            EXPECT_FLOAT_EQ(instance.uv_max_x, 0.5f);
            EXPECT_FLOAT_EQ(instance.uv_min_y, 0.5f);
            EXPECT_FLOAT_EQ(instance.uv_max_y, 1.0f);
            EXPECT_EQ((instance.flags & kSpriteFlagFlipX) != 0, (mask & 1) != 0);
            EXPECT_EQ((instance.flags & kSpriteFlagFlipY) != 0, (mask & 2) != 0);
            EXPECT_EQ((instance.flags & kSpriteFlagFlipDiagonal) != 0, (mask & 4) != 0);
        }
        EXPECT_EQ(TileIdOfGid(0xF0000002u), 2u);
    }

    TEST_F(TileGeometryTest, InvalidTileIdsAndAtlasRegionsDoNotProduceInstances) {
        EXPECT_FALSE(build(0));
        EXPECT_FALSE(build(9));
        tileset.tile_count = 7;
        EXPECT_FALSE(build(8)); // The last row is only partially populated.
        tileset.margin = 64;
        EXPECT_FALSE(build(1));
        tileset.margin = 0;
        map.tile_width = 0;
        EXPECT_FALSE(build(1));
    }

    TEST_F(TileGeometryTest, AffineCornersAndBoundsAgreeWithWorldTransform) {
        Matrix4f world = Math::Translate(Matrix4f(1), Vector3f(560, -12, 3));
        world = Math::Scale(world, Vector3f(-2, 3, 1));
        world = Math::Rotate(world, Math::Radians(30.0f), Vector3f(0, 0, 1));
        ASSERT_TRUE(build(1, 2, 3, world));
        const Vector3f extent = tile_render::InstanceExtents(instance);
        const Float c = std::cos(instance.rotation), s = std::sin(instance.rotation);
        for (Float x : {-0.5f, 0.5f}) {
            for (Float y : {-0.5f, 0.5f}) {
                const Vector3f expected = Vector3f(world * Vector4f(40 + x * 16, 56 + y * 16, 0, 1));
                const Float lx = x * instance.scale_x + y * instance.shape_param;
                const Float ly = y * instance.scale_y;
                const Vector2f actual(c * lx + s * ly + instance.position_x,
                                     -s * lx + c * ly + instance.position_y);
                EXPECT_NEAR(actual.x, expected.x, 1e-4f);
                EXPECT_NEAR(actual.y, expected.y, 1e-4f);
                EXPECT_LE(std::abs(actual.x - instance.position_x), extent.x + 1e-4f);
                EXPECT_LE(std::abs(actual.y - instance.position_y), extent.y + 1e-4f);
            }
        }
    }

    TEST_F(TileGeometryTest, OpacityAndSharedSortingAreApplied) {
        layer.opacity = 0.5f;
        ASSERT_TRUE(build());
        EXPECT_EQ(instance.color & 255u, 128u);
        EXPECT_LT(instance.sorting_key, MakeSpriteSortingKey(0, 0));
        layer.sorting_layer = 1;
        ASSERT_TRUE(build());
        EXPECT_GT(instance.sorting_key, MakeSpriteSortingKey(0, 32767));
    }

    TEST_F(TileGeometryTest, LegacySerializationDefaultsAndNewFieldsRoundTrip) {
        Serializer::read(Json{{"tile_width", 16}, {"tile_height", 16}}, map);
        EXPECT_FLOAT_EQ(map.getPixelsPerUnit(), 1);
        map.pixels_per_unit = 16;
        TilemapComponent restored;
        Serializer::read(Serializer::write(map), restored);
        EXPECT_FLOAT_EQ(restored.getCellSize().x, 1);
        layer.sorting_layer = 2;
        layer.order_in_layer = -7;
        TileLayerComponent restored_layer;
        Serializer::read(Serializer::write(layer), restored_layer);
        EXPECT_EQ(restored_layer.sorting_layer, 2);
        EXPECT_EQ(restored_layer.order_in_layer, -7);
        map.pixels_per_unit = std::numeric_limits<Float>::quiet_NaN();
        EXPECT_FLOAT_EQ(map.getPixelsPerUnit(), 1);
    }

    TEST_F(TileGeometryTest, SparseLayerStorageCanBeReadPaintedAndResized) {
        layer.layer_width = layer.layer_height = 2;
        EXPECT_EQ(layer.getTile(1, 1), 0u);
        EXPECT_TRUE(layer.setTile(1, 1, 7));
        layer.resize(3, 3);
        EXPECT_EQ(layer.getTile(1, 1), 7u);
        EXPECT_EQ(layer.getTile(2, 2), 0u);
    }

    TEST_F(TileGeometryTest, GidLookupDoesNotDependOnTilesetArrayOrder) {
        Tileset low(ObjectID{UUID(10001u), 0});
        Tileset high(ObjectID{UUID(10002u), 0});
        low.first_gid = 1;
        low.tile_count = 4;
        high.first_gid = 10;
        high.tile_count = 3;
        map.tilesets = {PPtr<Tileset>(&high), PPtr<Tileset>(&low)};
        EXPECT_EQ(map.findTilesetByGid(2), &low);
        EXPECT_EQ(map.findTilesetByGid(10), &high);
        EXPECT_EQ(map.findTilesetByGid(5), nullptr);
        EXPECT_EQ(map.findTilesetByGid(13), nullptr);
    }
}
} // namespace dodoe
