#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\function\world\components\mesh_renderer_component.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeMeshRendererComponentOperator {
public:
    static const char* TypeName() { return "MeshRendererComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new MeshRendererComponent();
        if (json_context.is_object()) {
            if (json_context.contains("mesh")) {
                dodoe::Serializer::read(json_context.at("mesh"), obj->mesh);
            }
            if (json_context.contains("section_index")) {
                dodoe::Serializer::read(json_context.at("section_index"), obj->section_index);
            }
            if (json_context.contains("override_materials")) {
                dodoe::Serializer::read(json_context.at("override_materials"), obj->override_materials);
            }
            if (json_context.contains("visible")) {
                dodoe::Serializer::read(json_context.at("visible"), obj->visible);
            }
            if (json_context.contains("cast_shadow")) {
                dodoe::Serializer::read(json_context.at("cast_shadow"), obj->cast_shadow);
            }
            if (json_context.contains("mobility")) {
                dodoe::Serializer::read(json_context.at("mobility"), obj->mobility);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<MeshRendererComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["mesh"] = dodoe::Serializer::write(obj->mesh);
        j["section_index"] = dodoe::Serializer::write(obj->section_index);
        j["override_materials"] = dodoe::Serializer::write(obj->override_materials);
        j["visible"] = dodoe::Serializer::write(obj->visible);
        j["cast_shadow"] = dodoe::Serializer::write(obj->cast_shadow);
        j["mobility"] = dodoe::Serializer::write(obj->mobility);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<MeshRendererComponent*>(instance)->mesh)>>;
                    static_cast<MeshRendererComponent*>(instance)->mesh = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<MeshRendererComponent*>(instance)->mesh);
                },
                []() -> const char* { return "MeshRendererComponent"; },
                []() -> const char* { return "mesh"; },
                []() -> const char* { return "PPtr<Mesh>"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<MeshRendererComponent*>(instance)->section_index)>>;
                    static_cast<MeshRendererComponent*>(instance)->section_index = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<MeshRendererComponent*>(instance)->section_index);
                },
                []() -> const char* { return "MeshRendererComponent"; },
                []() -> const char* { return "section_index"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<MeshRendererComponent*>(instance)->override_materials)>>;
                    static_cast<MeshRendererComponent*>(instance)->override_materials = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<MeshRendererComponent*>(instance)->override_materials);
                },
                []() -> const char* { return "MeshRendererComponent"; },
                []() -> const char* { return "override_materials"; },
                []() -> const char* { return "DynamicArray<PPtr<Material>>"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<MeshRendererComponent*>(instance)->visible)>>;
                    static_cast<MeshRendererComponent*>(instance)->visible = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<MeshRendererComponent*>(instance)->visible);
                },
                []() -> const char* { return "MeshRendererComponent"; },
                []() -> const char* { return "visible"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<MeshRendererComponent*>(instance)->cast_shadow)>>;
                    static_cast<MeshRendererComponent*>(instance)->cast_shadow = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<MeshRendererComponent*>(instance)->cast_shadow);
                },
                []() -> const char* { return "MeshRendererComponent"; },
                []() -> const char* { return "cast_shadow"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<MeshRendererComponent*>(instance)->mobility)>>;
                    static_cast<MeshRendererComponent*>(instance)->mobility = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<MeshRendererComponent*>(instance)->mobility);
                },
                []() -> const char* { return "MeshRendererComponent"; },
                []() -> const char* { return "mobility"; },
                []() -> const char* { return "PrimitiveMobility"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Enum; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );

        

        
    }
};

inline void RegisterAllMeshRendererComponentReflection() {
    TypeMeshRendererComponentOperator::Register();
        dodoe::TypeMetaRegisterInterface::register2enummap(
            "PrimitiveMobility",
            dodoe::EnumValueList{
                { "Static", 0 },
                { "Stationary", 1 },
                { "Movable", 2 },
            });
}

} // namespace dodoe::TypeFieldReflectionOperator


