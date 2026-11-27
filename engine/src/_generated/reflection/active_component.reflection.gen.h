#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\function\world\components\active_component.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeActiveComponentOperator {
public:
    static const char* TypeName() { return "ActiveComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new ActiveComponent();
        if (json_context.is_object()) {
            if (json_context.contains("active_self")) {
                dodoe::Serializer::read(json_context.at("active_self"), obj->active_self);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<ActiveComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["active_self"] = dodoe::Serializer::write(obj->active_self);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<ActiveComponent*>(instance)->active_self)>>;
                    static_cast<ActiveComponent*>(instance)->active_self = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<ActiveComponent*>(instance)->active_self);
                },
                []() -> const char* { return "ActiveComponent"; },
                []() -> const char* { return "active_self"; },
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

inline void RegisterAllActiveComponentReflection() {
    TypeActiveComponentOperator::Register();

}

} // namespace dodoe::TypeFieldReflectionOperator


