#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\function\world\components\hierarchy_component.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeHierarchyComponentOperator {
public:
    static const char* TypeName() { return "HierarchyComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new HierarchyComponent();
        if (json_context.is_object()) {
            if (json_context.contains("parent_uuid")) {
                dodoe::Serializer::read(json_context.at("parent_uuid"), obj->parent_uuid);
            }
            if (json_context.contains("child_count")) {
                dodoe::Serializer::read(json_context.at("child_count"), obj->child_count);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<HierarchyComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["parent_uuid"] = dodoe::Serializer::write(obj->parent_uuid);
        j["child_count"] = dodoe::Serializer::write(obj->child_count);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<HierarchyComponent*>(instance)->parent_uuid)>>;
                    static_cast<HierarchyComponent*>(instance)->parent_uuid = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<HierarchyComponent*>(instance)->parent_uuid);
                },
                []() -> const char* { return "HierarchyComponent"; },
                []() -> const char* { return "parent_uuid"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<HierarchyComponent*>(instance)->child_count)>>;
                    static_cast<HierarchyComponent*>(instance)->child_count = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<HierarchyComponent*>(instance)->child_count);
                },
                []() -> const char* { return "HierarchyComponent"; },
                []() -> const char* { return "child_count"; },
                []() -> const char* { return "int"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::I32; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );

        

        
    }
};

inline void RegisterAllHierarchyComponentReflection() {
    TypeHierarchyComponentOperator::Register();

}

} // namespace dodoe::TypeFieldReflectionOperator


