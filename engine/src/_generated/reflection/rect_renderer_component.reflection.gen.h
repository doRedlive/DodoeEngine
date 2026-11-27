#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\function\world\components\rect_renderer_component.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeRectRendererComponentOperator {
public:
    static const char* TypeName() { return "RectRendererComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new RectRendererComponent();
        if (json_context.is_object()) {
            if (json_context.contains("size")) {
                dodoe::Serializer::read(json_context.at("size"), obj->size);
            }
            if (json_context.contains("color")) {
                dodoe::Serializer::read(json_context.at("color"), obj->color);
            }
            if (json_context.contains("thickness")) {
                dodoe::Serializer::read(json_context.at("thickness"), obj->thickness);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<RectRendererComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["size"] = dodoe::Serializer::write(obj->size);
        j["color"] = dodoe::Serializer::write(obj->color);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<RectRendererComponent*>(instance)->size)>>;
                    static_cast<RectRendererComponent*>(instance)->size = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<RectRendererComponent*>(instance)->size);
                },
                []() -> const char* { return "RectRendererComponent"; },
                []() -> const char* { return "size"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<RectRendererComponent*>(instance)->color)>>;
                    static_cast<RectRendererComponent*>(instance)->color = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<RectRendererComponent*>(instance)->color);
                },
                []() -> const char* { return "RectRendererComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<RectRendererComponent*>(instance)->thickness)>>;
                    static_cast<RectRendererComponent*>(instance)->thickness = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<RectRendererComponent*>(instance)->thickness);
                },
                []() -> const char* { return "RectRendererComponent"; },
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

inline void RegisterAllRectRendererComponentReflection() {
    TypeRectRendererComponentOperator::Register();

}

} // namespace dodoe::TypeFieldReflectionOperator


