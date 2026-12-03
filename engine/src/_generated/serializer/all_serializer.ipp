#pragma once

#include "all_serializer.h"

namespace dodoe {

template<>
Json Serializer::write(const ActiveComponent& instance) {
    Json j = Json::object();
    j["active_self"] = Serializer::write(instance.active_self);
    return j;
}

template<>
ActiveComponent& Serializer::read(const Json& json_context, ActiveComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("active_self")) {
            Serializer::read(json_context.at("active_self"), instance.active_self);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const Anim2DClipAsset& instance) {
    Json j = Json::object();
    j["m_loop"] = Serializer::write(instance.m_loop);
    j["m_frame_ms"] = Serializer::write(instance.m_frame_ms);
    return j;
}

template<>
Anim2DClipAsset& Serializer::read(const Json& json_context, Anim2DClipAsset& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("m_loop")) {
            Serializer::read(json_context.at("m_loop"), instance.m_loop);
        }
        if (json_context.contains("m_frame_ms")) {
            Serializer::read(json_context.at("m_frame_ms"), instance.m_frame_ms);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const AnimationDriveModeComponent& instance) {
    Json j = Json::object();
    j["mode"] = Serializer::write(instance.mode);
    j["enabled"] = Serializer::write(instance.enabled);
    return j;
}

template<>
AnimationDriveModeComponent& Serializer::read(const Json& json_context, AnimationDriveModeComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("mode")) {
            Serializer::read(json_context.at("mode"), instance.mode);
        }
        if (json_context.contains("enabled")) {
            Serializer::read(json_context.at("enabled"), instance.enabled);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const AnimatorComponent& instance) {
    Json j = Json::object();
    j["controller"] = Serializer::write(instance.controller);
    j["speed"] = Serializer::write(instance.speed);
    j["play_on_awake"] = Serializer::write(instance.play_on_awake);
    return j;
}

template<>
AnimatorComponent& Serializer::read(const Json& json_context, AnimatorComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("controller")) {
            Serializer::read(json_context.at("controller"), instance.controller);
        }
        if (json_context.contains("speed")) {
            Serializer::read(json_context.at("speed"), instance.speed);
        }
        if (json_context.contains("play_on_awake")) {
            Serializer::read(json_context.at("play_on_awake"), instance.play_on_awake);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const ApplicationSpecification& instance) {
    Json j = Json::object();
    j["name"] = Serializer::write(instance.name);
    j["app_mode"] = Serializer::write(instance.app_mode);
    j["engine_mode"] = Serializer::write(instance.engine_mode);
    j["enable_script_system"] = Serializer::write(instance.enable_script_system);
    j["width"] = Serializer::write(instance.width);
    j["height"] = Serializer::write(instance.height);
    j["window_resizeable"] = Serializer::write(instance.window_resizeable);
    j["render_settings"] = Serializer::write(instance.render_settings);
    return j;
}

template<>
ApplicationSpecification& Serializer::read(const Json& json_context, ApplicationSpecification& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("name")) {
            Serializer::read(json_context.at("name"), instance.name);
        }
        if (json_context.contains("app_mode")) {
            Serializer::read(json_context.at("app_mode"), instance.app_mode);
        }
        if (json_context.contains("engine_mode")) {
            Serializer::read(json_context.at("engine_mode"), instance.engine_mode);
        }
        if (json_context.contains("enable_script_system")) {
            Serializer::read(json_context.at("enable_script_system"), instance.enable_script_system);
        }
        if (json_context.contains("width")) {
            Serializer::read(json_context.at("width"), instance.width);
        }
        if (json_context.contains("height")) {
            Serializer::read(json_context.at("height"), instance.height);
        }
        if (json_context.contains("window_resizeable")) {
            Serializer::read(json_context.at("window_resizeable"), instance.window_resizeable);
        }
        if (json_context.contains("render_settings")) {
            Serializer::read(json_context.at("render_settings"), instance.render_settings);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const AudioListenerComponent& instance) {
    Json j = Json::object();
    
    return j;
}

template<>
AudioListenerComponent& Serializer::read(const Json& json_context, AudioListenerComponent& instance) {
    if (json_context.is_object()) {
        
    }
    return instance;
}
template<>
Json Serializer::write(const AudioSourceComponent& instance) {
    Json j = Json::object();
    j["clip"] = Serializer::write(instance.clip);
    j["volume"] = Serializer::write(instance.volume);
    j["pitch"] = Serializer::write(instance.pitch);
    j["loop"] = Serializer::write(instance.loop);
    j["play_on_awake"] = Serializer::write(instance.play_on_awake);
    j["spatial_blend"] = Serializer::write(instance.spatial_blend);
    return j;
}

template<>
AudioSourceComponent& Serializer::read(const Json& json_context, AudioSourceComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("clip")) {
            Serializer::read(json_context.at("clip"), instance.clip);
        }
        if (json_context.contains("volume")) {
            Serializer::read(json_context.at("volume"), instance.volume);
        }
        if (json_context.contains("pitch")) {
            Serializer::read(json_context.at("pitch"), instance.pitch);
        }
        if (json_context.contains("loop")) {
            Serializer::read(json_context.at("loop"), instance.loop);
        }
        if (json_context.contains("play_on_awake")) {
            Serializer::read(json_context.at("play_on_awake"), instance.play_on_awake);
        }
        if (json_context.contains("spatial_blend")) {
            Serializer::read(json_context.at("spatial_blend"), instance.spatial_blend);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const BoneAttachmentComponent& instance) {
    Json j = Json::object();
    j["bone_name"] = Serializer::write(instance.bone_name);
    j["local_offset"] = Serializer::write(instance.local_offset);
    j["follow_rotation"] = Serializer::write(instance.follow_rotation);
    return j;
}

template<>
BoneAttachmentComponent& Serializer::read(const Json& json_context, BoneAttachmentComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("bone_name")) {
            Serializer::read(json_context.at("bone_name"), instance.bone_name);
        }
        if (json_context.contains("local_offset")) {
            Serializer::read(json_context.at("local_offset"), instance.local_offset);
        }
        if (json_context.contains("follow_rotation")) {
            Serializer::read(json_context.at("follow_rotation"), instance.follow_rotation);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const BoxColliderComponent& instance) {
    Json j = Json::object();
    j["offset"] = Serializer::write(instance.offset);
    j["rotation"] = Serializer::write(instance.rotation);
    j["size"] = Serializer::write(instance.size);
    j["is_sensor"] = Serializer::write(instance.is_sensor);
    j["layer"] = Serializer::write(instance.layer);
    j["mask"] = Serializer::write(instance.mask);
    j["density"] = Serializer::write(instance.density);
    j["friction"] = Serializer::write(instance.friction);
    j["restitution"] = Serializer::write(instance.restitution);
    return j;
}

template<>
BoxColliderComponent& Serializer::read(const Json& json_context, BoxColliderComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("offset")) {
            Serializer::read(json_context.at("offset"), instance.offset);
        }
        if (json_context.contains("rotation")) {
            Serializer::read(json_context.at("rotation"), instance.rotation);
        }
        if (json_context.contains("size")) {
            Serializer::read(json_context.at("size"), instance.size);
        }
        if (json_context.contains("is_sensor")) {
            Serializer::read(json_context.at("is_sensor"), instance.is_sensor);
        }
        if (json_context.contains("layer")) {
            Serializer::read(json_context.at("layer"), instance.layer);
        }
        if (json_context.contains("mask")) {
            Serializer::read(json_context.at("mask"), instance.mask);
        }
        if (json_context.contains("density")) {
            Serializer::read(json_context.at("density"), instance.density);
        }
        if (json_context.contains("friction")) {
            Serializer::read(json_context.at("friction"), instance.friction);
        }
        if (json_context.contains("restitution")) {
            Serializer::read(json_context.at("restitution"), instance.restitution);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const CameraComponent& instance) {
    Json j = Json::object();
    j["type"] = Serializer::write(instance.type);
    j["zoom"] = Serializer::write(instance.zoom);
    j["fov"] = Serializer::write(instance.fov);
    j["near_plane"] = Serializer::write(instance.near_plane);
    j["far_plane"] = Serializer::write(instance.far_plane);
    j["aspect_ratio"] = Serializer::write(instance.aspect_ratio);
    j["background"] = Serializer::write(instance.background);
    return j;
}

template<>
CameraComponent& Serializer::read(const Json& json_context, CameraComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("type")) {
            Serializer::read(json_context.at("type"), instance.type);
        }
        if (json_context.contains("zoom")) {
            Serializer::read(json_context.at("zoom"), instance.zoom);
        }
        if (json_context.contains("fov")) {
            Serializer::read(json_context.at("fov"), instance.fov);
        }
        if (json_context.contains("near_plane")) {
            Serializer::read(json_context.at("near_plane"), instance.near_plane);
        }
        if (json_context.contains("far_plane")) {
            Serializer::read(json_context.at("far_plane"), instance.far_plane);
        }
        if (json_context.contains("aspect_ratio")) {
            Serializer::read(json_context.at("aspect_ratio"), instance.aspect_ratio);
        }
        if (json_context.contains("background")) {
            Serializer::read(json_context.at("background"), instance.background);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const CapsuleColliderComponent& instance) {
    Json j = Json::object();
    j["offset"] = Serializer::write(instance.offset);
    j["rotation"] = Serializer::write(instance.rotation);
    j["radius"] = Serializer::write(instance.radius);
    j["half_height"] = Serializer::write(instance.half_height);
    j["is_sensor"] = Serializer::write(instance.is_sensor);
    j["layer"] = Serializer::write(instance.layer);
    j["mask"] = Serializer::write(instance.mask);
    j["density"] = Serializer::write(instance.density);
    j["friction"] = Serializer::write(instance.friction);
    j["restitution"] = Serializer::write(instance.restitution);
    return j;
}

template<>
CapsuleColliderComponent& Serializer::read(const Json& json_context, CapsuleColliderComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("offset")) {
            Serializer::read(json_context.at("offset"), instance.offset);
        }
        if (json_context.contains("rotation")) {
            Serializer::read(json_context.at("rotation"), instance.rotation);
        }
        if (json_context.contains("radius")) {
            Serializer::read(json_context.at("radius"), instance.radius);
        }
        if (json_context.contains("half_height")) {
            Serializer::read(json_context.at("half_height"), instance.half_height);
        }
        if (json_context.contains("is_sensor")) {
            Serializer::read(json_context.at("is_sensor"), instance.is_sensor);
        }
        if (json_context.contains("layer")) {
            Serializer::read(json_context.at("layer"), instance.layer);
        }
        if (json_context.contains("mask")) {
            Serializer::read(json_context.at("mask"), instance.mask);
        }
        if (json_context.contains("density")) {
            Serializer::read(json_context.at("density"), instance.density);
        }
        if (json_context.contains("friction")) {
            Serializer::read(json_context.at("friction"), instance.friction);
        }
        if (json_context.contains("restitution")) {
            Serializer::read(json_context.at("restitution"), instance.restitution);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const CircleRendererComponent& instance) {
    Json j = Json::object();
    j["radius"] = Serializer::write(instance.radius);
    j["color"] = Serializer::write(instance.color);
    j["segments"] = Serializer::write(instance.segments);
    j["thickness"] = Serializer::write(instance.thickness);
    return j;
}

template<>
CircleRendererComponent& Serializer::read(const Json& json_context, CircleRendererComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("radius")) {
            Serializer::read(json_context.at("radius"), instance.radius);
        }
        if (json_context.contains("color")) {
            Serializer::read(json_context.at("color"), instance.color);
        }
        if (json_context.contains("segments")) {
            Serializer::read(json_context.at("segments"), instance.segments);
        }
        if (json_context.contains("thickness")) {
            Serializer::read(json_context.at("thickness"), instance.thickness);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const BoxCollider2DComponent& instance) {
    Json j = Json::object();
    j["offset"] = Serializer::write(instance.offset);
    j["size"] = Serializer::write(instance.size);
    j["is_sensor"] = Serializer::write(instance.is_sensor);
    j["layer"] = Serializer::write(instance.layer);
    j["mask"] = Serializer::write(instance.mask);
    j["density"] = Serializer::write(instance.density);
    j["friction"] = Serializer::write(instance.friction);
    j["restitution"] = Serializer::write(instance.restitution);
    j["restitution_threshold"] = Serializer::write(instance.restitution_threshold);
    return j;
}

template<>
BoxCollider2DComponent& Serializer::read(const Json& json_context, BoxCollider2DComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("offset")) {
            Serializer::read(json_context.at("offset"), instance.offset);
        }
        if (json_context.contains("size")) {
            Serializer::read(json_context.at("size"), instance.size);
        }
        if (json_context.contains("is_sensor")) {
            Serializer::read(json_context.at("is_sensor"), instance.is_sensor);
        }
        if (json_context.contains("layer")) {
            Serializer::read(json_context.at("layer"), instance.layer);
        }
        if (json_context.contains("mask")) {
            Serializer::read(json_context.at("mask"), instance.mask);
        }
        if (json_context.contains("density")) {
            Serializer::read(json_context.at("density"), instance.density);
        }
        if (json_context.contains("friction")) {
            Serializer::read(json_context.at("friction"), instance.friction);
        }
        if (json_context.contains("restitution")) {
            Serializer::read(json_context.at("restitution"), instance.restitution);
        }
        if (json_context.contains("restitution_threshold")) {
            Serializer::read(json_context.at("restitution_threshold"), instance.restitution_threshold);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const CircleCollider2DComponent& instance) {
    Json j = Json::object();
    j["offset"] = Serializer::write(instance.offset);
    j["radius"] = Serializer::write(instance.radius);
    j["is_sensor"] = Serializer::write(instance.is_sensor);
    j["layer"] = Serializer::write(instance.layer);
    j["mask"] = Serializer::write(instance.mask);
    j["density"] = Serializer::write(instance.density);
    j["friction"] = Serializer::write(instance.friction);
    j["restitution"] = Serializer::write(instance.restitution);
    j["restitution_threshold"] = Serializer::write(instance.restitution_threshold);
    return j;
}

template<>
CircleCollider2DComponent& Serializer::read(const Json& json_context, CircleCollider2DComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("offset")) {
            Serializer::read(json_context.at("offset"), instance.offset);
        }
        if (json_context.contains("radius")) {
            Serializer::read(json_context.at("radius"), instance.radius);
        }
        if (json_context.contains("is_sensor")) {
            Serializer::read(json_context.at("is_sensor"), instance.is_sensor);
        }
        if (json_context.contains("layer")) {
            Serializer::read(json_context.at("layer"), instance.layer);
        }
        if (json_context.contains("mask")) {
            Serializer::read(json_context.at("mask"), instance.mask);
        }
        if (json_context.contains("density")) {
            Serializer::read(json_context.at("density"), instance.density);
        }
        if (json_context.contains("friction")) {
            Serializer::read(json_context.at("friction"), instance.friction);
        }
        if (json_context.contains("restitution")) {
            Serializer::read(json_context.at("restitution"), instance.restitution);
        }
        if (json_context.contains("restitution_threshold")) {
            Serializer::read(json_context.at("restitution_threshold"), instance.restitution_threshold);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const CapsuleCollider2DComponent& instance) {
    Json j = Json::object();
    j["offset"] = Serializer::write(instance.offset);
    j["size"] = Serializer::write(instance.size);
    j["radius"] = Serializer::write(instance.radius);
    j["is_sensor"] = Serializer::write(instance.is_sensor);
    j["layer"] = Serializer::write(instance.layer);
    j["mask"] = Serializer::write(instance.mask);
    j["density"] = Serializer::write(instance.density);
    j["friction"] = Serializer::write(instance.friction);
    j["restitution"] = Serializer::write(instance.restitution);
    j["restitution_threshold"] = Serializer::write(instance.restitution_threshold);
    return j;
}

template<>
CapsuleCollider2DComponent& Serializer::read(const Json& json_context, CapsuleCollider2DComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("offset")) {
            Serializer::read(json_context.at("offset"), instance.offset);
        }
        if (json_context.contains("size")) {
            Serializer::read(json_context.at("size"), instance.size);
        }
        if (json_context.contains("radius")) {
            Serializer::read(json_context.at("radius"), instance.radius);
        }
        if (json_context.contains("is_sensor")) {
            Serializer::read(json_context.at("is_sensor"), instance.is_sensor);
        }
        if (json_context.contains("layer")) {
            Serializer::read(json_context.at("layer"), instance.layer);
        }
        if (json_context.contains("mask")) {
            Serializer::read(json_context.at("mask"), instance.mask);
        }
        if (json_context.contains("density")) {
            Serializer::read(json_context.at("density"), instance.density);
        }
        if (json_context.contains("friction")) {
            Serializer::read(json_context.at("friction"), instance.friction);
        }
        if (json_context.contains("restitution")) {
            Serializer::read(json_context.at("restitution"), instance.restitution);
        }
        if (json_context.contains("restitution_threshold")) {
            Serializer::read(json_context.at("restitution_threshold"), instance.restitution_threshold);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const EdgeCollider2DComponent& instance) {
    Json j = Json::object();
    j["offset"] = Serializer::write(instance.offset);
    j["points"] = Serializer::write(instance.points);
    j["is_sensor"] = Serializer::write(instance.is_sensor);
    j["layer"] = Serializer::write(instance.layer);
    j["mask"] = Serializer::write(instance.mask);
    j["friction"] = Serializer::write(instance.friction);
    j["restitution"] = Serializer::write(instance.restitution);
    return j;
}

template<>
EdgeCollider2DComponent& Serializer::read(const Json& json_context, EdgeCollider2DComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("offset")) {
            Serializer::read(json_context.at("offset"), instance.offset);
        }
        if (json_context.contains("points")) {
            Serializer::read(json_context.at("points"), instance.points);
        }
        if (json_context.contains("is_sensor")) {
            Serializer::read(json_context.at("is_sensor"), instance.is_sensor);
        }
        if (json_context.contains("layer")) {
            Serializer::read(json_context.at("layer"), instance.layer);
        }
        if (json_context.contains("mask")) {
            Serializer::read(json_context.at("mask"), instance.mask);
        }
        if (json_context.contains("friction")) {
            Serializer::read(json_context.at("friction"), instance.friction);
        }
        if (json_context.contains("restitution")) {
            Serializer::read(json_context.at("restitution"), instance.restitution);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const PolygonCollider2DComponent& instance) {
    Json j = Json::object();
    j["offset"] = Serializer::write(instance.offset);
    j["points"] = Serializer::write(instance.points);
    j["is_sensor"] = Serializer::write(instance.is_sensor);
    j["layer"] = Serializer::write(instance.layer);
    j["mask"] = Serializer::write(instance.mask);
    j["density"] = Serializer::write(instance.density);
    j["friction"] = Serializer::write(instance.friction);
    j["restitution"] = Serializer::write(instance.restitution);
    j["restitution_threshold"] = Serializer::write(instance.restitution_threshold);
    return j;
}

template<>
PolygonCollider2DComponent& Serializer::read(const Json& json_context, PolygonCollider2DComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("offset")) {
            Serializer::read(json_context.at("offset"), instance.offset);
        }
        if (json_context.contains("points")) {
            Serializer::read(json_context.at("points"), instance.points);
        }
        if (json_context.contains("is_sensor")) {
            Serializer::read(json_context.at("is_sensor"), instance.is_sensor);
        }
        if (json_context.contains("layer")) {
            Serializer::read(json_context.at("layer"), instance.layer);
        }
        if (json_context.contains("mask")) {
            Serializer::read(json_context.at("mask"), instance.mask);
        }
        if (json_context.contains("density")) {
            Serializer::read(json_context.at("density"), instance.density);
        }
        if (json_context.contains("friction")) {
            Serializer::read(json_context.at("friction"), instance.friction);
        }
        if (json_context.contains("restitution")) {
            Serializer::read(json_context.at("restitution"), instance.restitution);
        }
        if (json_context.contains("restitution_threshold")) {
            Serializer::read(json_context.at("restitution_threshold"), instance.restitution_threshold);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const ComponentRes& instance) {
    Json j = Json::object();
    j["m_type_name"] = Serializer::write(instance.m_type_name);
    j["m_component"] = Serializer::write(instance.m_component);
    return j;
}

template<>
ComponentRes& Serializer::read(const Json& json_context, ComponentRes& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("m_type_name")) {
            Serializer::read(json_context.at("m_type_name"), instance.m_type_name);
        }
        if (json_context.contains("m_component")) {
            Serializer::read(json_context.at("m_component"), instance.m_component);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const EntityRes& instance) {
    Json j = Json::object();
    j["m_uuid"] = Serializer::write(instance.m_uuid);
    j["m_name"] = Serializer::write(instance.m_name);
    j["m_native_components"] = Serializer::write(instance.m_native_components);
    j["m_managed_components"] = Serializer::write(instance.m_managed_components);
    return j;
}

template<>
EntityRes& Serializer::read(const Json& json_context, EntityRes& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("m_uuid")) {
            Serializer::read(json_context.at("m_uuid"), instance.m_uuid);
        }
        if (json_context.contains("m_name")) {
            Serializer::read(json_context.at("m_name"), instance.m_name);
        }
        if (json_context.contains("m_native_components")) {
            Serializer::read(json_context.at("m_native_components"), instance.m_native_components);
        }
        if (json_context.contains("m_managed_components")) {
            Serializer::read(json_context.at("m_managed_components"), instance.m_managed_components);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const FoliageRendererInstance& instance) {
    Json j = Json::object();
    j["position"] = Serializer::write(instance.position);
    j["rotation"] = Serializer::write(instance.rotation);
    j["scale"] = Serializer::write(instance.scale);
    j["color_tint"] = Serializer::write(instance.color_tint);
    j["wind_phase"] = Serializer::write(instance.wind_phase);
    j["variation"] = Serializer::write(instance.variation);
    return j;
}

template<>
FoliageRendererInstance& Serializer::read(const Json& json_context, FoliageRendererInstance& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("position")) {
            Serializer::read(json_context.at("position"), instance.position);
        }
        if (json_context.contains("rotation")) {
            Serializer::read(json_context.at("rotation"), instance.rotation);
        }
        if (json_context.contains("scale")) {
            Serializer::read(json_context.at("scale"), instance.scale);
        }
        if (json_context.contains("color_tint")) {
            Serializer::read(json_context.at("color_tint"), instance.color_tint);
        }
        if (json_context.contains("wind_phase")) {
            Serializer::read(json_context.at("wind_phase"), instance.wind_phase);
        }
        if (json_context.contains("variation")) {
            Serializer::read(json_context.at("variation"), instance.variation);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const FoliageRendererComponent& instance) {
    Json j = Json::object();
    j["mesh"] = Serializer::write(instance.mesh);
    j["override_materials"] = Serializer::write(instance.override_materials);
    j["mobility"] = Serializer::write(instance.mobility);
    j["visible"] = Serializer::write(instance.visible);
    j["cast_shadow"] = Serializer::write(instance.cast_shadow);
    j["instance_bounds_extent"] = Serializer::write(instance.instance_bounds_extent);
    j["instances"] = Serializer::write(instance.instances);
    return j;
}

template<>
FoliageRendererComponent& Serializer::read(const Json& json_context, FoliageRendererComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("mesh")) {
            Serializer::read(json_context.at("mesh"), instance.mesh);
        }
        if (json_context.contains("override_materials")) {
            Serializer::read(json_context.at("override_materials"), instance.override_materials);
        }
        if (json_context.contains("mobility")) {
            Serializer::read(json_context.at("mobility"), instance.mobility);
        }
        if (json_context.contains("visible")) {
            Serializer::read(json_context.at("visible"), instance.visible);
        }
        if (json_context.contains("cast_shadow")) {
            Serializer::read(json_context.at("cast_shadow"), instance.cast_shadow);
        }
        if (json_context.contains("instance_bounds_extent")) {
            Serializer::read(json_context.at("instance_bounds_extent"), instance.instance_bounds_extent);
        }
        if (json_context.contains("instances")) {
            Serializer::read(json_context.at("instances"), instance.instances);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const HierarchyComponent& instance) {
    Json j = Json::object();
    j["parent_uuid"] = Serializer::write(instance.parent_uuid);
    j["child_count"] = Serializer::write(instance.child_count);
    return j;
}

template<>
HierarchyComponent& Serializer::read(const Json& json_context, HierarchyComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("parent_uuid")) {
            Serializer::read(json_context.at("parent_uuid"), instance.parent_uuid);
        }
        if (json_context.contains("child_count")) {
            Serializer::read(json_context.at("child_count"), instance.child_count);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const IDComponent& instance) {
    Json j = Json::object();
    j["id"] = Serializer::write(instance.id);
    j["name"] = Serializer::write(instance.name);
    return j;
}

template<>
IDComponent& Serializer::read(const Json& json_context, IDComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("id")) {
            Serializer::read(json_context.at("id"), instance.id);
        }
        if (json_context.contains("name")) {
            Serializer::read(json_context.at("name"), instance.name);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const DistanceJoint2DComponent& instance) {
    Json j = Json::object();
    j["target_entity"] = Serializer::write(instance.target_entity);
    j["local_anchor_a"] = Serializer::write(instance.local_anchor_a);
    j["local_anchor_b"] = Serializer::write(instance.local_anchor_b);
    j["length"] = Serializer::write(instance.length);
    j["frequency"] = Serializer::write(instance.frequency);
    j["damping_ratio"] = Serializer::write(instance.damping_ratio);
    return j;
}

template<>
DistanceJoint2DComponent& Serializer::read(const Json& json_context, DistanceJoint2DComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("target_entity")) {
            Serializer::read(json_context.at("target_entity"), instance.target_entity);
        }
        if (json_context.contains("local_anchor_a")) {
            Serializer::read(json_context.at("local_anchor_a"), instance.local_anchor_a);
        }
        if (json_context.contains("local_anchor_b")) {
            Serializer::read(json_context.at("local_anchor_b"), instance.local_anchor_b);
        }
        if (json_context.contains("length")) {
            Serializer::read(json_context.at("length"), instance.length);
        }
        if (json_context.contains("frequency")) {
            Serializer::read(json_context.at("frequency"), instance.frequency);
        }
        if (json_context.contains("damping_ratio")) {
            Serializer::read(json_context.at("damping_ratio"), instance.damping_ratio);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const FixedJoint2DComponent& instance) {
    Json j = Json::object();
    j["target_entity"] = Serializer::write(instance.target_entity);
    j["local_anchor_a"] = Serializer::write(instance.local_anchor_a);
    j["local_anchor_b"] = Serializer::write(instance.local_anchor_b);
    j["frequency"] = Serializer::write(instance.frequency);
    j["damping_ratio"] = Serializer::write(instance.damping_ratio);
    return j;
}

template<>
FixedJoint2DComponent& Serializer::read(const Json& json_context, FixedJoint2DComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("target_entity")) {
            Serializer::read(json_context.at("target_entity"), instance.target_entity);
        }
        if (json_context.contains("local_anchor_a")) {
            Serializer::read(json_context.at("local_anchor_a"), instance.local_anchor_a);
        }
        if (json_context.contains("local_anchor_b")) {
            Serializer::read(json_context.at("local_anchor_b"), instance.local_anchor_b);
        }
        if (json_context.contains("frequency")) {
            Serializer::read(json_context.at("frequency"), instance.frequency);
        }
        if (json_context.contains("damping_ratio")) {
            Serializer::read(json_context.at("damping_ratio"), instance.damping_ratio);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const RevoluteJoint2DComponent& instance) {
    Json j = Json::object();
    j["target_entity"] = Serializer::write(instance.target_entity);
    j["local_anchor_a"] = Serializer::write(instance.local_anchor_a);
    j["local_anchor_b"] = Serializer::write(instance.local_anchor_b);
    j["enable_limit"] = Serializer::write(instance.enable_limit);
    j["lower_angle"] = Serializer::write(instance.lower_angle);
    j["upper_angle"] = Serializer::write(instance.upper_angle);
    j["enable_motor"] = Serializer::write(instance.enable_motor);
    j["motor_speed"] = Serializer::write(instance.motor_speed);
    j["max_motor_torque"] = Serializer::write(instance.max_motor_torque);
    return j;
}

template<>
RevoluteJoint2DComponent& Serializer::read(const Json& json_context, RevoluteJoint2DComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("target_entity")) {
            Serializer::read(json_context.at("target_entity"), instance.target_entity);
        }
        if (json_context.contains("local_anchor_a")) {
            Serializer::read(json_context.at("local_anchor_a"), instance.local_anchor_a);
        }
        if (json_context.contains("local_anchor_b")) {
            Serializer::read(json_context.at("local_anchor_b"), instance.local_anchor_b);
        }
        if (json_context.contains("enable_limit")) {
            Serializer::read(json_context.at("enable_limit"), instance.enable_limit);
        }
        if (json_context.contains("lower_angle")) {
            Serializer::read(json_context.at("lower_angle"), instance.lower_angle);
        }
        if (json_context.contains("upper_angle")) {
            Serializer::read(json_context.at("upper_angle"), instance.upper_angle);
        }
        if (json_context.contains("enable_motor")) {
            Serializer::read(json_context.at("enable_motor"), instance.enable_motor);
        }
        if (json_context.contains("motor_speed")) {
            Serializer::read(json_context.at("motor_speed"), instance.motor_speed);
        }
        if (json_context.contains("max_motor_torque")) {
            Serializer::read(json_context.at("max_motor_torque"), instance.max_motor_torque);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const SliderJoint2DComponent& instance) {
    Json j = Json::object();
    j["target_entity"] = Serializer::write(instance.target_entity);
    j["local_anchor_a"] = Serializer::write(instance.local_anchor_a);
    j["local_anchor_b"] = Serializer::write(instance.local_anchor_b);
    j["axis"] = Serializer::write(instance.axis);
    j["enable_limit"] = Serializer::write(instance.enable_limit);
    j["lower_translation"] = Serializer::write(instance.lower_translation);
    j["upper_translation"] = Serializer::write(instance.upper_translation);
    j["enable_motor"] = Serializer::write(instance.enable_motor);
    j["motor_speed"] = Serializer::write(instance.motor_speed);
    j["max_motor_force"] = Serializer::write(instance.max_motor_force);
    return j;
}

template<>
SliderJoint2DComponent& Serializer::read(const Json& json_context, SliderJoint2DComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("target_entity")) {
            Serializer::read(json_context.at("target_entity"), instance.target_entity);
        }
        if (json_context.contains("local_anchor_a")) {
            Serializer::read(json_context.at("local_anchor_a"), instance.local_anchor_a);
        }
        if (json_context.contains("local_anchor_b")) {
            Serializer::read(json_context.at("local_anchor_b"), instance.local_anchor_b);
        }
        if (json_context.contains("axis")) {
            Serializer::read(json_context.at("axis"), instance.axis);
        }
        if (json_context.contains("enable_limit")) {
            Serializer::read(json_context.at("enable_limit"), instance.enable_limit);
        }
        if (json_context.contains("lower_translation")) {
            Serializer::read(json_context.at("lower_translation"), instance.lower_translation);
        }
        if (json_context.contains("upper_translation")) {
            Serializer::read(json_context.at("upper_translation"), instance.upper_translation);
        }
        if (json_context.contains("enable_motor")) {
            Serializer::read(json_context.at("enable_motor"), instance.enable_motor);
        }
        if (json_context.contains("motor_speed")) {
            Serializer::read(json_context.at("motor_speed"), instance.motor_speed);
        }
        if (json_context.contains("max_motor_force")) {
            Serializer::read(json_context.at("max_motor_force"), instance.max_motor_force);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const WheelJoint2DComponent& instance) {
    Json j = Json::object();
    j["target_entity"] = Serializer::write(instance.target_entity);
    j["local_anchor_a"] = Serializer::write(instance.local_anchor_a);
    j["local_anchor_b"] = Serializer::write(instance.local_anchor_b);
    j["axis"] = Serializer::write(instance.axis);
    j["frequency"] = Serializer::write(instance.frequency);
    j["damping_ratio"] = Serializer::write(instance.damping_ratio);
    j["enable_limit"] = Serializer::write(instance.enable_limit);
    j["lower_translation"] = Serializer::write(instance.lower_translation);
    j["upper_translation"] = Serializer::write(instance.upper_translation);
    j["enable_motor"] = Serializer::write(instance.enable_motor);
    j["motor_speed"] = Serializer::write(instance.motor_speed);
    j["max_motor_torque"] = Serializer::write(instance.max_motor_torque);
    return j;
}

template<>
WheelJoint2DComponent& Serializer::read(const Json& json_context, WheelJoint2DComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("target_entity")) {
            Serializer::read(json_context.at("target_entity"), instance.target_entity);
        }
        if (json_context.contains("local_anchor_a")) {
            Serializer::read(json_context.at("local_anchor_a"), instance.local_anchor_a);
        }
        if (json_context.contains("local_anchor_b")) {
            Serializer::read(json_context.at("local_anchor_b"), instance.local_anchor_b);
        }
        if (json_context.contains("axis")) {
            Serializer::read(json_context.at("axis"), instance.axis);
        }
        if (json_context.contains("frequency")) {
            Serializer::read(json_context.at("frequency"), instance.frequency);
        }
        if (json_context.contains("damping_ratio")) {
            Serializer::read(json_context.at("damping_ratio"), instance.damping_ratio);
        }
        if (json_context.contains("enable_limit")) {
            Serializer::read(json_context.at("enable_limit"), instance.enable_limit);
        }
        if (json_context.contains("lower_translation")) {
            Serializer::read(json_context.at("lower_translation"), instance.lower_translation);
        }
        if (json_context.contains("upper_translation")) {
            Serializer::read(json_context.at("upper_translation"), instance.upper_translation);
        }
        if (json_context.contains("enable_motor")) {
            Serializer::read(json_context.at("enable_motor"), instance.enable_motor);
        }
        if (json_context.contains("motor_speed")) {
            Serializer::read(json_context.at("motor_speed"), instance.motor_speed);
        }
        if (json_context.contains("max_motor_torque")) {
            Serializer::read(json_context.at("max_motor_torque"), instance.max_motor_torque);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const DirectionalLightComponent& instance) {
    Json j = Json::object();
    j["color"] = Serializer::write(instance.color);
    j["intensity"] = Serializer::write(instance.intensity);
    return j;
}

template<>
DirectionalLightComponent& Serializer::read(const Json& json_context, DirectionalLightComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("color")) {
            Serializer::read(json_context.at("color"), instance.color);
        }
        if (json_context.contains("intensity")) {
            Serializer::read(json_context.at("intensity"), instance.intensity);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const PointLightComponent& instance) {
    Json j = Json::object();
    j["color"] = Serializer::write(instance.color);
    j["intensity"] = Serializer::write(instance.intensity);
    j["radius"] = Serializer::write(instance.radius);
    j["range"] = Serializer::write(instance.range);
    return j;
}

template<>
PointLightComponent& Serializer::read(const Json& json_context, PointLightComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("color")) {
            Serializer::read(json_context.at("color"), instance.color);
        }
        if (json_context.contains("intensity")) {
            Serializer::read(json_context.at("intensity"), instance.intensity);
        }
        if (json_context.contains("radius")) {
            Serializer::read(json_context.at("radius"), instance.radius);
        }
        if (json_context.contains("range")) {
            Serializer::read(json_context.at("range"), instance.range);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const SpotLightComponent& instance) {
    Json j = Json::object();
    j["color"] = Serializer::write(instance.color);
    j["intensity"] = Serializer::write(instance.intensity);
    j["radius"] = Serializer::write(instance.radius);
    j["range"] = Serializer::write(instance.range);
    j["inner_angle"] = Serializer::write(instance.inner_angle);
    j["outer_angle"] = Serializer::write(instance.outer_angle);
    return j;
}

template<>
SpotLightComponent& Serializer::read(const Json& json_context, SpotLightComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("color")) {
            Serializer::read(json_context.at("color"), instance.color);
        }
        if (json_context.contains("intensity")) {
            Serializer::read(json_context.at("intensity"), instance.intensity);
        }
        if (json_context.contains("radius")) {
            Serializer::read(json_context.at("radius"), instance.radius);
        }
        if (json_context.contains("range")) {
            Serializer::read(json_context.at("range"), instance.range);
        }
        if (json_context.contains("inner_angle")) {
            Serializer::read(json_context.at("inner_angle"), instance.inner_angle);
        }
        if (json_context.contains("outer_angle")) {
            Serializer::read(json_context.at("outer_angle"), instance.outer_angle);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const LineRendererComponent& instance) {
    Json j = Json::object();
    j["direction"] = Serializer::write(instance.direction);
    j["length"] = Serializer::write(instance.length);
    j["thickness"] = Serializer::write(instance.thickness);
    j["color"] = Serializer::write(instance.color);
    return j;
}

template<>
LineRendererComponent& Serializer::read(const Json& json_context, LineRendererComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("direction")) {
            Serializer::read(json_context.at("direction"), instance.direction);
        }
        if (json_context.contains("length")) {
            Serializer::read(json_context.at("length"), instance.length);
        }
        if (json_context.contains("thickness")) {
            Serializer::read(json_context.at("thickness"), instance.thickness);
        }
        if (json_context.contains("color")) {
            Serializer::read(json_context.at("color"), instance.color);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const MaterialAsset& instance) {
    Json j = Json::object();
    j["m_color"] = Serializer::write(instance.m_color);
    j["m_emissive"] = Serializer::write(instance.m_emissive);
    j["m_metallic"] = Serializer::write(instance.m_metallic);
    j["m_roughness"] = Serializer::write(instance.m_roughness);
    j["m_base_color_texture"] = Serializer::write(instance.m_base_color_texture);
    j["m_normal_texture"] = Serializer::write(instance.m_normal_texture);
    j["m_metallic_roughness_texture"] = Serializer::write(instance.m_metallic_roughness_texture);
    j["m_emissive_texture"] = Serializer::write(instance.m_emissive_texture);
    return j;
}

template<>
MaterialAsset& Serializer::read(const Json& json_context, MaterialAsset& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("m_color")) {
            Serializer::read(json_context.at("m_color"), instance.m_color);
        }
        if (json_context.contains("m_emissive")) {
            Serializer::read(json_context.at("m_emissive"), instance.m_emissive);
        }
        if (json_context.contains("m_metallic")) {
            Serializer::read(json_context.at("m_metallic"), instance.m_metallic);
        }
        if (json_context.contains("m_roughness")) {
            Serializer::read(json_context.at("m_roughness"), instance.m_roughness);
        }
        if (json_context.contains("m_base_color_texture")) {
            Serializer::read(json_context.at("m_base_color_texture"), instance.m_base_color_texture);
        }
        if (json_context.contains("m_normal_texture")) {
            Serializer::read(json_context.at("m_normal_texture"), instance.m_normal_texture);
        }
        if (json_context.contains("m_metallic_roughness_texture")) {
            Serializer::read(json_context.at("m_metallic_roughness_texture"), instance.m_metallic_roughness_texture);
        }
        if (json_context.contains("m_emissive_texture")) {
            Serializer::read(json_context.at("m_emissive_texture"), instance.m_emissive_texture);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const MeshRendererComponent& instance) {
    Json j = Json::object();
    j["mesh"] = Serializer::write(instance.mesh);
    j["section_index"] = Serializer::write(instance.section_index);
    j["override_materials"] = Serializer::write(instance.override_materials);
    j["visible"] = Serializer::write(instance.visible);
    j["cast_shadow"] = Serializer::write(instance.cast_shadow);
    j["mobility"] = Serializer::write(instance.mobility);
    return j;
}

template<>
MeshRendererComponent& Serializer::read(const Json& json_context, MeshRendererComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("mesh")) {
            Serializer::read(json_context.at("mesh"), instance.mesh);
        }
        if (json_context.contains("section_index")) {
            Serializer::read(json_context.at("section_index"), instance.section_index);
        }
        if (json_context.contains("override_materials")) {
            Serializer::read(json_context.at("override_materials"), instance.override_materials);
        }
        if (json_context.contains("visible")) {
            Serializer::read(json_context.at("visible"), instance.visible);
        }
        if (json_context.contains("cast_shadow")) {
            Serializer::read(json_context.at("cast_shadow"), instance.cast_shadow);
        }
        if (json_context.contains("mobility")) {
            Serializer::read(json_context.at("mobility"), instance.mobility);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const PrefabInstanceComponent& instance) {
    Json j = Json::object();
    j["prefab"] = Serializer::write(instance.prefab);
    j["position"] = Serializer::write(instance.position);
    j["rotation"] = Serializer::write(instance.rotation);
    j["scale"] = Serializer::write(instance.scale);
    j["overrides"] = Serializer::write(instance.overrides);
    return j;
}

template<>
PrefabInstanceComponent& Serializer::read(const Json& json_context, PrefabInstanceComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("prefab")) {
            Serializer::read(json_context.at("prefab"), instance.prefab);
        }
        if (json_context.contains("position")) {
            Serializer::read(json_context.at("position"), instance.position);
        }
        if (json_context.contains("rotation")) {
            Serializer::read(json_context.at("rotation"), instance.rotation);
        }
        if (json_context.contains("scale")) {
            Serializer::read(json_context.at("scale"), instance.scale);
        }
        if (json_context.contains("overrides")) {
            Serializer::read(json_context.at("overrides"), instance.overrides);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const RectRendererComponent& instance) {
    Json j = Json::object();
    j["size"] = Serializer::write(instance.size);
    j["color"] = Serializer::write(instance.color);
    j["thickness"] = Serializer::write(instance.thickness);
    return j;
}

template<>
RectRendererComponent& Serializer::read(const Json& json_context, RectRendererComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("size")) {
            Serializer::read(json_context.at("size"), instance.size);
        }
        if (json_context.contains("color")) {
            Serializer::read(json_context.at("color"), instance.color);
        }
        if (json_context.contains("thickness")) {
            Serializer::read(json_context.at("thickness"), instance.thickness);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const RenderSettingsInitInfo& instance) {
    Json j = Json::object();
    j["api"] = Serializer::write(instance.api);
    j["pipeline"] = Serializer::write(instance.pipeline);
    j["enable_single_thread"] = Serializer::write(instance.enable_single_thread);
    j["enable_baseline_renderer"] = Serializer::write(instance.enable_baseline_renderer);
    j["present_mode"] = Serializer::write(instance.present_mode);
    j["aa_mode"] = Serializer::write(instance.aa_mode);
    j["msaa_sample_count"] = Serializer::write(instance.msaa_sample_count);
    j["windowless"] = Serializer::write(instance.windowless);
    j["enable_gpu_driven"] = Serializer::write(instance.enable_gpu_driven);
    j["enable_async_compute"] = Serializer::write(instance.enable_async_compute);
    j["enable_bindless"] = Serializer::write(instance.enable_bindless);
    j["culling_path"] = Serializer::write(instance.culling_path);
    return j;
}

template<>
RenderSettingsInitInfo& Serializer::read(const Json& json_context, RenderSettingsInitInfo& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("api")) {
            Serializer::read(json_context.at("api"), instance.api);
        }
        if (json_context.contains("pipeline")) {
            Serializer::read(json_context.at("pipeline"), instance.pipeline);
        }
        if (json_context.contains("enable_single_thread")) {
            Serializer::read(json_context.at("enable_single_thread"), instance.enable_single_thread);
        }
        if (json_context.contains("enable_baseline_renderer")) {
            Serializer::read(json_context.at("enable_baseline_renderer"), instance.enable_baseline_renderer);
        }
        if (json_context.contains("present_mode")) {
            Serializer::read(json_context.at("present_mode"), instance.present_mode);
        }
        if (json_context.contains("aa_mode")) {
            Serializer::read(json_context.at("aa_mode"), instance.aa_mode);
        }
        if (json_context.contains("msaa_sample_count")) {
            Serializer::read(json_context.at("msaa_sample_count"), instance.msaa_sample_count);
        }
        if (json_context.contains("windowless")) {
            Serializer::read(json_context.at("windowless"), instance.windowless);
        }
        if (json_context.contains("enable_gpu_driven")) {
            Serializer::read(json_context.at("enable_gpu_driven"), instance.enable_gpu_driven);
        }
        if (json_context.contains("enable_async_compute")) {
            Serializer::read(json_context.at("enable_async_compute"), instance.enable_async_compute);
        }
        if (json_context.contains("enable_bindless")) {
            Serializer::read(json_context.at("enable_bindless"), instance.enable_bindless);
        }
        if (json_context.contains("culling_path")) {
            Serializer::read(json_context.at("culling_path"), instance.culling_path);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const Rigidbody2DComponent& instance) {
    Json j = Json::object();
    j["type"] = Serializer::write(instance.type);
    j["gravity_scale"] = Serializer::write(instance.gravity_scale);
    j["linear_drag"] = Serializer::write(instance.linear_drag);
    j["angular_drag"] = Serializer::write(instance.angular_drag);
    j["fixed_rotation"] = Serializer::write(instance.fixed_rotation);
    return j;
}

template<>
Rigidbody2DComponent& Serializer::read(const Json& json_context, Rigidbody2DComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("type")) {
            Serializer::read(json_context.at("type"), instance.type);
        }
        if (json_context.contains("gravity_scale")) {
            Serializer::read(json_context.at("gravity_scale"), instance.gravity_scale);
        }
        if (json_context.contains("linear_drag")) {
            Serializer::read(json_context.at("linear_drag"), instance.linear_drag);
        }
        if (json_context.contains("angular_drag")) {
            Serializer::read(json_context.at("angular_drag"), instance.angular_drag);
        }
        if (json_context.contains("fixed_rotation")) {
            Serializer::read(json_context.at("fixed_rotation"), instance.fixed_rotation);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const RigidbodyComponent& instance) {
    Json j = Json::object();
    j["type"] = Serializer::write(instance.type);
    j["gravity_scale"] = Serializer::write(instance.gravity_scale);
    j["linear_damping"] = Serializer::write(instance.linear_damping);
    j["angular_damping"] = Serializer::write(instance.angular_damping);
    j["mass_override"] = Serializer::write(instance.mass_override);
    j["lock_rotation"] = Serializer::write(instance.lock_rotation);
    j["is_bullet"] = Serializer::write(instance.is_bullet);
    j["enabled"] = Serializer::write(instance.enabled);
    return j;
}

template<>
RigidbodyComponent& Serializer::read(const Json& json_context, RigidbodyComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("type")) {
            Serializer::read(json_context.at("type"), instance.type);
        }
        if (json_context.contains("gravity_scale")) {
            Serializer::read(json_context.at("gravity_scale"), instance.gravity_scale);
        }
        if (json_context.contains("linear_damping")) {
            Serializer::read(json_context.at("linear_damping"), instance.linear_damping);
        }
        if (json_context.contains("angular_damping")) {
            Serializer::read(json_context.at("angular_damping"), instance.angular_damping);
        }
        if (json_context.contains("mass_override")) {
            Serializer::read(json_context.at("mass_override"), instance.mass_override);
        }
        if (json_context.contains("lock_rotation")) {
            Serializer::read(json_context.at("lock_rotation"), instance.lock_rotation);
        }
        if (json_context.contains("is_bullet")) {
            Serializer::read(json_context.at("is_bullet"), instance.is_bullet);
        }
        if (json_context.contains("enabled")) {
            Serializer::read(json_context.at("enabled"), instance.enabled);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const SceneRes& instance) {
    Json j = Json::object();
    j["m_name"] = Serializer::write(instance.m_name);
    j["m_entities"] = Serializer::write(instance.m_entities);
    return j;
}

template<>
SceneRes& Serializer::read(const Json& json_context, SceneRes& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("m_name")) {
            Serializer::read(json_context.at("m_name"), instance.m_name);
        }
        if (json_context.contains("m_entities")) {
            Serializer::read(json_context.at("m_entities"), instance.m_entities);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const SkyLightComponent& instance) {
    Json j = Json::object();
    j["cubemap"] = Serializer::write(instance.cubemap);
    j["intensity"] = Serializer::write(instance.intensity);
    return j;
}

template<>
SkyLightComponent& Serializer::read(const Json& json_context, SkyLightComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("cubemap")) {
            Serializer::read(json_context.at("cubemap"), instance.cubemap);
        }
        if (json_context.contains("intensity")) {
            Serializer::read(json_context.at("intensity"), instance.intensity);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const SphereColliderComponent& instance) {
    Json j = Json::object();
    j["offset"] = Serializer::write(instance.offset);
    j["rotation"] = Serializer::write(instance.rotation);
    j["radius"] = Serializer::write(instance.radius);
    j["is_sensor"] = Serializer::write(instance.is_sensor);
    j["layer"] = Serializer::write(instance.layer);
    j["mask"] = Serializer::write(instance.mask);
    j["density"] = Serializer::write(instance.density);
    j["friction"] = Serializer::write(instance.friction);
    j["restitution"] = Serializer::write(instance.restitution);
    return j;
}

template<>
SphereColliderComponent& Serializer::read(const Json& json_context, SphereColliderComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("offset")) {
            Serializer::read(json_context.at("offset"), instance.offset);
        }
        if (json_context.contains("rotation")) {
            Serializer::read(json_context.at("rotation"), instance.rotation);
        }
        if (json_context.contains("radius")) {
            Serializer::read(json_context.at("radius"), instance.radius);
        }
        if (json_context.contains("is_sensor")) {
            Serializer::read(json_context.at("is_sensor"), instance.is_sensor);
        }
        if (json_context.contains("layer")) {
            Serializer::read(json_context.at("layer"), instance.layer);
        }
        if (json_context.contains("mask")) {
            Serializer::read(json_context.at("mask"), instance.mask);
        }
        if (json_context.contains("density")) {
            Serializer::read(json_context.at("density"), instance.density);
        }
        if (json_context.contains("friction")) {
            Serializer::read(json_context.at("friction"), instance.friction);
        }
        if (json_context.contains("restitution")) {
            Serializer::read(json_context.at("restitution"), instance.restitution);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const SpriteRendererComponent& instance) {
    Json j = Json::object();
    j["sprite"] = Serializer::write(instance.sprite);
    j["flip"] = Serializer::write(instance.flip);
    j["pivot"] = Serializer::write(instance.pivot);
    j["depth"] = Serializer::write(instance.depth);
    j["color"] = Serializer::write(instance.color);
    j["sorting_layer"] = Serializer::write(instance.sorting_layer);
    j["order_in_layer"] = Serializer::write(instance.order_in_layer);
    return j;
}

template<>
SpriteRendererComponent& Serializer::read(const Json& json_context, SpriteRendererComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("sprite")) {
            Serializer::read(json_context.at("sprite"), instance.sprite);
        }
        if (json_context.contains("flip")) {
            Serializer::read(json_context.at("flip"), instance.flip);
        }
        if (json_context.contains("pivot")) {
            Serializer::read(json_context.at("pivot"), instance.pivot);
        }
        if (json_context.contains("depth")) {
            Serializer::read(json_context.at("depth"), instance.depth);
        }
        if (json_context.contains("color")) {
            Serializer::read(json_context.at("color"), instance.color);
        }
        if (json_context.contains("sorting_layer")) {
            Serializer::read(json_context.at("sorting_layer"), instance.sorting_layer);
        }
        if (json_context.contains("order_in_layer")) {
            Serializer::read(json_context.at("order_in_layer"), instance.order_in_layer);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const TagComponent& instance) {
    Json j = Json::object();
    j["tag"] = Serializer::write(instance.tag);
    return j;
}

template<>
TagComponent& Serializer::read(const Json& json_context, TagComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("tag")) {
            Serializer::read(json_context.at("tag"), instance.tag);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const TileLayerComponent& instance) {
    Json j = Json::object();
    j["layer_name"] = Serializer::write(instance.layer_name);
    j["layer_width"] = Serializer::write(instance.layer_width);
    j["layer_height"] = Serializer::write(instance.layer_height);
    j["tiles"] = Serializer::write(instance.tiles);
    j["visible"] = Serializer::write(instance.visible);
    j["opacity"] = Serializer::write(instance.opacity);
    j["offset_x"] = Serializer::write(instance.offset_x);
    j["offset_y"] = Serializer::write(instance.offset_y);
    j["sorting_layer"] = Serializer::write(instance.sorting_layer);
    j["order_in_layer"] = Serializer::write(instance.order_in_layer);
    return j;
}

template<>
TileLayerComponent& Serializer::read(const Json& json_context, TileLayerComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("layer_name")) {
            Serializer::read(json_context.at("layer_name"), instance.layer_name);
        }
        if (json_context.contains("layer_width")) {
            Serializer::read(json_context.at("layer_width"), instance.layer_width);
        }
        if (json_context.contains("layer_height")) {
            Serializer::read(json_context.at("layer_height"), instance.layer_height);
        }
        if (json_context.contains("tiles")) {
            Serializer::read(json_context.at("tiles"), instance.tiles);
        }
        if (json_context.contains("visible")) {
            Serializer::read(json_context.at("visible"), instance.visible);
        }
        if (json_context.contains("opacity")) {
            Serializer::read(json_context.at("opacity"), instance.opacity);
        }
        if (json_context.contains("offset_x")) {
            Serializer::read(json_context.at("offset_x"), instance.offset_x);
        }
        if (json_context.contains("offset_y")) {
            Serializer::read(json_context.at("offset_y"), instance.offset_y);
        }
        if (json_context.contains("sorting_layer")) {
            Serializer::read(json_context.at("sorting_layer"), instance.sorting_layer);
        }
        if (json_context.contains("order_in_layer")) {
            Serializer::read(json_context.at("order_in_layer"), instance.order_in_layer);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const TilemapComponent& instance) {
    Json j = Json::object();
    j["map_width"] = Serializer::write(instance.map_width);
    j["map_height"] = Serializer::write(instance.map_height);
    j["tile_width"] = Serializer::write(instance.tile_width);
    j["tile_height"] = Serializer::write(instance.tile_height);
    j["pixels_per_unit"] = Serializer::write(instance.pixels_per_unit);
    j["tilesets"] = Serializer::write(instance.tilesets);
    return j;
}

template<>
TilemapComponent& Serializer::read(const Json& json_context, TilemapComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("map_width")) {
            Serializer::read(json_context.at("map_width"), instance.map_width);
        }
        if (json_context.contains("map_height")) {
            Serializer::read(json_context.at("map_height"), instance.map_height);
        }
        if (json_context.contains("tile_width")) {
            Serializer::read(json_context.at("tile_width"), instance.tile_width);
        }
        if (json_context.contains("tile_height")) {
            Serializer::read(json_context.at("tile_height"), instance.tile_height);
        }
        if (json_context.contains("pixels_per_unit")) {
            Serializer::read(json_context.at("pixels_per_unit"), instance.pixels_per_unit);
        }
        if (json_context.contains("tilesets")) {
            Serializer::read(json_context.at("tilesets"), instance.tilesets);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const TilesetAsset& instance) {
    Json j = Json::object();
    j["m_name"] = Serializer::write(instance.m_name);
    j["m_first_gid"] = Serializer::write(instance.m_first_gid);
    j["m_tile_width"] = Serializer::write(instance.m_tile_width);
    j["m_tile_height"] = Serializer::write(instance.m_tile_height);
    j["m_columns"] = Serializer::write(instance.m_columns);
    j["m_tile_count"] = Serializer::write(instance.m_tile_count);
    j["m_margin"] = Serializer::write(instance.m_margin);
    j["m_spacing"] = Serializer::write(instance.m_spacing);
    j["m_image_path"] = Serializer::write(instance.m_image_path);
    return j;
}

template<>
TilesetAsset& Serializer::read(const Json& json_context, TilesetAsset& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("m_name")) {
            Serializer::read(json_context.at("m_name"), instance.m_name);
        }
        if (json_context.contains("m_first_gid")) {
            Serializer::read(json_context.at("m_first_gid"), instance.m_first_gid);
        }
        if (json_context.contains("m_tile_width")) {
            Serializer::read(json_context.at("m_tile_width"), instance.m_tile_width);
        }
        if (json_context.contains("m_tile_height")) {
            Serializer::read(json_context.at("m_tile_height"), instance.m_tile_height);
        }
        if (json_context.contains("m_columns")) {
            Serializer::read(json_context.at("m_columns"), instance.m_columns);
        }
        if (json_context.contains("m_tile_count")) {
            Serializer::read(json_context.at("m_tile_count"), instance.m_tile_count);
        }
        if (json_context.contains("m_margin")) {
            Serializer::read(json_context.at("m_margin"), instance.m_margin);
        }
        if (json_context.contains("m_spacing")) {
            Serializer::read(json_context.at("m_spacing"), instance.m_spacing);
        }
        if (json_context.contains("m_image_path")) {
            Serializer::read(json_context.at("m_image_path"), instance.m_image_path);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const TransformComponent& instance) {
    Json j = Json::object();
    j["position"] = Serializer::write(instance.position);
    j["rotation"] = Serializer::write(instance.rotation);
    j["scale"] = Serializer::write(instance.scale);
    return j;
}

template<>
TransformComponent& Serializer::read(const Json& json_context, TransformComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("position")) {
            Serializer::read(json_context.at("position"), instance.position);
        }
        if (json_context.contains("rotation")) {
            Serializer::read(json_context.at("rotation"), instance.rotation);
        }
        if (json_context.contains("scale")) {
            Serializer::read(json_context.at("scale"), instance.scale);
        }
    }
    return instance;
}
template<>
Json Serializer::write(const UIDocumentComponent& instance) {
    Json j = Json::object();
    j["document"] = Serializer::write(instance.document);
    return j;
}

template<>
UIDocumentComponent& Serializer::read(const Json& json_context, UIDocumentComponent& instance) {
    if (json_context.is_object()) {
        if (json_context.contains("document")) {
            Serializer::read(json_context.at("document"), instance.document);
        }
    }
    return instance;
}

} // namespace dodoe


