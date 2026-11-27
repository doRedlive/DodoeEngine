#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\function\world\components\audio_listener_component.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeAudioListenerComponentOperator {
public:
    static const char* TypeName() { return "AudioListenerComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new AudioListenerComponent();
        if (json_context.is_object()) {
            
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<AudioListenerComponent*>(instance);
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

inline void RegisterAllAudioListenerComponentReflection() {
    TypeAudioListenerComponentOperator::Register();

}

} // namespace dodoe::TypeFieldReflectionOperator


