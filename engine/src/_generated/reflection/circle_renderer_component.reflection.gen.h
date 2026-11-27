#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\function\world\components\circle_renderer_component.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeCircleRendererComponentOperator {
public:
    static const char* TypeName() { return "CircleRendererComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new CircleRendererComponent();
        if (json_context.is_object()) {
            if (json_context.contains("radius")) {
                dodoe::Serializer::read(json_context.at("radius"), obj->radius);
            }
            if (json_context.contains("color")) {
                dodoe::Serializer::read(json_context.at("color"), obj->color);
            }
            if (json_context.contains("segments")) {
                dodoe::Serializer::read(json_context.at("segments"), obj->segments);
            }
            if (json_context.contains("thickness")) {
                dodoe::Serializer::read(json_context.at("thickness"), obj->thickness);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<CircleRendererComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["radius"] = dodoe::Serializer::write(obj->radius);
        j["color"] = dodoe::Serializer::write(obj->color);
        j["segments"] = dodoe::Serializer::write(obj->segments);
        j["thickness"] = dodoe::Serializer::write(obj->thickness);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<CircleRendererComponent*>(instance)->radius)>>;
                    static_cast<CircleRendererComponent*>(instance)->radius = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<CircleRendererComponent*>(instance)->radius);
                },
                []() -> const char* { return "CircleRendererComponent"; },
                []() -> const char* { return "radius"; },
                []() -> const char* { return "Float"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<CircleRendererComponent*>(instance)->color)>>;
                    static_cast<CircleRendererComponent*>(instance)->color = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<CircleRendererComponent*>(instance)->color);
                },
                []() -> const char* { return "CircleRendererComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<CircleRendererComponent*>(instance)->segments)>>;
                    static_cast<CircleRendererComponent*>(instance)->segments = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<CircleRendererComponent*>(instance)->segments);
                },
                []() -> const char* { return "CircleRendererComponent"; },
                []() -> const char* { return "segments"; },
                []() -> const char* { return "UInt32"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::U32; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<CircleRendererComponent*>(instance)->thickness)>>;
                    static_cast<CircleRendererComponent*>(instance)->thickness = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<CircleRendererComponent*>(instance)->thickness);
                },
                []() -> const char* { return "CircleRendererComponent"; },
                []() -> const char* { return "thickness"; },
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

inline void RegisterAllCircleRendererComponentReflection() {
    TypeCircleRendererComponentOperator::Register();

}

} // namespace dodoe::TypeFieldReflectionOperator


