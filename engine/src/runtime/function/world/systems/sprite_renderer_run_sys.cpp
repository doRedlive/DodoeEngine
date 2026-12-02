// do@Redlive

#include "sprite_renderer_run_sys.h"

#include "runtime/core/context/system_context.h"
#include "runtime/function/render/render_command_queue.h"
#include "runtime/function/render/render_pipeline/renderer.h"
#include "runtime/function/render/render_scene/sprite_render_object.h"
#include "runtime/resource/resource_manager.h"
#include "runtime/resource/file/file_id.h"

#include "runtime/core/math/math.h"

namespace dodoe {

    SpriteRendererRunSystem::~SpriteRendererRunSystem() = default;

    SystemAccess SpriteRendererRunSystem::getAccess() const {
        return SystemAccessBuilder{}
            .readsComponents<IDComponent, TransformComponent, SpriteRendererComponent, ActiveComponent, HierarchyComponent>()
            .build();
    }

    void SpriteRendererRunSystem::update(Registry& reg, float dt) {
        (void)dt;

        auto sprite_view = reg.view<IDComponent, TransformComponent, SpriteRendererComponent>();
        UnorderedSet<UUID> active_sprites{};

        for (auto entity : sprite_view) {
            if (!entity.activeInHierarchy()) {
                continue;
            }
            auto& id = entity.getComponent<IDComponent>();
            auto& transform = entity.getComponent<TransformComponent>();
            auto& sr = entity.getComponent<SpriteRendererComponent>();
            active_sprites.insert(id.id);

            syncSpriteRenderer(entity);

            transform.dirty = false;
            id.dirty = false;
            sr.dirty = false;
        }

        pruneRemovedSprites(active_sprites);
    }

    bool SpriteRendererRunSystem::syncSpriteRenderer(Entity entity) {
        auto& id = entity.getComponent<IDComponent>();
        auto& transform = entity.getComponent<TransformComponent>();
        auto& sr = entity.getComponent<SpriteRendererComponent>();

        if (!needsSync(entity)) {
            return false;
        }

        UInt32 flags = 0;
        if (sr.flip) {
            flags |= kSpriteFlagFlipX;
        }

        auto sprite_object = create_scope<SpriteRenderObject>();
        sprite_object->setUUID(id.id);

        Sprite* resolved = sr.sprite.get();
        if (resolved && String(resolved->getObjectTypeName()) != "Sprite") {
            resolved = nullptr;
        }
        if (!resolved && sr.sprite.getObjectID().isValid()) {
            const ObjectID& ref = sr.sprite.getObjectID();
            resolved = ResourceManager::Self().loadObject<Sprite>(ref.asset_id, ref.local_id);
        }
        if (!resolved && !sr.sprite.getLegacyPath().empty()) {
            resolved = ResourceManager::Self().loadObjectByPath<Sprite>(FileID(sr.sprite.getLegacyPath()));
        }

        if (resolved) {
            const String legacy_path = sr.sprite.getLegacyPath();
            sr.sprite = PPtr<Sprite>(resolved);
            if (!legacy_path.empty()) {
                sr.sprite.setLegacyPath(legacy_path);
            }
            sprite_object->setSprite(PPtr<Sprite>(resolved));
            const Vector2f natural = computeSpriteNaturalSize(resolved);
            Matrix4f world = Math::Scale(buildWorldMatrix(transform), Vector3f(natural.x, natural.y, 1.0f));
            sprite_object->setWorldTransform(world);
        } else {
            sprite_object->setUVRect(0.0f, 0.0f, 1.0f, 1.0f);
            sprite_object->setWorldTransform(buildWorldMatrix(transform));
        }

        sprite_object->setColor(sr.color.to_rgba32());
        sprite_object->setFlags(flags);
        sprite_object->setVisible(true);

        RenderCommandQueue::AddSprite(std::move(sprite_object));
        m_submitted_sprites.insert(id.id);
        return true;
    }

    void SpriteRendererRunSystem::pruneRemovedSprites(const UnorderedSet<UUID>& active_sprites) {
        for (auto it = m_submitted_sprites.begin(); it != m_submitted_sprites.end();) {
            if (active_sprites.find(*it) == active_sprites.end()) {
                RenderCommandQueue::RemoveSprite(*it);
                it = m_submitted_sprites.erase(it);
                continue;
            }
            ++it;
        }
    }

    bool SpriteRendererRunSystem::needsSync(Entity entity) const {
        const auto& id = entity.getComponent<IDComponent>();
        const auto& transform = entity.getComponent<TransformComponent>();
        const auto& sr = entity.getComponent<SpriteRendererComponent>();

        return m_submitted_sprites.find(id.id) == m_submitted_sprites.end() ||
            transform.dirty ||
            id.dirty ||
            sr.dirty;
    }

    Matrix4f SpriteRendererRunSystem::buildWorldMatrix(const TransformComponent& transform) {
        Matrix4f world(1.0f);
        world = Math::Translate(world, Vector3f(transform.position.x, transform.position.y, transform.position.z));
        world = Math::Rotate(world, Math::Radians(transform.rotation.z), Vector3f(0.0f, 0.0f, 1.0f));
        world = Math::Scale(world, Vector3f(transform.scale.x, transform.scale.y, 1.0f));
        return world;
    }

    Vector2f SpriteRendererRunSystem::computeSpriteNaturalSize(const Sprite* sprite) const {
        return sprite->getNaturalSize();
    }

} // dodoe
