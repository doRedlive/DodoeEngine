#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\function\world\components\collider2d_component.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeBoxCollider2DComponentOperator {
public:
    static const char* TypeName() { return "BoxCollider2DComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new BoxCollider2DComponent();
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
        auto* obj = static_cast<BoxCollider2DComponent*>(instance);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<BoxCollider2DComponent*>(instance)->offset)>>;
                    static_cast<BoxCollider2DComponent*>(instance)->offset = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<BoxCollider2DComponent*>(instance)->offset);
                },
                []() -> const char* { return "BoxCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<BoxCollider2DComponent*>(instance)->size)>>;
                    static_cast<BoxCollider2DComponent*>(instance)->size = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<BoxCollider2DComponent*>(instance)->size);
                },
                []() -> const char* { return "BoxCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<BoxCollider2DComponent*>(instance)->is_sensor)>>;
                    static_cast<BoxCollider2DComponent*>(instance)->is_sensor = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<BoxCollider2DComponent*>(instance)->is_sensor);
                },
                []() -> const char* { return "BoxCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<BoxCollider2DComponent*>(instance)->layer)>>;
                    static_cast<BoxCollider2DComponent*>(instance)->layer = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<BoxCollider2DComponent*>(instance)->layer);
                },
                []() -> const char* { return "BoxCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<BoxCollider2DComponent*>(instance)->mask)>>;
                    static_cast<BoxCollider2DComponent*>(instance)->mask = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<BoxCollider2DComponent*>(instance)->mask);
                },
                []() -> const char* { return "BoxCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<BoxCollider2DComponent*>(instance)->density)>>;
                    static_cast<BoxCollider2DComponent*>(instance)->density = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<BoxCollider2DComponent*>(instance)->density);
                },
                []() -> const char* { return "BoxCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<BoxCollider2DComponent*>(instance)->friction)>>;
                    static_cast<BoxCollider2DComponent*>(instance)->friction = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<BoxCollider2DComponent*>(instance)->friction);
                },
                []() -> const char* { return "BoxCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<BoxCollider2DComponent*>(instance)->restitution)>>;
                    static_cast<BoxCollider2DComponent*>(instance)->restitution = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<BoxCollider2DComponent*>(instance)->restitution);
                },
                []() -> const char* { return "BoxCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<BoxCollider2DComponent*>(instance)->restitution_threshold)>>;
                    static_cast<BoxCollider2DComponent*>(instance)->restitution_threshold = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<BoxCollider2DComponent*>(instance)->restitution_threshold);
                },
                []() -> const char* { return "BoxCollider2DComponent"; },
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
class TypeCircleCollider2DComponentOperator {
public:
    static const char* TypeName() { return "CircleCollider2DComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new CircleCollider2DComponent();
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
        auto* obj = static_cast<CircleCollider2DComponent*>(instance);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<CircleCollider2DComponent*>(instance)->offset)>>;
                    static_cast<CircleCollider2DComponent*>(instance)->offset = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<CircleCollider2DComponent*>(instance)->offset);
                },
                []() -> const char* { return "CircleCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<CircleCollider2DComponent*>(instance)->radius)>>;
                    static_cast<CircleCollider2DComponent*>(instance)->radius = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<CircleCollider2DComponent*>(instance)->radius);
                },
                []() -> const char* { return "CircleCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<CircleCollider2DComponent*>(instance)->is_sensor)>>;
                    static_cast<CircleCollider2DComponent*>(instance)->is_sensor = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<CircleCollider2DComponent*>(instance)->is_sensor);
                },
                []() -> const char* { return "CircleCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<CircleCollider2DComponent*>(instance)->layer)>>;
                    static_cast<CircleCollider2DComponent*>(instance)->layer = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<CircleCollider2DComponent*>(instance)->layer);
                },
                []() -> const char* { return "CircleCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<CircleCollider2DComponent*>(instance)->mask)>>;
                    static_cast<CircleCollider2DComponent*>(instance)->mask = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<CircleCollider2DComponent*>(instance)->mask);
                },
                []() -> const char* { return "CircleCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<CircleCollider2DComponent*>(instance)->density)>>;
                    static_cast<CircleCollider2DComponent*>(instance)->density = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<CircleCollider2DComponent*>(instance)->density);
                },
                []() -> const char* { return "CircleCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<CircleCollider2DComponent*>(instance)->friction)>>;
                    static_cast<CircleCollider2DComponent*>(instance)->friction = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<CircleCollider2DComponent*>(instance)->friction);
                },
                []() -> const char* { return "CircleCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<CircleCollider2DComponent*>(instance)->restitution)>>;
                    static_cast<CircleCollider2DComponent*>(instance)->restitution = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<CircleCollider2DComponent*>(instance)->restitution);
                },
                []() -> const char* { return "CircleCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<CircleCollider2DComponent*>(instance)->restitution_threshold)>>;
                    static_cast<CircleCollider2DComponent*>(instance)->restitution_threshold = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<CircleCollider2DComponent*>(instance)->restitution_threshold);
                },
                []() -> const char* { return "CircleCollider2DComponent"; },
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
class TypeCapsuleCollider2DComponentOperator {
public:
    static const char* TypeName() { return "CapsuleCollider2DComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new CapsuleCollider2DComponent();
        if (json_context.is_object()) {
            if (json_context.contains("offset")) {
                dodoe::Serializer::read(json_context.at("offset"), obj->offset);
            }
            if (json_context.contains("size")) {
                dodoe::Serializer::read(json_context.at("size"), obj->size);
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
        auto* obj = static_cast<CapsuleCollider2DComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["offset"] = dodoe::Serializer::write(obj->offset);
        j["size"] = dodoe::Serializer::write(obj->size);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<CapsuleCollider2DComponent*>(instance)->offset)>>;
                    static_cast<CapsuleCollider2DComponent*>(instance)->offset = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<CapsuleCollider2DComponent*>(instance)->offset);
                },
                []() -> const char* { return "CapsuleCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<CapsuleCollider2DComponent*>(instance)->size)>>;
                    static_cast<CapsuleCollider2DComponent*>(instance)->size = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<CapsuleCollider2DComponent*>(instance)->size);
                },
                []() -> const char* { return "CapsuleCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<CapsuleCollider2DComponent*>(instance)->radius)>>;
                    static_cast<CapsuleCollider2DComponent*>(instance)->radius = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<CapsuleCollider2DComponent*>(instance)->radius);
                },
                []() -> const char* { return "CapsuleCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<CapsuleCollider2DComponent*>(instance)->is_sensor)>>;
                    static_cast<CapsuleCollider2DComponent*>(instance)->is_sensor = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<CapsuleCollider2DComponent*>(instance)->is_sensor);
                },
                []() -> const char* { return "CapsuleCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<CapsuleCollider2DComponent*>(instance)->layer)>>;
                    static_cast<CapsuleCollider2DComponent*>(instance)->layer = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<CapsuleCollider2DComponent*>(instance)->layer);
                },
                []() -> const char* { return "CapsuleCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<CapsuleCollider2DComponent*>(instance)->mask)>>;
                    static_cast<CapsuleCollider2DComponent*>(instance)->mask = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<CapsuleCollider2DComponent*>(instance)->mask);
                },
                []() -> const char* { return "CapsuleCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<CapsuleCollider2DComponent*>(instance)->density)>>;
                    static_cast<CapsuleCollider2DComponent*>(instance)->density = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<CapsuleCollider2DComponent*>(instance)->density);
                },
                []() -> const char* { return "CapsuleCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<CapsuleCollider2DComponent*>(instance)->friction)>>;
                    static_cast<CapsuleCollider2DComponent*>(instance)->friction = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<CapsuleCollider2DComponent*>(instance)->friction);
                },
                []() -> const char* { return "CapsuleCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<CapsuleCollider2DComponent*>(instance)->restitution)>>;
                    static_cast<CapsuleCollider2DComponent*>(instance)->restitution = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<CapsuleCollider2DComponent*>(instance)->restitution);
                },
                []() -> const char* { return "CapsuleCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<CapsuleCollider2DComponent*>(instance)->restitution_threshold)>>;
                    static_cast<CapsuleCollider2DComponent*>(instance)->restitution_threshold = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<CapsuleCollider2DComponent*>(instance)->restitution_threshold);
                },
                []() -> const char* { return "CapsuleCollider2DComponent"; },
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
class TypeEdgeCollider2DComponentOperator {
public:
    static const char* TypeName() { return "EdgeCollider2DComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new EdgeCollider2DComponent();
        if (json_context.is_object()) {
            if (json_context.contains("offset")) {
                dodoe::Serializer::read(json_context.at("offset"), obj->offset);
            }
            if (json_context.contains("points")) {
                dodoe::Serializer::read(json_context.at("points"), obj->points);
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
            if (json_context.contains("friction")) {
                dodoe::Serializer::read(json_context.at("friction"), obj->friction);
            }
            if (json_context.contains("restitution")) {
                dodoe::Serializer::read(json_context.at("restitution"), obj->restitution);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<EdgeCollider2DComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["offset"] = dodoe::Serializer::write(obj->offset);
        j["points"] = dodoe::Serializer::write(obj->points);
        j["is_sensor"] = dodoe::Serializer::write(obj->is_sensor);
        j["layer"] = dodoe::Serializer::write(obj->layer);
        j["mask"] = dodoe::Serializer::write(obj->mask);
        j["friction"] = dodoe::Serializer::write(obj->friction);
        j["restitution"] = dodoe::Serializer::write(obj->restitution);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<EdgeCollider2DComponent*>(instance)->offset)>>;
                    static_cast<EdgeCollider2DComponent*>(instance)->offset = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<EdgeCollider2DComponent*>(instance)->offset);
                },
                []() -> const char* { return "EdgeCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<EdgeCollider2DComponent*>(instance)->points)>>;
                    static_cast<EdgeCollider2DComponent*>(instance)->points = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<EdgeCollider2DComponent*>(instance)->points);
                },
                []() -> const char* { return "EdgeCollider2DComponent"; },
                []() -> const char* { return "points"; },
                []() -> const char* { return "DynamicArray<Vector2f>"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Struct; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<EdgeCollider2DComponent*>(instance)->is_sensor)>>;
                    static_cast<EdgeCollider2DComponent*>(instance)->is_sensor = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<EdgeCollider2DComponent*>(instance)->is_sensor);
                },
                []() -> const char* { return "EdgeCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<EdgeCollider2DComponent*>(instance)->layer)>>;
                    static_cast<EdgeCollider2DComponent*>(instance)->layer = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<EdgeCollider2DComponent*>(instance)->layer);
                },
                []() -> const char* { return "EdgeCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<EdgeCollider2DComponent*>(instance)->mask)>>;
                    static_cast<EdgeCollider2DComponent*>(instance)->mask = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<EdgeCollider2DComponent*>(instance)->mask);
                },
                []() -> const char* { return "EdgeCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<EdgeCollider2DComponent*>(instance)->friction)>>;
                    static_cast<EdgeCollider2DComponent*>(instance)->friction = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<EdgeCollider2DComponent*>(instance)->friction);
                },
                []() -> const char* { return "EdgeCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<EdgeCollider2DComponent*>(instance)->restitution)>>;
                    static_cast<EdgeCollider2DComponent*>(instance)->restitution = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<EdgeCollider2DComponent*>(instance)->restitution);
                },
                []() -> const char* { return "EdgeCollider2DComponent"; },
                []() -> const char* { return "restitution"; },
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
class TypePolygonCollider2DComponentOperator {
public:
    static const char* TypeName() { return "PolygonCollider2DComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new PolygonCollider2DComponent();
        if (json_context.is_object()) {
            if (json_context.contains("offset")) {
                dodoe::Serializer::read(json_context.at("offset"), obj->offset);
            }
            if (json_context.contains("points")) {
                dodoe::Serializer::read(json_context.at("points"), obj->points);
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
        auto* obj = static_cast<PolygonCollider2DComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["offset"] = dodoe::Serializer::write(obj->offset);
        j["points"] = dodoe::Serializer::write(obj->points);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<PolygonCollider2DComponent*>(instance)->offset)>>;
                    static_cast<PolygonCollider2DComponent*>(instance)->offset = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<PolygonCollider2DComponent*>(instance)->offset);
                },
                []() -> const char* { return "PolygonCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<PolygonCollider2DComponent*>(instance)->points)>>;
                    static_cast<PolygonCollider2DComponent*>(instance)->points = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<PolygonCollider2DComponent*>(instance)->points);
                },
                []() -> const char* { return "PolygonCollider2DComponent"; },
                []() -> const char* { return "points"; },
                []() -> const char* { return "DynamicArray<Vector2f>"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Struct; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<PolygonCollider2DComponent*>(instance)->is_sensor)>>;
                    static_cast<PolygonCollider2DComponent*>(instance)->is_sensor = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<PolygonCollider2DComponent*>(instance)->is_sensor);
                },
                []() -> const char* { return "PolygonCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<PolygonCollider2DComponent*>(instance)->layer)>>;
                    static_cast<PolygonCollider2DComponent*>(instance)->layer = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<PolygonCollider2DComponent*>(instance)->layer);
                },
                []() -> const char* { return "PolygonCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<PolygonCollider2DComponent*>(instance)->mask)>>;
                    static_cast<PolygonCollider2DComponent*>(instance)->mask = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<PolygonCollider2DComponent*>(instance)->mask);
                },
                []() -> const char* { return "PolygonCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<PolygonCollider2DComponent*>(instance)->density)>>;
                    static_cast<PolygonCollider2DComponent*>(instance)->density = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<PolygonCollider2DComponent*>(instance)->density);
                },
                []() -> const char* { return "PolygonCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<PolygonCollider2DComponent*>(instance)->friction)>>;
                    static_cast<PolygonCollider2DComponent*>(instance)->friction = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<PolygonCollider2DComponent*>(instance)->friction);
                },
                []() -> const char* { return "PolygonCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<PolygonCollider2DComponent*>(instance)->restitution)>>;
                    static_cast<PolygonCollider2DComponent*>(instance)->restitution = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<PolygonCollider2DComponent*>(instance)->restitution);
                },
                []() -> const char* { return "PolygonCollider2DComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<PolygonCollider2DComponent*>(instance)->restitution_threshold)>>;
                    static_cast<PolygonCollider2DComponent*>(instance)->restitution_threshold = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<PolygonCollider2DComponent*>(instance)->restitution_threshold);
                },
                []() -> const char* { return "PolygonCollider2DComponent"; },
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
    TypeBoxCollider2DComponentOperator::Register();
    TypeCircleCollider2DComponentOperator::Register();
    TypeCapsuleCollider2DComponentOperator::Register();
    TypeEdgeCollider2DComponentOperator::Register();
    TypePolygonCollider2DComponentOperator::Register();

}

} // namespace dodoe::TypeFieldReflectionOperator


