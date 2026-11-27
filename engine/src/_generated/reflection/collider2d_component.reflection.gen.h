#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\function\world\components\collider2d_component.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeBoxCollider2dComponentOperator {
public:
    static const char* TypeName() { return "BoxCollider2dComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new BoxCollider2dComponent();
        if (json_context.is_object()) {
            if (json_context.contains("offset")) {
                dodoe::Serializer::read(json_context.at("offset"), obj->offset);
            }
            if (json_context.contains("size")) {
                dodoe::Serializer::read(json_context.at("size"), obj->size);
            }
            if (json_context.contains("is_sensor")) {
                dodoe::Serializer::read(json_context.at("is_sensor"), obj->is_sensor);
            }
            if (json_context.contains("layer")) {
                dodoe::Serializer::read(json_context.at("layer"), obj->layer);
            }
            if (json_context.contains("mask")) {
                dodoe::Serializer::read(json_context.at("mask"), obj->mask);
            }
            if (json_context.contains("density")) {
                dodoe::Serializer::read(json_context.at("density"), obj->density);
            }
            if (json_context.contains("friction")) {
                dodoe::Serializer::read(json_context.at("friction"), obj->friction);
            }
            if (json_context.contains("restitution")) {
                dodoe::Serializer::read(json_context.at("restitution"), obj->restitution);
            }
            if (json_context.contains("restitution_threshold")) {
                dodoe::Serializer::read(json_context.at("restitution_threshold"), obj->restitution_threshold);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<BoxCollider2dComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["offset"] = dodoe::Serializer::write(obj->offset);
        j["size"] = dodoe::Serializer::write(obj->size);
        j["is_sensor"] = dodoe::Serializer::write(obj->is_sensor);
        j["layer"] = dodoe::Serializer::write(obj->layer);
        j["mask"] = dodoe::Serializer::write(obj->mask);
        j["density"] = dodoe::Serializer::write(obj->density);
        j["friction"] = dodoe::Serializer::write(obj->friction);
        j["restitution"] = dodoe::Serializer::write(obj->restitution);
        j["restitution_threshold"] = dodoe::Serializer::write(obj->restitution_threshold);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<BoxCollider2dComponent*>(instance)->offset)>>;
                    static_cast<BoxCollider2dComponent*>(instance)->offset = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<BoxCollider2dComponent*>(instance)->offset);
                },
                []() -> const char* { return "BoxCollider2dComponent"; },
                []() -> const char* { return "offset"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<BoxCollider2dComponent*>(instance)->size)>>;
                    static_cast<BoxCollider2dComponent*>(instance)->size = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<BoxCollider2dComponent*>(instance)->size);
                },
                []() -> const char* { return "BoxCollider2dComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<BoxCollider2dComponent*>(instance)->is_sensor)>>;
                    static_cast<BoxCollider2dComponent*>(instance)->is_sensor = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<BoxCollider2dComponent*>(instance)->is_sensor);
                },
                []() -> const char* { return "BoxCollider2dComponent"; },
                []() -> const char* { return "is_sensor"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<BoxCollider2dComponent*>(instance)->layer)>>;
                    static_cast<BoxCollider2dComponent*>(instance)->layer = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<BoxCollider2dComponent*>(instance)->layer);
                },
                []() -> const char* { return "BoxCollider2dComponent"; },
                []() -> const char* { return "layer"; },
                []() -> const char* { return "uint32_t"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<BoxCollider2dComponent*>(instance)->mask)>>;
                    static_cast<BoxCollider2dComponent*>(instance)->mask = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<BoxCollider2dComponent*>(instance)->mask);
                },
                []() -> const char* { return "BoxCollider2dComponent"; },
                []() -> const char* { return "mask"; },
                []() -> const char* { return "uint32_t"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<BoxCollider2dComponent*>(instance)->density)>>;
                    static_cast<BoxCollider2dComponent*>(instance)->density = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<BoxCollider2dComponent*>(instance)->density);
                },
                []() -> const char* { return "BoxCollider2dComponent"; },
                []() -> const char* { return "density"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<BoxCollider2dComponent*>(instance)->friction)>>;
                    static_cast<BoxCollider2dComponent*>(instance)->friction = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<BoxCollider2dComponent*>(instance)->friction);
                },
                []() -> const char* { return "BoxCollider2dComponent"; },
                []() -> const char* { return "friction"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<BoxCollider2dComponent*>(instance)->restitution)>>;
                    static_cast<BoxCollider2dComponent*>(instance)->restitution = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<BoxCollider2dComponent*>(instance)->restitution);
                },
                []() -> const char* { return "BoxCollider2dComponent"; },
                []() -> const char* { return "restitution"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<BoxCollider2dComponent*>(instance)->restitution_threshold)>>;
                    static_cast<BoxCollider2dComponent*>(instance)->restitution_threshold = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<BoxCollider2dComponent*>(instance)->restitution_threshold);
                },
                []() -> const char* { return "BoxCollider2dComponent"; },
                []() -> const char* { return "restitution_threshold"; },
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
class TypeCircleCollider2dComponentOperator {
public:
    static const char* TypeName() { return "CircleCollider2dComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new CircleCollider2dComponent();
        if (json_context.is_object()) {
            if (json_context.contains("offset")) {
                dodoe::Serializer::read(json_context.at("offset"), obj->offset);
            }
            if (json_context.contains("radius")) {
                dodoe::Serializer::read(json_context.at("radius"), obj->radius);
            }
            if (json_context.contains("is_sensor")) {
                dodoe::Serializer::read(json_context.at("is_sensor"), obj->is_sensor);
            }
            if (json_context.contains("layer")) {
                dodoe::Serializer::read(json_context.at("layer"), obj->layer);
            }
            if (json_context.contains("mask")) {
                dodoe::Serializer::read(json_context.at("mask"), obj->mask);
            }
            if (json_context.contains("density")) {
                dodoe::Serializer::read(json_context.at("density"), obj->density);
            }
            if (json_context.contains("friction")) {
                dodoe::Serializer::read(json_context.at("friction"), obj->friction);
            }
            if (json_context.contains("restitution")) {
                dodoe::Serializer::read(json_context.at("restitution"), obj->restitution);
            }
            if (json_context.contains("restitution_threshold")) {
                dodoe::Serializer::read(json_context.at("restitution_threshold"), obj->restitution_threshold);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<CircleCollider2dComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["offset"] = dodoe::Serializer::write(obj->offset);
        j["radius"] = dodoe::Serializer::write(obj->radius);
        j["is_sensor"] = dodoe::Serializer::write(obj->is_sensor);
        j["layer"] = dodoe::Serializer::write(obj->layer);
        j["mask"] = dodoe::Serializer::write(obj->mask);
        j["density"] = dodoe::Serializer::write(obj->density);
        j["friction"] = dodoe::Serializer::write(obj->friction);
        j["restitution"] = dodoe::Serializer::write(obj->restitution);
        j["restitution_threshold"] = dodoe::Serializer::write(obj->restitution_threshold);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<CircleCollider2dComponent*>(instance)->offset)>>;
                    static_cast<CircleCollider2dComponent*>(instance)->offset = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<CircleCollider2dComponent*>(instance)->offset);
                },
                []() -> const char* { return "CircleCollider2dComponent"; },
                []() -> const char* { return "offset"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<CircleCollider2dComponent*>(instance)->radius)>>;
                    static_cast<CircleCollider2dComponent*>(instance)->radius = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<CircleCollider2dComponent*>(instance)->radius);
                },
                []() -> const char* { return "CircleCollider2dComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<CircleCollider2dComponent*>(instance)->is_sensor)>>;
                    static_cast<CircleCollider2dComponent*>(instance)->is_sensor = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<CircleCollider2dComponent*>(instance)->is_sensor);
                },
                []() -> const char* { return "CircleCollider2dComponent"; },
                []() -> const char* { return "is_sensor"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<CircleCollider2dComponent*>(instance)->layer)>>;
                    static_cast<CircleCollider2dComponent*>(instance)->layer = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<CircleCollider2dComponent*>(instance)->layer);
                },
                []() -> const char* { return "CircleCollider2dComponent"; },
                []() -> const char* { return "layer"; },
                []() -> const char* { return "uint32_t"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<CircleCollider2dComponent*>(instance)->mask)>>;
                    static_cast<CircleCollider2dComponent*>(instance)->mask = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<CircleCollider2dComponent*>(instance)->mask);
                },
                []() -> const char* { return "CircleCollider2dComponent"; },
                []() -> const char* { return "mask"; },
                []() -> const char* { return "uint32_t"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<CircleCollider2dComponent*>(instance)->density)>>;
                    static_cast<CircleCollider2dComponent*>(instance)->density = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<CircleCollider2dComponent*>(instance)->density);
                },
                []() -> const char* { return "CircleCollider2dComponent"; },
                []() -> const char* { return "density"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<CircleCollider2dComponent*>(instance)->friction)>>;
                    static_cast<CircleCollider2dComponent*>(instance)->friction = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<CircleCollider2dComponent*>(instance)->friction);
                },
                []() -> const char* { return "CircleCollider2dComponent"; },
                []() -> const char* { return "friction"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<CircleCollider2dComponent*>(instance)->restitution)>>;
                    static_cast<CircleCollider2dComponent*>(instance)->restitution = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<CircleCollider2dComponent*>(instance)->restitution);
                },
                []() -> const char* { return "CircleCollider2dComponent"; },
                []() -> const char* { return "restitution"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<CircleCollider2dComponent*>(instance)->restitution_threshold)>>;
                    static_cast<CircleCollider2dComponent*>(instance)->restitution_threshold = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<CircleCollider2dComponent*>(instance)->restitution_threshold);
                },
                []() -> const char* { return "CircleCollider2dComponent"; },
                []() -> const char* { return "restitution_threshold"; },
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

inline void RegisterAllCollider2dComponentReflection() {
    TypeBoxCollider2dComponentOperator::Register();
    TypeCircleCollider2dComponentOperator::Register();

}

} // namespace dodoe::TypeFieldReflectionOperator


