// do@Redlive

#pragma once

#include "dopch.h"

#include "scene_inspection.h"

#if defined(DODOE_DEBUG_ENABLED) && defined(DODOE_IMGUI_ENABLED)

namespace dodoe {

    class HierarchyPanel {
    public:
        static void Render();

    private:
        static constexpr float kIndentWidth = 16.0f;
        static constexpr float kArrowWidth = 14.0f;
        static constexpr float kIconWidth = 18.0f;
        static constexpr Size_t kMaxHierarchyDepth = 64;

        using ChildMap = UnorderedMap<UUID, DynamicArray<Entity>>;

        static inline UnorderedSet<UUID> s_expanded;
        static inline DynamicArray<Entity> s_visible_order;
        static inline bool s_rename_active = false;
        static inline String s_rename_buffer;
        static inline Entity s_rename_entity{};

        static void DrawToolbar(Scene& scene);
        static void BuildChildIndex(Scene& scene, ChildMap& children, DynamicArray<Entity>& roots);
        static void DrawRows(Scene& scene, const ChildMap& children, const DynamicArray<Entity>& entities,
                             int depth, DynamicArray<Entity>& visible_order);
        static void DrawEntityRow(Scene& scene, const ChildMap& children, Entity entity, int depth,
                                  DynamicArray<Entity>& visible_order);
        static void DrawKindIcon(ImDrawList* draw_list, const ImVec2& center, float radius, EntityKind kind);
        static void DrawEye(ImDrawList* draw_list, const ImVec2& center, float radius, bool visible);
        static void HandleRowKeyboard(Scene& scene);
        static Entity CreateEntity(Scene& scene, Entity parent, const String& name);
        static void AttachToParent(Entity entity, Entity parent);
        static void DestroyEntitySubtree(Scene& scene, Entity entity);
        static Entity DuplicateEntity(Scene& scene, Entity source, Entity parent);
        static void DeleteSelection(Scene& scene);
        static void DuplicateSelection(Scene& scene);
        static bool IsHidden(Entity& entity);
        static void SetHidden(Entity& entity, bool hidden);
        static bool HasChildren(const ChildMap& children, Entity& entity);
    };

} // namespace dodoe

#endif//DODOE_DEBUG_ENABLED && DODOE_IMGUI_ENABLED
