#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\function\world\components\bone_attachment_component.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeBoneAttachmentComponentOperator {
public:
    static const char* TypeName() { return "BoneAttachmentComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new BoneAttachmentComponent();
        if (json_context.is_object()) {
            if (json_context.contains("bone_name")) {
                dodoe::Serializer::read(json_context.at("bone_name"), obj->bone_name);
            }
            if (json_context.contains("local_offset")) {
                dodoe::Serializer::read(json_context.at("local_offset"), obj->local_offset);
            }
            if (json_context.contains("follow_rotation")) {
                dodoe::Serializer::read(json_context.at("follow_rotation"), obj->follow_rotation);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<BoneAttachmentComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["bone_name"] = dodoe::Serializer::write(obj->bone_name);
        j["local_offset"] = dodoe::Serializer::write(obj->local_offset);
        j["follow_rotation"] = dodoe::Serializer::write(obj->follow_rotation);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<BoneAttachmentComponent*>(instance)->bone_name)>>;
                    static_cast<BoneAttachmentComponent*>(instance)->bone_name = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<BoneAttachmentComponent*>(instance)->bone_name);
                },
                []() -> const char* { return "BoneAttachmentComponent"; },
                []() -> const char* { return "bone_name"; },
                []() -> const char* { return "String"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::String; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<BoneAttachmentComponent*>(instance)->local_offset)>>;
                    static_cast<BoneAttachmentComponent*>(instance)->local_offset = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<BoneAttachmentComponent*>(instance)->local_offset);
                },
                []() -> const char* { return "BoneAttachmentComponent"; },
                []() -> const char* { return "local_offset"; },
                []() -> const char* { return "Vector3f"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Vec3; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<BoneAttachmentComponent*>(instance)->follow_rotation)>>;
                    static_cast<BoneAttachmentComponent*>(instance)->follow_rotation = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<BoneAttachmentComponent*>(instance)->follow_rotation);
                },
                []() -> const char* { return "BoneAttachmentComponent"; },
                []() -> const char* { return "follow_rotation"; },
                []() -> const char* { return "bool"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Bool; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );

        

        
    }
};

inline void RegisterAllBoneAttachmentComponentReflection() {
    TypeBoneAttachmentComponentOperator::Register();

}

} // namespace dodoe::TypeFieldReflectionOperator


