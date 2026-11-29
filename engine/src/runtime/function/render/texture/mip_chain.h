// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/core/math/math.h"

#include <cstring>

namespace dodoe::mipgen {

    inline Float SrgbToLinearChannel(Float c) {
        return c <= 0.04045f ? c / 12.92f : Math::Pow((c + 0.055f) / 1.055f, 2.4f);
    }

    inline Float LinearToSrgbChannel(Float c) {
        c = Math::Max(c, 0.0f);
        return c <= 0.0031308f ? c * 12.92f : 1.055f * Math::Pow(c, 1.0f / 2.4f) - 0.055f;
    }

    inline void DecodeToLinearRgba(const UByte* src, bool is_hdr, Size_t pixel_count, DynamicArray<Float>& out_rgba) {
        out_rgba.resize(pixel_count * 4u);
        if (is_hdr) {
            const Float* floats = reinterpret_cast<const Float*>(src);
            for (Size_t i = 0; i < pixel_count * 4u; ++i) {
                out_rgba[i] = floats[i];
            }
            return;
        }
        for (Size_t i = 0; i < pixel_count; ++i) {
            out_rgba[i * 4u + 0u] = SrgbToLinearChannel(static_cast<Float>(src[i * 4u + 0u]) / 255.0f);
            out_rgba[i * 4u + 1u] = SrgbToLinearChannel(static_cast<Float>(src[i * 4u + 1u]) / 255.0f);
            out_rgba[i * 4u + 2u] = SrgbToLinearChannel(static_cast<Float>(src[i * 4u + 2u]) / 255.0f);
            out_rgba[i * 4u + 3u] = static_cast<Float>(src[i * 4u + 3u]) / 255.0f;
        }
    }

    inline void SampleLinearRgba(const DynamicArray<Float>& rgba, UInt32 width, UInt32 height,
                                 UInt32 x, UInt32 y, Float* out_rgba) {
        const UInt32 x0 = Math::Min(x, width - 1u);
        const UInt32 y0 = Math::Min(y, height - 1u);
        const Size_t index = (static_cast<Size_t>(y0) * width + x0) * 4u;
        for (UInt32 c = 0; c < 4u; ++c) {
            out_rgba[c] = rgba[index + c];
        }
    }

    inline void BuildMipChain(const UByte* base_pixels, bool is_hdr,
                              UInt32 width, UInt32 height,
                              DynamicArray<DynamicArray<UByte>>& out_mips,
                              UInt32& out_mip_count) {
        out_mips.clear();
        UInt32 mip_width = width;
        UInt32 mip_height = height;
        UInt32 mip_count = 1;
        while ((mip_width > 1u || mip_height > 1u)) {
            mip_width = Math::Max(mip_width / 2u, 1u);
            mip_height = Math::Max(mip_height / 2u, 1u);
            ++mip_count;
        }
        out_mip_count = mip_count;
        if (mip_count <= 1u) {
            return;
        }

        DynamicArray<Float> source_rgba{};
        DecodeToLinearRgba(base_pixels, is_hdr, static_cast<Size_t>(width) * height, source_rgba);
        DynamicArray<Float> target_rgba{};

        UInt32 src_width = width;
        UInt32 src_height = height;
        while (src_width > 1u || src_height > 1u) {
            const UInt32 dst_width = Math::Max(src_width / 2u, 1u);
            const UInt32 dst_height = Math::Max(src_height / 2u, 1u);
            target_rgba.resize(static_cast<Size_t>(dst_width) * dst_height * 4u);
            for (UInt32 y = 0; y < dst_height; ++y) {
                for (UInt32 x = 0; x < dst_width; ++x) {
                    Float t00[4];
                    Float t10[4];
                    Float t01[4];
                    Float t11[4];
                    SampleLinearRgba(source_rgba, src_width, src_height, x * 2u, y * 2u, t00);
                    SampleLinearRgba(source_rgba, src_width, src_height, x * 2u + 1u, y * 2u, t10);
                    SampleLinearRgba(source_rgba, src_width, src_height, x * 2u, y * 2u + 1u, t01);
                    SampleLinearRgba(source_rgba, src_width, src_height, x * 2u + 1u, y * 2u + 1u, t11);
                    const Size_t dst_index = (static_cast<Size_t>(y) * dst_width + x) * 4u;
                    for (UInt32 c = 0; c < 4u; ++c) {
                        target_rgba[dst_index + c] = (t00[c] + t10[c] + t01[c] + t11[c]) * 0.25f;
                    }
                }
            }

            DynamicArray<UByte> mip_bytes(static_cast<Size_t>(dst_width) * dst_height * 4u);
            for (Size_t i = 0; i < static_cast<Size_t>(dst_width) * dst_height; ++i) {
                if (is_hdr) {
                    Float value[4] = {
                        target_rgba[i * 4u + 0u], target_rgba[i * 4u + 1u],
                        target_rgba[i * 4u + 2u], target_rgba[i * 4u + 3u]};
                    std::memcpy(&mip_bytes[i * 4u], value, sizeof(Float) * 4u);
                } else {
                    mip_bytes[i * 4u + 0u] = static_cast<UByte>(Math::Clamp(
                        LinearToSrgbChannel(target_rgba[i * 4u + 0u]) * 255.0f + 0.5f, 0.0f, 255.0f));
                    mip_bytes[i * 4u + 1u] = static_cast<UByte>(Math::Clamp(
                        LinearToSrgbChannel(target_rgba[i * 4u + 1u]) * 255.0f + 0.5f, 0.0f, 255.0f));
                    mip_bytes[i * 4u + 2u] = static_cast<UByte>(Math::Clamp(
                        LinearToSrgbChannel(target_rgba[i * 4u + 2u]) * 255.0f + 0.5f, 0.0f, 255.0f));
                    mip_bytes[i * 4u + 3u] = static_cast<UByte>(Math::Clamp(
                        target_rgba[i * 4u + 3u] * 255.0f + 0.5f, 0.0f, 255.0f));
                }
            }
            out_mips.push_back(std::move(mip_bytes));

            source_rgba = std::move(target_rgba);
            target_rgba.clear();
            src_width = dst_width;
            src_height = dst_height;
        }
    }

} // namespace dodoe::mipgen
