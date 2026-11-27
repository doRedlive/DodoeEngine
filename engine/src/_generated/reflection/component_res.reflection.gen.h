#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\resource\res_type\component_res.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeComponentResOperator {
public:
    static const char* TypeName() { return "ComponentRes"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new ComponentRes();
        if (json_context.is_object()) {
            if (json_context.contains("m_type_name")) {
                dodoe::Serializer::read(json_context.at("m_type_name"), obj->m_type_name);
            }
            if (json_context.contains("m_component")) {
                dodoe::Serializer::read(json_context.at("m_component"), obj->m_component);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<ComponentRes*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["m_type_name"] = dodoe::Serializer::write(obj->m_type_name);
        j["m_component"] = dodoe::Serializer::write(obj->m_component);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<ComponentRes*>(instance)->m_type_name)>>;
                    static_cast<ComponentRes*>(instance)->m_type_name = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<ComponentRes*>(instance)->m_type_name);
                },
                []() -> const char* { return "ComponentRes"; },
                []() -> const char* { return "m_type_name"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<ComponentRes*>(instance)->m_component)>>;
                    static_cast<ComponentRes*>(instance)->m_component = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<ComponentRes*>(instance)->m_component);
                },
                []() -> const char* { return "ComponentRes"; },
                []() -> const char* { return "m_component"; },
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

inline void RegisterAllComponentResReflection() {
    TypeComponentResOperator::Register();

}

} // namespace dodoe::TypeFieldReflectionOperator


