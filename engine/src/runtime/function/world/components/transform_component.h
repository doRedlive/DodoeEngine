// do->GreenMuffin

#pragma once

#include "dopch.h"

#include "runtime/core/utils/uuid.h"
#include "runtime/core/meta/reflection/reflection.h"

#include <functional>

REFLECTION_TYPE(TransformComponent)

namespace dodoe {

    STRUCT(TransformComponent, WhiteListFields, ScriptBind) {
        REFLECTION_BODY(TransformComponent)

        META(Enable)
        Vector3f position{ 0.0f, 0.0f, 0.0f };
        META(Enable)
        Vector3f rotation{ 0.0f, 0.0f, 0.0f };
        META(Enable)
        Vector3f scale{ 1.0f, 1.0f, 1.0f };

        UInt32 local_revision{1};
        UInt32 world_revision{0};
        UInt32 parent_world_revision{0};
        Matrix4f world_matrix{1.0f};

        bool dirty{true};

        using DirtyCallback = std::function<void()>;

        void setDirtyCallback(DirtyCallback callback) { m_dirty_callback = std::move(callback); }
        void markChanged() {
            ++local_revision;
            if (local_revision == 0) {
                local_revision = 1;
            }
            dirty = true;
            if (m_dirty_callback) {
                m_dirty_callback();
            }
        }

        void setPosition(const Vector3f& in_position) { position = in_position; markChanged(); }
        void setRotation(const Vector3f& in_rotation) { rotation = in_rotation; markChanged(); }
        void setScale(const Vector3f& in_scale) { scale = in_scale; markChanged(); }

        [[nodiscard]] const Matrix4f& getWorldMatrix() const { return world_matrix; }
        [[nodiscard]] UInt32 getLocalRevision() const { return local_revision; }
        [[nodiscard]] UInt32 getWorldRevision() const { return world_revision; }

        [[nodiscard]] const Vector3f& getPosition() const { return position; }
        [[nodiscard]] const Vector3f& getRotation() const { return rotation; }
        [[nodiscard]] const Vector3f& getScale() const { return scale; }

    private:
        DirtyCallback m_dirty_callback{};
    };

} // dodoe