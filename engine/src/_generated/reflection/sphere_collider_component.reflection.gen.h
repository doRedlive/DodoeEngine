#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\function\world\components\sphere_collider_component.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeSphereColliderComponentOperator {
public:
    static const char* TypeName() { return "SphereColliderComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new SphereColliderComponent();
        if (json_context.is_object()) {
            if (json_context.contains("offset")) {
                dodoe::Serializer::read(json_context.at("offset"), obj->offset);
            }
            if (json_context.contains("rotation")) {
                dodoe::Serializer::read(json_context.at("rotation"), obj->rotation);
            }
            if (json_context.contains("radius")) {
                dodoe::Serializer::read(json_context.at("radius"), obj->radius);
            }
            if (json_context.contains("is_sensor")) {
                dodoe::Serializer::read(json_context.at("is_sensor"), obj->is_sensor);
            }
            if (json_context.contains("layer")) {
                dodoe::Serializer::read(json_context.at("layer"), obj->layer);
            }
            if (json_context.contains("mask")) {
                dodoe::Serializer::read(json_context.at("mask"), obj->mask);
            }
            if (json_context.contains("density")) {
                dodoe::Serializer::read(json_context.at("density"), obj->density);
            }
            if (json_context.contains("friction")) {
                dodoe::Serializer::read(json_context.at("friction"), obj->friction);
            }
            if (json_context.contains("restitution")) {
                dodoe::Serializer::read(json_context.at("restitution"), obj->restitution);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<SphereColliderComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["offset"] = dodoe::Serializer::write(obj->offset);
        j["rotation"] = dodoe::Serializer::write(obj->rotation);
        j["radius"] = dodoe::Serializer::write(obj->radius);
        j["is_sensor"] = dodoe::Serializer::write(obj->is_sensor);
        j["layer"] = dodoe::Serializer::write(obj->layer);
        j["mask"] = dodoe::Serializer::write(obj->mask);
        j["density"] = dodoe::Serializer::write(obj->density);
        j["friction"] = dodoe::Serializer::write(obj->friction);
        j["restitution"] = dodoe::Serializer::write(obj->restitution);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SphereColliderComponent*>(instance)->offset)>>;
                    static_cast<SphereColliderComponent*>(instance)->offset = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SphereColliderComponent*>(instance)->offset);
                },
                []() -> const char* { return "SphereColliderComponent"; },
                []() -> const char* { return "offset"; },
                []() -> const char* { return "Vector3f"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Vec3; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SphereColliderComponent*>(instance)->rotation)>>;
                    static_cast<SphereColliderComponent*>(instance)->rotation = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SphereColliderComponent*>(instance)->rotation);
                },
                []() -> const char* { return "SphereColliderComponent"; },
                []() -> const char* { return "rotation"; },
                []() -> const char* { return "Vector3f"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Vec3; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SphereColliderComponent*>(instance)->radius)>>;
                    static_cast<SphereColliderComponent*>(instance)->radius = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SphereColliderComponent*>(instance)->radius);
                },
                []() -> const char* { return "SphereColliderComponent"; },
                []() -> const char* { return "radius"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SphereColliderComponent*>(instance)->is_sensor)>>;
                    static_cast<SphereColliderComponent*>(instance)->is_sensor = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SphereColliderComponent*>(instance)->is_sensor);
                },
                []() -> const char* { return "SphereColliderComponent"; },
                []() -> const char* { return "is_sensor"; },
                []() -> const char* { return "bool"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Bool; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SphereColliderComponent*>(instance)->layer)>>;
                    static_cast<SphereColliderComponent*>(instance)->layer = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SphereColliderComponent*>(instance)->layer);
                },
                []() -> const char* { return "SphereColliderComponent"; },
                []() -> const char* { return "layer"; },
                []() -> const char* { return "uint32_t"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::U32; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SphereColliderComponent*>(instance)->mask)>>;
                    static_cast<SphereColliderComponent*>(instance)->mask = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SphereColliderComponent*>(instance)->mask);
                },
                []() -> const char* { return "SphereColliderComponent"; },
                []() -> const char* { return "mask"; },
                []() -> const char* { return "uint32_t"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::U32; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SphereColliderComponent*>(instance)->density)>>;
                    static_cast<SphereColliderComponent*>(instance)->density = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SphereColliderComponent*>(instance)->density);
                },
                []() -> const char* { return "SphereColliderComponent"; },
                []() -> const char* { return "density"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SphereColliderComponent*>(instance)->friction)>>;
                    static_cast<SphereColliderComponent*>(instance)->friction = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SphereColliderComponent*>(instance)->friction);
                },
                []() -> const char* { return "SphereColliderComponent"; },
                []() -> const char* { return "friction"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SphereColliderComponent*>(instance)->restitution)>>;
                    static_cast<SphereColliderComponent*>(instance)->restitution = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SphereColliderComponent*>(instance)->restitution);
                },
                []() -> const char* { return "SphereColliderComponent"; },
                []() -> const char* { return "restitution"; },
                []() -> const char* { return "float"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::F32; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );

        

        
    }
};

inline void RegisterAllSphereColliderComponentReflection() {
    TypeSphereColliderComponentOperator::Register();

}

} // namespace dodoe::TypeFieldReflectionOperator


