#ifdef DODOE_PYTHON_ENABLED

#include "runtime/function/script/tooling/py_bindings.h"

#include "runtime/function/world/components.h"
#include "runtime/function/world/entity.h"

namespace dodoe::py_bindings {

void RegisterGeneratedComponents(py::module_& m) {
    py::class_<AnimatorComponent>(m, "AnimatorComponent")
        .def(py::init<>())
        .def_readwrite("controller", &AnimatorComponent::controller)
        .def_readwrite("speed", &AnimatorComponent::speed)
        .def_readwrite("play_on_awake", &AnimatorComponent::play_on_awake)
        ;

    RegisterComponentType<AnimatorComponent>("AnimatorComponent");

    py::class_<TagComponent>(m, "TagComponent")
        .def(py::init<>())
        .def_readwrite("tag", &TagComponent::tag)
        ;

    RegisterComponentType<TagComponent>("TagComponent");

    py::class_<BoxCollider2dComponent>(m, "BoxCollider2dComponent")
        .def(py::init<>())
        .def_readwrite("offset", &BoxCollider2dComponent::offset)
        .def_readwrite("size", &BoxCollider2dComponent::size)
        .def_readwrite("is_sensor", &BoxCollider2dComponent::is_sensor)
        .def_readwrite("layer", &BoxCollider2dComponent::layer)
        .def_readwrite("mask", &BoxCollider2dComponent::mask)
        .def_readwrite("density", &BoxCollider2dComponent::density)
        .def_readwrite("friction", &BoxCollider2dComponent::friction)
        .def_readwrite("restitution", &BoxCollider2dComponent::restitution)
        .def_readwrite("restitution_threshold", &BoxCollider2dComponent::restitution_threshold)
        ;

    RegisterComponentType<BoxCollider2dComponent>("BoxCollider2dComponent");

    py::class_<CircleCollider2dComponent>(m, "CircleCollider2dComponent")
        .def(py::init<>())
        .def_readwrite("offset", &CircleCollider2dComponent::offset)
        .def_readwrite("radius", &CircleCollider2dComponent::radius)
        .def_readwrite("is_sensor", &CircleCollider2dComponent::is_sensor)
        .def_readwrite("layer", &CircleCollider2dComponent::layer)
        .def_readwrite("mask", &CircleCollider2dComponent::mask)
        .def_readwrite("density", &CircleCollider2dComponent::density)
        .def_readwrite("friction", &CircleCollider2dComponent::friction)
        .def_readwrite("restitution", &CircleCollider2dComponent::restitution)
        .def_readwrite("restitution_threshold", &CircleCollider2dComponent::restitution_threshold)
        ;

    RegisterComponentType<CircleCollider2dComponent>("CircleCollider2dComponent");

    py::class_<AudioSourceComponent>(m, "AudioSourceComponent")
        .def(py::init<>())
        .def_readwrite("clip", &AudioSourceComponent::clip)
        .def_readwrite("volume", &AudioSourceComponent::volume)
        .def_readwrite("pitch", &AudioSourceComponent::pitch)
        .def_readwrite("loop", &AudioSourceComponent::loop)
        .def_readwrite("play_on_awake", &AudioSourceComponent::play_on_awake)
        .def_readwrite("spatial_blend", &AudioSourceComponent::spatial_blend)
        ;

    RegisterComponentType<AudioSourceComponent>("AudioSourceComponent");

    py::class_<AnimationDriveModeComponent>(m, "AnimationDriveModeComponent")
        .def(py::init<>())
        .def_readwrite("enabled", &AnimationDriveModeComponent::enabled)
        ;

    RegisterComponentType<AnimationDriveModeComponent>("AnimationDriveModeComponent");

    py::class_<BoneAttachmentComponent>(m, "BoneAttachmentComponent")
        .def(py::init<>())
        .def_readwrite("bone_name", &BoneAttachmentComponent::bone_name)
        .def_readwrite("local_offset", &BoneAttachmentComponent::local_offset)
        .def_readwrite("follow_rotation", &BoneAttachmentComponent::follow_rotation)
        ;

    RegisterComponentType<BoneAttachmentComponent>("BoneAttachmentComponent");

    py::class_<SkyLightComponent>(m, "SkyLightComponent")
        .def(py::init<>())
        .def_readwrite("cubemap", &SkyLightComponent::cubemap)
        .def_readwrite("intensity", &SkyLightComponent::intensity)
        ;

    RegisterComponentType<SkyLightComponent>("SkyLightComponent");

    py::class_<BoxColliderComponent>(m, "BoxColliderComponent")
        .def(py::init<>())
        .def_readwrite("offset", &BoxColliderComponent::offset)
        .def_readwrite("rotation", &BoxColliderComponent::rotation)
        .def_readwrite("size", &BoxColliderComponent::size)
        .def_readwrite("is_sensor", &BoxColliderComponent::is_sensor)
        .def_readwrite("layer", &BoxColliderComponent::layer)
        .def_readwrite("mask", &BoxColliderComponent::mask)
        .def_readwrite("density", &BoxColliderComponent::density)
        .def_readwrite("friction", &BoxColliderComponent::friction)
        .def_readwrite("restitution", &BoxColliderComponent::restitution)
        ;

    RegisterComponentType<BoxColliderComponent>("BoxColliderComponent");

    py::class_<CameraComponent>(m, "CameraComponent")
        .def(py::init<>())
        .def_readwrite("zoom", &CameraComponent::zoom)
        .def_readwrite("fov", &CameraComponent::fov)
        .def_readwrite("near_plane", &CameraComponent::near_plane)
        .def_readwrite("far_plane", &CameraComponent::far_plane)
        .def_readwrite("aspect_ratio", &CameraComponent::aspect_ratio)
        .def_readwrite("background", &CameraComponent::background)
        ;

    RegisterComponentType<CameraComponent>("CameraComponent");

    py::class_<CapsuleColliderComponent>(m, "CapsuleColliderComponent")
        .def(py::init<>())
        .def_readwrite("offset", &CapsuleColliderComponent::offset)
        .def_readwrite("rotation", &CapsuleColliderComponent::rotation)
        .def_readwrite("radius", &CapsuleColliderComponent::radius)
        .def_readwrite("half_height", &CapsuleColliderComponent::half_height)
        .def_readwrite("is_sensor", &CapsuleColliderComponent::is_sensor)
        .def_readwrite("layer", &CapsuleColliderComponent::layer)
        .def_readwrite("mask", &CapsuleColliderComponent::mask)
        .def_readwrite("density", &CapsuleColliderComponent::density)
        .def_readwrite("friction", &CapsuleColliderComponent::friction)
        .def_readwrite("restitution", &CapsuleColliderComponent::restitution)
        ;

    RegisterComponentType<CapsuleColliderComponent>("CapsuleColliderComponent");

    py::class_<CircleRendererComponent>(m, "CircleRendererComponent")
        .def(py::init<>())
        .def_readwrite("radius", &CircleRendererComponent::radius)
        .def_readwrite("color", &CircleRendererComponent::color)
        .def_readwrite("segments", &CircleRendererComponent::segments)
        .def_readwrite("thickness", &CircleRendererComponent::thickness)
        ;

    RegisterComponentType<CircleRendererComponent>("CircleRendererComponent");

    py::class_<TilemapComponent>(m, "TilemapComponent")
        .def(py::init<>())
        .def_readwrite("map_width", &TilemapComponent::map_width)
        .def_readwrite("map_height", &TilemapComponent::map_height)
        .def_readwrite("tile_width", &TilemapComponent::tile_width)
        .def_readwrite("tile_height", &TilemapComponent::tile_height)
        ;

    RegisterComponentType<TilemapComponent>("TilemapComponent");

    py::class_<FoliageRendererInstance>(m, "FoliageRendererInstance")
        .def(py::init<>())
        .def_readwrite("position", &FoliageRendererInstance::position)
        .def_readwrite("rotation", &FoliageRendererInstance::rotation)
        .def_readwrite("scale", &FoliageRendererInstance::scale)
        .def_readwrite("color_tint", &FoliageRendererInstance::color_tint)
        .def_readwrite("wind_phase", &FoliageRendererInstance::wind_phase)
        .def_readwrite("variation", &FoliageRendererInstance::variation)
        ;

    RegisterComponentType<FoliageRendererInstance>("FoliageRendererInstance");

    py::class_<FoliageRendererComponent>(m, "FoliageRendererComponent")
        .def(py::init<>())
        .def_readwrite("mesh", &FoliageRendererComponent::mesh)
        .def_readwrite("visible", &FoliageRendererComponent::visible)
        .def_readwrite("cast_shadow", &FoliageRendererComponent::cast_shadow)
        .def_readwrite("instance_bounds_extent", &FoliageRendererComponent::instance_bounds_extent)
        ;

    RegisterComponentType<FoliageRendererComponent>("FoliageRendererComponent");

    py::class_<DistanceJoint2dComponent>(m, "DistanceJoint2dComponent")
        .def(py::init<>())
        .def_readwrite("target_entity", &DistanceJoint2dComponent::target_entity)
        .def_readwrite("local_anchor_a", &DistanceJoint2dComponent::local_anchor_a)
        .def_readwrite("local_anchor_b", &DistanceJoint2dComponent::local_anchor_b)
        .def_readwrite("length", &DistanceJoint2dComponent::length)
        .def_readwrite("frequency", &DistanceJoint2dComponent::frequency)
        .def_readwrite("damping_ratio", &DistanceJoint2dComponent::damping_ratio)
        ;

    RegisterComponentType<DistanceJoint2dComponent>("DistanceJoint2dComponent");

    py::class_<RevoluteJoint2dComponent>(m, "RevoluteJoint2dComponent")
        .def(py::init<>())
        .def_readwrite("target_entity", &RevoluteJoint2dComponent::target_entity)
        .def_readwrite("local_anchor_a", &RevoluteJoint2dComponent::local_anchor_a)
        .def_readwrite("local_anchor_b", &RevoluteJoint2dComponent::local_anchor_b)
        .def_readwrite("enable_limit", &RevoluteJoint2dComponent::enable_limit)
        .def_readwrite("lower_angle", &RevoluteJoint2dComponent::lower_angle)
        .def_readwrite("upper_angle", &RevoluteJoint2dComponent::upper_angle)
        .def_readwrite("enable_motor", &RevoluteJoint2dComponent::enable_motor)
        .def_readwrite("motor_speed", &RevoluteJoint2dComponent::motor_speed)
        .def_readwrite("max_motor_torque", &RevoluteJoint2dComponent::max_motor_torque)
        ;

    RegisterComponentType<RevoluteJoint2dComponent>("RevoluteJoint2dComponent");

    py::class_<Rigidbody2dComponent>(m, "Rigidbody2dComponent")
        .def(py::init<>())
        .def_readwrite("gravity_scale", &Rigidbody2dComponent::gravity_scale)
        .def_readwrite("fixed_rotation", &Rigidbody2dComponent::fixed_rotation)
        ;

    RegisterComponentType<Rigidbody2dComponent>("Rigidbody2dComponent");

    py::class_<MeshRendererComponent>(m, "MeshRendererComponent")
        .def(py::init<>())
        .def_readwrite("mesh", &MeshRendererComponent::mesh)
        .def_readwrite("section_index", &MeshRendererComponent::section_index)
        .def_readwrite("visible", &MeshRendererComponent::visible)
        .def_readwrite("cast_shadow", &MeshRendererComponent::cast_shadow)
        ;

    RegisterComponentType<MeshRendererComponent>("MeshRendererComponent");

    py::class_<DirectionalLightComponent>(m, "DirectionalLightComponent")
        .def(py::init<>())
        .def_readwrite("color", &DirectionalLightComponent::color)
        .def_readwrite("intensity", &DirectionalLightComponent::intensity)
        ;

    RegisterComponentType<DirectionalLightComponent>("DirectionalLightComponent");

    py::class_<PointLightComponent>(m, "PointLightComponent")
        .def(py::init<>())
        .def_readwrite("color", &PointLightComponent::color)
        .def_readwrite("intensity", &PointLightComponent::intensity)
        .def_readwrite("radius", &PointLightComponent::radius)
        .def_readwrite("range", &PointLightComponent::range)
        ;

    RegisterComponentType<PointLightComponent>("PointLightComponent");

    py::class_<SpotLightComponent>(m, "SpotLightComponent")
        .def(py::init<>())
        .def_readwrite("color", &SpotLightComponent::color)
        .def_readwrite("intensity", &SpotLightComponent::intensity)
        .def_readwrite("radius", &SpotLightComponent::radius)
        .def_readwrite("range", &SpotLightComponent::range)
        .def_readwrite("inner_angle", &SpotLightComponent::inner_angle)
        .def_readwrite("outer_angle", &SpotLightComponent::outer_angle)
        ;

    RegisterComponentType<SpotLightComponent>("SpotLightComponent");

    py::class_<RectRendererComponent>(m, "RectRendererComponent")
        .def(py::init<>())
        .def_readwrite("size", &RectRendererComponent::size)
        .def_readwrite("color", &RectRendererComponent::color)
        .def_readwrite("thickness", &RectRendererComponent::thickness)
        ;

    RegisterComponentType<RectRendererComponent>("RectRendererComponent");

    py::class_<RigidbodyComponent>(m, "RigidbodyComponent")
        .def(py::init<>())
        .def_readwrite("gravity_scale", &RigidbodyComponent::gravity_scale)
        .def_readwrite("linear_damping", &RigidbodyComponent::linear_damping)
        .def_readwrite("angular_damping", &RigidbodyComponent::angular_damping)
        .def_readwrite("mass_override", &RigidbodyComponent::mass_override)
        .def_readwrite("lock_rotation", &RigidbodyComponent::lock_rotation)
        .def_readwrite("is_bullet", &RigidbodyComponent::is_bullet)
        .def_readwrite("enabled", &RigidbodyComponent::enabled)
        ;

    RegisterComponentType<RigidbodyComponent>("RigidbodyComponent");

    py::class_<SphereColliderComponent>(m, "SphereColliderComponent")
        .def(py::init<>())
        .def_readwrite("offset", &SphereColliderComponent::offset)
        .def_readwrite("rotation", &SphereColliderComponent::rotation)
        .def_readwrite("radius", &SphereColliderComponent::radius)
        .def_readwrite("is_sensor", &SphereColliderComponent::is_sensor)
        .def_readwrite("layer", &SphereColliderComponent::layer)
        .def_readwrite("mask", &SphereColliderComponent::mask)
        .def_readwrite("density", &SphereColliderComponent::density)
        .def_readwrite("friction", &SphereColliderComponent::friction)
        .def_readwrite("restitution", &SphereColliderComponent::restitution)
        ;

    RegisterComponentType<SphereColliderComponent>("SphereColliderComponent");

    py::class_<LineRendererComponent>(m, "LineRendererComponent")
        .def(py::init<>())
        .def_readwrite("direction", &LineRendererComponent::direction)
        .def_readwrite("length", &LineRendererComponent::length)
        .def_readwrite("thickness", &LineRendererComponent::thickness)
        .def_readwrite("color", &LineRendererComponent::color)
        ;

    RegisterComponentType<LineRendererComponent>("LineRendererComponent");

    py::class_<SpriteRendererComponent>(m, "SpriteRendererComponent")
        .def(py::init<>())
        .def_readwrite("sprite", &SpriteRendererComponent::sprite)
        .def_readwrite("flip", &SpriteRendererComponent::flip)
        .def_readwrite("pivot", &SpriteRendererComponent::pivot)
        .def_readwrite("depth", &SpriteRendererComponent::depth)
        .def_readwrite("color", &SpriteRendererComponent::color)
        ;

    RegisterComponentType<SpriteRendererComponent>("SpriteRendererComponent");

    py::class_<TransformComponent>(m, "TransformComponent")
        .def(py::init<>())
        .def_readwrite("position", &TransformComponent::position)
        .def_readwrite("rotation", &TransformComponent::rotation)
        .def_readwrite("scale", &TransformComponent::scale)
        ;

    RegisterComponentType<TransformComponent>("TransformComponent");

    py::class_<HierarchyComponent>(m, "HierarchyComponent")
        .def(py::init<>())
        .def_readwrite("parent_uuid", &HierarchyComponent::parent_uuid)
        .def_readwrite("child_count", &HierarchyComponent::child_count)
        ;

    RegisterComponentType<HierarchyComponent>("HierarchyComponent");

    py::class_<PrefabInstanceComponent>(m, "PrefabInstanceComponent")
        .def(py::init<>())
        .def_readwrite("prefab", &PrefabInstanceComponent::prefab)
        .def_readwrite("position", &PrefabInstanceComponent::position)
        .def_readwrite("rotation", &PrefabInstanceComponent::rotation)
        .def_readwrite("scale", &PrefabInstanceComponent::scale)
        .def_readwrite("overrides", &PrefabInstanceComponent::overrides)
        ;

    RegisterComponentType<PrefabInstanceComponent>("PrefabInstanceComponent");

    py::class_<TileLayerComponent>(m, "TileLayerComponent")
        .def(py::init<>())
        .def_readwrite("layer_name", &TileLayerComponent::layer_name)
        .def_readwrite("layer_width", &TileLayerComponent::layer_width)
        .def_readwrite("layer_height", &TileLayerComponent::layer_height)
        .def_readwrite("visible", &TileLayerComponent::visible)
        .def_readwrite("opacity", &TileLayerComponent::opacity)
        .def_readwrite("offset_x", &TileLayerComponent::offset_x)
        .def_readwrite("offset_y", &TileLayerComponent::offset_y)
        ;

    RegisterComponentType<TileLayerComponent>("TileLayerComponent");

}

} // namespace dodoe::py_bindings

#endif // DODOE_PYTHON_ENABLED

