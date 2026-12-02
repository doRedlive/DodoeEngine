#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\function\world\components\transform_component.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeTransformComponentOperator {
public:
    static const char* TypeName() { return "TransformComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new TransformComponent();
        if (json_context.is_object()) {
            if (json_context.contains("position")) {
                dodoe::Serializer::read(json_context.at("position"), obj->position);
            }
            if (json_context.contains("rotation")) {
                dodoe::Serializer::read(json_context.at("rotation"), obj->rotation);
            }
            if (json_context.contains("scale")) {
                dodoe::Serializer::read(json_context.at("scale"), obj->scale);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<TransformComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["position"] = dodoe::Serializer::write(obj->position);
        j["rotation"] = dodoe::Serializer::write(obj->rotation);
        j["scale"] = dodoe::Serializer::write(obj->scale);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<TransformComponent*>(instance)->position)>>;
                    static_cast<TransformComponent*>(instance)->setPosition(*static_cast<FieldType*>(value));
                },
                [](void* instance) -> void* {
                    return &(static_cast<TransformComponent*>(instance)->position);
                },
                []() -> const char* { return "TransformComponent"; },
                []() -> const char* { return "position"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<TransformComponent*>(instance)->rotation)>>;
                    static_cast<TransformComponent*>(instance)->setRotation(*static_cast<FieldType*>(value));
                },
                [](void* instance) -> void* {
                    return &(static_cast<TransformComponent*>(instance)->rotation);
                },
                []() -> const char* { return "TransformComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<TransformComponent*>(instance)->scale)>>;
                    static_cast<TransformComponent*>(instance)->setScale(*static_cast<FieldType*>(value));
                },
                [](void* instance) -> void* {
                    return &(static_cast<TransformComponent*>(instance)->scale);
                },
                []() -> const char* { return "TransformComponent"; },
                []() -> const char* { return "scale"; },
                []() -> const char* { return "Vector3f"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Vec3; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );

        

        
    }
};

inline void RegisterAllTransformComponentReflection() {
    TypeTransformComponentOperator::Register();

}

} // namespace dodoe::TypeFieldReflectionOperator


