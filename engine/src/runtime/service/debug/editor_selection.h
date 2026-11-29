// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/function/world/entity.h"

#if defined(DODOE_DEBUG_ENABLED) && defined(DODOE_IMGUI_ENABLED)

namespace dodoe {

    class EditorSelection {
    public:
        [[nodiscard]] static Entity& Primary() { return s_primary; }
        [[nodiscard]] static UnorderedSet<UUID>& Multi() { return s_multi; }

        static void SetPrimary(const Entity& entity) {
            Entity selected = entity;
            s_primary = selected;
            s_multi.clear();
            if (selected.valid()) {
                s_multi.insert(selected.uuid());
            }
        }

        static void SetPrimaryKeepMulti(const Entity& entity) {
            Entity selected = entity;
            s_primary = selected;
        }

        static void ToggleMulti(const UUID& uuid) {
            if (s_multi.contains(uuid)) {
                s_multi.erase(uuid);
            }
            else {
                s_multi.insert(uuid);
            }
        }

        static void Clear() {
            s_primary = Entity{};
            s_multi.clear();
        }

    private:
        static inline Entity s_primary{};
        static inline UnorderedSet<UUID> s_multi{};
    };

} // namespace dodoe

#endif//DODOE_DEBUG_ENABLED && DODOE_IMGUI_ENABLED
