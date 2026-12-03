// do@Redlive

#include "tilemap_renderer_run_sys.h"

#include "runtime/function/render/pixel2d/tile_render_geometry.h"
#include "runtime/function/render/render_command_queue.h"
#include "runtime/function/render/render_scene/sprite_render_object.h"
#include "runtime/function/render/texture/texture.h"
#include "runtime/resource/resource_manager.h"
#include "runtime/resource/file/file_id.h"

#include <bit>
#include <limits>

namespace dodoe {
    namespace {
        constexpr UInt32 kChunkSize = 32;

        struct Signature {
            UInt64 value{1469598103934665603ULL};
            void mix(UInt64 v) { value = (value ^ v) * 1099511628211ULL; }
            void real(Float v) { mix(std::bit_cast<UInt32>(v)); }
            void matrix(const Matrix4f& m) {
                for (int c = 0; c < 4; ++c)
                    for (int r = 0; r < 4; ++r) real(m[c][r]);
            }
        };

        struct AtlasInfo {
            UInt32 slot{0};
            Int32 width{0};
            Int32 height{0};
        };
    }

    TilemapRendererRunSystem::~TilemapRendererRunSystem() = default;

    SystemAccess TilemapRendererRunSystem::getAccess() const {
        return SystemAccessBuilder{}
            .readsComponents<IDComponent, TransformComponent, HierarchyComponent, TileLayerComponent, ActiveComponent>()
            .writesComponents<TilemapComponent>()
            .build();
    }

    void TilemapRendererRunSystem::update(Registry& reg, float dt) {
        (void)dt;
        UnorderedSet<UUID> active_chunks{};
        for (auto entity : reg.view<IDComponent, TilemapComponent, TransformComponent, HierarchyComponent>()) {
            if (entity.activeInHierarchy()) syncTilemap(entity, active_chunks);
        }
        pruneRemovedChunks(active_chunks);
    }

    void TilemapRendererRunSystem::syncTilemap(Entity entity, UnorderedSet<UUID>& active_chunks) {
        auto& tm = entity.getComponent<TilemapComponent>();
        const auto& hier = entity.getComponent<HierarchyComponent>();
        const auto now = std::chrono::steady_clock::now();

        DynamicArray<PPtr<Texture2D>> batch_atlases{};
        UnorderedMap<const Tileset*, AtlasInfo> atlas_indices{};
        UnorderedMap<const Texture2D*, UInt32> texture_slots{};
        Signature resources;
        resources.mix(tm.tile_width);
        resources.mix(tm.tile_height);
        resources.real(tm.getPixelsPerUnit());

        for (auto& ref : tm.tilesets) {
            const ObjectID object_id = ref.getObjectID();
            resources.mix(static_cast<UInt64>(object_id.asset_id));
            resources.mix(object_id.local_id);
            const auto retry = m_resource_retry_after.find(object_id.asset_id);
            if (!tm.dirty && retry != m_resource_retry_after.end() && now < retry->second) continue;
            auto* tileset = ref.get();
            if (tileset && String(tileset->getObjectTypeName()) != "Tileset") tileset = nullptr;
            if (!tileset && object_id.isValid()) {
                tileset = ResourceManager::Self().loadObject<Tileset>(object_id.asset_id, object_id.local_id);
                if (tileset) ref = PPtr<Tileset>(tileset);
            }
            if (!tileset) {
                m_resource_retry_after[object_id.asset_id] = now + std::chrono::seconds(1);
                continue;
            }
            if (atlas_indices.find(tileset) != atlas_indices.end()) continue;
            auto* texture = ResourceManager::Self().loadObjectByPath<Texture2D>(FileID(tileset->image_path));
            if (!texture || texture->getWidth() <= 0 || texture->getHeight() <= 0) {
                DO_WARN("Tilemap: atlas '{}' unavailable for tileset '{}'", tileset->image_path, tileset->name);
                m_resource_retry_after[object_id.asset_id] = now + std::chrono::seconds(1);
                continue;
            }
            m_resource_retry_after.erase(object_id.asset_id);
            auto [slot, inserted] = texture_slots.try_emplace(texture, static_cast<UInt32>(batch_atlases.size()));
            if (inserted) batch_atlases.push_back(PPtr<Texture2D>(texture));
            atlas_indices.emplace(tileset, AtlasInfo{slot->second, texture->getWidth(), texture->getHeight()});
            resources.mix(tileset->first_gid);
            resources.mix(tileset->tile_width);
            resources.mix(tileset->tile_height);
            resources.mix(tileset->columns);
            resources.mix(tileset->tile_count);
            resources.mix(tileset->margin);
            resources.mix(tileset->spacing);
            resources.mix(texture->getInstanceID());
            resources.mix(texture->getWidth());
            resources.mix(texture->getHeight());
        }

        Size_t layer_index = 0;
        for (auto child : hier.children) {
            if (!child.valid() || !child.hasComponent<TileLayerComponent>()) continue;
            const auto& layer = child.getComponent<TileLayerComponent>();
            const Int32 order = static_cast<Int32>(std::clamp<Int64>(
                static_cast<Int64>(layer.order_in_layer) + static_cast<Int64>(layer_index++), -32768, 32767));
            if (!child.activeInHierarchy() || !layer.visible || !std::isfinite(layer.opacity) || layer.opacity <= 0.0f) continue;
            const Matrix4f& world = child.hasComponent<TransformComponent>()
                ? child.getComponent<TransformComponent>().world_matrix
                : entity.getComponent<TransformComponent>().world_matrix;
            Signature layer_signature = resources;
            layer_signature.matrix(world);
            layer_signature.mix(layer.layer_width);
            layer_signature.mix(layer.layer_height);
            layer_signature.mix(static_cast<UInt64>(static_cast<Int64>(layer.offset_x)));
            layer_signature.mix(static_cast<UInt64>(static_cast<Int64>(layer.offset_y)));
            layer_signature.real(layer.opacity);
            const UInt32 sorting_key = MakeSpriteSortingKey(layer.sorting_layer, order);
            layer_signature.mix(sorting_key);

            const UInt32 chunk_cols = layer.layer_width / kChunkSize + (layer.layer_width % kChunkSize != 0);
            const UInt32 chunk_rows = layer.layer_height / kChunkSize + (layer.layer_height % kChunkSize != 0);
            for (UInt32 cy = 0; cy < chunk_rows; ++cy) {
                for (UInt32 cx = 0; cx < chunk_cols; ++cx) {
                    const UInt32 x0 = cx * kChunkSize, y0 = cy * kChunkSize;
                    const UInt32 x1 = x0 + std::min(kChunkSize, layer.layer_width - x0);
                    const UInt32 y1 = y0 + std::min(kChunkSize, layer.layer_height - y0);
                    const UUID chunk_id = MakeChunkUuid(entity.uuid(), child.uuid(), cx, cy);
                    active_chunks.insert(chunk_id);
                    Signature signature = layer_signature;
                    for (UInt32 y = y0; y < y1; ++y) {
                        for (UInt32 x = x0; x < x1; ++x) {
                            const Size_t i = static_cast<Size_t>(y) * layer.layer_width + x;
                            signature.mix(i < layer.tiles.size() ? layer.tiles[i] : 0);
                        }
                    }
                    const auto previous = m_chunk_signatures.find(chunk_id);
                    if (previous != m_chunk_signatures.end() && previous->second == signature.value) continue;

                    DynamicArray<SpriteInstance> instances;
                    instances.reserve(static_cast<Size_t>(x1 - x0) * (y1 - y0));
                    Vector3f bounds_min(std::numeric_limits<Float>::max());
                    Vector3f bounds_max(std::numeric_limits<Float>::lowest());
                    for (UInt32 y = y0; y < y1; ++y) {
                        for (UInt32 x = x0; x < x1; ++x) {
                            const Size_t i = static_cast<Size_t>(y) * layer.layer_width + x;
                            const UInt32 gid = i < layer.tiles.size() ? layer.tiles[i] : 0;
                            const Tileset* tileset = tm.findTilesetByGid(TileIdOfGid(gid));
                            if (!tileset) continue;
                            const auto atlas = atlas_indices.find(tileset);
                            if (atlas == atlas_indices.end()) continue;
                            SpriteInstance instance;
                            if (!tile_render::BuildInstance(tm, layer, *tileset, gid, x, y,
                                    atlas->second.width, atlas->second.height, world, instance)) continue;
                            instance.atlas_index = atlas->second.slot;
                            instance.sorting_key = sorting_key;
                            const Vector3f center(instance.position_x, instance.position_y, instance.position_z);
                            const Vector3f extents = tile_render::InstanceExtents(instance);
                            bounds_min = glm::min(bounds_min, center - extents);
                            bounds_max = glm::max(bounds_max, center + extents);
                            instances.push_back(instance);
                        }
                    }
                    m_chunk_signatures[chunk_id] = signature.value;
                    if (instances.empty()) {
                        if (m_submitted_chunks.erase(chunk_id)) RenderCommandQueue::RemoveSprite(chunk_id);
                        continue;
                    }
                    auto chunk = create_scope<SpriteRenderObject>();
                    chunk->setUUID(chunk_id);
                    chunk->setSortingKey(sorting_key);
                    chunk->setBatchInstances(std::move(instances));
                    chunk->setBatchAtlases(batch_atlases);
                    chunk->setBounds((bounds_min + bounds_max) * 0.5f, (bounds_max - bounds_min) * 0.5f);
                    RenderCommandQueue::AddSprite(std::move(chunk));
                    m_submitted_chunks.insert(chunk_id);
                }
            }
        }
        tm.dirty = false;
    }

    void TilemapRendererRunSystem::pruneRemovedChunks(const UnorderedSet<UUID>& active_chunks) {
        for (auto it = m_chunk_signatures.begin(); it != m_chunk_signatures.end();) {
            if (active_chunks.find(it->first) == active_chunks.end()) {
                if (m_submitted_chunks.erase(it->first)) RenderCommandQueue::RemoveSprite(it->first);
                it = m_chunk_signatures.erase(it);
            } else ++it;
        }
        const auto now = std::chrono::steady_clock::now();
        for (auto it = m_resource_retry_after.begin(); it != m_resource_retry_after.end();) {
            if (it->second <= now) it = m_resource_retry_after.erase(it);
            else ++it;
        }
    }

    UUID TilemapRendererRunSystem::MakeChunkUuid(UUID tilemap_uuid, UUID layer_uuid, UInt32 x, UInt32 y) {
        Signature signature;
        signature.mix(0x54494C454348554EULL);
        signature.mix(static_cast<UInt64>(tilemap_uuid));
        signature.mix(static_cast<UInt64>(layer_uuid));
        signature.mix(x);
        signature.mix(y);
        return UUID(signature.value);
    }
} // namespace dodoe
