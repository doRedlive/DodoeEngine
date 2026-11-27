#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\function\world\components\animator_component.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeAnimatorComponentOperator {
public:
    static const char* TypeName() { return "AnimatorComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new AnimatorComponent();
        if (json_context.is_object()) {
            if (json_context.contains("controller")) {
                dodoe::Serializer::read(json_context.at("controller"), obj->controller);
            }
            if (json_context.contains("speed")) {
                dodoe::Serializer::read(json_context.at("speed"), obj->speed);
            }
            if (json_context.contains("play_on_awake")) {
                dodoe::Serializer::read(json_context.at("play_on_awake"), obj->play_on_awake);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<AnimatorComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["controller"] = dodoe::Serializer::write(obj->controller);
        j["speed"] = dodoe::Serializer::write(obj->speed);
        j["play_on_awake"] = dodoe::Serializer::write(obj->play_on_awake);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<AnimatorComponent*>(instance)->controller)>>;
                    static_cast<AnimatorComponent*>(instance)->controller = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<AnimatorComponent*>(instance)->controller);
                },
                []() -> const char* { return "AnimatorComponent"; },
                []() -> const char* { return "controller"; },
                []() -> const char* { return "PPtr<AnimatorController>"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Ptr; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<AnimatorComponent*>(instance)->speed)>>;
                    static_cast<AnimatorComponent*>(instance)->speed = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<AnimatorComponent*>(instance)->speed);
                },
                []() -> const char* { return "AnimatorComponent"; },
                []() -> const char* { return "speed"; },
                []() -> const char* { return "Float"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<AnimatorComponent*>(instance)->play_on_awake)>>;
                    static_cast<AnimatorComponent*>(instance)->play_on_awake = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<AnimatorComponent*>(instance)->play_on_awake);
                },
                []() -> const char* { return "AnimatorComponent"; },
                []() -> const char* { return "play_on_awake"; },
                []() -> const char* { return "Bool"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Bool; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );

        

        
    }
};

inline void RegisterAllAnimatorComponentReflection() {
    TypeAnimatorComponentOperator::Register();

}

} // namespace dodoe::TypeFieldReflectionOperator


