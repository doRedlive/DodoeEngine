#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\resource\asset\types\tileset_asset.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeTilesetAssetOperator {
public:
    static const char* TypeName() { return "TilesetAsset"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        out_list = new dodoe::ReflectionInstance[1];
        out_list[0] = dodoe::ReflectionInstance(
            dodoe::TypeMeta::newMetaFromName("Asset"),
            static_cast<Asset*>(static_cast<TilesetAsset*>(instance))
        );
        return 1;
        
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new TilesetAsset();
        if (json_context.is_object()) {
            if (json_context.contains("m_name")) {
                dodoe::Serializer::read(json_context.at("m_name"), obj->m_name);
            }
            if (json_context.contains("m_first_gid")) {
                dodoe::Serializer::read(json_context.at("m_first_gid"), obj->m_first_gid);
            }
            if (json_context.contains("m_tile_width")) {
                dodoe::Serializer::read(json_context.at("m_tile_width"), obj->m_tile_width);
            }
            if (json_context.contains("m_tile_height")) {
                dodoe::Serializer::read(json_context.at("m_tile_height"), obj->m_tile_height);
            }
            if (json_context.contains("m_columns")) {
                dodoe::Serializer::read(json_context.at("m_columns"), obj->m_columns);
            }
            if (json_context.contains("m_tile_count")) {
                dodoe::Serializer::read(json_context.at("m_tile_count"), obj->m_tile_count);
            }
            if (json_context.contains("m_margin")) {
                dodoe::Serializer::read(json_context.at("m_margin"), obj->m_margin);
            }
            if (json_context.contains("m_spacing")) {
                dodoe::Serializer::read(json_context.at("m_spacing"), obj->m_spacing);
            }
            if (json_context.contains("m_image_path")) {
                dodoe::Serializer::read(json_context.at("m_image_path"), obj->m_image_path);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<TilesetAsset*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["m_name"] = dodoe::Serializer::write(obj->m_name);
        j["m_first_gid"] = dodoe::Serializer::write(obj->m_first_gid);
        j["m_tile_width"] = dodoe::Serializer::write(obj->m_tile_width);
        j["m_tile_height"] = dodoe::Serializer::write(obj->m_tile_height);
        j["m_columns"] = dodoe::Serializer::write(obj->m_columns);
        j["m_tile_count"] = dodoe::Serializer::write(obj->m_tile_count);
        j["m_margin"] = dodoe::Serializer::write(obj->m_margin);
        j["m_spacing"] = dodoe::Serializer::write(obj->m_spacing);
        j["m_image_path"] = dodoe::Serializer::write(obj->m_image_path);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<TilesetAsset*>(instance)->m_name)>>;
                    static_cast<TilesetAsset*>(instance)->m_name = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<TilesetAsset*>(instance)->m_name);
                },
                []() -> const char* { return "TilesetAsset"; },
                []() -> const char* { return "m_name"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<TilesetAsset*>(instance)->m_first_gid)>>;
                    static_cast<TilesetAsset*>(instance)->m_first_gid = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<TilesetAsset*>(instance)->m_first_gid);
                },
                []() -> const char* { return "TilesetAsset"; },
                []() -> const char* { return "m_first_gid"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<TilesetAsset*>(instance)->m_tile_width)>>;
                    static_cast<TilesetAsset*>(instance)->m_tile_width = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<TilesetAsset*>(instance)->m_tile_width);
                },
                []() -> const char* { return "TilesetAsset"; },
                []() -> const char* { return "m_tile_width"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<TilesetAsset*>(instance)->m_tile_height)>>;
                    static_cast<TilesetAsset*>(instance)->m_tile_height = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<TilesetAsset*>(instance)->m_tile_height);
                },
                []() -> const char* { return "TilesetAsset"; },
                []() -> const char* { return "m_tile_height"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<TilesetAsset*>(instance)->m_columns)>>;
                    static_cast<TilesetAsset*>(instance)->m_columns = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<TilesetAsset*>(instance)->m_columns);
                },
                []() -> const char* { return "TilesetAsset"; },
                []() -> const char* { return "m_columns"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<TilesetAsset*>(instance)->m_tile_count)>>;
                    static_cast<TilesetAsset*>(instance)->m_tile_count = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<TilesetAsset*>(instance)->m_tile_count);
                },
                []() -> const char* { return "TilesetAsset"; },
                []() -> const char* { return "m_tile_count"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<TilesetAsset*>(instance)->m_margin)>>;
                    static_cast<TilesetAsset*>(instance)->m_margin = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<TilesetAsset*>(instance)->m_margin);
                },
                []() -> const char* { return "TilesetAsset"; },
                []() -> const char* { return "m_margin"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<TilesetAsset*>(instance)->m_spacing)>>;
                    static_cast<TilesetAsset*>(instance)->m_spacing = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<TilesetAsset*>(instance)->m_spacing);
                },
                []() -> const char* { return "TilesetAsset"; },
                []() -> const char* { return "m_spacing"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<TilesetAsset*>(instance)->m_image_path)>>;
                    static_cast<TilesetAsset*>(instance)->m_image_path = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<TilesetAsset*>(instance)->m_image_path);
                },
                []() -> const char* { return "TilesetAsset"; },
                []() -> const char* { return "m_image_path"; },
                []() -> const char* { return "String"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::String; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );

        

        
    }
};

inline void RegisterAllTilesetAssetReflection() {
    TypeTilesetAssetOperator::Register();

}

} // namespace dodoe::TypeFieldReflectionOperator


