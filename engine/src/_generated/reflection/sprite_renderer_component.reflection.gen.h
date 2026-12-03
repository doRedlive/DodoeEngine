#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\function\world\components\sprite_renderer_component.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeSpriteRendererComponentOperator {
public:
    static const char* TypeName() { return "SpriteRendererComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new SpriteRendererComponent();
        if (json_context.is_object()) {
            if (json_context.contains("sprite")) {
                dodoe::Serializer::read(json_context.at("sprite"), obj->sprite);
            }
            if (json_context.contains("flip")) {
                dodoe::Serializer::read(json_context.at("flip"), obj->flip);
            }
            if (json_context.contains("pivot")) {
                dodoe::Serializer::read(json_context.at("pivot"), obj->pivot);
            }
            if (json_context.contains("depth")) {
                dodoe::Serializer::read(json_context.at("depth"), obj->depth);
            }
            if (json_context.contains("color")) {
                dodoe::Serializer::read(json_context.at("color"), obj->color);
            }
            if (json_context.contains("sorting_layer")) {
                dodoe::Serializer::read(json_context.at("sorting_layer"), obj->sorting_layer);
            }
            if (json_context.contains("order_in_layer")) {
                dodoe::Serializer::read(json_context.at("order_in_layer"), obj->order_in_layer);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<SpriteRendererComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["sprite"] = dodoe::Serializer::write(obj->sprite);
        j["flip"] = dodoe::Serializer::write(obj->flip);
        j["pivot"] = dodoe::Serializer::write(obj->pivot);
        j["depth"] = dodoe::Serializer::write(obj->depth);
        j["color"] = dodoe::Serializer::write(obj->color);
        j["sorting_layer"] = dodoe::Serializer::write(obj->sorting_layer);
        j["order_in_layer"] = dodoe::Serializer::write(obj->order_in_layer);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SpriteRendererComponent*>(instance)->sprite)>>;
                    static_cast<SpriteRendererComponent*>(instance)->sprite = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SpriteRendererComponent*>(instance)->sprite);
                },
                []() -> const char* { return "SpriteRendererComponent"; },
                []() -> const char* { return "sprite"; },
                []() -> const char* { return "PPtr<Sprite>"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SpriteRendererComponent*>(instance)->flip)>>;
                    static_cast<SpriteRendererComponent*>(instance)->flip = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SpriteRendererComponent*>(instance)->flip);
                },
                []() -> const char* { return "SpriteRendererComponent"; },
                []() -> const char* { return "flip"; },
                []() -> const char* { return "bool"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Bool; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SpriteRendererComponent*>(instance)->pivot)>>;
                    static_cast<SpriteRendererComponent*>(instance)->pivot = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SpriteRendererComponent*>(instance)->pivot);
                },
                []() -> const char* { return "SpriteRendererComponent"; },
                []() -> const char* { return "pivot"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SpriteRendererComponent*>(instance)->depth)>>;
                    static_cast<SpriteRendererComponent*>(instance)->depth = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SpriteRendererComponent*>(instance)->depth);
                },
                []() -> const char* { return "SpriteRendererComponent"; },
                []() -> const char* { return "depth"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SpriteRendererComponent*>(instance)->color)>>;
                    static_cast<SpriteRendererComponent*>(instance)->color = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SpriteRendererComponent*>(instance)->color);
                },
                []() -> const char* { return "SpriteRendererComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SpriteRendererComponent*>(instance)->sorting_layer)>>;
                    static_cast<SpriteRendererComponent*>(instance)->sorting_layer = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SpriteRendererComponent*>(instance)->sorting_layer);
                },
                []() -> const char* { return "SpriteRendererComponent"; },
                []() -> const char* { return "sorting_layer"; },
                []() -> const char* { return "Int32"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::I32; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SpriteRendererComponent*>(instance)->order_in_layer)>>;
                    static_cast<SpriteRendererComponent*>(instance)->order_in_layer = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SpriteRendererComponent*>(instance)->order_in_layer);
                },
                []() -> const char* { return "SpriteRendererComponent"; },
                []() -> const char* { return "order_in_layer"; },
                []() -> const char* { return "Int32"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::I32; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );

        

        
    }
};

inline void RegisterAllSpriteRendererComponentReflection() {
    TypeSpriteRendererComponentOperator::Register();

}

} // namespace dodoe::TypeFieldReflectionOperator


