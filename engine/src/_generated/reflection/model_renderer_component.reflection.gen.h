#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/meta/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\function\world\components\model_renderer_component.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeModelRendererComponentOperator {
public:
    static const char* TypeName() { return "ModelRendererComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new ModelRendererComponent();
        if (json_context.is_object()) {
            if (json_context.contains("model_id")) {
                dodoe::Serializer::read(json_context.at("model_id"), obj->model_id);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<ModelRendererComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["model_id"] = dodoe::Serializer::write(obj->model_id);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<ModelRendererComponent*>(instance)->model_id)>>;
                    static_cast<ModelRendererComponent*>(instance)->model_id = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<ModelRendererComponent*>(instance)->model_id);
                },
                []() -> const char* { return "ModelRendererComponent"; },
                []() -> const char* { return "model_id"; },
                []() -> const char* { return "identifier"; },
                []() -> bool { return false; }
            )
        );

        

        
    }
};
class TypeMeshRendererComponentOperator {
public:
    static const char* TypeName() { return "MeshRendererComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new MeshRendererComponent();
        if (json_context.is_object()) {
            if (json_context.contains("mesh_id")) {
                dodoe::Serializer::read(json_context.at("mesh_id"), obj->mesh_id);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<MeshRendererComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["mesh_id"] = dodoe::Serializer::write(obj->mesh_id);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<MeshRendererComponent*>(instance)->mesh_id)>>;
                    static_cast<MeshRendererComponent*>(instance)->mesh_id = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<MeshRendererComponent*>(instance)->mesh_id);
                },
                []() -> const char* { return "MeshRendererComponent"; },
                []() -> const char* { return "mesh_id"; },
                []() -> const char* { return "identifier"; },
                []() -> bool { return false; }
            )
        );

        

        
    }
};

inline void RegisterAllModelRendererComponentReflection() {
    TypeModelRendererComponentOperator::Register();
    TypeMeshRendererComponentOperator::Register();
}

} // namespace dodoe::TypeFieldReflectionOperator


