#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\function\world\components\animation_drive_mode_component.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeAnimationDriveModeComponentOperator {
public:
    static const char* TypeName() { return "AnimationDriveModeComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new AnimationDriveModeComponent();
        if (json_context.is_object()) {
            if (json_context.contains("mode")) {
                dodoe::Serializer::read(json_context.at("mode"), obj->mode);
            }
            if (json_context.contains("enabled")) {
                dodoe::Serializer::read(json_context.at("enabled"), obj->enabled);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<AnimationDriveModeComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["mode"] = dodoe::Serializer::write(obj->mode);
        j["enabled"] = dodoe::Serializer::write(obj->enabled);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<AnimationDriveModeComponent*>(instance)->mode)>>;
                    static_cast<AnimationDriveModeComponent*>(instance)->mode = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<AnimationDriveModeComponent*>(instance)->mode);
                },
                []() -> const char* { return "AnimationDriveModeComponent"; },
                []() -> const char* { return "mode"; },
                []() -> const char* { return "DriveMode"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<AnimationDriveModeComponent*>(instance)->enabled)>>;
                    static_cast<AnimationDriveModeComponent*>(instance)->enabled = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<AnimationDriveModeComponent*>(instance)->enabled);
                },
                []() -> const char* { return "AnimationDriveModeComponent"; },
                []() -> const char* { return "enabled"; },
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

inline void RegisterAllAnimationDriveModeComponentReflection() {
    TypeAnimationDriveModeComponentOperator::Register();
        dodoe::TypeMetaRegisterInterface::register2enummap(
            "DriveMode",
            dodoe::EnumValueList{
                { "Animated", 0 },
                { "Kinematic", 1 },
                { "Ragdoll", 2 },
                { "Partial", 3 },
            });
}

} // namespace dodoe::TypeFieldReflectionOperator


