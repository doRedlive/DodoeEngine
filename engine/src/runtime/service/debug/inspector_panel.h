// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/core/meta/component_db.h"
#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/function/world/entity.h"

#if defined(DODOE_DEBUG_ENABLED) && defined(DODOE_IMGUI_ENABLED)

namespace dodoe {

    class Material;

    class InspectorPanel {
    public:
        static void Render();

    private:
        struct FieldInfo;
        struct TypeInfo;
        using FieldPath = DynamicArray<String>;

        static constexpr float kDragSpeed = 0.1f;
        static constexpr Size_t kMaxNestingDepth = 4;
        static constexpr const char* kMaterialArrayType = "DynamicArray<PPtr<Material>>";

        static inline String s_clipboard_type{};
        static inline Json s_clipboard_json;
        static inline bool s_clipboard_valid = false;

        static UnorderedMap<String, TypeInfo>& TypeCache();
        static void BuildFields(TypeMeta& meta, DynamicArray<FieldInfo>& out, Size_t depth, Bool& has_enum);
        static TypeInfo& TypeInfoFor(const String& type_name);
        static String DescribeAssetRef(const void* value);
        static bool DrawJsonValue(Json& value, bool read_only);
        static bool DrawJsonMember(const String& name, Json& value, bool read_only);
        static bool DrawScalarFloat(const char* label, float* value, const FieldInfo& field);
        static bool DrawScalarInt(const char* label, int* value, const FieldInfo& field);
        template <typename T, int N, typename DrawComponent>
        static bool DrawVector(const char* id, T* vector, const FieldInfo& field, DrawComponent draw_component);
        static const Json* ResolveJsonPath(const Json& root, const FieldPath& path);
        static void WriteJsonPatch(const ComponentDB::Entry& entry, void* component, const FieldPath& path, Json value);
        static const EnumValue* DrawEnumField(const FieldInfo& field, const Json* enum_source, const FieldPath& path);
        static void DrawMaterialArray(const void* value);
        static bool DrawOpaqueStruct(const ComponentDB::Entry& entry, void* component, const FieldInfo& field,
                                     void* value, const FieldPath& path);
        static bool DrawFieldValue(Entity& entity, const ComponentDB::Entry& entry, void* component, FieldInfo& field,
                                   void* value, const FieldPath& path, const Json* enum_source);
        static void DrawFieldList(DynamicArray<FieldInfo>& fields, Entity& entity, const ComponentDB::Entry& entry,
                                  void* component, void* owner, FieldPath& path, const String& label_prefix,
                                  const Json* enum_source);
        static void DrawHierarchySummary(Entity& entity);
        static void DrawComponentBody(Entity& entity, const ComponentDB::Entry& entry, void* component);
        static void DrawMeshRendererComponent(Entity& entity, void* component);
        static void DrawMaterialEditor(const String& label, Material* material, Entity& entity);
        static void NotifyMeshRendererChanged(Entity& entity);
        static bool CanPasteInto(const ComponentDB::Entry& entry);
        static void DrawAddComponent(Entity& entity);
        static void DrawManagedComponents(Entity entity);
        static void DrawComponents(Entity& entity);
        static void DrawObjectHeader(Entity& entity);
    };

} // namespace dodoe

#endif//DODOE_DEBUG_ENABLED && DODOE_IMGUI_ENABLED
