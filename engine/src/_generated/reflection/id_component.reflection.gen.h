#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\function\world\components\id_component.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeIDComponentOperator {
public:
    static const char* TypeName() { return "IDComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new IDComponent();
        if (json_context.is_object()) {
            if (json_context.contains("id")) {
                dodoe::Serializer::read(json_context.at("id"), obj->id);
            }
            if (json_context.contains("name")) {
                dodoe::Serializer::read(json_context.at("name"), obj->name);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<IDComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["id"] = dodoe::Serializer::write(obj->id);
        j["name"] = dodoe::Serializer::write(obj->name);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<IDComponent*>(instance)->id)>>;
                    static_cast<IDComponent*>(instance)->id = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<IDComponent*>(instance)->id);
                },
                []() -> const char* { return "IDComponent"; },
                []() -> const char* { return "id"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<IDComponent*>(instance)->name)>>;
                    static_cast<IDComponent*>(instance)->name = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<IDComponent*>(instance)->name);
                },
                []() -> const char* { return "IDComponent"; },
                []() -> const char* { return "name"; },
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

inline void RegisterAllIdComponentReflection() {
    TypeIDComponentOperator::Register();

}

} // namespace dodoe::TypeFieldReflectionOperator


