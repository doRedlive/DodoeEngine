// do@Redlive

#include "dopch.h"

#include "AssetFileOperations.h"

#include <system_error>
#include <algorithm>
#include <cwctype>

namespace cakery {

namespace {

FsPath MetaFor(const FsPath& path)
{
    FsPath meta = path;
    meta += ".meta";
    return meta;
}

} // namespace

AssetFileResult AssetFileOperations::copyFile(const FsPath& source,
                                              const FsPath& destination)
{
    std::error_code ec;
    if (!std::filesystem::is_regular_file(source, ec)) {
        return AssetFileResult::SourceMissing;
    }
    if (std::filesystem::exists(destination, ec)) {
        return AssetFileResult::DestinationExists;
    }
    if (!std::filesystem::copy_file(source, destination,
                                    std::filesystem::copy_options::none, ec) || ec) {
        return AssetFileResult::Failed;
    }
    return AssetFileResult::Ok;
}

AssetFileResult AssetFileOperations::moveFile(const FsPath& source,
                                              const FsPath& destination)
{
    std::error_code ec;
    if (!std::filesystem::is_regular_file(source, ec) && !std::filesystem::is_directory(source, ec)) {
        return AssetFileResult::SourceMissing;
    }
    if (source.lexically_normal() == destination.lexically_normal()) {
        return AssetFileResult::Ok;
    }
#ifdef _WIN32
    if (std::filesystem::exists(destination, ec)
        && std::filesystem::equivalent(source, destination, ec)
        && std::filesystem::equivalent(source.parent_path(), destination.parent_path(), ec)) {
        auto oldName = source.filename().wstring();
        auto newName = destination.filename().wstring();
        std::transform(oldName.begin(), oldName.end(), oldName.begin(), std::towlower);
        std::transform(newName.begin(), newName.end(), newName.begin(), std::towlower);
        if (oldName == newName) {
            FsPath temporary;
            for (unsigned suffix = 0; suffix < 10000; ++suffix) {
                temporary = source;
                temporary += ".rename-" + std::to_string(suffix);
                if (!std::filesystem::exists(temporary, ec)
                    && !std::filesystem::exists(MetaFor(temporary), ec)) break;
                temporary.clear();
            }
            if (temporary.empty()) return AssetFileResult::Failed;
            const auto staged = moveFile(source, temporary);
            if (staged != AssetFileResult::Ok) return staged;
            const auto renamed = moveFile(temporary, destination);
            if (renamed != AssetFileResult::Ok) moveFile(temporary, source);
            return renamed;
        }
    }
#endif
    if (std::filesystem::exists(destination, ec)) {
        return AssetFileResult::DestinationExists;
    }
    const FsPath sourceMeta = MetaFor(source);
    const FsPath destinationMeta = MetaFor(destination);
    const bool hasMeta = std::filesystem::is_regular_file(sourceMeta, ec);
    if (hasMeta && std::filesystem::exists(destinationMeta, ec)) {
        return AssetFileResult::DestinationExists;
    }
    std::filesystem::rename(source, destination, ec);
    if (ec) {
        return AssetFileResult::Failed;
    }
    if (hasMeta) {
        std::error_code metaError;
        std::filesystem::rename(sourceMeta, destinationMeta, metaError);
        if (metaError) {
            std::error_code rollbackError;
            std::filesystem::rename(destination, source, rollbackError);
            return AssetFileResult::Failed;
        }
    }
    return AssetFileResult::Ok;
}

bool AssetFileOperations::removeWithMeta(const FsPath& path)
{
    std::error_code ec;
    if (!std::filesystem::remove(path, ec) || ec) {
        return false;
    }
    const FsPath meta = MetaFor(path);
    if (std::filesystem::exists(meta, ec)) {
        std::error_code metaError;
        std::filesystem::remove(meta, metaError);
    }
    return true;
}

FsPath AssetFileOperations::metaPath(const FsPath& path)
{
    return MetaFor(path);
}

} // namespace cakery
