// do@Redlive
#pragma once

#include "EditorDocument.h"

namespace cakery {

// Used by both project creation and the editor's New Scene actions.
inline EditorDocument makeDefaultScene(const String& name, bool orthographic = false)
{
    EditorDocument document;
    document.name = name.empty() ? String("Untitled") : name;
    EditorEntity camera;
    camera.uuid = 1;
    camera.name = "Main Camera";
    camera.nativeComponents = {
        {"TagComponent", {{"tag", "PrimaryCamera"}}},
        {"ActiveComponent", {{"active_self", true}}},
        {"TransformComponent", {{"position", {0.0, 0.0, 10.0}},
            {"rotation", {0.0, 0.0, 0.0}}, {"scale", {1.0, 1.0, 1.0}}}},
        {"CameraComponent", {{"type", orthographic ? 2 : 1}, {"zoom", 1.0},
            {"fov", 60.0}, {"near_plane", 0.01}, {"far_plane", 1000.0},
            {"aspect_ratio", 16.0 / 9.0}, {"background", {0.15, 0.16, 0.20, 1.0}}}}
    };
    document.entities.push_back(camera);
    if (!orthographic) {
        EditorEntity light;
        light.uuid = 2;
        light.name = "Directional Light";
        light.nativeComponents = {
            {"TagComponent", {{"tag", "default"}}},
            {"ActiveComponent", {{"active_self", true}}},
            {"TransformComponent", {{"position", {0.0, 3.0, 0.0}},
                {"rotation", {-45.0, -30.0, 0.0}}, {"scale", {1.0, 1.0, 1.0}}}},
            {"DirectionalLightComponent", {{"color", {1.0, 1.0, 1.0, 1.0}}, {"intensity", 1.0}}}
        };
        document.entities.push_back(light);
    }
    return document;
}

} // namespace cakery
