#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\function\world\components\prefab_instance_component.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypePrefabInstanceComponentOperator {
public:
    static const char* TypeName() { return "PrefabInstanceComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new PrefabInstanceComponent();
        if (json_context.is_object()) {
            if (json_context.contains("prefab")) {
                dodoe::Serializer::read(json_context.at("prefab"), obj->prefab);
            }
            if (json_context.contains("position")) {
                dodoe::Serializer::read(json_context.at("position"), obj->position);
            }
            if (json_context.contains("rotation")) {
                dodoe::Serializer::read(json_context.at("rotation"), obj->rotation);
            }
            if (json_context.contains("scale")) {
                dodoe::Serializer::read(json_context.at("scale"), obj->scale);
            }
            if (json_context.contains("overrides")) {
                dodoe::Serializer::read(json_context.at("overrides"), obj->overrides);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<PrefabInstanceComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["prefab"] = dodoe::Serializer::write(obj->prefab);
        j["position"] = dodoe::Serializer::write(obj->position);
        j["rotation"] = dodoe::Serializer::write(obj->rotation);
        j["scale"] = dodoe::Serializer::write(obj->scale);
        j["overrides"] = dodoe::Serializer::write(obj->overrides);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<PrefabInstanceComponent*>(instance)->prefab)>>;
                    static_cast<PrefabInstanceComponent*>(instance)->prefab = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<PrefabInstanceComponent*>(instance)->prefab);
                },
                []() -> const char* { return "PrefabInstanceComponent"; },
                []() -> const char* { return "prefab"; },
                []() -> const char* { return "PPtr<Prefab>"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<PrefabInstanceComponent*>(instance)->position)>>;
                    static_cast<PrefabInstanceComponent*>(instance)->position = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<PrefabInstanceComponent*>(instance)->position);
                },
                []() -> const char* { return "PrefabInstanceComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<PrefabInstanceComponent*>(instance)->rotation)>>;
                    static_cast<PrefabInstanceComponent*>(instance)->rotation = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<PrefabInstanceComponent*>(instance)->rotation);
                },
                []() -> const char* { return "PrefabInstanceComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<PrefabInstanceComponent*>(instance)->scale)>>;
                    static_cast<PrefabInstanceComponent*>(instance)->scale = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<PrefabInstanceComponent*>(instance)->scale);
                },
                []() -> const char* { return "PrefabInstanceComponent"; },
                []() -> const char* { return "scale"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<PrefabInstanceComponent*>(instance)->overrides)>>;
                    static_cast<PrefabInstanceComponent*>(instance)->overrides = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<PrefabInstanceComponent*>(instance)->overrides);
                },
                []() -> const char* { return "PrefabInstanceComponent"; },
                []() -> const char* { return "overrides"; },
                []() -> const char* { return "String"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::String; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );

        

        
    }
};

inline void RegisterAllPrefabInstanceComponentReflection() {
    TypePrefabInstanceComponentOperator::Register();

}

} // namespace dodoe::TypeFieldReflectionOperator


