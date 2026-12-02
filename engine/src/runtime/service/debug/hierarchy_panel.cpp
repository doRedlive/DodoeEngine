// do@Redlive

#include "hierarchy_panel.h"

#if defined(DODOE_DEBUG_ENABLED) && defined(DODOE_IMGUI_ENABLED)

#include "imgui/imgui.h"
#include "imgui_internal.h"

#include "runtime/core/context/system_context.h"
#include "runtime/core/meta/component_db.h"
#include "runtime/function/world/components/active_component.h"
#include "runtime/function/world/components/hierarchy_component.h"
#include "runtime/function/world/components/id_component.h"
#include "runtime/function/world/components/mesh_renderer_component.h"
#include "runtime/function/world/components/tag_component.h"
#include "runtime/function/world/world.h"
#include "runtime/service/camera/fly_camera_layer.h"

#include "debug_imgui.h"
#include "editor_selection.h"
#include "scene_inspection.h"

#include <algorithm>
#include <array>
#include <cstring>

namespace dodoe {

    void HierarchyPanel::Render() {
        ImGui::Begin("Hierarchy");
        Scene* scene = GetWorld() ? GetWorld()->getActiveScene() : nullptr;
        if (scene == nullptr) {
            ImGui::TextDisabled("No active scene.");
            ImGui::End();
            return;
        }

        DrawToolbar(*scene);
        ImGui::Separator();

        ChildMap children;
        DynamicArray<Entity> roots;
        BuildChildIndex(*scene, children, roots);

        s_visible_order.clear();
        DrawRows(*scene, children, roots, 0, s_visible_order);

        if (s_visible_order.empty()) {
            ImGui::TextDisabled("No entities. Use + to create one.");
        }
        ImGui::TextDisabled("%zu entities", s_visible_order.size());

        HandleRowKeyboard(*scene);
        ImGui::End();
    }

    void HierarchyPanel::DrawToolbar(Scene& scene) {
        if (ImGui::SmallButton("+")) {
            Entity entity = CreateEntity(scene, Entity{}, "Entity");
            EditorSelection::SetPrimary(entity);
        }
        if (ImGui::IsItemHovered()) {
            ImGui::SetTooltip("New entity");
        }
        ImGui::SameLine();

        Entity primary = EditorSelection::Primary();
        ImGui::BeginDisabled(!primary.valid());
        if (ImGui::SmallButton("+ Child")) {
            Entity entity = CreateEntity(scene, primary, "Child");
            EditorSelection::SetPrimary(entity);
            s_expanded.insert(primary.uuid());
        }
        ImGui::SameLine();
        if (ImGui::SmallButton("Duplicate")) {
            DuplicateSelection(scene);
        }
        ImGui::SameLine();
        if (ImGui::SmallButton("Delete")) {
            DeleteSelection(scene);
        }
        ImGui::EndDisabled();
        ImGui::SameLine();

        if (ImGui::SmallButton("Collapse All")) {
            s_expanded.clear();
        }
        ImGui::SameLine();
        if (ImGui::SmallButton("Show All")) {
            const auto all = scene.getEntities();
            for (Entity entity : all) {
                SetHidden(entity, false);
            }
        }
    }

    void HierarchyPanel::BuildChildIndex(Scene& scene, ChildMap& children, DynamicArray<Entity>& roots) {
        const auto all = scene.getEntities();
        children.reserve(all.size());
        for (Entity entity : all) {
            if (!entity.valid() || !scene.registry().valid(entity.handle())) {
                continue;
            }
            UUID parent_uuid(0);
            if (entity.hasComponent<HierarchyComponent>()) {
                Entity parent = entity.getComponent<HierarchyComponent>().parent;
                if (parent.valid() && scene.registry().valid(parent.handle())) {
                    parent_uuid = parent.uuid();
                }
            }
            if (parent_uuid == UUID(0)) {
                roots.push_back(entity);
            }
            else {
                children[parent_uuid].push_back(entity);
            }
        }
    }

    bool HierarchyPanel::HasChildren(const ChildMap& children, Entity& entity) {
        const auto it = children.find(entity.uuid());
        return it != children.end() && !it->second.empty();
    }

    bool HierarchyPanel::IsHidden(Entity& entity) {
        return entity.hasComponent<ActiveComponent>() && !entity.getComponent<ActiveComponent>().active_self;
    }

    void HierarchyPanel::SetHidden(Entity& entity, const bool hidden) {
        if (entity.hasComponent<MeshRendererComponent>()) {
            auto& renderer = entity.getComponent<MeshRendererComponent>();
            if (renderer.visible == hidden) {
                renderer.visible = !hidden;
                renderer.dirty = true;
            }
            return;
        }
        if (entity.hasComponent<ActiveComponent>()) {
            entity.getComponent<ActiveComponent>().setActive(!hidden);
        }
    }

    void HierarchyPanel::DrawKindIcon(ImDrawList* draw_list, const ImVec2& center, const float radius,
                                      const EntityKind kind) {
        const ImU32 color = ImGui::GetColorU32(ImVec4(0.65f, 0.72f, 0.85f, 1.0f));
        switch (kind) {
        case EntityKind::Light:
            draw_list->AddCircleFilled(center, radius, ImGui::GetColorU32(ImVec4(1.0f, 0.85f, 0.35f, 1.0f)));
            break;
        case EntityKind::Camera:
            draw_list->AddRect(ImVec2(center.x - radius, center.y - radius * 0.7f),
                ImVec2(center.x + radius, center.y + radius * 0.7f),
                ImGui::GetColorU32(ImVec4(0.45f, 0.75f, 1.0f, 1.0f)), 0.0f, 0, 1.5f);
            break;
        case EntityKind::Mesh:
            draw_list->AddTriangleFilled(
                ImVec2(center.x, center.y - radius),
                ImVec2(center.x - radius, center.y + radius),
                ImVec2(center.x + radius, center.y + radius),
                ImGui::GetColorU32(ImVec4(0.45f, 0.85f, 0.50f, 1.0f)));
            break;
        case EntityKind::Sprite:
            draw_list->AddRectFilled(ImVec2(center.x - radius * 0.8f, center.y - radius * 0.8f),
                ImVec2(center.x + radius * 0.8f, center.y + radius * 0.8f),
                ImGui::GetColorU32(ImVec4(0.40f, 0.85f, 0.85f, 1.0f)));
            break;
        case EntityKind::Audio:
            draw_list->AddCircle(center, radius, ImGui::GetColorU32(ImVec4(1.0f, 0.65f, 0.35f, 1.0f)), 12, 1.5f);
            break;
        case EntityKind::Physics:
            draw_list->AddConvexPolyFilled(std::array<ImVec2, 4>{
                ImVec2(center.x, center.y - radius),
                ImVec2(center.x + radius, center.y),
                ImVec2(center.x, center.y + radius),
                ImVec2(center.x - radius, center.y)
            }.data(), 4, ImGui::GetColorU32(ImVec4(0.80f, 0.55f, 0.95f, 1.0f)));
            break;
        default:
            draw_list->AddCircleFilled(center, radius * 0.45f, color);
            break;
        }
    }

    void HierarchyPanel::DrawEye(ImDrawList* draw_list, const ImVec2& center, const float radius, const bool visible) {
        const ImU32 color = ImGui::GetColorU32(visible ? ImVec4(0.75f, 0.80f, 0.85f, 1.0f)
                                                       : ImVec4(0.45f, 0.48f, 0.52f, 1.0f));
        draw_list->AddCircle(center, radius, color, 16, 1.5f);
        if (visible) {
            draw_list->AddCircleFilled(center, radius * 0.4f, color);
        }
        else {
            const float offset = radius * 0.8f;
            draw_list->AddLine(ImVec2(center.x - offset, center.y + offset),
                ImVec2(center.x + offset, center.y - offset), color, 1.5f);
        }
    }

    void HierarchyPanel::DrawRows(Scene& scene, const ChildMap& children, const DynamicArray<Entity>& entities,
                                  const int depth, DynamicArray<Entity>& visible_order) {
        for (Entity entity : entities) {
            if (!entity.valid() || !scene.registry().valid(entity.handle())) {
                continue;
            }
            visible_order.push_back(entity);
            DrawEntityRow(scene, children, entity, depth, visible_order);
        }
    }

    void HierarchyPanel::DrawEntityRow(Scene& scene, const ChildMap& children, Entity entity, const int depth,
                                       DynamicArray<Entity>& visible_order) {
        const bool is_leaf = !HasChildren(children, entity);
        const bool expanded = !is_leaf && s_expanded.contains(entity.uuid());
        const bool selected = EditorSelection::Multi().contains(entity.uuid());
        const bool hidden = IsHidden(entity);
        const String& name = entity.name();

        ImGui::PushID(static_cast<int>(static_cast<ui32>(entity)));
        if (depth > 0) {
            ImGui::Indent(kIndentWidth * static_cast<float>(depth));
        }

        const ImGuiStyle& style = ImGui::GetStyle();
        const float line_height = ImGui::GetTextLineHeight();
        const float row_height = line_height + style.FramePadding.y;
        const ImVec2 row_min = ImGui::GetCursorScreenPos();
        const float row_width = ImGui::GetContentRegionAvail().x;
        const ImVec2 row_max(row_min.x + row_width, row_min.y + row_height);

        ImGui::InvisibleButton("##row", ImVec2(row_width, row_height));
        const bool hovered = ImGui::IsItemHovered();
        bool clicked = ImGui::IsItemClicked(ImGuiMouseButton_Left);
        const bool ctrl_down = ImGui::IsKeyDown(ImGuiMod_Ctrl);
        const bool rename_active = s_rename_active && s_rename_entity == entity;

        const ImVec2 mouse = ImGui::GetIO().MousePos;
        const bool in_arrow = !is_leaf && mouse.x >= row_min.x && mouse.x < row_min.x + kArrowWidth;
        const float eye_center_x = row_max.x - 10.0f;
        const ImVec2 eye_center(eye_center_x, row_min.y + row_height * 0.5f);
        const bool in_eye = hovered && mouse.x >= eye_center_x - 8.0f && mouse.x <= eye_center_x + 8.0f;

        ImDrawList* draw_list = ImGui::GetWindowDrawList();
        if (selected) {
            draw_list->AddRectFilled(row_min, row_max,
                ImGui::GetColorU32(hovered ? ImGuiCol_HeaderHovered : ImGuiCol_Header));
        }
        else if (hovered) {
            draw_list->AddRectFilled(row_min, row_max, ImGui::GetColorU32(ImGuiCol_HeaderHovered, 0.45f));
        }

        if (!is_leaf) {
            ImGui::RenderArrow(draw_list, ImVec2(row_min.x + 2.0f, row_min.y + (row_height - line_height) * 0.5f),
                ImGui::GetColorU32(ImGuiCol_Text), expanded ? ImGuiDir_Down : ImGuiDir_Right, 0.75f);
        }

        const float icon_center_x = row_min.x + kArrowWidth + kIconWidth * 0.5f;
        DrawKindIcon(draw_list, ImVec2(icon_center_x, row_min.y + row_height * 0.5f),
            line_height * 0.38f, KindOf(entity));

        char text_buffer[256];
        std::snprintf(text_buffer, sizeof(text_buffer), "%s", name.c_str());
        const ImU32 text_color = ImGui::GetColorU32(ImGuiCol_Text, hidden ? 0.45f : 1.0f);
        draw_list->AddText(ImVec2(row_min.x + kArrowWidth + kIconWidth, row_min.y + (row_height - line_height) * 0.5f),
            text_color, text_buffer);

        DrawEye(draw_list, eye_center, line_height * 0.32f, !hidden);
        if (in_eye && hovered) {
            ImGui::SetTooltip("Toggle visibility");
        }

        if (rename_active) {
            ImGui::SetCursorScreenPos(ImVec2(row_min.x + kArrowWidth + kIconWidth, row_min.y));
            ImGui::SetNextItemWidth(row_width - (kArrowWidth + kIconWidth) - 24.0f);
            if (InputTextResizable("##rename", s_rename_buffer) ||
                ImGui::IsKeyPressed(ImGuiKey_Enter, false)) {
                if (entity.hasComponent<IDComponent>()) {
                    entity.getComponent<IDComponent>().setName(s_rename_buffer);
                }
                s_rename_active = false;
                s_rename_entity = Entity{};
            }
            if (ImGui::IsItemDeactivatedAfterEdit() || ImGui::IsKeyPressed(ImGuiKey_Escape, false)) {
                s_rename_active = false;
                s_rename_entity = Entity{};
            }
            if (depth > 0) {
                ImGui::Unindent(kIndentWidth * static_cast<float>(depth));
            }
            ImGui::PopID();
            return;
        }

        if (clicked) {
            if (in_arrow) {
                if (expanded) {
                    s_expanded.erase(entity.uuid());
                }
                else {
                    s_expanded.insert(entity.uuid());
                }
            }
            else if (in_eye) {
                SetHidden(entity, !hidden);
            }
            else if (ctrl_down) {
                EditorSelection::ToggleMulti(entity.uuid());
                EditorSelection::SetPrimaryKeepMulti(entity);
            }
            else {
                EditorSelection::SetPrimary(entity);
            }
        }
        if (clicked && ImGui::IsMouseDoubleClicked(0) && !in_arrow && !in_eye) {
            s_rename_active = true;
            s_rename_entity = entity;
            s_rename_buffer = name;
        }

        if (ImGui::BeginPopupContextItem("row_menu")) {
            if (ImGui::MenuItem("Create Child", nullptr, false, true)) {
                Entity entity_child = CreateEntity(scene, entity, "Child");
                EditorSelection::SetPrimary(entity_child);
                s_expanded.insert(entity.uuid());
            }
            if (ImGui::MenuItem("Rename", nullptr, false, !s_rename_active)) {
                s_rename_active = true;
                s_rename_entity = entity;
                s_rename_buffer = name;
            }
            if (ImGui::MenuItem("Duplicate", nullptr, false, true)) {
                Entity parent{};
                if (entity.hasComponent<HierarchyComponent>()) {
                    parent = entity.getComponent<HierarchyComponent>().parent;
                }
                Entity cloned = DuplicateEntity(scene, entity, parent);
                EditorSelection::SetPrimary(cloned);
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Delete", nullptr, false, true)) {
                DestroyEntitySubtree(scene, entity);
                ImGui::EndPopup();
                if (depth > 0) {
                    ImGui::Unindent(kIndentWidth * static_cast<float>(depth));
                }
                ImGui::PopID();
                return;
            }
            ImGui::EndPopup();
        }

        if (depth > 0) {
            ImGui::Unindent(kIndentWidth * static_cast<float>(depth));
        }

        if (expanded) {
            const auto it = children.find(entity.uuid());
            if (it != children.end()) {
                if (depth + 1 < static_cast<int>(kMaxHierarchyDepth)) {
                    DrawRows(scene, children, it->second, depth + 1, visible_order);
                }
            }
        }

        ImGui::PopID();
    }

    Entity HierarchyPanel::CreateEntity(Scene& scene, Entity parent, const String& name) {
        Entity entity = scene.createEntity(name);
        if (parent.valid() && scene.registry().valid(parent.handle())) {
            AttachToParent(entity, parent);
        }
        return entity;
    }

    void HierarchyPanel::AttachToParent(Entity entity, Entity parent) {
        if (!entity.hasComponent<HierarchyComponent>()) {
            entity.addComponent<HierarchyComponent>();
        }
        auto& hierarchy = entity.getComponent<HierarchyComponent>();
        hierarchy.parent = parent;
        hierarchy.parent_uuid = parent.uuid();
        if (!parent.hasComponent<HierarchyComponent>()) {
            parent.addComponent<HierarchyComponent>();
        }
        auto& children = parent.getComponent<HierarchyComponent>().children;
        if (std::find(children.begin(), children.end(), entity) == children.end()) {
            children.push_back(entity);
        }
        if (entity.hasComponent<TransformComponent>()) {
            entity.getComponent<TransformComponent>().markChanged();
        }
    }

    void HierarchyPanel::DestroyEntitySubtree(Scene& scene, Entity entity) {
        if (!entity.valid() || !scene.registry().valid(entity.handle())) {
            return;
        }
        if (entity.hasComponent<HierarchyComponent>()) {
            auto& hierarchy = entity.getComponent<HierarchyComponent>();
            Entity parent = hierarchy.parent;
            if (parent.valid() && scene.registry().valid(parent.handle()) &&
                parent.hasComponent<HierarchyComponent>()) {
                auto& siblings = parent.getComponent<HierarchyComponent>().children;
                siblings.erase(std::remove(siblings.begin(), siblings.end(), entity), siblings.end());
            }
            const DynamicArray<Entity> children_to_destroy(hierarchy.children.begin(), hierarchy.children.end());
            for (Entity child : children_to_destroy) {
                DestroyEntitySubtree(scene, child);
            }
        }
        EditorSelection::Multi().erase(entity.uuid());
        if (EditorSelection::Primary().valid() && EditorSelection::Primary().uuid() == entity.uuid()) {
            EditorSelection::Primary() = Entity{};
        }
        if (s_rename_entity == entity) {
            s_rename_active = false;
            s_rename_entity = Entity{};
        }
        scene.destroyEntity(entity);
    }

    Entity HierarchyPanel::DuplicateEntity(Scene& scene, Entity source, Entity parent) {
        Entity clone = scene.createEntity(source.name() + " (Copy)");
        auto& db = ComponentDB::self();

        Entity src = source;
        for (const auto& entry : db.entries()) {
            if (entry.name == "IDComponent" || entry.name == "HierarchyComponent") {
                continue;
            }
            if (!entry.contains(src) || entry.writeJson == nullptr || entry.readJson == nullptr) {
                continue;
            }
            Json data = entry.writeJson(entry.get(src));
            if (!entry.contains(clone) && entry.add != nullptr) {
                entry.add(clone);
            }
            if (entry.contains(clone)) {
                entry.readJson(entry.get(clone), data);
            }
        }

        Entity parent_for_clone = parent;
        if (parent_for_clone.valid() && scene.registry().valid(parent_for_clone.handle())) {
            AttachToParent(clone, parent_for_clone);
        }
        if (src.hasComponent<HierarchyComponent>()) {
            const DynamicArray<Entity> source_children(src.getComponent<HierarchyComponent>().children.begin(),
                                                       src.getComponent<HierarchyComponent>().children.end());
            for (Entity child : source_children) {
                if (child.valid() && scene.registry().valid(child.handle())) {
                    DuplicateEntity(scene, child, clone);
                }
            }
        }
        return clone;
    }

    void HierarchyPanel::DeleteSelection(Scene& scene) {
        DynamicArray<UUID> to_delete(EditorSelection::Multi().begin(), EditorSelection::Multi().end());
        for (const UUID& uuid : to_delete) {
            Entity entity = scene.tryGetEntityByUUID(uuid);
            if (entity.valid() && scene.registry().valid(entity.handle())) {
                DestroyEntitySubtree(scene, entity);
            }
        }
        EditorSelection::Clear();
    }

    void HierarchyPanel::DuplicateSelection(Scene& scene) {
        Entity primary = EditorSelection::Primary();
        if (!primary.valid() || !scene.registry().valid(primary.handle())) {
            return;
        }
        Entity parent{};
        if (primary.hasComponent<HierarchyComponent>()) {
            parent = primary.getComponent<HierarchyComponent>().parent;
        }
        Entity cloned = DuplicateEntity(scene, primary, parent);
        EditorSelection::SetPrimary(cloned);
    }

    void HierarchyPanel::HandleRowKeyboard(Scene& scene) {
        if (s_rename_active) {
            return;
        }
        if (!ImGui::IsWindowFocused(ImGuiFocusedFlags_RootAndChildWindows)) {
            return;
        }

        Entity primary = EditorSelection::Primary();
        if (ImGui::IsKeyPressed(ImGuiKey_F, false) && primary.valid() &&
            scene.registry().valid(primary.handle())) {
            FlyCameraLayer::RequestFocus(WorldPositionOf(primary));
        }
        if (ImGui::IsKeyPressed(ImGuiKey_Delete, false)) {
            DeleteSelection(scene);
            return;
        }
        if (ImGui::IsKeyDown(ImGuiMod_Ctrl) && ImGui::IsKeyPressed(ImGuiKey_D, false)) {
            DuplicateSelection(scene);
            return;
        }

        const bool up = ImGui::IsKeyPressed(ImGuiKey_UpArrow, true);
        const bool down = ImGui::IsKeyPressed(ImGuiKey_DownArrow, true);
        if (!up && !down || s_visible_order.empty()) {
            return;
        }

        Size_t index = up ? s_visible_order.size() - 1 : 0;
        if (primary.valid()) {
            const UUID current = primary.uuid();
            for (Size_t i = 0; i < s_visible_order.size(); ++i) {
                if (s_visible_order[i].uuid() == current) {
                    index = i;
                    break;
                }
            }
            index = up ? (index > 0 ? index - 1 : index) : (index + 1 < s_visible_order.size() ? index + 1 : index);
        }
        EditorSelection::SetPrimary(s_visible_order[index]);
        s_expanded.insert(s_visible_order[index].uuid());
    }

} // namespace dodoe

#endif//DODOE_DEBUG_ENABLED && DODOE_IMGUI_ENABLED
