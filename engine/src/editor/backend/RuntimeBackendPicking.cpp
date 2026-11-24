// do@Redlive
#include "dopch.h"
#include "RuntimeBackend.h"
#include "EditorCamera.h"
#include "runtime/core/context/system_context.h"
#include "scene/SceneSelectionBounds.h"
#include "runtime/function/world/components/transform_component.h"
#include "runtime/function/world/components/hierarchy_component.h"
#include "runtime/function/world/components/mesh_renderer_component.h"
#include "runtime/function/world/components/circle_renderer_component.h"
#include "core/EditorSession.h"
#include "runtime/function/world/scene.h"
#include "runtime/function/world/world.h"
#include <cmath>
#include <limits>
#include <algorithm>

using namespace dodoe;
namespace cakery {
void RuntimeBackend::pickAt(float screenX, float screenY, bool includeMeshes)
{
    if (!m_camera) {
        return;
    }
    SystemContext* ctx = m_app ? &m_app->context() : nullptr;
    World* world = ctx ? ctx->getWorld() : nullptr;
    if (!world) {
        return;
    }
    Scene* scene = world->getActiveScene();
    if (!scene) {
        return;
    }
    Vector3f origin, dir;
    m_camera->screenToRay(screenX, screenY, origin, dir);
    UInt64 selected = 0;
    float nearest = std::numeric_limits<float>::max();
    for (Entity entity : scene->getEntities()) {
        if (!entity.valid() || !entity.hasComponent<TransformComponent>() ||
            !entity.activeInHierarchy()) continue;
        // A completed GPU miss is authoritative for mesh silhouettes. Bounds are
        // only a fallback when that render path did not return a pick result.
        if (entity.hasComponent<MeshRendererComponent>() &&
            (!includeMeshes || !entity.getComponent<MeshRendererComponent>().visible)) continue;
        const auto bounds = sceneSelectionBounds(entity);
        float distance = 0.0f;
        if (!bounds.hasGeometry) {
            if (!m_session->documentModel().findEntity(static_cast<UInt64>(entity.uuid()))) continue;
            // Cameras, lights and empty objects can be picked at their pivot.
            const Vector3f position(bounds.localToWorld[3]);
            distance = Math::Dot(position - origin, dir);
            if (distance < 0.0f) continue;
            const Vector2f screen = m_camera->projectToScreen(position);
            const float dx = screen.x - screenX, dy = screen.y - screenY;
            if (dx * dx + dy * dy > 64.0f) continue;
        } else {
            if (std::abs(glm::determinant(bounds.localToWorld)) < 1e-8f) continue;
            const Matrix4f inverse = Math::Inverse(bounds.localToWorld);
            const Vector3f localOrigin(inverse * Vector4f(origin, 1.0f));
            const Vector3f localDirection(inverse * Vector4f(dir, 0.0f));
            float farDistance = std::numeric_limits<float>::max();
            bool hit = true;
            for (int axis = 0; axis < 3; ++axis) {
                if (std::abs(localDirection[axis]) < 1e-8f) {
                    if (localOrigin[axis] < bounds.minimum[axis] ||
                        localOrigin[axis] > bounds.maximum[axis]) hit = false;
                    continue;
                }
                float a = (bounds.minimum[axis] - localOrigin[axis]) / localDirection[axis];
                float b = (bounds.maximum[axis] - localOrigin[axis]) / localDirection[axis];
                if (a > b) std::swap(a, b);
                distance = std::max(distance, a);
                farDistance = std::min(farDistance, b);
            }
            if (!hit || distance > farDistance) continue;
            if (entity.hasComponent<CircleRendererComponent>()) {
                const Vector3f point = localOrigin + localDirection * distance;
                const float radius = entity.getComponent<CircleRendererComponent>().radius;
                if (point.x * point.x + point.y * point.y > radius * radius) continue;
            }
        }
        if (distance < nearest) {
            nearest = distance;
            selected = static_cast<UInt64>(entity.uuid());
        }
    }
    setSelectedUuid(selected);
}

void RuntimeBackend::requestPick(float screenX, float screenY)
{
    if (!m_camera) {
        return;
    }
    auto& channel = GetPickChannel().get<PickChannelData>();
    m_pickPending = true;
    m_pickFrames = 0;
    m_pickX = screenX;
    m_pickY = screenY;
    m_pickToggle = m_ctrlHeld;
    m_pickAdd = m_shiftHeld;
    const float dpr = m_surface.devicePixelRatio > 0.0f ? m_surface.devicePixelRatio : 1.0f;
    channel.request.x = static_cast<Int32>(std::lround(screenX * dpr));
    channel.request.y = static_cast<Int32>(std::lround(screenY * dpr));
    channel.request.sequence = ++m_pick_sequence;
    DO_INFO("EditorPick: request ({}, {}) seq={}", channel.request.x, channel.request.y, channel.request.sequence);
}

void RuntimeBackend::setSelectedUuid(UInt64 uuid)
{
    // Rendered prefab nodes may not have a separate document row. Select the
    // nearest editable ancestor instead of leaving the Inspector and gizmo empty.
    if (uuid != 0 && !m_session->documentModel().findEntity(uuid)) {
        Scene* scene = runtimeWorld() ? runtimeWorld()->getActiveScene() : nullptr;
        Entity entity = scene ? scene->tryGetEntityByUUID(dodoe::UUID(uuid)) : Entity{};
        for (int depth = 0; entity.valid() && depth < 256; ++depth) {
            if (m_session->documentModel().findEntity(static_cast<UInt64>(entity.uuid()))) break;
            if (!entity.hasComponent<HierarchyComponent>()) { entity = {}; break; }
            entity = entity.getComponent<HierarchyComponent>().parent;
        }
        uuid = entity.valid() && m_session->documentModel().findEntity(static_cast<UInt64>(entity.uuid()))
            ? static_cast<UInt64>(entity.uuid()) : 0;
    }
    if (uuid != m_selectedUuid) m_sceneGizmos.cancelDrag(sceneGizmoContext());
    const bool toggle = m_pickToggle, add = m_pickAdd;
    m_pickToggle = m_pickAdd = false;
    if (toggle || add) {
        if (uuid != 0) m_eventCallback(BackendEventMessage{
            toggle ? "selection_toggle" : "selection_add", ToString(uuid)});
        return;
    }
    if (uuid == 0) {
        if (m_selectedUuid != 0) {
            m_selectedUuid = 0;
            m_sceneGizmos.resetHover();
            m_eventCallback(BackendEventMessage{"selection_changed", String()});
        }
        return;
    }
    m_selectedUuid = uuid;
    m_sceneGizmos.resetHover();
    m_eventCallback(BackendEventMessage{"selection_changed", ToString(uuid)});
}

Entity RuntimeBackend::selectedSceneEntity() const
{
    SystemContext* ctx = m_app ? &m_app->context() : nullptr;
    World* world = ctx ? ctx->getWorld() : nullptr;
    if (!world) {
        return {};
    }
    Scene* scene = world->getActiveScene();
    if (!scene || m_selectedUuid == 0) {
        return {};
    }
    return scene->tryGetEntityByUUID(dodoe::UUID(m_selectedUuid));
}

} // namespace cakery
