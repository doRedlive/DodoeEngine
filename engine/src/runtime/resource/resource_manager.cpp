// do@Redlive

#include "resource_manager.h"

#include "runtime/core/context/system_context.h"
#include "runtime/core/project/project.h"
#include "runtime/core/utils/common.h"
#include "runtime/resource/file/file_system.h"
#include "runtime/resource/parser/texture_blob.h"
#include "runtime/function/render/render_command.h"
#include "runtime/function/render/material/material.h"
#include "runtime/function/render/mesh_draw/mesh.h"
#include "runtime/function/animation/animation.h"
#include "runtime/function/animation/anim_clip.h"
#include "runtime/function/animation/skeleton.h"
#include "runtime/function/animation/animator_controller.h"
#include "runtime/function/render/pixel2d/tileset.h"
#include "runtime/function/render/pixel2d/sprite_manager.h"
#include "runtime/function/world/prefab.h"
#include "runtime/function/render/texture/texture.h"
#include "runtime/function/ui/ui_document.h"
#include "runtime/resource/asset/types/ui_document_asset.h"
#include "runtime/resource/asset/types/audio_clip_asset.h"
#include "runtime/resource/asset/types/cubemap_asset.h"
#include "runtime/resource/asset/types/mesh_asset.h"

namespace dodoe {

    ResourceManager& ResourceManager::Self() {
        static ResourceManager instance;
        return instance;
    }

    void ResourceManager::initialize(const ResourceManagerInitInfo& info) {
        DO_PROFILE_SCOPE_CATEGORY("ResourceManager::initialize", "startup");
        m_assetManager = AssetManager::Create({});
        SpriteManager::Initialize();
    }

    void ResourceManager::shutdown() {
        DO_PROFILE_SCOPE_CATEGORY("ResourceManager::shutdown", "shutdown");
        SpriteManager::Shutdown();
        Material::Shutdown();
        Mesh::Shutdown();
        Anim2DClip::Shutdown();
        Skeleton::Shutdown();
        AnimClip::Shutdown();
        AnimatorController::Shutdown();
        Tileset::Shutdown();
        Prefab::Shutdown();
        m_ui_documents.clear();
        AssetManager::Destroy(m_assetManager);
    }

    Bool ResourceManager::loadAssets() {
        DO_PROFILE_SCOPE_CATEGORY("ResourceManager::loadAssets", "startup");
        return m_assetManager->loadAssets();
    }

    AssetHandle<TextureAsset> ResourceManager::getTexture(const String& path) {
        AssetHandle<TextureAsset> handle = m_assetManager->getHandleByPath<TextureAsset>(path);
        if (!handle.isValid()) {
            String normalized = FileSystem::NormalizePath(path);
            handle = m_assetManager->getHandleByPath<TextureAsset>(normalized);
        }
        return handle;
    }

    AssetHandle<MeshAsset> ResourceManager::getMesh(const String& path) {
        AssetHandle<MeshAsset> handle = m_assetManager->getHandleByPath<MeshAsset>(path);
        if (!handle.isValid()) {
            String normalized = FileSystem::NormalizePath(path);
            handle = m_assetManager->getHandleByPath<MeshAsset>(normalized);
        }
        return handle;
    }

    AssetHandle<SceneAsset> ResourceManager::loadScene(const String& path) {
        AssetHandle<SceneAsset> handle = m_assetManager->getHandleByPath<SceneAsset>(path);
        if (!handle.isValid()) {
            return AssetHandle<SceneAsset>();
        }
        (void)m_assetManager->loadAssetSync<SceneAsset>(handle.getObjectID().asset_id);
        return handle;
    }

    UIDocument* ResourceManager::resolveUIDocument(PPtr<UIDocument>& reference) {
        UIDocument* document = reference.get();
        const ObjectID& object_id = reference.getObjectID();
        if (!document && object_id.isValid()) {
            document = loadObject<UIDocument>(object_id.asset_id, object_id.local_id);
        }

        const String legacy_path = reference.getLegacyPath();
        if (!document && !legacy_path.empty() && m_assetManager) {
            const FsPath absolute_path =
                (Project::AssetDirectory() / FsPath(legacy_path)).lexically_normal();
            const ObjectID imported_id = m_assetManager->ensureImported(absolute_path.generic_string());
            if (imported_id.isValid()) {
                document = loadObject<UIDocument>(imported_id.asset_id, imported_id.local_id);
            }
        }

        if (document) {
            reference = PPtr<UIDocument>(document);
            if (!legacy_path.empty()) {
                reference.setLegacyPath(legacy_path);
            }
        }
        return document;
    }

    Texture2D* ResourceManager::loadTexture2D(const UUID& asset_id, UInt32 local_id) {
        Asset* asset = m_assetManager->findAsset(asset_id);
        if (!asset) {
            DO_WARN("ResourceManager: loadTexture2D asset not registered (asset_id={})", static_cast<UInt64>(asset_id));
            return nullptr;
        }
        const String& path = asset->getSourcePath();
        const FsPath base = m_assetManager->getAssetDir();
        const auto absolute_path = FileSystem::RelativeToAbsolute(path, base);
        TextureBlob data(absolute_path);
        if (!data.isValid()) {
            DO_ERROR("ResourceManager: Load texture {0} failed!", path);
            return nullptr;
        }

        const Size_t bytes_per_channel = data.is_hdr ? sizeof(Float) : sizeof(UByte);
        const Size_t data_size = static_cast<Size_t>(data.width) * static_cast<Size_t>(data.height) * 4u * bytes_per_channel;

        auto texture = create_scope<Texture2D>(ObjectID{asset_id, local_id});
        Texture2D* texture_raw = texture.get();
        texture->setDimensions(data.width, data.height);
        texture->setPath(path);

        ResourceCommand cmd;
        cmd.type = ResourceCommandType::CreateTexture;
        cmd.texture_object = std::move(texture);
        cmd.texture_is_hdr = data.is_hdr;
        if (data.pixels && data_size > 0) {
            cmd.resource_data.assign(static_cast<const UInt8*>(data.pixels), static_cast<const UInt8*>(data.pixels) + data_size);
        }
        if (auto* rs = GetRenderSystem()) {
            rs->getCommandRecorder().recordResourceCommand(std::move(cmd));
        }
        return texture_raw;
    }

    Sprite* ResourceManager::loadSprite(const UUID& asset_id, UInt32 local_id) {
        Asset* asset = m_assetManager->findAsset(asset_id);
        if (!asset) {
            DO_WARN("ResourceManager: loadSprite asset not registered (asset_id={}, local_id={})",
                static_cast<UInt64>(asset_id), local_id);
            return nullptr;
        }
        return SpriteManager::Create(ObjectID{asset_id, local_id}, asset->getSourcePath());
    }

    Material* ResourceManager::loadMaterial(const UUID& asset_id, UInt32 local_id) {
        Asset* asset = m_assetManager->findAsset(asset_id);
        if (!asset) {
            DO_WARN("ResourceManager: loadMaterial asset not registered (asset_id={})", static_cast<UInt64>(asset_id));
            return nullptr;
        }
        return Material::Create(ObjectID{asset_id, local_id}, asset->getSourcePath());
    }

    Anim2DClip* ResourceManager::loadAnim2DClip(const UUID& asset_id, UInt32 local_id) {
        Asset* asset = m_assetManager->findAsset(asset_id);
        if (!asset) {
            return nullptr;
        }
        return Anim2DClip::Create(ObjectID{asset_id, local_id}, asset->getSourcePath());
    }

    Skeleton* ResourceManager::loadSkeleton(const UUID& asset_id, UInt32 local_id) {
        Skeleton* skeleton = Skeleton::Create(ObjectID{asset_id, local_id});
        if (!skeleton) {
            return nullptr;
        }
        if (skeleton->getNodeCount() > 0) {
            return skeleton;
        }
        if (local_id != Skeleton::kLocalId) {
            return skeleton;
        }
        if (!m_assetManager->loadAssetSync<MeshAsset>(asset_id)) {
            DO_WARN("ResourceManager: skeleton asset not loadable (asset_id={})", static_cast<UInt64>(asset_id));
            return skeleton;
        }
        return Skeleton::Create(ObjectID{asset_id, local_id});
    }

    AnimClip* ResourceManager::loadAnimClip(const UUID& asset_id, UInt32 local_id) {
        AnimClip* clip = AnimClip::Create(ObjectID{asset_id, local_id});
        if (!clip) {
            return nullptr;
        }
        if (!clip->channels.empty() || clip->duration > 0.0f) {
            return clip;
        }
        if (!m_assetManager->loadAssetSync<MeshAsset>(asset_id)) {
            DO_WARN("ResourceManager: anim clip asset not loadable (asset_id={})", static_cast<UInt64>(asset_id));
            return clip;
        }
        return AnimClip::Create(ObjectID{asset_id, local_id});
    }

    AnimatorController* ResourceManager::loadAnimatorController(const UUID& asset_id, UInt32 local_id) {
        Asset* asset = m_assetManager->findAsset(asset_id);
        if (!asset) {
            return nullptr;
        }
        return AnimatorController::Create(ObjectID{asset_id, local_id}, asset->getSourcePath());
    }

    Tileset* ResourceManager::loadTileset(const UUID& asset_id, UInt32 local_id) {
        Asset* asset = m_assetManager->findAsset(asset_id);
        if (!asset) {
            return nullptr;
        }
        const FsPath source(asset->getSourcePath());
        const FsPath absolute = source.is_absolute() ? source : m_assetManager->getAssetDir() / source;
        return Tileset::Create(ObjectID{asset_id, local_id}, String(absolute.generic_string()));
    }

    Mesh* ResourceManager::loadMesh(const UUID& asset_id, UInt32 local_id) {
        MeshAsset* asset = m_assetManager->loadAssetSync<MeshAsset>(asset_id);
        if (!asset) {
            return nullptr;
        }
        return Mesh::Create(ObjectID{asset_id, local_id}, *asset);
    }

    AudioClip* ResourceManager::loadAudioClip(const UUID& asset_id, UInt32 local_id) {
        Asset* asset = m_assetManager->findAsset(asset_id);
        if (!asset || asset->getType() != AssetType::Audio) {
            return nullptr;
        }
        auto* clip_asset = static_cast<AudioClipAsset*>(asset);
        return clip_asset->getClip();
    }

    Prefab* ResourceManager::loadPrefab(const UUID& asset_id, UInt32 local_id) {
        Asset* asset = m_assetManager->findAsset(asset_id);
        if (!asset) {
            return nullptr;
        }
        return Prefab::Create(ObjectID{asset_id, local_id}, asset->getSourcePath());
    }

    TextureCubemap* ResourceManager::loadCubemapTexture(const UUID& asset_id, UInt32 local_id) {
        auto* cubemap_asset = m_assetManager->loadAssetSync<CubemapAsset>(asset_id);
        if (!cubemap_asset) {
            return nullptr;
        }

        auto texture = create_scope<TextureCubemap>(ObjectID{asset_id, local_id});
        TextureCubemap* texture_raw = texture.get();
        texture_raw->setPath(cubemap_asset->getSourcePath());
        texture_raw->setFacePaths(cubemap_asset->getFacePaths());
        m_cubemap_textures.emplace(texture_raw->getInstanceID(), std::move(texture));
        return texture_raw;
    }

    UIDocument* ResourceManager::loadUIDocument(const UUID& asset_id, UInt32 local_id) {
        if (local_id != 0) {
            return nullptr;
        }
        auto* asset = m_assetManager->loadAssetSync<UIDocumentAsset>(asset_id);
        if (!asset) {
            return nullptr;
        }

        auto document = create_scope<UIDocument>(ObjectID{asset_id, local_id});
        UIDocument* document_raw = document.get();
        document->setName(asset->getName());
        document->setDocument(asset->getDocument());
        m_ui_documents.emplace(document_raw->getInstanceID(), std::move(document));
        return document_raw;
    }

} // dodoe
