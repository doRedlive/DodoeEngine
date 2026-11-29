// do@Redlive

#pragma once

#include "imgui/imgui.h"

#include "dopch.h"

#include "runtime/core/meta/component_db.h"
#include "runtime/core/math/math.h"
#include "runtime/function/world/components/hierarchy_component.h"
#include "runtime/function/world/components/transform_component.h"
#include "runtime/function/world/entity.h"

#if defined(DODOE_DEBUG_ENABLED) && defined(DODOE_IMGUI_ENABLED)

#include <cctype>
#include <cstring>

namespace dodoe {

    enum class EntityKind : UInt8 { Empty, Mesh, Sprite, Camera, Light, Audio, Physics };

    [[nodiscard]] inline EntityKind KindOf(Entity& entity) {
        auto& db = ComponentDB::self();
        EntityKind kind = EntityKind::Empty;
        for (const auto& entry : db.entries()) {
            if (!entry.contains(entity)) {
                continue;
            }
            const String& name = entry.name;
            if (name == "CameraComponent") {
                return EntityKind::Camera;
            }
            if (name.ends_with("LightComponent")) {
                return EntityKind::Light;
            }
            if (name.ends_with("RendererComponent")) {
                kind = (name == "SpriteRendererComponent") ? EntityKind::Sprite : EntityKind::Mesh;
            } else if (kind == EntityKind::Empty) {
                if (name.starts_with("Audio")) {
                    kind = EntityKind::Audio;
                } else if (name.find("Collider") != String::npos || name.find("Rigidbody") != String::npos ||
                           name.find("Joint") != String::npos) {
                    kind = EntityKind::Physics;
                }
            }
        }
        return kind;
    }

    [[nodiscard]] inline const char* KindLabel(const EntityKind kind) {
        switch (kind) {
        case EntityKind::Mesh: return "Mesh";
        case EntityKind::Sprite: return "Sprite";
        case EntityKind::Camera: return "Camera";
        case EntityKind::Light: return "Light";
        case EntityKind::Audio: return "Audio";
        case EntityKind::Physics: return "Physics";
        default: return "Entity";
        }
    }

    [[nodiscard]] inline String BeautifyName(const String& source, const Bool drop_component_suffix) {
        String work = source;
        if (drop_component_suffix && work.ends_with("Component") && work.size() > 9) {
            work.resize(work.size() - 9);
        }
        String out;
        out.reserve(work.size() + 8);
        for (Size_t i = 0; i < work.size(); ++i) {
            const char c = work[i];
            if (c == '_') {
                if (!out.empty() && out.back() != ' ') {
                    out.push_back(' ');
                }
                continue;
            }
            const bool upper = std::isupper(static_cast<unsigned char>(c)) != 0;
            const bool prev_lower = !out.empty() && std::islower(static_cast<unsigned char>(out.back())) != 0;
            const bool next_lower = i + 1 < work.size() && std::islower(static_cast<unsigned char>(work[i + 1])) != 0;
            const bool prev_upper = i > 0 && std::isupper(static_cast<unsigned char>(work[i - 1])) != 0;
            if (upper && (prev_lower || (next_lower && prev_upper))) {
                out.push_back(' ');
            }
            if (out.empty() || out.back() == ' ') {
                out.push_back(static_cast<char>(std::toupper(static_cast<unsigned char>(c))));
            } else {
                out.push_back(c);
            }
        }
        return out;
    }

    [[nodiscard]] inline Vector3f WorldPositionOf(Entity entity) {
        std::array<const TransformComponent*, 256> chain{};
        Size_t depth = 0;
        Entity current = entity;
        while (current.valid() && depth < chain.size()) {
            if (!current.hasComponent<TransformComponent>()) {
                break;
            }
            chain[depth++] = &current.getComponent<TransformComponent>();
            if (!current.hasComponent<HierarchyComponent>()) {
                break;
            }
            Entity parent = current.getComponent<HierarchyComponent>().parent;
            if (!parent.valid()) {
                break;
            }
            current = parent;
        }

        Matrix4f world(1.0f);
        for (Size_t i = depth; i > 0; --i) {
            const TransformComponent& transform = *chain[i - 1];
            world = Math::Translate(world, transform.position);
            world = Math::Rotate(world, Math::Radians(transform.rotation.x), Vector3f(1.0f, 0.0f, 0.0f));
            world = Math::Rotate(world, Math::Radians(transform.rotation.y), Vector3f(0.0f, 1.0f, 0.0f));
            world = Math::Rotate(world, Math::Radians(transform.rotation.z), Vector3f(0.0f, 0.0f, 1.0f));
            world = Math::Scale(world, transform.scale);
        }
        return Vector3f(world[3].x, world[3].y, world[3].z);
    }

    inline int TextResizeCallback(ImGuiInputTextCallbackData* data) {
        auto* text = static_cast<String*>(data->UserData);
        if (data->EventFlag == ImGuiInputTextFlags_CallbackResize) {
            text->resize(static_cast<Size_t>(data->BufTextLen));
            data->Buf = text->data();
        }
        return 0;
    }

    inline bool InputTextResizable(const char* label, String& text) {
        return ImGui::InputText(label, text.data(), text.capacity() + 1,
            ImGuiInputTextFlags_CallbackResize, TextResizeCallback, &text);
    }

} // namespace dodoe

#endif//DODOE_DEBUG_ENABLED && DODOE_IMGUI_ENABLED
