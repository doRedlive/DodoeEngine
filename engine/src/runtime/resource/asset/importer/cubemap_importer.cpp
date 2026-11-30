// do@Redlive
#include "cubemap_importer.h"

#include "runtime/core/project/project.h"
#include "runtime/resource/file/file_system.h"
#include "runtime/resource/asset/types/cubemap_asset.h"

#include <cmath>
#include <fstream>

namespace dodoe {

    CubemapImporter::RgbePixel CubemapImporter::EncodeRgbe(const Float* rgba) {
        const Float peak = std::max({rgba[0], rgba[1], rgba[2]});
        if (!(peak > 1e-32f)) {
            return {};
        }
        Int32 exponent = 0;
        const Float scale = std::frexp(peak, &exponent) * 256.0f / peak;
        return RgbePixel{
            static_cast<UInt8>(std::clamp(rgba[0] * scale, 0.0f, 255.0f)),
            static_cast<UInt8>(std::clamp(rgba[1] * scale, 0.0f, 255.0f)),
            static_cast<UInt8>(std::clamp(rgba[2] * scale, 0.0f, 255.0f)),
            static_cast<UInt8>(std::clamp(exponent + 128, 0, 255))
        };
    }

    Bool CubemapImporter::WriteHdr(const FsPath& path, UInt32 size, const DynamicArray<Float>& pixels) {
        std::ofstream out(path, std::ios::binary);
        if (!out) {
            return false;
        }
        out << "#?RADIANCE\nFORMAT=32-bit_rle_rgbe\n\n-Y " << size << " +X " << size << '\n';
        DynamicArray<RgbePixel> scanline(size);
        DynamicArray<UInt8> channel(size);
        for (UInt32 y = 0; y < size; ++y) {
            for (UInt32 x = 0; x < size; ++x) {
                const Size_t pixel = (static_cast<Size_t>(y) * size + x) * 4u;
                scanline[x] = EncodeRgbe(pixels.data() + pixel);
            }
            const UInt8 marker[4] = {2, 2, static_cast<UInt8>(size >> 8u), static_cast<UInt8>(size & 0xffu)};
            out.write(reinterpret_cast<const char*>(marker), sizeof(marker));
            for (UInt32 component_index = 0; component_index < 4u; ++component_index) {
                for (UInt32 x = 0; x < size; ++x) {
                    switch (component_index) {
                    case 0: channel[x] = scanline[x].r; break;
                    case 1: channel[x] = scanline[x].g; break;
                    case 2: channel[x] = scanline[x].b; break;
                    default: channel[x] = scanline[x].e; break;
                    }
                }
                UInt32 x = 0;
                while (x < size) {
                    UInt32 run = 1;
                    while (x + run < size && run < 127 && channel[x + run] == channel[x]) {
                        ++run;
                    }
                    if (run >= 4) {
                        const UInt8 packet[2] = {static_cast<UInt8>(128u + run), channel[x]};
                        out.write(reinterpret_cast<const char*>(packet), sizeof(packet));
                        x += run;
                        continue;
                    }
                    const UInt32 start = x;
                    x += run;
                    while (x < size && x - start < 128) {
                        run = 1;
                        while (x + run < size && run < 4 && channel[x + run] == channel[x]) {
                            ++run;
                        }
                        if (run >= 4) {
                            break;
                        }
                        x += run;
                    }
                    const UInt8 count = static_cast<UInt8>(x - start);
                    out.put(static_cast<char>(count));
                    out.write(reinterpret_cast<const char*>(channel.data() + start), count);
                }
            }
        }
        return static_cast<Bool>(out.good());
    }

    void CubemapImporter::TexelDirection(UInt32 face, UInt32 x, UInt32 y, UInt32 size, Float* direction) {
        const Float s = (static_cast<Float>(x) + 0.5f) / static_cast<Float>(size) * 2.0f - 1.0f;
        const Float t = (static_cast<Float>(y) + 0.5f) / static_cast<Float>(size) * 2.0f - 1.0f;
        switch (face) {
        case 0: direction[0] = 1.0f; direction[1] = -t; direction[2] = -s; break;
        case 1: direction[0] = -1.0f; direction[1] = -t; direction[2] = s; break;
        case 2: direction[0] = s; direction[1] = 1.0f; direction[2] = t; break;
        case 3: direction[0] = s; direction[1] = -1.0f; direction[2] = -t; break;
        case 4: direction[0] = s; direction[1] = -t; direction[2] = 1.0f; break;
        default: direction[0] = -s; direction[1] = -t; direction[2] = -1.0f; break;
        }
    }

    void CubemapImporter::SamplePanorama(const TextureBlob& panorama, const Float* direction, Float* rgba) {
        const Float* pixels = static_cast<const Float*>(panorama.pixels);
        const Float u = std::atan2(direction[2], direction[0]) / 6.28318530718f + 0.5f;
        const Float v = std::acos(std::clamp(direction[1], -1.0f, 1.0f)) / 3.14159265359f;
        const Float fx = u * static_cast<Float>(panorama.width) - 0.5f;
        const Float fy = v * static_cast<Float>(panorama.height) - 0.5f;
        const Int32 raw_x = static_cast<Int32>(std::floor(fx));
        const Int32 raw_y = static_cast<Int32>(std::floor(fy));
        const Int32 x0 = (raw_x % panorama.width + panorama.width) % panorama.width;
        const Int32 x1 = (x0 + 1) % panorama.width;
        const Int32 y0 = std::clamp(raw_y, 0, panorama.height - 1);
        const Int32 y1 = std::clamp(raw_y + 1, 0, panorama.height - 1);
        const Float tx = fx - std::floor(fx);
        const Float ty = std::clamp(fy - std::floor(fy), 0.0f, 1.0f);
        for (UInt32 c = 0; c < 4u; ++c) {
            const Float a = pixels[(static_cast<Size_t>(y0) * panorama.width + x0) * 4u + c];
            const Float b = pixels[(static_cast<Size_t>(y0) * panorama.width + x1) * 4u + c];
            const Float d = pixels[(static_cast<Size_t>(y1) * panorama.width + x0) * 4u + c];
            const Float e = pixels[(static_cast<Size_t>(y1) * panorama.width + x1) * 4u + c];
            rgba[c] = (a + (b - a) * tx) + ((d + (e - d) * tx) - (a + (b - a) * tx)) * ty;
        }
    }

    Bool CubemapImporter::BakeFromPanorama(const ImportContext& ctx, const Json& descriptor,
                                           const DynamicArray<FsPath>& face_paths) {
        if (!descriptor["panoramaPath"].is_string()) {
            DO_ERROR("CubemapImporter: '{}': 'panoramaPath' must be a string", ctx.source_path);
            return false;
        }
        const FsPath descriptor_path(ctx.absolute_source_path);
        const FsPath panorama_path = descriptor_path.parent_path() /
            FsPath(descriptor["panoramaPath"].get<String>());
        TextureBlob panorama{};
        panorama.load(String(panorama_path.lexically_normal().generic_string()), false);
        if (!panorama.isValid()) {
            DO_ERROR("CubemapImporter: '{}': failed to load panorama '{}'",
                ctx.source_path, panorama_path.lexically_normal().generic_string());
            return false;
        }
        if (!panorama.is_hdr ||
            std::abs(static_cast<Double>(panorama.width) / static_cast<Double>(panorama.height) - 2.0) > 0.05) {
            DO_ERROR("CubemapImporter: '{}': expected a 2:1 HDR panorama, got {}x{} (hdr={})",
                ctx.source_path, panorama.width, panorama.height, panorama.is_hdr);
            return false;
        }

        const UInt32 face_size = static_cast<UInt32>(std::min(panorama.width / 4, panorama.height / 2));
        if (face_size < 8 || face_size > 32767) {
            DO_ERROR("CubemapImporter: '{}': derived face size {} is out of range [8, 32767]",
                ctx.source_path, face_size);
            return false;
        }
        std::error_code ec;
        static constexpr UInt32 face_flips[6] = {1, 1, 2, 2, 1, 1};
        for (UInt32 face = 0; face < 6u; ++face) {
            const FsPath& face_path = face_paths[face];
            DynamicArray<Float> pixels(static_cast<Size_t>(face_size) * face_size * 4u);
            for (UInt32 y = 0; y < face_size; ++y) {
                for (UInt32 x = 0; x < face_size; ++x) {
                    UInt32 sx = x;
                    UInt32 sy = y;
                    if ((face_flips[face] & 1u) != 0) sx = face_size - 1u - sx;
                    if ((face_flips[face] & 2u) != 0) sy = face_size - 1u - sy;
                    Float direction[3];
                    TexelDirection(face, sx, sy, face_size, direction);
                    const Float length = std::sqrt(direction[0] * direction[0] +
                        direction[1] * direction[1] + direction[2] * direction[2]);
                    for (Float& value : direction) value /= length;
                    const Size_t offset = (static_cast<Size_t>(y) * face_size + x) * 4u;
                    SamplePanorama(panorama, direction, pixels.data() + offset);
                }
            }
            std::filesystem::create_directories(face_path.parent_path(), ec);
            if (ec || !WriteHdr(face_path, face_size, pixels)) {
                DO_ERROR("CubemapImporter: '{}': failed to write cubemap face '{}'",
                    ctx.source_path, face_path.string());
                return false;
            }
        }
        return true;
    }

    Scope<Asset> CubemapImporter::import(const ImportContext& ctx) {
        std::ifstream source(ctx.absolute_source_path);
        if (!source) {
            DO_ERROR("CubemapImporter: cannot open '{}'", ctx.source_path);
            return nullptr;
        }
        Json descriptor;
        try {
            source >> descriptor;
        } catch (const Json::exception& e) {
            DO_ERROR("CubemapImporter: '{}': invalid JSON ({})", ctx.source_path, e.what());
            return nullptr;
        }
        if (!descriptor.is_object()) {
            DO_ERROR("CubemapImporter: '{}': descriptor must be a JSON object", ctx.source_path);
            return nullptr;
        }
        if (!descriptor.contains("facePaths") || !descriptor["facePaths"].is_array() ||
            descriptor["facePaths"].size() != 6) {
            DO_ERROR("CubemapImporter: '{}': 'facePaths' must be an array of exactly 6 paths", ctx.source_path);
            return nullptr;
        }

        const FsPath asset_root = Project::AssetDirectory();
        DynamicArray<FsPath> face_paths;
        face_paths.reserve(6);
        for (UInt32 face = 0; face < 6u; ++face) {
            const auto& entry = descriptor["facePaths"][face];
            if (!entry.is_string() || entry.get<String>().empty()) {
                DO_ERROR("CubemapImporter: '{}': facePaths[{}] must be a non-empty string", ctx.source_path, face);
                return nullptr;
            }
            const FsPath relative_face_path(entry.get<String>());
            face_paths.push_back(relative_face_path.is_absolute()
                ? relative_face_path : (asset_root / relative_face_path).lexically_normal());
        }

        if (descriptor.contains("panoramaPath")) {
            if (!BakeFromPanorama(ctx, descriptor, face_paths)) {
                return nullptr;
            }
        } else {
            Bool all_exist = true;
            for (UInt32 face = 0; face < 6u; ++face) {
                if (!std::filesystem::is_regular_file(face_paths[face])) {
                    DO_ERROR("CubemapImporter: '{}': face file for facePaths[{}] not found: '{}'",
                        ctx.source_path, face, face_paths[face].generic_string());
                    all_exist = false;
                }
            }
            if (!all_exist) {
                return nullptr;
            }
        }

        auto asset = create_scope<CubemapAsset>();
        asset->setName(FileSystem::PathToNameNoExt(ctx.source_path));
        if (!asset->loadFromSource(ctx.absolute_source_path)) {
            DO_ERROR("CubemapImporter: '{}': failed to load descriptor into asset", ctx.source_path);
            return nullptr;
        }
        asset->setLoadState(AssetLoadState::Loaded);
        return asset;
    }

} // namespace dodoe
