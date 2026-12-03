// do@Redlive
#include "dopch.h"
#include "SceneSelectionBounds.h"
#include "runtime/function/world/entity.h"
#include "runtime/function/world/components/hierarchy_component.h"
#include "runtime/function/world/components/transform_component.h"
#include "runtime/function/world/components/sprite_renderer_component.h"
#include "runtime/function/world/components/mesh_renderer_component.h"
#include "runtime/function/world/components/rect_renderer_component.h"
#include "runtime/function/world/components/line_renderer_component.h"
#include "runtime/function/world/components/circle_renderer_component.h"
#include "runtime/function/world/components/tilemap/tilemap_component.h"
#include "runtime/function/render/mesh_draw/mesh.h"
#include <array>
#include <algorithm>
#include <cmath>

using namespace dodoe;
namespace cakery {
namespace {
Matrix4f localTransform(const TransformComponent& t) {
    Matrix4f result = Math::Translate(Matrix4f(1.0f), t.position);
    result = Math::Rotate(result, Math::Radians(t.rotation.x), Vector3f(1, 0, 0));
    result = Math::Rotate(result, Math::Radians(t.rotation.y), Vector3f(0, 1, 0));
    result = Math::Rotate(result, Math::Radians(t.rotation.z), Vector3f(0, 0, 1));
    return Math::Scale(result, t.scale);
}
}

Matrix4f sceneEntityParentTransform(Entity entity)
{
    // Sprites currently use the flat XY transform in SpriteRendererRunSystem.
    if (!entity || entity.hasComponent<SpriteRendererComponent>() ||
        entity.hasComponent<RectRendererComponent>() || entity.hasComponent<LineRendererComponent>() ||
        entity.hasComponent<CircleRendererComponent>())
        return Matrix4f(1.0f);
    std::array<const TransformComponent*, 256> chain{};
    Size_t count = 0;
    while (entity && entity.hasComponent<HierarchyComponent>() && count < chain.size()) {
        entity = entity.getComponent<HierarchyComponent>().parent;
        if (!entity || !entity.hasComponent<TransformComponent>()) break;
        chain[count++] = &entity.getComponent<TransformComponent>();
    }
    Matrix4f result(1.0f);
    while (count > 0) result = result * localTransform(*chain[--count]);
    return result;
}

Matrix4f sceneEntityTransform(Entity entity)
{
    if (!entity || !entity.hasComponent<TransformComponent>()) return Matrix4f(1.0f);
    const auto& t = entity.getComponent<TransformComponent>();
    if (entity.hasComponent<RectRendererComponent>() || entity.hasComponent<LineRendererComponent>() ||
        entity.hasComponent<CircleRendererComponent>()) {
        // These renderer systems use flat XY coordinates and ignore parent transforms.
        Matrix4f result = Math::Translate(Matrix4f(1.0f), Vector3f(t.position.x, t.position.y, t.position.z));
        if (entity.hasComponent<LineRendererComponent>()) {
            const auto& line = entity.getComponent<LineRendererComponent>();
            const float angle = Math::Radians(t.rotation.z) + std::atan2(line.direction.y, line.direction.x);
            result = Math::Rotate(result, angle, Vector3f(0, 0, 1));
        } else {
            result = Math::Rotate(result, Math::Radians(t.rotation.z), Vector3f(0, 0, 1));
        }
        return Math::Scale(result, Vector3f(t.scale.x, t.scale.y, 1.0f));
    }
    if (entity.hasComponent<SpriteRendererComponent>()) {
        Matrix4f result = Math::Translate(Matrix4f(1.0f), Vector3f(t.position.x, t.position.y, t.position.z));
        result = Math::Rotate(result, Math::Radians(t.rotation.z), Vector3f(0, 0, 1));
        return Math::Scale(result, Vector3f(t.scale.x, t.scale.y, 1.0f));
    }
    return sceneEntityParentTransform(entity) * localTransform(t);
}

SceneSelectionBounds sceneSelectionBounds(Entity entity)
{
    SceneSelectionBounds result;
    if (!entity || !entity.hasComponent<TransformComponent>()) return result;
    result.localToWorld = sceneEntityTransform(entity);
    if (entity.hasComponent<SpriteRendererComponent>()) {
        const auto* sprite = entity.getComponent<SpriteRendererComponent>().sprite.get();
        if (sprite && String(sprite->getObjectTypeName()) != "Sprite") sprite = nullptr;
        const Vector2f size = sprite ? sprite->getNaturalSize() : Vector2f(1.0f);
        result.minimum = Vector3f(-size.x * 0.5f, -size.y * 0.5f, 0.0f);
        result.maximum = -result.minimum;
        result.planar = result.hasGeometry = true;
    } else if (entity.hasComponent<TilemapComponent>()) {
        const auto& map = entity.getComponent<TilemapComponent>();
        const Vector2f size = map.getCellSize() * Vector2f(static_cast<float>(map.map_width), static_cast<float>(map.map_height));
        result.minimum = Vector3f(0.0f);
        result.maximum = Vector3f(size, 0.0f);
        result.planar = result.hasGeometry = true;
    } else if (entity.hasComponent<RectRendererComponent>()) {
        const auto& rect = entity.getComponent<RectRendererComponent>();
        result.minimum = Vector3f(-std::abs(rect.size.x) * 0.5f, -std::abs(rect.size.y) * 0.5f, 0.0f);
        result.maximum = -result.minimum;
        result.planar = result.hasGeometry = true;
    } else if (entity.hasComponent<LineRendererComponent>()) {
        const auto& line = entity.getComponent<LineRendererComponent>();
        result.minimum = Vector3f(std::min(0.0f, line.length), -std::abs(line.thickness) * 0.5f, 0.0f);
        result.maximum = Vector3f(std::max(0.0f, line.length), std::abs(line.thickness) * 0.5f, 0.0f);
        result.planar = result.hasGeometry = true;
    } else if (entity.hasComponent<CircleRendererComponent>()) {
        const float radius = std::abs(entity.getComponent<CircleRendererComponent>().radius);
        result.minimum = Vector3f(-radius, -radius, 0.0f);
        result.maximum = -result.minimum;
        result.planar = result.hasGeometry = true;
    } else if (entity.hasComponent<MeshRendererComponent>()) {
        if (const auto* mesh = entity.getComponent<MeshRendererComponent>().mesh.get()) {
            result.minimum = mesh->getBoundsMin();
            result.maximum = mesh->getBoundsMax();
            result.hasGeometry = true;
        }
    }
    return result;
}

} // namespace cakery
