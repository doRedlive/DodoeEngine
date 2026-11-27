#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/meta/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\function\world\components\mesh_component.h"

namespace dodoe::TypeFieldReflectionOperator {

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
            
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<MeshRendererComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        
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

        

        

        
    }
};

inline void RegisterAllMeshComponentReflection() {
    TypeMeshRendererComponentOperator::Register();
}

} // namespace dodoe::TypeFieldReflectionOperator


