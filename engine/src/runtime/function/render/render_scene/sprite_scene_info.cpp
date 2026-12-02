// do@Redlive

#include "sprite_scene_info.h"
#include <cmath>

namespace dodoe {

    SpriteSceneInfo::SpriteSceneInfo(const RenderId id)
        : m_id(id) {}

    void SpriteSceneInfo::setWorldTransform(const Matrix4f& transform) {
        m_world_transform = transform;
        m_position = Vector2f(transform[3]);
        m_position_z = transform[3].z;
        const Float sx = std::hypot(transform[0][0], transform[0][1]);
        if (sx > 1e-8f) {
            const Float determinant = transform[0][0] * transform[1][1] - transform[1][0] * transform[0][1];
            m_scale = Vector2f(sx, determinant / sx);
            // sprite_pass.vert uses a clockwise mat2; preserve the world
            // transform's rotation and reflection in that convention.
            m_rotation = -std::atan2(transform[0][1], transform[0][0]);
        } else {
            m_scale = Vector2f(0.0f, std::hypot(transform[1][0], transform[1][1]));
            m_rotation = -std::atan2(-transform[1][0], transform[1][1]);
        }
    }

    void SpriteSceneInfo::setSprite(const PPtr<Sprite>& sprite) {
        m_sprite = sprite;
        if (auto* sp = sprite.get()) {
            m_atlas_index = sp->getAtlasIndex();
            m_uv_min_x = sp->getUVMinX();
            m_uv_min_y = sp->getUVMinY();
            m_uv_max_x = sp->getUVMaxX();
            m_uv_max_y = sp->getUVMaxY();
        }
    }

    void SpriteSceneInfo::setUVRect(const Float min_x, const Float min_y, const Float max_x, const Float max_y) {
        m_uv_min_x = min_x;
        m_uv_min_y = min_y;
        m_uv_max_x = max_x;
        m_uv_max_y = max_y;
    }

    SpriteInstance SpriteSceneInfo::toInstance() const {
        SpriteInstance instance{};
        instance.position_x = m_position.x;
        instance.position_y = m_position.y;
        instance.scale_x = m_scale.x;
        instance.scale_y = m_scale.y;
        instance.rotation = m_rotation;
        instance.position_z = m_position_z;
        instance.atlas_index = m_atlas_index;
        instance.shape_param = m_shape_param;
        instance.uv_min_x = m_uv_min_x;
        instance.uv_min_y = m_uv_min_y;
        instance.uv_max_x = m_uv_max_x;
        instance.uv_max_y = m_uv_max_y;
        instance.color = m_color;
        instance.sorting_key = m_sorting_key;
        instance.material_id = m_material_id;
        instance.flags = m_flags;
        return instance;
    }

} // namespace dodoe
