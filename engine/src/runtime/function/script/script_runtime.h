// do@Redlive

#pragma once

#include "dopch.h"
#include "runtime/core/utils/json.h"
#include "script_command.h"

namespace dodoe {

    class ScriptEngine;

    struct ComponentTypeInfo {
        String full_name;
        String ns;
        String name;
    };

    struct ScriptRuntimeCreateInfo {
        ScriptEngine* script_engine;
    };

    struct ScriptGcInfo {
        ui64 heap_allocated_bytes{0};
        ui64 heap_size_bytes{0};
        ui64 memory_load_bytes{0};
        ui32 gen0_collections{0};
        ui32 gen1_collections{0};
        ui32 gen2_collections{0};
        ui32 assembly_count{0};
        ui64 object_registry_count{0};
        ui64 instance_type_cache_count{0};
        ui64 entity_handle_total{0};
    };

    class DODOE_API ScriptRuntime : public Managed<ScriptRuntime, ScriptRuntimeCreateInfo> {
        friend class Managed<ScriptRuntime, ScriptRuntimeCreateInfo>;
        ScriptEngine* m_script_engine{nullptr};
        ScriptCallFn m_call{nullptr};
        ScriptLifecycleFn m_invoke_start{nullptr};
        ScriptLifecycleFn m_invoke_update{nullptr};
        ScriptLifecycleFn m_invoke_fixed_update{nullptr};
        ScriptLifecycleFn m_invoke_finalize{nullptr};

        UnorderedMap<String, ComponentTypeInfo> m_system_class_umap;
        UnorderedMap<String, ComponentTypeInfo> m_component_class_umap;
        UnorderedMap<String, i64> m_system_instance_handles;
        UnorderedMap<ui64, DynamicArray<Pair<String, String>>> m_field_snapshot;

    public:
        Int logSystemClassCount() { return m_system_class_umap.size(); }

        void loadAssemblyClasses();
        void createSystemInstances();
        void reloadAssemblyClasses();
        void clearRuntimeState();
        void snapshotFields();
        void restoreFields();

        bool listToolActions(DynamicArray<String>& out_actions);
        bool invokeToolAction(const String& action_name, String& out_error);
        bool fetchScriptGcInfo(ScriptGcInfo& out_info);

        void loadEntityManagedComponentsFromManaged(uint64_t entity_uuid);
        bool getEntityManagedComponentFields(uint64_t entity_uuid,
                                              DynamicArray<Pair<String, Json>>& out_components);
        bool setEntityManagedComponentFields(uint64_t entity_uuid, const String& full_name,
                                              const Json& fields);
        bool addEntityManagedComponentFromManaged(uint64_t entity_uuid, const String& full_name);
        bool getManagedComponentDefaults(const String& full_name, Json& out);
        bool getManagedComponentMetadata(const String& full_name, Json& out);
        bool removeEntityManagedComponentFromManaged(uint64_t entity_uuid, const String& full_name);
        void removeEntityFromManagedWorld(uint64_t entity_uuid);
        [[nodiscard]] const UnorderedMap<String, ComponentTypeInfo>& getComponentClassUmap() const { return m_component_class_umap; }
        [[nodiscard]] const UnorderedMap<ui64, DynamicArray<Pair<String, String>>>& getFieldSnapshot() const { return m_field_snapshot; }

        void onRuntimeStart();
        void onRuntimeUpdate();
        void onRuntimeFixedUpdate();
        void onRuntimeFinalize();

    private:
        bool initialize(const ScriptRuntimeCreateInfo& info);
        void shutdown();
    };

} // dodoe
