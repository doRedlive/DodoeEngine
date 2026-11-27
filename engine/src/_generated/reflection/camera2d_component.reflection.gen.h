#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\function\world\components\camera2d_component.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeCamera2dComponentOperator {
public:
    static const char* TypeName() { return "Camera2dComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new Camera2dComponent();
        if (json_context.is_object()) {
            if (json_context.contains("type")) {
                dodoe::Serializer::read(json_context.at("type"), obj->type);
            }
            if (json_context.contains("zoom")) {
                dodoe::Serializer::read(json_context.at("zoom"), obj->zoom);
            }
            if (json_context.contains("fov")) {
                dodoe::Serializer::read(json_context.at("fov"), obj->fov);
            }
            if (json_context.contains("near_plane")) {
                dodoe::Serializer::read(json_context.at("near_plane"), obj->near_plane);
            }
            if (json_context.contains("far_plane")) {
                dodoe::Serializer::read(json_context.at("far_plane"), obj->far_plane);
            }
            if (json_context.contains("aspect_ratio")) {
                dodoe::Serializer::read(json_context.at("aspect_ratio"), obj->aspect_ratio);
            }
            if (json_context.contains("background")) {
                dodoe::Serializer::read(json_context.at("background"), obj->background);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<Camera2dComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["type"] = dodoe::Serializer::write(obj->type);
        j["zoom"] = dodoe::Serializer::write(obj->zoom);
        j["fov"] = dodoe::Serializer::write(obj->fov);
        j["near_plane"] = dodoe::Serializer::write(obj->near_plane);
        j["far_plane"] = dodoe::Serializer::write(obj->far_plane);
        j["aspect_ratio"] = dodoe::Serializer::write(obj->aspect_ratio);
        j["background"] = dodoe::Serializer::write(obj->background);
        return j;
    }

    static void Register() {
        dodoe::TypeMetaRegisterInterface::register2classmap(
            TypeName(),
            new dodoe::ClassFuncTuple(
                GetBaseClassReflectionInstanceList,
                ConstructorWithJson,
                WriteJsonByName
            )
        );

        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<Camera2dComponent*>(instance)->type)>>;
                    static_cast<Camera2dComponent*>(instance)->type = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<Camera2dComponent*>(instance)->type);
                },
                []() -> const char* { return "Camera2dComponent"; },
                []() -> const char* { return "type"; },
                []() -> const char* { return "CameraType"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Enum; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<Camera2dComponent*>(instance)->zoom)>>;
                    static_cast<Camera2dComponent*>(instance)->zoom = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<Camera2dComponent*>(instance)->zoom);
                },
                []() -> const char* { return "Camera2dComponent"; },
                []() -> const char* { return "zoom"; },
                []() -> const char* { return "float"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::F32; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<Camera2dComponent*>(instance)->fov)>>;
                    static_cast<Camera2dComponent*>(instance)->fov = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<Camera2dComponent*>(instance)->fov);
                },
                []() -> const char* { return "Camera2dComponent"; },
                []() -> const char* { return "fov"; },
                []() -> const char* { return "float"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::F32; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<Camera2dComponent*>(instance)->near_plane)>>;
                    static_cast<Camera2dComponent*>(instance)->near_plane = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<Camera2dComponent*>(instance)->near_plane);
                },
                []() -> const char* { return "Camera2dComponent"; },
                []() -> const char* { return "near_plane"; },
                []() -> const char* { return "float"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::F32; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<Camera2dComponent*>(instance)->far_plane)>>;
                    static_cast<Camera2dComponent*>(instance)->far_plane = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<Camera2dComponent*>(instance)->far_plane);
                },
                []() -> const char* { return "Camera2dComponent"; },
                []() -> const char* { return "far_plane"; },
                []() -> const char* { return "float"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::F32; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<Camera2dComponent*>(instance)->aspect_ratio)>>;
                    static_cast<Camera2dComponent*>(instance)->aspect_ratio = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<Camera2dComponent*>(instance)->aspect_ratio);
                },
                []() -> const char* { return "Camera2dComponent"; },
                []() -> const char* { return "aspect_ratio"; },
                []() -> const char* { return "float"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::F32; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<Camera2dComponent*>(instance)->background)>>;
                    static_cast<Camera2dComponent*>(instance)->background = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<Camera2dComponent*>(instance)->background);
                },
                []() -> const char* { return "Camera2dComponent"; },
                []() -> const char* { return "background"; },
                []() -> const char* { return "Color"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Color; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );

        

        
    }
};

inline void RegisterAllCamera2dComponentReflection() {
    TypeCamera2dComponentOperator::Register();
        dodoe::TypeMetaRegisterInterface::register2enummap(
            "CameraType",
            dodoe::EnumValueList{
                { "None", 0 },
                { "Perspective", 1 },
                { "Orthographic", 2 },
            });
}

} // namespace dodoe::TypeFieldReflectionOperator


