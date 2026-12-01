#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\resource\asset\types\material_asset.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeMaterialAssetOperator {
public:
    static const char* TypeName() { return "MaterialAsset"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        out_list = new dodoe::ReflectionInstance[1];
        out_list[0] = dodoe::ReflectionInstance(
            dodoe::TypeMeta::newMetaFromName("Asset"),
            static_cast<Asset*>(static_cast<MaterialAsset*>(instance))
        );
        return 1;
        
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new MaterialAsset();
        if (json_context.is_object()) {
            if (json_context.contains("m_color")) {
                dodoe::Serializer::read(json_context.at("m_color"), obj->m_color);
            }
            if (json_context.contains("m_emissive")) {
                dodoe::Serializer::read(json_context.at("m_emissive"), obj->m_emissive);
            }
            if (json_context.contains("m_metallic")) {
                dodoe::Serializer::read(json_context.at("m_metallic"), obj->m_metallic);
            }
            if (json_context.contains("m_roughness")) {
                dodoe::Serializer::read(json_context.at("m_roughness"), obj->m_roughness);
            }
            if (json_context.contains("m_base_color_texture")) {
                dodoe::Serializer::read(json_context.at("m_base_color_texture"), obj->m_base_color_texture);
            }
            if (json_context.contains("m_normal_texture")) {
                dodoe::Serializer::read(json_context.at("m_normal_texture"), obj->m_normal_texture);
            }
            if (json_context.contains("m_metallic_roughness_texture")) {
                dodoe::Serializer::read(json_context.at("m_metallic_roughness_texture"), obj->m_metallic_roughness_texture);
            }
            if (json_context.contains("m_emissive_texture")) {
                dodoe::Serializer::read(json_context.at("m_emissive_texture"), obj->m_emissive_texture);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<MaterialAsset*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["m_color"] = dodoe::Serializer::write(obj->m_color);
        j["m_emissive"] = dodoe::Serializer::write(obj->m_emissive);
        j["m_metallic"] = dodoe::Serializer::write(obj->m_metallic);
        j["m_roughness"] = dodoe::Serializer::write(obj->m_roughness);
        j["m_base_color_texture"] = dodoe::Serializer::write(obj->m_base_color_texture);
        j["m_normal_texture"] = dodoe::Serializer::write(obj->m_normal_texture);
        j["m_metallic_roughness_texture"] = dodoe::Serializer::write(obj->m_metallic_roughness_texture);
        j["m_emissive_texture"] = dodoe::Serializer::write(obj->m_emissive_texture);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<MaterialAsset*>(instance)->m_color)>>;
                    static_cast<MaterialAsset*>(instance)->m_color = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<MaterialAsset*>(instance)->m_color);
                },
                []() -> const char* { return "MaterialAsset"; },
                []() -> const char* { return "m_color"; },
                []() -> const char* { return "Vector4f"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Vec4; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<MaterialAsset*>(instance)->m_emissive)>>;
                    static_cast<MaterialAsset*>(instance)->m_emissive = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<MaterialAsset*>(instance)->m_emissive);
                },
                []() -> const char* { return "MaterialAsset"; },
                []() -> const char* { return "m_emissive"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<MaterialAsset*>(instance)->m_metallic)>>;
                    static_cast<MaterialAsset*>(instance)->m_metallic = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<MaterialAsset*>(instance)->m_metallic);
                },
                []() -> const char* { return "MaterialAsset"; },
                []() -> const char* { return "m_metallic"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<MaterialAsset*>(instance)->m_roughness)>>;
                    static_cast<MaterialAsset*>(instance)->m_roughness = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<MaterialAsset*>(instance)->m_roughness);
                },
                []() -> const char* { return "MaterialAsset"; },
                []() -> const char* { return "m_roughness"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<MaterialAsset*>(instance)->m_base_color_texture)>>;
                    static_cast<MaterialAsset*>(instance)->m_base_color_texture = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<MaterialAsset*>(instance)->m_base_color_texture);
                },
                []() -> const char* { return "MaterialAsset"; },
                []() -> const char* { return "m_base_color_texture"; },
                []() -> const char* { return "AssetHandle<TextureAsset>"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Struct; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("AssetHandle", "");
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<MaterialAsset*>(instance)->m_normal_texture)>>;
                    static_cast<MaterialAsset*>(instance)->m_normal_texture = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<MaterialAsset*>(instance)->m_normal_texture);
                },
                []() -> const char* { return "MaterialAsset"; },
                []() -> const char* { return "m_normal_texture"; },
                []() -> const char* { return "AssetHandle<TextureAsset>"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Struct; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("AssetHandle", "");
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<MaterialAsset*>(instance)->m_metallic_roughness_texture)>>;
                    static_cast<MaterialAsset*>(instance)->m_metallic_roughness_texture = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<MaterialAsset*>(instance)->m_metallic_roughness_texture);
                },
                []() -> const char* { return "MaterialAsset"; },
                []() -> const char* { return "m_metallic_roughness_texture"; },
                []() -> const char* { return "AssetHandle<TextureAsset>"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Struct; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("AssetHandle", "");
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<MaterialAsset*>(instance)->m_emissive_texture)>>;
                    static_cast<MaterialAsset*>(instance)->m_emissive_texture = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<MaterialAsset*>(instance)->m_emissive_texture);
                },
                []() -> const char* { return "MaterialAsset"; },
                []() -> const char* { return "m_emissive_texture"; },
                []() -> const char* { return "AssetHandle<TextureAsset>"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Struct; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("AssetHandle", "");
                    out.emplace_back("Enable", "");
                }
            )
        );

        

        
    }
};

inline void RegisterAllMaterialAssetReflection() {
    TypeMaterialAssetOperator::Register();

}

} // namespace dodoe::TypeFieldReflectionOperator


