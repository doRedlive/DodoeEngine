#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/meta/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\core\meta\sample\sample_class.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeSampleClassOperator {
public:
    static const char* TypeName() { return "SampleClass"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new SampleClass();
        if (json_context.is_object()) {
            if (json_context.contains("sample_value")) {
                dodoe::Serializer::read(json_context.at("sample_value"), obj->sample_value);
            }
            if (json_context.contains("sample_name")) {
                dodoe::Serializer::read(json_context.at("sample_name"), obj->sample_name);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<SampleClass*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["sample_value"] = dodoe::Serializer::write(obj->sample_value);
        j["sample_name"] = dodoe::Serializer::write(obj->sample_name);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SampleClass*>(instance)->sample_value)>>;
                    static_cast<SampleClass*>(instance)->sample_value = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SampleClass*>(instance)->sample_value);
                },
                []() -> const char* { return "SampleClass"; },
                []() -> const char* { return "sample_value"; },
                []() -> const char* { return "int"; },
                []() -> bool { return false; }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SampleClass*>(instance)->sample_name)>>;
                    static_cast<SampleClass*>(instance)->sample_name = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SampleClass*>(instance)->sample_name);
                },
                []() -> const char* { return "SampleClass"; },
                []() -> const char* { return "sample_name"; },
                []() -> const char* { return "std::string"; },
                []() -> bool { return false; }
            )
        );

        

        
    }
};

inline void RegisterAllSampleClassReflection() {
    TypeSampleClassOperator::Register();
}

} // namespace dodoe::TypeFieldReflectionOperator


