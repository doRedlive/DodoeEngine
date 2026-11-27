#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\resource\res_type\entity_res.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeEntityResOperator {
public:
    static const char* TypeName() { return "EntityRes"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new EntityRes();
        if (json_context.is_object()) {
            if (json_context.contains("m_uuid")) {
                dodoe::Serializer::read(json_context.at("m_uuid"), obj->m_uuid);
            }
            if (json_context.contains("m_name")) {
                dodoe::Serializer::read(json_context.at("m_name"), obj->m_name);
            }
            if (json_context.contains("m_native_components")) {
                dodoe::Serializer::read(json_context.at("m_native_components"), obj->m_native_components);
            }
            if (json_context.contains("m_managed_components")) {
                dodoe::Serializer::read(json_context.at("m_managed_components"), obj->m_managed_components);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<EntityRes*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["m_uuid"] = dodoe::Serializer::write(obj->m_uuid);
        j["m_name"] = dodoe::Serializer::write(obj->m_name);
        j["m_native_components"] = dodoe::Serializer::write(obj->m_native_components);
        j["m_managed_components"] = dodoe::Serializer::write(obj->m_managed_components);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<EntityRes*>(instance)->m_uuid)>>;
                    static_cast<EntityRes*>(instance)->m_uuid = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<EntityRes*>(instance)->m_uuid);
                },
                []() -> const char* { return "EntityRes"; },
                []() -> const char* { return "m_uuid"; },
                []() -> const char* { return "UUID"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Struct; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<EntityRes*>(instance)->m_name)>>;
                    static_cast<EntityRes*>(instance)->m_name = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<EntityRes*>(instance)->m_name);
                },
                []() -> const char* { return "EntityRes"; },
                []() -> const char* { return "m_name"; },
                []() -> const char* { return "String"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::String; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<EntityRes*>(instance)->m_native_components)>>;
                    static_cast<EntityRes*>(instance)->m_native_components = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<EntityRes*>(instance)->m_native_components);
                },
                []() -> const char* { return "EntityRes"; },
                []() -> const char* { return "m_native_components"; },
                []() -> const char* { return "std::vector<ComponentRes>"; },
                []() -> bool { return true; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Array; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<EntityRes*>(instance)->m_managed_components)>>;
                    static_cast<EntityRes*>(instance)->m_managed_components = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<EntityRes*>(instance)->m_managed_components);
                },
                []() -> const char* { return "EntityRes"; },
                []() -> const char* { return "m_managed_components"; },
                []() -> const char* { return "std::vector<ComponentRes>"; },
                []() -> bool { return true; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Array; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );

        dodoe::TypeMetaRegisterInterface::register2arraymap(
            "std::vector<ComponentRes>",
            new dodoe::ArrayFuncTuple(
                [](int index, void* instance, void* element_value) {
                    auto* vec = static_cast<std::vector<ComponentRes>*>(instance);
                    (*vec)[index] = *static_cast<ComponentRes*>(element_value);
                },
                [](int index, void* instance) -> void* {
                    auto* vec = static_cast<std::vector<ComponentRes>*>(instance);
                    return &((*vec)[index]);
                },
                [](void* instance) -> int {
                    auto* vec = static_cast<std::vector<ComponentRes>*>(instance);
                    return static_cast<int>(vec->size());
                },
                []() -> const char* { return "std::vector<ComponentRes>"; },
                []() -> const char* { return "ComponentRes"; }
            )
        );

        
    }
};

inline void RegisterAllEntityResReflection() {
    TypeEntityResOperator::Register();

}

} // namespace dodoe::TypeFieldReflectionOperator


