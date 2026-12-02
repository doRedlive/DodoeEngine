#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\function\world\components\joint2d_component.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeDistanceJoint2DComponentOperator {
public:
    static const char* TypeName() { return "DistanceJoint2DComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new DistanceJoint2DComponent();
        if (json_context.is_object()) {
            if (json_context.contains("target_entity")) {
                dodoe::Serializer::read(json_context.at("target_entity"), obj->target_entity);
            }
            if (json_context.contains("local_anchor_a")) {
                dodoe::Serializer::read(json_context.at("local_anchor_a"), obj->local_anchor_a);
            }
            if (json_context.contains("local_anchor_b")) {
                dodoe::Serializer::read(json_context.at("local_anchor_b"), obj->local_anchor_b);
            }
            if (json_context.contains("length")) {
                dodoe::Serializer::read(json_context.at("length"), obj->length);
            }
            if (json_context.contains("frequency")) {
                dodoe::Serializer::read(json_context.at("frequency"), obj->frequency);
            }
            if (json_context.contains("damping_ratio")) {
                dodoe::Serializer::read(json_context.at("damping_ratio"), obj->damping_ratio);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<DistanceJoint2DComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["target_entity"] = dodoe::Serializer::write(obj->target_entity);
        j["local_anchor_a"] = dodoe::Serializer::write(obj->local_anchor_a);
        j["local_anchor_b"] = dodoe::Serializer::write(obj->local_anchor_b);
        j["length"] = dodoe::Serializer::write(obj->length);
        j["frequency"] = dodoe::Serializer::write(obj->frequency);
        j["damping_ratio"] = dodoe::Serializer::write(obj->damping_ratio);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<DistanceJoint2DComponent*>(instance)->target_entity)>>;
                    static_cast<DistanceJoint2DComponent*>(instance)->target_entity = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<DistanceJoint2DComponent*>(instance)->target_entity);
                },
                []() -> const char* { return "DistanceJoint2DComponent"; },
                []() -> const char* { return "target_entity"; },
                []() -> const char* { return "UUID"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<DistanceJoint2DComponent*>(instance)->local_anchor_a)>>;
                    static_cast<DistanceJoint2DComponent*>(instance)->local_anchor_a = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<DistanceJoint2DComponent*>(instance)->local_anchor_a);
                },
                []() -> const char* { return "DistanceJoint2DComponent"; },
                []() -> const char* { return "local_anchor_a"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<DistanceJoint2DComponent*>(instance)->local_anchor_b)>>;
                    static_cast<DistanceJoint2DComponent*>(instance)->local_anchor_b = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<DistanceJoint2DComponent*>(instance)->local_anchor_b);
                },
                []() -> const char* { return "DistanceJoint2DComponent"; },
                []() -> const char* { return "local_anchor_b"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<DistanceJoint2DComponent*>(instance)->length)>>;
                    static_cast<DistanceJoint2DComponent*>(instance)->length = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<DistanceJoint2DComponent*>(instance)->length);
                },
                []() -> const char* { return "DistanceJoint2DComponent"; },
                []() -> const char* { return "length"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<DistanceJoint2DComponent*>(instance)->frequency)>>;
                    static_cast<DistanceJoint2DComponent*>(instance)->frequency = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<DistanceJoint2DComponent*>(instance)->frequency);
                },
                []() -> const char* { return "DistanceJoint2DComponent"; },
                []() -> const char* { return "frequency"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<DistanceJoint2DComponent*>(instance)->damping_ratio)>>;
                    static_cast<DistanceJoint2DComponent*>(instance)->damping_ratio = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<DistanceJoint2DComponent*>(instance)->damping_ratio);
                },
                []() -> const char* { return "DistanceJoint2DComponent"; },
                []() -> const char* { return "damping_ratio"; },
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
class TypeFixedJoint2DComponentOperator {
public:
    static const char* TypeName() { return "FixedJoint2DComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new FixedJoint2DComponent();
        if (json_context.is_object()) {
            if (json_context.contains("target_entity")) {
                dodoe::Serializer::read(json_context.at("target_entity"), obj->target_entity);
            }
            if (json_context.contains("local_anchor_a")) {
                dodoe::Serializer::read(json_context.at("local_anchor_a"), obj->local_anchor_a);
            }
            if (json_context.contains("local_anchor_b")) {
                dodoe::Serializer::read(json_context.at("local_anchor_b"), obj->local_anchor_b);
            }
            if (json_context.contains("frequency")) {
                dodoe::Serializer::read(json_context.at("frequency"), obj->frequency);
            }
            if (json_context.contains("damping_ratio")) {
                dodoe::Serializer::read(json_context.at("damping_ratio"), obj->damping_ratio);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<FixedJoint2DComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["target_entity"] = dodoe::Serializer::write(obj->target_entity);
        j["local_anchor_a"] = dodoe::Serializer::write(obj->local_anchor_a);
        j["local_anchor_b"] = dodoe::Serializer::write(obj->local_anchor_b);
        j["frequency"] = dodoe::Serializer::write(obj->frequency);
        j["damping_ratio"] = dodoe::Serializer::write(obj->damping_ratio);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<FixedJoint2DComponent*>(instance)->target_entity)>>;
                    static_cast<FixedJoint2DComponent*>(instance)->target_entity = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<FixedJoint2DComponent*>(instance)->target_entity);
                },
                []() -> const char* { return "FixedJoint2DComponent"; },
                []() -> const char* { return "target_entity"; },
                []() -> const char* { return "UUID"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<FixedJoint2DComponent*>(instance)->local_anchor_a)>>;
                    static_cast<FixedJoint2DComponent*>(instance)->local_anchor_a = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<FixedJoint2DComponent*>(instance)->local_anchor_a);
                },
                []() -> const char* { return "FixedJoint2DComponent"; },
                []() -> const char* { return "local_anchor_a"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<FixedJoint2DComponent*>(instance)->local_anchor_b)>>;
                    static_cast<FixedJoint2DComponent*>(instance)->local_anchor_b = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<FixedJoint2DComponent*>(instance)->local_anchor_b);
                },
                []() -> const char* { return "FixedJoint2DComponent"; },
                []() -> const char* { return "local_anchor_b"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<FixedJoint2DComponent*>(instance)->frequency)>>;
                    static_cast<FixedJoint2DComponent*>(instance)->frequency = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<FixedJoint2DComponent*>(instance)->frequency);
                },
                []() -> const char* { return "FixedJoint2DComponent"; },
                []() -> const char* { return "frequency"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<FixedJoint2DComponent*>(instance)->damping_ratio)>>;
                    static_cast<FixedJoint2DComponent*>(instance)->damping_ratio = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<FixedJoint2DComponent*>(instance)->damping_ratio);
                },
                []() -> const char* { return "FixedJoint2DComponent"; },
                []() -> const char* { return "damping_ratio"; },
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
class TypeRevoluteJoint2DComponentOperator {
public:
    static const char* TypeName() { return "RevoluteJoint2DComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new RevoluteJoint2DComponent();
        if (json_context.is_object()) {
            if (json_context.contains("target_entity")) {
                dodoe::Serializer::read(json_context.at("target_entity"), obj->target_entity);
            }
            if (json_context.contains("local_anchor_a")) {
                dodoe::Serializer::read(json_context.at("local_anchor_a"), obj->local_anchor_a);
            }
            if (json_context.contains("local_anchor_b")) {
                dodoe::Serializer::read(json_context.at("local_anchor_b"), obj->local_anchor_b);
            }
            if (json_context.contains("enable_limit")) {
                dodoe::Serializer::read(json_context.at("enable_limit"), obj->enable_limit);
            }
            if (json_context.contains("lower_angle")) {
                dodoe::Serializer::read(json_context.at("lower_angle"), obj->lower_angle);
            }
            if (json_context.contains("upper_angle")) {
                dodoe::Serializer::read(json_context.at("upper_angle"), obj->upper_angle);
            }
            if (json_context.contains("enable_motor")) {
                dodoe::Serializer::read(json_context.at("enable_motor"), obj->enable_motor);
            }
            if (json_context.contains("motor_speed")) {
                dodoe::Serializer::read(json_context.at("motor_speed"), obj->motor_speed);
            }
            if (json_context.contains("max_motor_torque")) {
                dodoe::Serializer::read(json_context.at("max_motor_torque"), obj->max_motor_torque);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<RevoluteJoint2DComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["target_entity"] = dodoe::Serializer::write(obj->target_entity);
        j["local_anchor_a"] = dodoe::Serializer::write(obj->local_anchor_a);
        j["local_anchor_b"] = dodoe::Serializer::write(obj->local_anchor_b);
        j["enable_limit"] = dodoe::Serializer::write(obj->enable_limit);
        j["lower_angle"] = dodoe::Serializer::write(obj->lower_angle);
        j["upper_angle"] = dodoe::Serializer::write(obj->upper_angle);
        j["enable_motor"] = dodoe::Serializer::write(obj->enable_motor);
        j["motor_speed"] = dodoe::Serializer::write(obj->motor_speed);
        j["max_motor_torque"] = dodoe::Serializer::write(obj->max_motor_torque);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<RevoluteJoint2DComponent*>(instance)->target_entity)>>;
                    static_cast<RevoluteJoint2DComponent*>(instance)->target_entity = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<RevoluteJoint2DComponent*>(instance)->target_entity);
                },
                []() -> const char* { return "RevoluteJoint2DComponent"; },
                []() -> const char* { return "target_entity"; },
                []() -> const char* { return "UUID"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<RevoluteJoint2DComponent*>(instance)->local_anchor_a)>>;
                    static_cast<RevoluteJoint2DComponent*>(instance)->local_anchor_a = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<RevoluteJoint2DComponent*>(instance)->local_anchor_a);
                },
                []() -> const char* { return "RevoluteJoint2DComponent"; },
                []() -> const char* { return "local_anchor_a"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<RevoluteJoint2DComponent*>(instance)->local_anchor_b)>>;
                    static_cast<RevoluteJoint2DComponent*>(instance)->local_anchor_b = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<RevoluteJoint2DComponent*>(instance)->local_anchor_b);
                },
                []() -> const char* { return "RevoluteJoint2DComponent"; },
                []() -> const char* { return "local_anchor_b"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<RevoluteJoint2DComponent*>(instance)->enable_limit)>>;
                    static_cast<RevoluteJoint2DComponent*>(instance)->enable_limit = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<RevoluteJoint2DComponent*>(instance)->enable_limit);
                },
                []() -> const char* { return "RevoluteJoint2DComponent"; },
                []() -> const char* { return "enable_limit"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<RevoluteJoint2DComponent*>(instance)->lower_angle)>>;
                    static_cast<RevoluteJoint2DComponent*>(instance)->lower_angle = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<RevoluteJoint2DComponent*>(instance)->lower_angle);
                },
                []() -> const char* { return "RevoluteJoint2DComponent"; },
                []() -> const char* { return "lower_angle"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<RevoluteJoint2DComponent*>(instance)->upper_angle)>>;
                    static_cast<RevoluteJoint2DComponent*>(instance)->upper_angle = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<RevoluteJoint2DComponent*>(instance)->upper_angle);
                },
                []() -> const char* { return "RevoluteJoint2DComponent"; },
                []() -> const char* { return "upper_angle"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<RevoluteJoint2DComponent*>(instance)->enable_motor)>>;
                    static_cast<RevoluteJoint2DComponent*>(instance)->enable_motor = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<RevoluteJoint2DComponent*>(instance)->enable_motor);
                },
                []() -> const char* { return "RevoluteJoint2DComponent"; },
                []() -> const char* { return "enable_motor"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<RevoluteJoint2DComponent*>(instance)->motor_speed)>>;
                    static_cast<RevoluteJoint2DComponent*>(instance)->motor_speed = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<RevoluteJoint2DComponent*>(instance)->motor_speed);
                },
                []() -> const char* { return "RevoluteJoint2DComponent"; },
                []() -> const char* { return "motor_speed"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<RevoluteJoint2DComponent*>(instance)->max_motor_torque)>>;
                    static_cast<RevoluteJoint2DComponent*>(instance)->max_motor_torque = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<RevoluteJoint2DComponent*>(instance)->max_motor_torque);
                },
                []() -> const char* { return "RevoluteJoint2DComponent"; },
                []() -> const char* { return "max_motor_torque"; },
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
class TypeSliderJoint2DComponentOperator {
public:
    static const char* TypeName() { return "SliderJoint2DComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new SliderJoint2DComponent();
        if (json_context.is_object()) {
            if (json_context.contains("target_entity")) {
                dodoe::Serializer::read(json_context.at("target_entity"), obj->target_entity);
            }
            if (json_context.contains("local_anchor_a")) {
                dodoe::Serializer::read(json_context.at("local_anchor_a"), obj->local_anchor_a);
            }
            if (json_context.contains("local_anchor_b")) {
                dodoe::Serializer::read(json_context.at("local_anchor_b"), obj->local_anchor_b);
            }
            if (json_context.contains("axis")) {
                dodoe::Serializer::read(json_context.at("axis"), obj->axis);
            }
            if (json_context.contains("enable_limit")) {
                dodoe::Serializer::read(json_context.at("enable_limit"), obj->enable_limit);
            }
            if (json_context.contains("lower_translation")) {
                dodoe::Serializer::read(json_context.at("lower_translation"), obj->lower_translation);
            }
            if (json_context.contains("upper_translation")) {
                dodoe::Serializer::read(json_context.at("upper_translation"), obj->upper_translation);
            }
            if (json_context.contains("enable_motor")) {
                dodoe::Serializer::read(json_context.at("enable_motor"), obj->enable_motor);
            }
            if (json_context.contains("motor_speed")) {
                dodoe::Serializer::read(json_context.at("motor_speed"), obj->motor_speed);
            }
            if (json_context.contains("max_motor_force")) {
                dodoe::Serializer::read(json_context.at("max_motor_force"), obj->max_motor_force);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<SliderJoint2DComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["target_entity"] = dodoe::Serializer::write(obj->target_entity);
        j["local_anchor_a"] = dodoe::Serializer::write(obj->local_anchor_a);
        j["local_anchor_b"] = dodoe::Serializer::write(obj->local_anchor_b);
        j["axis"] = dodoe::Serializer::write(obj->axis);
        j["enable_limit"] = dodoe::Serializer::write(obj->enable_limit);
        j["lower_translation"] = dodoe::Serializer::write(obj->lower_translation);
        j["upper_translation"] = dodoe::Serializer::write(obj->upper_translation);
        j["enable_motor"] = dodoe::Serializer::write(obj->enable_motor);
        j["motor_speed"] = dodoe::Serializer::write(obj->motor_speed);
        j["max_motor_force"] = dodoe::Serializer::write(obj->max_motor_force);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SliderJoint2DComponent*>(instance)->target_entity)>>;
                    static_cast<SliderJoint2DComponent*>(instance)->target_entity = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SliderJoint2DComponent*>(instance)->target_entity);
                },
                []() -> const char* { return "SliderJoint2DComponent"; },
                []() -> const char* { return "target_entity"; },
                []() -> const char* { return "UUID"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SliderJoint2DComponent*>(instance)->local_anchor_a)>>;
                    static_cast<SliderJoint2DComponent*>(instance)->local_anchor_a = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SliderJoint2DComponent*>(instance)->local_anchor_a);
                },
                []() -> const char* { return "SliderJoint2DComponent"; },
                []() -> const char* { return "local_anchor_a"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SliderJoint2DComponent*>(instance)->local_anchor_b)>>;
                    static_cast<SliderJoint2DComponent*>(instance)->local_anchor_b = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SliderJoint2DComponent*>(instance)->local_anchor_b);
                },
                []() -> const char* { return "SliderJoint2DComponent"; },
                []() -> const char* { return "local_anchor_b"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SliderJoint2DComponent*>(instance)->axis)>>;
                    static_cast<SliderJoint2DComponent*>(instance)->axis = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SliderJoint2DComponent*>(instance)->axis);
                },
                []() -> const char* { return "SliderJoint2DComponent"; },
                []() -> const char* { return "axis"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SliderJoint2DComponent*>(instance)->enable_limit)>>;
                    static_cast<SliderJoint2DComponent*>(instance)->enable_limit = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SliderJoint2DComponent*>(instance)->enable_limit);
                },
                []() -> const char* { return "SliderJoint2DComponent"; },
                []() -> const char* { return "enable_limit"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SliderJoint2DComponent*>(instance)->lower_translation)>>;
                    static_cast<SliderJoint2DComponent*>(instance)->lower_translation = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SliderJoint2DComponent*>(instance)->lower_translation);
                },
                []() -> const char* { return "SliderJoint2DComponent"; },
                []() -> const char* { return "lower_translation"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SliderJoint2DComponent*>(instance)->upper_translation)>>;
                    static_cast<SliderJoint2DComponent*>(instance)->upper_translation = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SliderJoint2DComponent*>(instance)->upper_translation);
                },
                []() -> const char* { return "SliderJoint2DComponent"; },
                []() -> const char* { return "upper_translation"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SliderJoint2DComponent*>(instance)->enable_motor)>>;
                    static_cast<SliderJoint2DComponent*>(instance)->enable_motor = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SliderJoint2DComponent*>(instance)->enable_motor);
                },
                []() -> const char* { return "SliderJoint2DComponent"; },
                []() -> const char* { return "enable_motor"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SliderJoint2DComponent*>(instance)->motor_speed)>>;
                    static_cast<SliderJoint2DComponent*>(instance)->motor_speed = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SliderJoint2DComponent*>(instance)->motor_speed);
                },
                []() -> const char* { return "SliderJoint2DComponent"; },
                []() -> const char* { return "motor_speed"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<SliderJoint2DComponent*>(instance)->max_motor_force)>>;
                    static_cast<SliderJoint2DComponent*>(instance)->max_motor_force = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<SliderJoint2DComponent*>(instance)->max_motor_force);
                },
                []() -> const char* { return "SliderJoint2DComponent"; },
                []() -> const char* { return "max_motor_force"; },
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
class TypeWheelJoint2DComponentOperator {
public:
    static const char* TypeName() { return "WheelJoint2DComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new WheelJoint2DComponent();
        if (json_context.is_object()) {
            if (json_context.contains("target_entity")) {
                dodoe::Serializer::read(json_context.at("target_entity"), obj->target_entity);
            }
            if (json_context.contains("local_anchor_a")) {
                dodoe::Serializer::read(json_context.at("local_anchor_a"), obj->local_anchor_a);
            }
            if (json_context.contains("local_anchor_b")) {
                dodoe::Serializer::read(json_context.at("local_anchor_b"), obj->local_anchor_b);
            }
            if (json_context.contains("axis")) {
                dodoe::Serializer::read(json_context.at("axis"), obj->axis);
            }
            if (json_context.contains("frequency")) {
                dodoe::Serializer::read(json_context.at("frequency"), obj->frequency);
            }
            if (json_context.contains("damping_ratio")) {
                dodoe::Serializer::read(json_context.at("damping_ratio"), obj->damping_ratio);
            }
            if (json_context.contains("enable_limit")) {
                dodoe::Serializer::read(json_context.at("enable_limit"), obj->enable_limit);
            }
            if (json_context.contains("lower_translation")) {
                dodoe::Serializer::read(json_context.at("lower_translation"), obj->lower_translation);
            }
            if (json_context.contains("upper_translation")) {
                dodoe::Serializer::read(json_context.at("upper_translation"), obj->upper_translation);
            }
            if (json_context.contains("enable_motor")) {
                dodoe::Serializer::read(json_context.at("enable_motor"), obj->enable_motor);
            }
            if (json_context.contains("motor_speed")) {
                dodoe::Serializer::read(json_context.at("motor_speed"), obj->motor_speed);
            }
            if (json_context.contains("max_motor_torque")) {
                dodoe::Serializer::read(json_context.at("max_motor_torque"), obj->max_motor_torque);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<WheelJoint2DComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["target_entity"] = dodoe::Serializer::write(obj->target_entity);
        j["local_anchor_a"] = dodoe::Serializer::write(obj->local_anchor_a);
        j["local_anchor_b"] = dodoe::Serializer::write(obj->local_anchor_b);
        j["axis"] = dodoe::Serializer::write(obj->axis);
        j["frequency"] = dodoe::Serializer::write(obj->frequency);
        j["damping_ratio"] = dodoe::Serializer::write(obj->damping_ratio);
        j["enable_limit"] = dodoe::Serializer::write(obj->enable_limit);
        j["lower_translation"] = dodoe::Serializer::write(obj->lower_translation);
        j["upper_translation"] = dodoe::Serializer::write(obj->upper_translation);
        j["enable_motor"] = dodoe::Serializer::write(obj->enable_motor);
        j["motor_speed"] = dodoe::Serializer::write(obj->motor_speed);
        j["max_motor_torque"] = dodoe::Serializer::write(obj->max_motor_torque);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<WheelJoint2DComponent*>(instance)->target_entity)>>;
                    static_cast<WheelJoint2DComponent*>(instance)->target_entity = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<WheelJoint2DComponent*>(instance)->target_entity);
                },
                []() -> const char* { return "WheelJoint2DComponent"; },
                []() -> const char* { return "target_entity"; },
                []() -> const char* { return "UUID"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<WheelJoint2DComponent*>(instance)->local_anchor_a)>>;
                    static_cast<WheelJoint2DComponent*>(instance)->local_anchor_a = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<WheelJoint2DComponent*>(instance)->local_anchor_a);
                },
                []() -> const char* { return "WheelJoint2DComponent"; },
                []() -> const char* { return "local_anchor_a"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<WheelJoint2DComponent*>(instance)->local_anchor_b)>>;
                    static_cast<WheelJoint2DComponent*>(instance)->local_anchor_b = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<WheelJoint2DComponent*>(instance)->local_anchor_b);
                },
                []() -> const char* { return "WheelJoint2DComponent"; },
                []() -> const char* { return "local_anchor_b"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<WheelJoint2DComponent*>(instance)->axis)>>;
                    static_cast<WheelJoint2DComponent*>(instance)->axis = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<WheelJoint2DComponent*>(instance)->axis);
                },
                []() -> const char* { return "WheelJoint2DComponent"; },
                []() -> const char* { return "axis"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<WheelJoint2DComponent*>(instance)->frequency)>>;
                    static_cast<WheelJoint2DComponent*>(instance)->frequency = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<WheelJoint2DComponent*>(instance)->frequency);
                },
                []() -> const char* { return "WheelJoint2DComponent"; },
                []() -> const char* { return "frequency"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<WheelJoint2DComponent*>(instance)->damping_ratio)>>;
                    static_cast<WheelJoint2DComponent*>(instance)->damping_ratio = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<WheelJoint2DComponent*>(instance)->damping_ratio);
                },
                []() -> const char* { return "WheelJoint2DComponent"; },
                []() -> const char* { return "damping_ratio"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<WheelJoint2DComponent*>(instance)->enable_limit)>>;
                    static_cast<WheelJoint2DComponent*>(instance)->enable_limit = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<WheelJoint2DComponent*>(instance)->enable_limit);
                },
                []() -> const char* { return "WheelJoint2DComponent"; },
                []() -> const char* { return "enable_limit"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<WheelJoint2DComponent*>(instance)->lower_translation)>>;
                    static_cast<WheelJoint2DComponent*>(instance)->lower_translation = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<WheelJoint2DComponent*>(instance)->lower_translation);
                },
                []() -> const char* { return "WheelJoint2DComponent"; },
                []() -> const char* { return "lower_translation"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<WheelJoint2DComponent*>(instance)->upper_translation)>>;
                    static_cast<WheelJoint2DComponent*>(instance)->upper_translation = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<WheelJoint2DComponent*>(instance)->upper_translation);
                },
                []() -> const char* { return "WheelJoint2DComponent"; },
                []() -> const char* { return "upper_translation"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<WheelJoint2DComponent*>(instance)->enable_motor)>>;
                    static_cast<WheelJoint2DComponent*>(instance)->enable_motor = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<WheelJoint2DComponent*>(instance)->enable_motor);
                },
                []() -> const char* { return "WheelJoint2DComponent"; },
                []() -> const char* { return "enable_motor"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<WheelJoint2DComponent*>(instance)->motor_speed)>>;
                    static_cast<WheelJoint2DComponent*>(instance)->motor_speed = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<WheelJoint2DComponent*>(instance)->motor_speed);
                },
                []() -> const char* { return "WheelJoint2DComponent"; },
                []() -> const char* { return "motor_speed"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<WheelJoint2DComponent*>(instance)->max_motor_torque)>>;
                    static_cast<WheelJoint2DComponent*>(instance)->max_motor_torque = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<WheelJoint2DComponent*>(instance)->max_motor_torque);
                },
                []() -> const char* { return "WheelJoint2DComponent"; },
                []() -> const char* { return "max_motor_torque"; },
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

inline void RegisterAllJoint2dComponentReflection() {
    TypeDistanceJoint2DComponentOperator::Register();
    TypeFixedJoint2DComponentOperator::Register();
    TypeRevoluteJoint2DComponentOperator::Register();
    TypeSliderJoint2DComponentOperator::Register();
    TypeWheelJoint2DComponentOperator::Register();

}

} // namespace dodoe::TypeFieldReflectionOperator


