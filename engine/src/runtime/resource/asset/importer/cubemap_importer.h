// do@Redlive
#pragma once

#include "runtime/resource/asset/importer/asset_importer.h"
#include "runtime/resource/parser/texture_blob.h"

namespace dodoe {

    class CubemapImporter final : public AssetImporter {
        struct RgbePixel {
            UInt8 r{0};
            UInt8 g{0};
            UInt8 b{0};
            UInt8 e{0};
        };

        static RgbePixel EncodeRgbe(const Float* rgba);
        static Bool WriteHdr(const FsPath& path, UInt32 size, const DynamicArray<Float>& pixels);
        static void TexelDirection(UInt32 face, UInt32 x, UInt32 y, UInt32 size, Float* direction);
        static void SamplePanorama(const TextureBlob& panorama, const Float* direction, Float* rgba);
        static Bool BakeFromPanorama(const ImportContext& ctx, const Json& descriptor,
                                     const DynamicArray<FsPath>& face_paths);

    public:
        [[nodiscard]] const char* getName() const override { return "CubemapImporter"; }
        Scope<Asset> import(const ImportContext& ctx) override;
    };

} // namespace dodoe
