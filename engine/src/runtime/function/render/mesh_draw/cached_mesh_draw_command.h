// do@Redlive

#pragma once

#include "dopch.h"

#include "mesh_draw_command.h"

namespace dodoe {

    struct MaterialInstance;
    struct MeshBatchElement;
    namespace CacheHashUtils {

        [[nodiscard]] MeshDrawCommandCacheKey MakeCacheKey(const MeshBatchElement& element,
                                                           const MaterialInstance* mi,
                                                           MeshPassType pass_type,
                                                           const GfxGraphicsPipelineHandle& pipeline,
                                                           Size_t processor_state_hash);

    } // namespace CacheHashUtils

    class MeshDrawCommandCache {
        UnorderedMap<MeshDrawCommandCacheKey, UInt32> m_key_to_index;
        UnorderedMap<MeshDrawCommandCacheKey, UInt32> m_loose_key_to_index;
        DynamicArray<MeshDrawCommandCacheKey> m_keys;
        DynamicArray<MeshDrawCommand> m_commands;
        DynamicArray<PrimitiveMeshDrawShaderData> m_shader_data;
        DynamicArray<UInt64> m_last_used_frame;
        UInt64 m_frame_index{0};

        [[nodiscard]] static MeshDrawCommandCacheKey MakeLooseKey(const MeshDrawCommandCacheKey& key);
        void pruneExpired();

    public:
        MeshDrawCommandCache() = default;
        ~MeshDrawCommandCache();

        [[nodiscard]] Bool tryGetIndex(const MeshDrawCommandCacheKey& key, UInt32& index) const;
        [[nodiscard]] UInt32 findOrCreate(const MeshDrawCommandCacheKey& key,
                                          MeshDrawCommand&& cmd,
                                          const PrimitiveMeshDrawShaderData& shader_data);
        void beginFrame();
        void invalidate();

        [[nodiscard]] const MeshDrawCommand& getCommand(const UInt32 index) const {
            return m_commands[index];
        }

        [[nodiscard]] const PrimitiveMeshDrawShaderData& getShaderData(const UInt32 index) const {
            return m_shader_data[index];
        }

        [[nodiscard]] const DynamicArray<MeshDrawCommand>& getCommands() const {
            return m_commands;
        }

        [[nodiscard]] Bool isEmpty() const {
            return m_commands.empty();
        }

        [[nodiscard]] Size_t size() const { return m_commands.size(); }
    };

} // dodoe
