#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\function\world\components\rigidbody2d_component.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeRigidbody2DComponentOperator {
public:
    static const char* TypeName() { return "Rigidbody2DComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new Rigidbody2DComponent();
        if (json_context.is_object()) {
            if (json_context.contains("type")) {
                dodoe::Serializer::read(json_context.at("type"), obj->type);
            }
            if (json_context.contains("gravity_scale")) {
                dodoe::Serializer::read(json_context.at("gravity_scale"), obj->gravity_scale);
            }
            if (json_context.contains("linear_drag")) {
                dodoe::Serializer::read(json_context.at("linear_drag"), obj->linear_drag);
            }
            if (json_context.contains("angular_drag")) {
                dodoe::Serializer::read(json_context.at("angular_drag"), obj->angular_drag);
            }
            if (json_context.contains("fixed_rotation")) {
                dodoe::Serializer::read(json_context.at("fixed_rotation"), obj->fixed_rotation);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<Rigidbody2DComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["type"] = dodoe::Serializer::write(obj->type);
        j["gravity_scale"] = dodoe::Serializer::write(obj->gravity_scale);
        j["linear_drag"] = dodoe::Serializer::write(obj->linear_drag);
        j["angular_drag"] = dodoe::Serializer::write(obj->angular_drag);
        j["fixed_rotation"] = dodoe::Serializer::write(obj->fixed_rotation);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<Rigidbody2DComponent*>(instance)->type)>>;
                    static_cast<Rigidbody2DComponent*>(instance)->type = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<Rigidbody2DComponent*>(instance)->type);
                },
                []() -> const char* { return "Rigidbody2DComponent"; },
                []() -> const char* { return "type"; },
                []() -> const char* { return "BodyType"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<Rigidbody2DComponent*>(instance)->gravity_scale)>>;
                    static_cast<Rigidbody2DComponent*>(instance)->gravity_scale = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<Rigidbody2DComponent*>(instance)->gravity_scale);
                },
                []() -> const char* { return "Rigidbody2DComponent"; },
                []() -> const char* { return "gravity_scale"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<Rigidbody2DComponent*>(instance)->linear_drag)>>;
                    static_cast<Rigidbody2DComponent*>(instance)->linear_drag = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<Rigidbody2DComponent*>(instance)->linear_drag);
                },
                []() -> const char* { return "Rigidbody2DComponent"; },
                []() -> const char* { return "linear_drag"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<Rigidbody2DComponent*>(instance)->angular_drag)>>;
                    static_cast<Rigidbody2DComponent*>(instance)->angular_drag = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<Rigidbody2DComponent*>(instance)->angular_drag);
                },
                []() -> const char* { return "Rigidbody2DComponent"; },
                []() -> const char* { return "angular_drag"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<Rigidbody2DComponent*>(instance)->fixed_rotation)>>;
                    static_cast<Rigidbody2DComponent*>(instance)->fixed_rotation = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<Rigidbody2DComponent*>(instance)->fixed_rotation);
                },
                []() -> const char* { return "Rigidbody2DComponent"; },
                []() -> const char* { return "fixed_rotation"; },
                []() -> const char* { return "bool"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Bool; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );

        

        
    }
};

inline void RegisterAllRigidbody2dComponentReflection() {
    TypeRigidbody2DComponentOperator::Register();
        dodoe::TypeMetaRegisterInterface::register2enummap(
            "BodyType",
            dodoe::EnumValueList{
                { "Static", 0 },
                { "Dynamic", 1 },
                { "Kinematic", 2 },
            });
}

} // namespace dodoe::TypeFieldReflectionOperator


