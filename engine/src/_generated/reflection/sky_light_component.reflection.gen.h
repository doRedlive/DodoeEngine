#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\function\world\components\sky_light_component.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeSkyLightComponentOperator {
public:
    static const char* TypeName() { return "SkyLightComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new SkyLightComponent();
        if (json_context.is_object()) {
            if (json_context.contains("cubemap")) {
                dodoe::Serializer::read(json_context.at("cubemap"), obj->cubemap);
            }
            if (json_context.contains("intensity")) {
                dodoe::Serializer::read(json_context.at("intensity"), obj->intensity);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<SkyLightComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["cubemap"] = dodoe::Serializer::write(obj->cubemap);
        j["intensity"] = dodoe::Serializer::write(obj->intensity);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SkyLightComponent*>(instance)->cubemap)>>;
                    static_cast<SkyLightComponent*>(instance)->cubemap = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SkyLightComponent*>(instance)->cubemap);
                },
                []() -> const char* { return "SkyLightComponent"; },
                []() -> const char* { return "cubemap"; },
                []() -> const char* { return "PPtr<TextureCubemap>"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Ptr; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SkyLightComponent*>(instance)->intensity)>>;
                    static_cast<SkyLightComponent*>(instance)->intensity = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SkyLightComponent*>(instance)->intensity);
                },
                []() -> const char* { return "SkyLightComponent"; },
                []() -> const char* { return "intensity"; },
                []() -> const char* { return "Float"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::F32; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );

        

        
    }
};

inline void RegisterAllSkyLightComponentReflection() {
    TypeSkyLightComponentOperator::Register();

}

} // namespace dodoe::TypeFieldReflectionOperator


