// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/util.h"
#include "runtime/core/object/pptr.h"
#include "runtime/function/render/pixel2d/tileset.h"
#include <cmath>

REFLECTION_TYPE(TilemapComponent)

namespace dodoe {

    STRUCT(TilemapComponent, WhiteListFields, ScriptBind) {
        REFLECTION_BODY(TilemapComponent)

        META(Enable)
        UInt32 map_width{0};
        META(Enable)
        UInt32 map_height{0};
        META(Enable)
        UInt32 tile_width{16};
        META(Enable)
        UInt32 tile_height{16};

        // Legacy maps use pixel world coordinates. Keep their layout on load.
        META(Enable)
        Float pixels_per_unit{1.0f};

        META(Enable)
        DynamicArray<PPtr<Tileset>> tilesets;
        Bool dirty{true};

        [[nodiscard]] Float getPixelsPerUnit() const {
            return std::isfinite(pixels_per_unit) && pixels_per_unit > 0.0f ? pixels_per_unit : 1.0f;
        }

        [[nodiscard]] Vector2f getCellSize() const {
            return Vector2f(static_cast<Float>(tile_width), static_cast<Float>(tile_height)) / getPixelsPerUnit();
        }

        [[nodiscard]] const Tileset* findTilesetByGid(UInt32 gid) const {
            const Tileset* result = nullptr;
            for (const auto& ref : tilesets) {
                if (const Tileset* tileset = ref.get(); tileset && String(tileset->getObjectTypeName()) == "Tileset" &&
                    gid >= tileset->first_gid &&
                    (!result || tileset->first_gid > result->first_gid)) {
                    result = tileset;
                }
            }
            return result && gid - result->first_gid < result->tile_count ? result : nullptr;
        }
    };

} // dodoe

