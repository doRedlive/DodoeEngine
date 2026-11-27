#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\resource\res_type\scene_res.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeSceneResOperator {
public:
    static const char* TypeName() { return "SceneRes"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new SceneRes();
        if (json_context.is_object()) {
            if (json_context.contains("m_name")) {
                dodoe::Serializer::read(json_context.at("m_name"), obj->m_name);
            }
            if (json_context.contains("m_entities")) {
                dodoe::Serializer::read(json_context.at("m_entities"), obj->m_entities);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<SceneRes*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["m_name"] = dodoe::Serializer::write(obj->m_name);
        j["m_entities"] = dodoe::Serializer::write(obj->m_entities);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SceneRes*>(instance)->m_name)>>;
                    static_cast<SceneRes*>(instance)->m_name = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SceneRes*>(instance)->m_name);
                },
                []() -> const char* { return "SceneRes"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SceneRes*>(instance)->m_entities)>>;
                    static_cast<SceneRes*>(instance)->m_entities = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SceneRes*>(instance)->m_entities);
                },
                []() -> const char* { return "SceneRes"; },
                []() -> const char* { return "m_entities"; },
                []() -> const char* { return "std::vector<EntityRes>"; },
                []() -> bool { return true; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Array; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );

        dodoe::TypeMetaRegisterInterface::register2arraymap(
            "std::vector<EntityRes>",
            new dodoe::ArrayFuncTuple(
                [](int index, void* instance, void* element_value) {
                    auto* vec = static_cast<std::vector<EntityRes>*>(instance);
                    (*vec)[index] = *static_cast<EntityRes*>(element_value);
                },
                [](int index, void* instance) -> void* {
                    auto* vec = static_cast<std::vector<EntityRes>*>(instance);
                    return &((*vec)[index]);
                },
                [](void* instance) -> int {
                    auto* vec = static_cast<std::vector<EntityRes>*>(instance);
                    return static_cast<int>(vec->size());
                },
                []() -> const char* { return "std::vector<EntityRes>"; },
                []() -> const char* { return "EntityRes"; }
            )
        );

        
    }
};

inline void RegisterAllSceneResReflection() {
    TypeSceneResOperator::Register();

}

} // namespace dodoe::TypeFieldReflectionOperator


