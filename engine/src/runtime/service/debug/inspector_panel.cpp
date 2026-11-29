// do@Redlive

#include "inspector_panel.h"

#if defined(DODOE_DEBUG_ENABLED) && defined(DODOE_IMGUI_ENABLED)

#include "imgui/imgui.h"

#include "runtime/core/context/system_context.h"
#include "runtime/core/object/object.h"
#include "runtime/core/object/object_id.h"
#include "runtime/core/object/pptr.h"
#include "runtime/function/render/material/material.h"
#include "runtime/function/render/render_command_queue.h"
#include "runtime/function/render/render_system.h"
#include "runtime/function/render/texture/texture.h"
#include "runtime/function/script/script_system.h"
#include "runtime/function/world/components/active_component.h"
#include "runtime/function/world/components/hierarchy_component.h"
#include "runtime/function/world/components/id_component.h"
#include "runtime/function/world/components/mesh_renderer_component.h"
#include "runtime/function/world/components/tag_component.h"

#include "debug_imgui.h"
#include "scene_inspection.h"

#include <algorithm>
#include <array>
#include <cfloat>
#include <cstdio>

namespace dodoe {

    struct InspectorPanel::FieldInfo {
        FieldAccessor accessor;
        FieldType type{FieldType::Unknown};
        String name;
        String type_name;
        String label;
        String tooltip;
        Bool hidden{false};
        Bool read_only{false};
        Bool has_range{false};
        float range_min{0.0f};
        float range_max{0.0f};
        EnumValueList enums;
        Bool has_nested{false};
        DynamicArray<FieldInfo> nested;
    };

    struct InspectorPanel::TypeInfo {
        Bool valid{false};
        Bool has_enum{false};
        DynamicArray<FieldInfo> fields;
    };

    UnorderedMap<String, InspectorPanel::TypeInfo>& InspectorPanel::TypeCache() {
        static UnorderedMap<String, TypeInfo> cache;
        return cache;
    }

    void InspectorPanel::BuildFields(TypeMeta& meta, DynamicArray<FieldInfo>& out, const Size_t depth, Bool& has_enum) {
        FieldAccessor* list = nullptr;
        const int count = meta.get_field_list(list);
        for (int i = 0; i < count; ++i) {
            FieldInfo info;
            info.accessor = list[i];
            info.type = info.accessor.getFieldType();
            info.name = info.accessor.getFieldName();
            info.type_name = info.accessor.getFieldTypeName();
            info.tooltip = info.accessor.attribute("Tooltip");
            info.hidden = info.accessor.isHidden();
            info.read_only = info.accessor.isReadOnly();
            info.has_range = info.accessor.attributeRange(info.range_min, info.range_max);
            info.label = BeautifyName(info.name, false);
            if (info.type == FieldType::Enum) {
                has_enum = true;
                info.accessor.enumValues(info.enums);
            }
            else if (info.type == FieldType::Struct && depth < kMaxNestingDepth) {
                TypeMeta nested;
                if (info.accessor.get_type_meta(nested) && nested.isValid()) {
                    info.has_nested = true;
                    BuildFields(nested, info.nested, depth + 1, has_enum);
                }
            }
            out.push_back(std::move(info));
        }
        delete[] list;
    }

    InspectorPanel::TypeInfo& InspectorPanel::TypeInfoFor(const String& type_name) {
        auto& cache = TypeCache();
        const auto it = cache.find(type_name);
        if (it != cache.end()) {
            return it->second;
        }
        TypeInfo info;
        TypeMeta meta = TypeMeta::newMetaFromName(type_name);
        if (meta.isValid()) {
            info.valid = true;
            BuildFields(meta, info.fields, 0, info.has_enum);
        }
        return cache.emplace(type_name, std::move(info)).first->second;
    }

    String InspectorPanel::DescribeAssetRef(const void* value) {
        struct AssetRefLayout {
            ObjectID id{};
            InstanceID instance_id{0};
            String legacy_path{};
        };
        static_assert(sizeof(AssetRefLayout) == sizeof(PPtr<Object>));

        const auto& ref = *static_cast<const AssetRefLayout*>(value);
        const Object* object = nullptr;
        if (ref.instance_id != 0) {
            object = Object::FindObjectFromInstanceID(ref.instance_id);
        }
        else if (ref.id.isValid()) {
            const InstanceID instance = Object::FindInstanceID(ref.id);
            if (instance != 0) {
                object = Object::FindObjectFromInstanceID(instance);
            }
        }
        if (object != nullptr) {
            return String(object->getName()) + " (" + object->getObjectTypeName() + ")";
        }
        if (ref.id.isValid()) {
            return String("<unresolved ") + std::to_string(static_cast<UInt64>(ref.id.asset_id)) + ">";
        }
        return "None";
    }

    bool InspectorPanel::DrawJsonValue(Json& value, const bool read_only) {
        if (value.is_boolean()) {
            bool v = value.get<bool>();
            if (read_only) {
                ImGui::TextDisabled("%s", v ? "true" : "false");
                return false;
            }
            if (ImGui::Checkbox("##value", &v)) {
                value = v;
                return true;
            }
            return false;
        }
        if (value.is_number_integer()) {
            ImS64 v = value.get<ImS64>();
            if (read_only) {
                ImGui::TextDisabled("%lld", static_cast<long long>(v));
                return false;
            }
            if (ImGui::InputScalar("##value", ImGuiDataType_S64, &v)) {
                value = static_cast<int64_t>(v);
                return true;
            }
            return false;
        }
        if (value.is_number_unsigned()) {
            ImU64 v = value.get<ImU64>();
            if (read_only) {
                ImGui::TextDisabled("%llu", static_cast<unsigned long long>(v));
                return false;
            }
            if (ImGui::InputScalar("##value", ImGuiDataType_U64, &v)) {
                value = static_cast<uint64_t>(v);
                return true;
            }
            return false;
        }
        if (value.is_number_float()) {
            double v = value.get<double>();
            if (read_only) {
                ImGui::TextDisabled("%.6g", v);
                return false;
            }
            if (ImGui::DragScalar("##value", ImGuiDataType_Double, &v, kDragSpeed, nullptr, nullptr, "%.6g")) {
                value = v;
                return true;
            }
            return false;
        }
        if (value.is_string()) {
            std::array<char, 1024> buffer{};
            const std::string current = value.get<std::string>();
            std::snprintf(buffer.data(), buffer.size(), "%s", current.c_str());
            if (read_only) {
                ImGui::TextDisabled("%s", current.c_str());
                return false;
            }
            if (ImGui::InputText("##value", buffer.data(), buffer.size())) {
                value = std::string(buffer.data());
                return true;
            }
            return false;
        }
        if (value.is_object()) {
            bool changed = false;
            for (auto& [name, child] : value.items()) {
                changed |= DrawJsonMember(String(name), child, read_only);
            }
            return changed;
        }
        if (value.is_array()) {
            bool changed = false;
            for (std::size_t i = 0; i < value.size(); ++i) {
                ImGui::PushID(static_cast<int>(i));
                if (value[i].is_object() || value[i].is_array()) {
                    const bool open = ImGui::TreeNodeEx("##array", ImGuiTreeNodeFlags_SpanAvailWidth,
                        "[%zu]", i);
                    if (open) {
                        changed |= DrawJsonValue(value[i], read_only);
                        ImGui::TreePop();
                    }
                }
                else {
                    ImGui::Text("[%zu]", i);
                    ImGui::SameLine();
                    changed |= DrawJsonValue(value[i], read_only);
                }
                ImGui::PopID();
            }
            return changed;
        }

        ImGui::TextDisabled("null");
        return false;
    }

    bool InspectorPanel::DrawJsonMember(const String& name, Json& value, const bool read_only) {
        ImGui::PushID(name.c_str());
        bool changed = false;

        if (value.is_object() || value.is_array()) {
            const bool open = ImGui::TreeNodeEx("##value", ImGuiTreeNodeFlags_SpanAvailWidth,
                "%s", name.c_str());
            if (open) {
                changed = DrawJsonValue(value, read_only);
                ImGui::TreePop();
            }
        }
        else {
            ImGui::AlignTextToFramePadding();
            ImGui::TextUnformatted(name.c_str());
            ImGui::SameLine();
            changed = DrawJsonValue(value, read_only);
        }

        ImGui::PopID();
        return changed;
    }

    bool InspectorPanel::DrawScalarFloat(const char* label, float* value, const FieldInfo& field) {
        if (field.has_range) {
            return ImGui::SliderFloat(label, value, field.range_min, field.range_max, "%.3f",
                ImGuiSliderFlags_AlwaysClamp);
        }
        return ImGui::DragFloat(label, value, kDragSpeed, 0.0f, 0.0f, "%.3f");
    }

    bool InspectorPanel::DrawScalarInt(const char* label, int* value, const FieldInfo& field) {
        if (field.has_range) {
            return ImGui::SliderInt(label, value, static_cast<int>(field.range_min),
                static_cast<int>(field.range_max), "%d", ImGuiSliderFlags_AlwaysClamp);
        }
        return ImGui::DragInt(label, value, 1.0f);
    }

    template <typename T, int N, typename DrawComponent>
    bool InspectorPanel::DrawVector(const char* id, T* vector, const FieldInfo& field, DrawComponent draw_component) {
        static const char* kAxes[4] = {"X", "Y", "Z", "W"};
        static const ImVec4 kAxisColors[4] = {
            ImVec4(0.95f, 0.35f, 0.35f, 1.0f),
            ImVec4(0.45f, 0.85f, 0.35f, 1.0f),
            ImVec4(0.35f, 0.55f, 0.95f, 1.0f),
            ImVec4(0.80f, 0.80f, 0.80f, 1.0f)
        };
        using Index = typename T::length_type;
        const ImGuiStyle& style = ImGui::GetStyle();
        const float available = ImGui::GetContentRegionAvail().x;
        const float reserved = N * (ImGui::CalcTextSize("X").x + style.ItemInnerSpacing.x) +
            (N - 1) * style.ItemSpacing.x;
        const float part = std::max(1.0f, (available - reserved) / static_cast<float>(N));

        bool changed = false;
        ImGui::BeginGroup();
        for (int i = 0; i < N; ++i) {
            if (i > 0) {
                ImGui::SameLine(0.0f, style.ItemSpacing.x);
            }
            ImGui::TextColored(kAxisColors[i], "%s", kAxes[i]);
            ImGui::SameLine(0.0f, style.ItemInnerSpacing.x);
            ImGui::SetNextItemWidth(i + 1 == N ? -FLT_MIN : part);
            ImGui::PushID(i);
            changed |= draw_component("v", &((*vector)[static_cast<Index>(i)]));
            ImGui::PopID();
        }
        ImGui::EndGroup();
        return changed;
    }

    const Json* InspectorPanel::ResolveJsonPath(const Json& root, const FieldPath& path) {
        const Json* node = &root;
        for (const String& key : path) {
            if (!node->is_object()) {
                return nullptr;
            }
            const auto it = node->find(key.c_str());
            if (it == node->end()) {
                return nullptr;
            }
            node = &(*it);
        }
        return node;
    }

    void InspectorPanel::WriteJsonPatch(const ComponentDB::Entry& entry, void* component, const FieldPath& path, Json value) {
        if (!entry.readJson || path.empty()) {
            return;
        }
        Json patch = Json::object();
        Json* node = &patch;
        for (Size_t i = 0; i + 1 < path.size(); ++i) {
            (*node)[path[i].c_str()] = Json::object();
            node = &((*node)[path[i].c_str()]);
        }
        (*node)[path.back().c_str()] = std::move(value);
        entry.readJson(component, patch);
    }

    const EnumValue* InspectorPanel::DrawEnumField(const FieldInfo& field, const Json* enum_source, const FieldPath& path) {
        Int64 current = 0;
        if (enum_source != nullptr) {
            if (const Json* node = ResolveJsonPath(*enum_source, path); node != nullptr && node->is_number_integer()) {
                current = node->get<Int64>();
            }
        }
        int current_index = -1;
        const char* preview = "Unknown";
        for (Size_t i = 0; i < field.enums.size(); ++i) {
            if (field.enums[i].second == current) {
                current_index = static_cast<int>(i);
                preview = field.enums[i].first;
            }
        }

        const EnumValue* selected = nullptr;
        if (ImGui::BeginCombo("##value", preview)) {
            for (Size_t i = 0; i < field.enums.size(); ++i) {
                const bool active = static_cast<int>(i) == current_index;
                if (ImGui::Selectable(field.enums[i].first, active) && !active) {
                    selected = field.enums.data() + i;
                }
            }
            ImGui::EndCombo();
        }
        return selected;
    }

    void InspectorPanel::DrawMaterialArray(const void* value) {
        const auto& materials = *static_cast<const DynamicArray<PPtr<Material>>*>(value);
        if (materials.empty()) {
            ImGui::TextDisabled("None");
            return;
        }
        for (const auto& material : materials) {
            ImGui::TextUnformatted(DescribeAssetRef(&material).c_str());
        }
    }

    bool InspectorPanel::DrawOpaqueStruct(const ComponentDB::Entry& entry, void* component, const FieldInfo& field,
                                          void* value, const FieldPath& path) {
        if (field.type_name == "UUID") {
            const auto* id = static_cast<const UUID*>(value);
            ImGui::TextDisabled("%016llx", static_cast<unsigned long long>(static_cast<UInt64>(*id)));
            return false;
        }
        if (field.type_name == kMaterialArrayType) {
            DrawMaterialArray(value);
            return false;
        }
        if (!entry.writeJson || path.empty()) {
            ImGui::TextDisabled("%s", field.type_name.c_str());
            return false;
        }

        const Json snapshot = entry.writeJson(component);
        const Json* node = ResolveJsonPath(snapshot, path);
        if (node == nullptr) {
            ImGui::TextDisabled("%s", field.type_name.c_str());
            return false;
        }
        Json member = *node;
        ImGui::PushID("json");
        const bool changed = DrawJsonValue(member, false);
        ImGui::PopID();
        if (changed) {
            WriteJsonPatch(entry, component, path, std::move(member));
        }
        return changed;
    }

    bool InspectorPanel::DrawFieldValue(Entity& entity, const ComponentDB::Entry& entry, void* component, FieldInfo& field,
                                        void* value, const FieldPath& path, const Json* enum_source) {
        switch (field.type) {
        case FieldType::Bool:
            return ImGui::Checkbox("##value", static_cast<bool*>(value));
        case FieldType::I32:
            return DrawScalarInt("##value", static_cast<Int32*>(value), field);
        case FieldType::U32:
            return ImGui::DragScalar("##value", ImGuiDataType_U32, value, 1.0f);
        case FieldType::F32:
            return DrawScalarFloat("##value", static_cast<float*>(value), field);
        case FieldType::F64:
            return ImGui::DragScalar("##value", ImGuiDataType_Double, value, kDragSpeed, nullptr, nullptr, "%.6g");
        case FieldType::String: {
            auto* text = static_cast<String*>(value);
            const bool changed = InputTextResizable("##value", *text);
            if (changed && entry.name == "TagComponent" && field.name == "tag") {
                entity.getComponent<TagComponent>().setTag(*text);
            }
            return changed;
        }
        case FieldType::Enum: {
            if (const EnumValue* selected = DrawEnumField(field, enum_source, path)) {
                WriteJsonPatch(entry, component, path, Json(selected->second));
                return true;
            }
            return false;
        }
        case FieldType::Vec2:
            return DrawVector<Vector2f, 2>("##value", static_cast<Vector2f*>(value), field,
                [&](const char* label, float* v) { return DrawScalarFloat(label, v, field); });
        case FieldType::Vec3:
            return DrawVector<Vector3f, 3>("##value", static_cast<Vector3f*>(value), field,
                [&](const char* label, float* v) { return DrawScalarFloat(label, v, field); });
        case FieldType::Vec4:
            return DrawVector<Vector4f, 4>("##value", static_cast<Vector4f*>(value), field,
                [&](const char* label, float* v) { return DrawScalarFloat(label, v, field); });
        case FieldType::Vec2i:
            return DrawVector<Vector2i, 2>("##value", static_cast<Vector2i*>(value), field,
                [&](const char* label, int* v) { return DrawScalarInt(label, v, field); });
        case FieldType::Vec3i:
            return DrawVector<Vector3i, 3>("##value", static_cast<Vector3i*>(value), field,
                [&](const char* label, int* v) { return DrawScalarInt(label, v, field); });
        case FieldType::Vec4i:
            return DrawVector<Vector4i, 4>("##value", static_cast<Vector4i*>(value), field,
                [&](const char* label, int* v) { return DrawScalarInt(label, v, field); });
        case FieldType::Color:
            return ImGui::ColorEdit4("##value", static_cast<float*>(value));
        case FieldType::Ptr:
            ImGui::TextDisabled("%s", DescribeAssetRef(value).c_str());
            return false;
        case FieldType::Struct:
            return DrawOpaqueStruct(entry, component, field, value, path);
        default:
            ImGui::TextDisabled("%s", field.type_name.c_str());
            return false;
        }
    }

    void InspectorPanel::DrawFieldList(DynamicArray<FieldInfo>& fields, Entity& entity, const ComponentDB::Entry& entry,
                                       void* component, void* owner, FieldPath& path, const String& label_prefix,
                                       const Json* enum_source) {
        for (FieldInfo& field : fields) {
            if (field.hidden) {
                continue;
            }
            path.push_back(field.name);
            const String label = label_prefix.empty() ? field.label : label_prefix + " / " + field.label;

            if (field.has_nested) {
                void* nested_owner = field.accessor.get(owner);
                ImGui::PushID(field.name.c_str());
                if (nested_owner != nullptr) {
                    DrawFieldList(field.nested, entity, entry, component, nested_owner, path, label, enum_source);
                }
                ImGui::PopID();
                path.pop_back();
                continue;
            }

            ImGui::TableNextColumn();
            ImGui::AlignTextToFramePadding();
            ImGui::TextUnformatted(label.c_str());
            if (!field.tooltip.empty() && ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
                ImGui::SetTooltip("%s", field.tooltip.c_str());
            }
            ImGui::TableNextColumn();

            void* value = field.accessor.get(owner);
            if (value != nullptr) {
                ImGui::PushID(field.name.c_str());
                ImGui::BeginDisabled(field.read_only);
                const bool changed = DrawFieldValue(entity, entry, component, field, value, path, enum_source);
                ImGui::EndDisabled();
                ImGui::PopID();
                if (changed) {
                    ComponentDB::self().markComponentDirty(entity, entry.name);
                }
            }
            path.pop_back();
        }
    }

    void InspectorPanel::DrawHierarchySummary(Entity& entity) {
        if (!entity.hasComponent<HierarchyComponent>()) {
            return;
        }
        const auto& hierarchy = entity.getComponent<HierarchyComponent>();
        Scene* scene = entity.getScene();
        String parent_label = "None";
        Entity parent = hierarchy.parent;
        if (parent.valid() && scene != nullptr && scene->registry().valid(parent.handle())) {
            parent_label = parent.name();
        }
        ImGui::Text("Parent: %s", parent_label.c_str());
        ImGui::Text("Children: %zu", hierarchy.children.size());
    }

    void InspectorPanel::NotifyMeshRendererChanged(Entity& entity) {
        ComponentDB::self().markComponentDirty(entity, "MeshRendererComponent");
        RenderCommandQueue::UpdatePrimitiveMaterials(entity.uuid());
    }

    void InspectorPanel::DrawMaterialEditor(const String& label, Material* material, Entity& entity) {
        if (material == nullptr) {
            ImGui::TextDisabled("%s: None", label.c_str());
            return;
        }
        if (!ImGui::CollapsingHeader(label.c_str(), ImGuiTreeNodeFlags_DefaultOpen)) {
            return;
        }
        ImGui::PushID(label.c_str());

        Float metallic = material->getMetallic();
        if (ImGui::SliderFloat("Metallic", &metallic, 0.0f, 1.0f, "%.2f")) {
            material->setMetallic(metallic);
            NotifyMeshRendererChanged(entity);
        }
        Float roughness = material->getRoughness();
        if (ImGui::SliderFloat("Roughness", &roughness, 0.0f, 1.0f, "%.2f")) {
            material->setRoughness(roughness);
            NotifyMeshRendererChanged(entity);
        }
        Vector3f emissive = material->getEmissive();
        if (ImGui::ColorEdit3("Emissive", &emissive.x, ImGuiColorEditFlags_Float)) {
            material->setEmissive(emissive);
            NotifyMeshRendererChanged(entity);
        }

        static constexpr std::array<const char*, 4> kTextureSlots = {
            "Base Color", "Normal", "Metallic Roughness", "Emissive"
        };
        const std::array<const PPtr<Texture2D>*, 4> texture_slots = {
            &material->getBaseColorTexture(), &material->getNormalTexture(),
            &material->getMetallicRoughnessTexture(), &material->getEmissiveTexture()
        };
        for (Size_t slot = 0; slot < texture_slots.size(); ++slot) {
            const Texture2D* texture = texture_slots[slot]->get();
            if (texture != nullptr) {
                ImGui::BulletText("%s: %s", kTextureSlots[slot], texture->getName().c_str());
            }
            else {
                ImGui::BulletText("%s: None", kTextureSlots[slot]);
            }
        }
        ImGui::PopID();
    }

    void InspectorPanel::DrawMeshRendererComponent(Entity& entity, void* component) {
        auto& mesh = *static_cast<MeshRendererComponent*>(component);

        if (ImGui::BeginTable("fields", 2, ImGuiTableFlags_SizingStretchProp)) {
            ImGui::TableSetupColumn("label", ImGuiTableColumnFlags_WidthStretch, 0.42f);
            ImGui::TableSetupColumn("value", ImGuiTableColumnFlags_WidthStretch, 0.58f);

            ImGui::TableNextColumn();
            ImGui::AlignTextToFramePadding();
            ImGui::TextUnformatted("Mesh");
            ImGui::TableNextColumn();
            ImGui::TextDisabled("%s", DescribeAssetRef(&mesh.mesh).c_str());

            ImGui::TableNextColumn();
            ImGui::AlignTextToFramePadding();
            ImGui::TextUnformatted("Section Index");
            ImGui::TableNextColumn();
            if (ImGui::DragInt("##section_index", &mesh.section_index, 0.5f, 0, 1024, "%d",
                               ImGuiSliderFlags_AlwaysClamp)) {
                mesh.dirty = true;
            }

            ImGui::TableNextColumn();
            ImGui::AlignTextToFramePadding();
            ImGui::TextUnformatted("Visible");
            ImGui::TableNextColumn();
            if (ImGui::Checkbox("##visible", &mesh.visible)) {
                mesh.dirty = true;
            }

            ImGui::TableNextColumn();
            ImGui::AlignTextToFramePadding();
            ImGui::TextUnformatted("Cast Shadow");
            ImGui::TableNextColumn();
            if (ImGui::Checkbox("##cast_shadow", &mesh.cast_shadow)) {
                mesh.dirty = true;
            }

            ImGui::TableNextColumn();
            ImGui::AlignTextToFramePadding();
            ImGui::TextUnformatted("Mobility");
            ImGui::TableNextColumn();
            EnumValueList mobility_values;
            const int current = static_cast<int>(mesh.mobility);
            if (TypeMeta::get_enum_values("PrimitiveMobility", mobility_values)) {
                const char* preview = "Unknown";
                for (const auto& [enum_name, enum_value] : mobility_values) {
                    if (enum_value == current) {
                        preview = enum_name;
                    }
                }
                if (ImGui::BeginCombo("##mobility", preview)) {
                    for (const auto& [enum_name, enum_value] : mobility_values) {
                        if (ImGui::Selectable(enum_name, enum_value == current) && enum_value != current) {
                            mesh.mobility = static_cast<PrimitiveMobility>(enum_value);
                            mesh.dirty = true;
                        }
                    }
                    ImGui::EndCombo();
                }
            }
            else {
                ImGui::TextDisabled("%d", current);
            }
            ImGui::EndTable();
        }

        ImGui::SeparatorText("Materials");
        if (mesh.override_materials.empty()) {
            ImGui::TextDisabled("None (using mesh materials)");
        }
        for (Size_t i = 0; i < mesh.override_materials.size(); ++i) {
            ImGui::PushID(static_cast<int>(i));
            Material* material = mesh.override_materials[i].get();
            const String label = "Material " + std::to_string(i);
            if (material != nullptr) {
                const String titled = label + ": " + material->getName();
                DrawMaterialEditor(titled, material, entity);
            }
            else {
                ImGui::TextDisabled("%s: None", label.c_str());
            }
            ImGui::PopID();
        }
    }

    void InspectorPanel::DrawComponentBody(Entity& entity, const ComponentDB::Entry& entry, void* component) {
        if (entry.name == "HierarchyComponent") {
            DrawHierarchySummary(entity);
            return;
        }
        if (entry.name == "MeshRendererComponent") {
            DrawMeshRendererComponent(entity, component);
            return;
        }
        TypeInfo& type = TypeInfoFor(entry.name);
        if (!type.valid) {
            ImGui::TextDisabled("No editable fields");
            return;
        }

        Json enum_source;
        const Json* enums = nullptr;
        if (type.has_enum && entry.writeJson) {
            enum_source = entry.writeJson(component);
            enums = &enum_source;
        }

        ImGui::PushID("fields");
        if (ImGui::BeginTable("fields", 2, ImGuiTableFlags_SizingStretchProp)) {
            ImGui::TableSetupColumn("label", ImGuiTableColumnFlags_WidthStretch, 0.42f);
            ImGui::TableSetupColumn("value", ImGuiTableColumnFlags_WidthStretch, 0.58f);
            FieldPath path;
            DrawFieldList(type.fields, entity, entry, component, component, path, String{}, enums);
            ImGui::EndTable();
        }
        ImGui::PopID();
    }

    bool InspectorPanel::CanPasteInto(const ComponentDB::Entry& entry) {
        return s_clipboard_valid && entry.readJson != nullptr && s_clipboard_type == entry.name;
    }

    void InspectorPanel::DrawAddComponent(Entity& entity) {
        auto& db = ComponentDB::self();
        if (ImGui::Button("Add Component", ImVec2(ImGui::GetContentRegionAvail().x, 0.0f))) {
            ImGui::OpenPopup("add_component");
        }
        if (!ImGui::BeginPopup("add_component")) {
            return;
        }

        static ImGuiTextFilter filter;
        filter.Draw("##add_filter", ImGui::GetContentRegionAvail().x);
        for (const auto& entry : db.entries()) {
            if (!entry.canAdd() || entry.contains(entity)) {
                continue;
            }
            const String label = BeautifyName(entry.name, true);
            if (!filter.PassFilter(label.c_str())) {
                continue;
            }
            if (ImGui::Selectable(label.c_str())) {
                db.addComponent(entity, entry.name);
                ImGui::CloseCurrentPopup();
            }
        }

        const ComponentDB::Entry* copied = s_clipboard_valid ? db.find(s_clipboard_type) : nullptr;
        if (copied != nullptr && copied->canAdd() && !copied->contains(entity)) {
            const String paste_label = "Paste As New: " + BeautifyName(s_clipboard_type, true);
            if (filter.PassFilter(paste_label.c_str())) {
                ImGui::Separator();
                if (ImGui::Selectable(paste_label.c_str())) {
                    if (db.addComponent(entity, s_clipboard_type) && copied->readJson) {
                        void* component = copied->get(entity);
                        if (component != nullptr) {
                            copied->readJson(component, s_clipboard_json);
                        }
                    }
                    ImGui::CloseCurrentPopup();
                }
            }
        }
        ImGui::EndPopup();
    }

    void InspectorPanel::DrawManagedComponents(Entity entity) {
        auto* script_system = GetScriptSystem();
        auto* runtime = script_system ? script_system->getScriptRuntime() : nullptr;
        if (!runtime) return;

        static uint64_t s_cached_uuid = 0;
        static DynamicArray<Pair<String, Json>> s_cached_components;
        static Bool s_cache_valid = false;

        const uint64_t entity_uuid = static_cast<uint64_t>(entity.uuid());
        if (entity_uuid != s_cached_uuid || !s_cache_valid) {
            s_cached_uuid = entity_uuid;
            s_cache_valid = runtime->getEntityManagedComponentFields(entity_uuid, s_cached_components);
        }

        ImGui::AlignTextToFramePadding();
        ImGui::TextDisabled("Managed");
        ImGui::SameLine();
        if (ImGui::SmallButton("Refresh##managed")) {
            s_cache_valid = runtime->getEntityManagedComponentFields(entity_uuid, s_cached_components);
        }

        if (!s_cache_valid) return;

        for (auto& [type_name, fields] : s_cached_components) {
            ImGui::PushID(type_name.c_str());
            String title = type_name;
            const auto dot = title.find_last_of('.');
            if (dot != String::npos) {
                title = title.substr(dot + 1);
            }
            if (ImGui::CollapsingHeader(title.c_str(), ImGuiTreeNodeFlags_DefaultOpen)) {
                if (DrawJsonValue(fields, false)) {
                    runtime->setEntityManagedComponentFields(entity_uuid, type_name, fields);
                }
            }
            ImGui::PopID();
        }
    }

    void InspectorPanel::DrawComponents(Entity& entity) {
        auto& db = ComponentDB::self();
        for (const auto& entry : db.entries()) {
            if (entry.name == "IDComponent" || entry.name == "ActiveComponent") {
                continue;
            }
            if (!entry.contains(entity)) {
                continue;
            }
            void* component = entry.get(entity);
            if (component == nullptr) {
                continue;
            }

            const String title = BeautifyName(entry.name, true);
            ImGui::PushID(entry.name.c_str());
            const bool open = ImGui::CollapsingHeader(title.c_str(), ImGuiTreeNodeFlags_DefaultOpen);

            bool reset = false;
            bool remove = false;
            if (ImGui::BeginPopupContextItem("component_menu")) {
                if (ImGui::MenuItem("Reset", nullptr, false, entry.add != nullptr)) {
                    reset = true;
                }
                if (ImGui::MenuItem("Remove Component", nullptr, false, entry.addable)) {
                    remove = true;
                }
                if (ImGui::MenuItem("Copy Component", nullptr, false, entry.writeJson != nullptr)) {
                    s_clipboard_type = entry.name;
                    s_clipboard_json = entry.writeJson(component);
                    s_clipboard_valid = true;
                }
                if (ImGui::MenuItem("Paste Component Values", nullptr, false, CanPasteInto(entry))) {
                    entry.readJson(component, s_clipboard_json);
                    db.markComponentDirty(entity, entry.name);
                }
                ImGui::EndPopup();
            }

            if (remove) {
                db.removeComponent(entity, entry.name);
                ImGui::PopID();
                continue;
            }
            if (reset) {
                entry.remove(entity);
                entry.add(entity);
                ImGui::PopID();
                continue;
            }
            if (open) {
                DrawComponentBody(entity, entry, component);
            }
            ImGui::PopID();
        }
        DrawAddComponent(entity);
        DrawManagedComponents(entity);
    }

    void InspectorPanel::DrawObjectHeader(Entity& entity) {
        auto& db = ComponentDB::self();
        ImGui::PushID("header");

        if (entity.hasComponent<ActiveComponent>()) {
            auto& active = entity.getComponent<ActiveComponent>();
            bool enabled = active.active_self;
            if (ImGui::Checkbox("##active", &enabled)) {
                active.setActive(enabled);
            }
            ImGui::SameLine();
        }

        String& name = entity.getComponent<IDComponent>().name;
        ImGui::SetNextItemWidth(-FLT_MIN);
        if (InputTextResizable("##name", name)) {
            db.markComponentDirty(entity, "IDComponent");
        }
        ImGui::PopID();

        ImGui::TextDisabled("%s   UUID: %016llx", KindLabel(KindOf(entity)),
            static_cast<unsigned long long>(static_cast<UInt64>(entity.uuid())));
        ImGui::Separator();
    }

    void InspectorPanel::Render() {
        ImGui::Begin("Inspector");
        Scene* scene = GetWorld() ? GetWorld()->getActiveScene() : nullptr;
        Entity entity = DebugImGui::GetSelectedEntity();
        if (scene == nullptr || !entity.valid() || entity.getScene() != scene ||
            !scene->registry().valid(entity.handle()) || !entity.hasComponent<IDComponent>()) {
            ImGui::TextDisabled("No entity selected.");
            ImGui::End();
            return;
        }

        ImGui::PushID(static_cast<int>(static_cast<ui32>(entity)));
        DrawObjectHeader(entity);
        DrawComponents(entity);
        ImGui::PopID();
        ImGui::End();
    }

} // namespace dodoe

#endif//DODOE_DEBUG_ENABLED && DODOE_IMGUI_ENABLED
