#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\function\world\components\line_renderer_component.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeLineRendererComponentOperator {
public:
    static const char* TypeName() { return "LineRendererComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new LineRendererComponent();
        if (json_context.is_object()) {
            if (json_context.contains("direction")) {
                dodoe::Serializer::read(json_context.at("direction"), obj->direction);
            }
            if (json_context.contains("length")) {
                dodoe::Serializer::read(json_context.at("length"), obj->length);
            }
            if (json_context.contains("thickness")) {
                dodoe::Serializer::read(json_context.at("thickness"), obj->thickness);
            }
            if (json_context.contains("color")) {
                dodoe::Serializer::read(json_context.at("color"), obj->color);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<LineRendererComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["direction"] = dodoe::Serializer::write(obj->direction);
        j["length"] = dodoe::Serializer::write(obj->length);
        j["thickness"] = dodoe::Serializer::write(obj->thickness);
        j["color"] = dodoe::Serializer::write(obj->color);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<LineRendererComponent*>(instance)->direction)>>;
                    static_cast<LineRendererComponent*>(instance)->direction = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<LineRendererComponent*>(instance)->direction);
                },
                []() -> const char* { return "LineRendererComponent"; },
                []() -> const char* { return "direction"; },
                []() -> const char* { return "Vector2f"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Vec2; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<LineRendererComponent*>(instance)->length)>>;
                    static_cast<LineRendererComponent*>(instance)->length = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<LineRendererComponent*>(instance)->length);
                },
                []() -> const char* { return "LineRendererComponent"; },
                []() -> const char* { return "length"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<LineRendererComponent*>(instance)->thickness)>>;
                    static_cast<LineRendererComponent*>(instance)->thickness = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<LineRendererComponent*>(instance)->thickness);
                },
                []() -> const char* { return "LineRendererComponent"; },
                []() -> const char* { return "thickness"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<LineRendererComponent*>(instance)->color)>>;
                    static_cast<LineRendererComponent*>(instance)->color = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<LineRendererComponent*>(instance)->color);
                },
                []() -> const char* { return "LineRendererComponent"; },
                []() -> const char* { return "color"; },
                []() -> const char* { return "Color"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Color; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );

        

        
    }
};

inline void RegisterAllLineRendererComponentReflection() {
    TypeLineRendererComponentOperator::Register();

}

} // namespace dodoe::TypeFieldReflectionOperator


