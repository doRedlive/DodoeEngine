#include "light_run_sys.h"

#include "runtime/core/context/system_context.h"
#include "runtime/function/render/render_command_queue.h"
#include "runtime/function/render/render_pipeline/renderer.h"
#include "runtime/function/render/render_scene/light_scene_info.h"

#include "runtime/core/math/math.h"

namespace dodoe {

    LightRunSystem::~LightRunSystem() = default;

    SystemAccess LightRunSystem::getAccess() const {
        return SystemAccessBuilder{}
            .readsComponents<IDComponent, TransformComponent, DirectionalLightComponent, PointLightComponent, SpotLightComponent, ActiveComponent, HierarchyComponent>()
            .build();
    }

    void LightRunSystem::update(Registry& reg, float dt) {
        (void)dt;
        if (!GetRenderSystem()) { return; }

        UnorderedSet<UUID> active_lights{};

        auto directional_view = reg.view<IDComponent, TransformComponent, DirectionalLightComponent>();
        for (auto entity : directional_view) {
            if (!entity.activeInHierarchy()) {
                continue;
            }
            auto& id = entity.getComponent<IDComponent>();
            auto& light = entity.getComponent<DirectionalLightComponent>();
            active_lights.insert(id.id);
            if (entity.hasComponent<PointLightComponent>() || entity.hasComponent<SpotLightComponent>() || !light.enabled) {
                continue;
            }
            syncDirectionalLight(entity);
        }

        auto point_view = reg.view<IDComponent, TransformComponent, PointLightComponent>();
        for (auto entity : point_view) {
            if (!entity.activeInHierarchy()) {
                continue;
            }
            auto& id = entity.getComponent<IDComponent>();
            auto& light = entity.getComponent<PointLightComponent>();
            active_lights.insert(id.id);
            if (!light.enabled) {
                continue;
            }
            syncPointLight(entity);
        }

        auto spot_view = reg.view<IDComponent, TransformComponent, SpotLightComponent>();
        for (auto entity : spot_view) {
            if (!entity.activeInHierarchy()) {
                continue;
            }
            auto& id = entity.getComponent<IDComponent>();
            auto& light = entity.getComponent<SpotLightComponent>();
            active_lights.insert(id.id);
            if (entity.hasComponent<PointLightComponent>() || !light.enabled) {
                continue;
            }
            syncSpotLight(entity);
        }

        pruneRemovedLights(active_lights);
    }

    bool LightRunSystem::syncDirectionalLight(Entity entity) {
        auto& id = entity.getComponent<IDComponent>();
        auto& transform = entity.getComponent<TransformComponent>();
        auto& light = entity.getComponent<DirectionalLightComponent>();

        if (!needsLightSync(entity, LightType::Directional)) {
            return false;
        }

        LightSceneInfo info(RenderId(static_cast<UInt64>(id.id)));
        info.setLightType(LightType::Directional);
        info.setWorldTransform(buildWorldMatrix(transform));
        info.setEnabled(light.enabled);

        DirectionalLightData data{};
        // Directional lights emit along local -Z, matching the camera/mesh convention.
        data.direction = -Math::Normalize(Vector3f(info.getWorldTransform()[2]));
        data.color = Vector3f(light.color.r, light.color.g, light.color.b);
        data.irradiance = light.intensity;
        info.setDirectionalLightData(data);

        RenderCommandQueue::AddLight(std::move(info));
        m_submitted_lights[id.id] = LightType::Directional;

        m_transform_revisions[id.id] = transform.world_revision;
        id.dirty = false;
        light.dirty = false;
        return true;
    }

    bool LightRunSystem::syncPointLight(Entity entity) {
        auto& id = entity.getComponent<IDComponent>();
        auto& transform = entity.getComponent<TransformComponent>();
        auto& light = entity.getComponent<PointLightComponent>();

        if (!needsLightSync(entity, LightType::Point)) {
            return false;
        }

        LightSceneInfo info(RenderId(static_cast<UInt64>(id.id)));
        info.setLightType(LightType::Point);
        info.setWorldTransform(buildWorldMatrix(transform));
        info.setEnabled(light.enabled);

        PointLightData data{};
        data.color = Vector3f(light.color.r, light.color.g, light.color.b);
        data.intensity = light.intensity;
        data.radius = light.radius;
        data.range = light.range;
        info.setPointLightData(data);

        RenderCommandQueue::AddLight(std::move(info));
        m_submitted_lights[id.id] = LightType::Point;

        m_transform_revisions[id.id] = transform.world_revision;
        id.dirty = false;
        light.dirty = false;
        return true;
    }

    bool LightRunSystem::syncSpotLight(Entity entity) {
        auto& id = entity.getComponent<IDComponent>();
        auto& transform = entity.getComponent<TransformComponent>();
        auto& light = entity.getComponent<SpotLightComponent>();

        if (!needsLightSync(entity, LightType::Spot)) {
            return false;
        }

        LightSceneInfo info(RenderId(static_cast<UInt64>(id.id)));
        info.setLightType(LightType::Spot);
        info.setWorldTransform(buildWorldMatrix(transform));
        info.setEnabled(light.enabled);

        SpotLightData data{};
        data.color = Vector3f(light.color.r, light.color.g, light.color.b);
        data.intensity = light.intensity;
        data.radius = light.radius;
        data.range = light.range;
        data.inner_angle = light.inner_angle;
        data.outer_angle = light.outer_angle;
        info.setSpotLightData(data);

        RenderCommandQueue::AddLight(std::move(info));
        m_submitted_lights[id.id] = LightType::Spot;

        m_transform_revisions[id.id] = transform.world_revision;
        id.dirty = false;
        light.dirty = false;
        return true;
    }

    void LightRunSystem::pruneRemovedLights(const UnorderedSet<UUID>& active_lights) {
        for (auto it = m_submitted_lights.begin(); it != m_submitted_lights.end();) {
            if (!active_lights.contains(it->first)) {
                RenderCommandQueue::RemoveLight(it->first);
                m_transform_revisions.erase(it->first);
                it = m_submitted_lights.erase(it);
                continue;
            }
            ++it;
        }
    }

    bool LightRunSystem::needsLightSync(Entity entity, const LightType kind) const {
        const auto& id = entity.getComponent<IDComponent>();
        const auto& transform = entity.getComponent<TransformComponent>();
        const bool light_dirty = kind == LightType::Point
            ? entity.getComponent<PointLightComponent>().dirty
            : kind == LightType::Spot
                ? entity.getComponent<SpotLightComponent>().dirty
                : entity.getComponent<DirectionalLightComponent>().dirty;

        const auto submitted_it = m_submitted_lights.find(id.id);
        const auto transform_revision_it = m_transform_revisions.find(id.id);
        const bool transform_changed = transform_revision_it == m_transform_revisions.end() ||
            transform_revision_it->second != transform.world_revision;
        return submitted_it == m_submitted_lights.end() ||
            submitted_it->second != kind ||
            !GetRenderSystem()->getRenderScene()->hasLight(id.id) ||
            transform_changed ||
            id.dirty ||
            light_dirty;
    }

    Matrix4f LightRunSystem::buildWorldMatrix(const TransformComponent& transform) {
        return transform.world_matrix;
    }

} // dodoe
