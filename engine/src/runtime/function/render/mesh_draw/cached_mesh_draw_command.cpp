// do@Redlive

#include "cached_mesh_draw_command.h"

#include "mesh_batch.h"
#include "runtime/function/render/material/material_system.h"

namespace dodoe {

    namespace CacheHashUtils {

        namespace {

            void HashCombine(Size_t& seed, const Size_t value) {
                seed ^= value + static_cast<Size_t>(0x9e3779b9) + (seed << 6) + (seed >> 2);
            }

            Size_t ComputeElementHash(const MeshBatchElement& element) {
                Size_t hash = 0;
                HashCombine(hash, reinterpret_cast<Size_t>(element.vertex_buffer.get()));
                HashCombine(hash, reinterpret_cast<Size_t>(element.index_buffer.get()));
                HashCombine(hash, element.index_count);
                HashCombine(hash, element.index_offset);
                HashCombine(hash, element.vertex_offset);
                HashCombine(hash, element.instance_count);
                return hash;
            }

            Size_t ComputeMaterialHash(const MaterialInstance* mi) {
                return reinterpret_cast<Size_t>(mi);
            }

        } // namespace

        MeshDrawCommandCacheKey MakeCacheKey(const MeshBatchElement& element,
                                             const MaterialInstance* mi,
                                             const MeshPassType pass_type,
                                             const GfxGraphicsPipelineHandle& pipeline,
                                             const Size_t processor_state_hash) {
            return MeshDrawCommandCacheKey{
                .batch_hash    = ComputeElementHash(element),
                .material_hash = ComputeMaterialHash(mi),
                .material_revision = mi ? mi->revision : 0,
                .pass_hash     = static_cast<Size_t>(pass_type),
                .pipeline_hash = reinterpret_cast<Size_t>(pipeline.get()),
                .processor_state_hash = processor_state_hash,
            };
        }

    } // namespace CacheHashUtils

    MeshDrawCommandCacheKey MeshDrawCommandCache::MakeLooseKey(const MeshDrawCommandCacheKey& key) {
        MeshDrawCommandCacheKey loose = key;
        loose.material_revision = 0;
        return loose;
    }

    MeshDrawCommandCache::~MeshDrawCommandCache() = default;

    Bool MeshDrawCommandCache::tryGetIndex(const MeshDrawCommandCacheKey& key, UInt32& index) const {
        const auto it = m_key_to_index.find(key);
        if (it == m_key_to_index.end()) {
            return false;
        }
        index = it->second;
        return true;
    }

    UInt32 MeshDrawCommandCache::findOrCreate(
        const MeshDrawCommandCacheKey& key,
        MeshDrawCommand&& cmd,
        const PrimitiveMeshDrawShaderData& shader_data) {
        const auto exact = m_key_to_index.find(key);
        if (exact != m_key_to_index.end()) {
            m_last_used_frame[exact->second] = m_frame_index;
            return exact->second;
        }

        const auto loose_key = MakeLooseKey(key);
        const auto loose = m_loose_key_to_index.find(loose_key);
        if (loose != m_loose_key_to_index.end()) {
            const UInt32 index = loose->second;
            m_key_to_index.erase(m_keys[index]);
            m_keys[index] = key;
            m_commands[index] = std::move(cmd);
            m_shader_data[index] = shader_data;
            m_last_used_frame[index] = m_frame_index;
            m_key_to_index[key] = index;
            return index;
        }

        const UInt32 index = static_cast<UInt32>(m_commands.size());
        m_commands.push_back(std::move(cmd));
        m_shader_data.push_back(shader_data);
        m_last_used_frame.push_back(m_frame_index);
        m_keys.push_back(key);
        m_key_to_index[key] = index;
        m_loose_key_to_index[loose_key] = index;
        return index;
    }

    void MeshDrawCommandCache::beginFrame() {
        ++m_frame_index;
        if (m_frame_index % 120 == 0) {
            pruneExpired();
        }
    }

    void MeshDrawCommandCache::pruneExpired() {
        constexpr UInt64 kMaxIdleFrames = 600;
        DynamicArray<MeshDrawCommandCacheKey> keys;
        DynamicArray<MeshDrawCommand> commands;
        DynamicArray<PrimitiveMeshDrawShaderData> shader_data;
        DynamicArray<UInt64> last_used_frame;
        keys.reserve(m_keys.size());
        commands.reserve(m_commands.size());
        shader_data.reserve(m_shader_data.size());
        last_used_frame.reserve(m_last_used_frame.size());

        for (Size_t index = 0; index < m_keys.size(); ++index) {
            if (m_frame_index - m_last_used_frame[index] > kMaxIdleFrames) {
                continue;
            }
            keys.push_back(m_keys[index]);
            commands.push_back(std::move(m_commands[index]));
            shader_data.push_back(m_shader_data[index]);
            last_used_frame.push_back(m_last_used_frame[index]);
        }

        m_keys = std::move(keys);
        m_commands = std::move(commands);
        m_shader_data = std::move(shader_data);
        m_last_used_frame = std::move(last_used_frame);
        m_key_to_index.clear();
        m_loose_key_to_index.clear();
        for (UInt32 index = 0; index < m_keys.size(); ++index) {
            m_key_to_index[m_keys[index]] = index;
            m_loose_key_to_index[MakeLooseKey(m_keys[index])] = index;
        }
    }

    void MeshDrawCommandCache::invalidate() {
        m_key_to_index.clear();
        m_loose_key_to_index.clear();
        m_keys.clear();
        m_commands.clear();
        m_shader_data.clear();
        m_last_used_frame.clear();
    }

} // dodoe
