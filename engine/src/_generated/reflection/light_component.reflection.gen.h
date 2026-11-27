#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\function\world\components\light_component.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeDirectionalLightComponentOperator {
public:
    static const char* TypeName() { return "DirectionalLightComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new DirectionalLightComponent();
        if (json_context.is_object()) {
            if (json_context.contains("color")) {
                dodoe::Serializer::read(json_context.at("color"), obj->color);
            }
            if (json_context.contains("intensity")) {
                dodoe::Serializer::read(json_context.at("intensity"), obj->intensity);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<DirectionalLightComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["color"] = dodoe::Serializer::write(obj->color);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<DirectionalLightComponent*>(instance)->color)>>;
                    static_cast<DirectionalLightComponent*>(instance)->color = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<DirectionalLightComponent*>(instance)->color);
                },
                []() -> const char* { return "DirectionalLightComponent"; },
                []() -> const char* { return "color"; },
                []() -> const char* { return "Color"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Color; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<DirectionalLightComponent*>(instance)->intensity)>>;
                    static_cast<DirectionalLightComponent*>(instance)->intensity = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<DirectionalLightComponent*>(instance)->intensity);
                },
                []() -> const char* { return "DirectionalLightComponent"; },
                []() -> const char* { return "intensity"; },
                []() -> const char* { return "float"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::F32; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );

        

        
    }
};
class TypePointLightComponentOperator {
public:
    static const char* TypeName() { return "PointLightComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new PointLightComponent();
        if (json_context.is_object()) {
            if (json_context.contains("color")) {
                dodoe::Serializer::read(json_context.at("color"), obj->color);
            }
            if (json_context.contains("intensity")) {
                dodoe::Serializer::read(json_context.at("intensity"), obj->intensity);
            }
            if (json_context.contains("radius")) {
                dodoe::Serializer::read(json_context.at("radius"), obj->radius);
            }
            if (json_context.contains("range")) {
                dodoe::Serializer::read(json_context.at("range"), obj->range);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<PointLightComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["color"] = dodoe::Serializer::write(obj->color);
        j["intensity"] = dodoe::Serializer::write(obj->intensity);
        j["radius"] = dodoe::Serializer::write(obj->radius);
        j["range"] = dodoe::Serializer::write(obj->range);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<PointLightComponent*>(instance)->color)>>;
                    static_cast<PointLightComponent*>(instance)->color = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<PointLightComponent*>(instance)->color);
                },
                []() -> const char* { return "PointLightComponent"; },
                []() -> const char* { return "color"; },
                []() -> const char* { return "Color"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Color; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<PointLightComponent*>(instance)->intensity)>>;
                    static_cast<PointLightComponent*>(instance)->intensity = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<PointLightComponent*>(instance)->intensity);
                },
                []() -> const char* { return "PointLightComponent"; },
                []() -> const char* { return "intensity"; },
                []() -> const char* { return "float"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::F32; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<PointLightComponent*>(instance)->radius)>>;
                    static_cast<PointLightComponent*>(instance)->radius = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<PointLightComponent*>(instance)->radius);
                },
                []() -> const char* { return "PointLightComponent"; },
                []() -> const char* { return "radius"; },
                []() -> const char* { return "float"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::F32; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<PointLightComponent*>(instance)->range)>>;
                    static_cast<PointLightComponent*>(instance)->range = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<PointLightComponent*>(instance)->range);
                },
                []() -> const char* { return "PointLightComponent"; },
                []() -> const char* { return "range"; },
                []() -> const char* { return "float"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::F32; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );

        

        
    }
};
class TypeSpotLightComponentOperator {
public:
    static const char* TypeName() { return "SpotLightComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new SpotLightComponent();
        if (json_context.is_object()) {
            if (json_context.contains("color")) {
                dodoe::Serializer::read(json_context.at("color"), obj->color);
            }
            if (json_context.contains("intensity")) {
                dodoe::Serializer::read(json_context.at("intensity"), obj->intensity);
            }
            if (json_context.contains("radius")) {
                dodoe::Serializer::read(json_context.at("radius"), obj->radius);
            }
            if (json_context.contains("range")) {
                dodoe::Serializer::read(json_context.at("range"), obj->range);
            }
            if (json_context.contains("inner_angle")) {
                dodoe::Serializer::read(json_context.at("inner_angle"), obj->inner_angle);
            }
            if (json_context.contains("outer_angle")) {
                dodoe::Serializer::read(json_context.at("outer_angle"), obj->outer_angle);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<SpotLightComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["color"] = dodoe::Serializer::write(obj->color);
        j["intensity"] = dodoe::Serializer::write(obj->intensity);
        j["radius"] = dodoe::Serializer::write(obj->radius);
        j["range"] = dodoe::Serializer::write(obj->range);
        j["inner_angle"] = dodoe::Serializer::write(obj->inner_angle);
        j["outer_angle"] = dodoe::Serializer::write(obj->outer_angle);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SpotLightComponent*>(instance)->color)>>;
                    static_cast<SpotLightComponent*>(instance)->color = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SpotLightComponent*>(instance)->color);
                },
                []() -> const char* { return "SpotLightComponent"; },
                []() -> const char* { return "color"; },
                []() -> const char* { return "Color"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Color; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SpotLightComponent*>(instance)->intensity)>>;
                    static_cast<SpotLightComponent*>(instance)->intensity = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SpotLightComponent*>(instance)->intensity);
                },
                []() -> const char* { return "SpotLightComponent"; },
                []() -> const char* { return "intensity"; },
                []() -> const char* { return "float"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::F32; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SpotLightComponent*>(instance)->radius)>>;
                    static_cast<SpotLightComponent*>(instance)->radius = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SpotLightComponent*>(instance)->radius);
                },
                []() -> const char* { return "SpotLightComponent"; },
                []() -> const char* { return "radius"; },
                []() -> const char* { return "float"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::F32; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SpotLightComponent*>(instance)->range)>>;
                    static_cast<SpotLightComponent*>(instance)->range = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SpotLightComponent*>(instance)->range);
                },
                []() -> const char* { return "SpotLightComponent"; },
                []() -> const char* { return "range"; },
                []() -> const char* { return "float"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::F32; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SpotLightComponent*>(instance)->inner_angle)>>;
                    static_cast<SpotLightComponent*>(instance)->inner_angle = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SpotLightComponent*>(instance)->inner_angle);
                },
                []() -> const char* { return "SpotLightComponent"; },
                []() -> const char* { return "inner_angle"; },
                []() -> const char* { return "float"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::F32; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SpotLightComponent*>(instance)->outer_angle)>>;
                    static_cast<SpotLightComponent*>(instance)->outer_angle = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SpotLightComponent*>(instance)->outer_angle);
                },
                []() -> const char* { return "SpotLightComponent"; },
                []() -> const char* { return "outer_angle"; },
                []() -> const char* { return "float"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::F32; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );

        

        
    }
};

inline void RegisterAllLightComponentReflection() {
    TypeDirectionalLightComponentOperator::Register();
    TypePointLightComponentOperator::Register();
    TypeSpotLightComponentOperator::Register();

}

} // namespace dodoe::TypeFieldReflectionOperator


