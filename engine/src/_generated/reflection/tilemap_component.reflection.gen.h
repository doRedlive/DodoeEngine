#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\function\world\components\tilemap\tilemap_component.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeTilemapComponentOperator {
public:
    static const char* TypeName() { return "TilemapComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new TilemapComponent();
        if (json_context.is_object()) {
            if (json_context.contains("map_width")) {
                dodoe::Serializer::read(json_context.at("map_width"), obj->map_width);
            }
            if (json_context.contains("map_height")) {
                dodoe::Serializer::read(json_context.at("map_height"), obj->map_height);
            }
            if (json_context.contains("tile_width")) {
                dodoe::Serializer::read(json_context.at("tile_width"), obj->tile_width);
            }
            if (json_context.contains("tile_height")) {
                dodoe::Serializer::read(json_context.at("tile_height"), obj->tile_height);
            }
            if (json_context.contains("pixels_per_unit")) {
                dodoe::Serializer::read(json_context.at("pixels_per_unit"), obj->pixels_per_unit);
            }
            if (json_context.contains("tilesets")) {
                dodoe::Serializer::read(json_context.at("tilesets"), obj->tilesets);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<TilemapComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["map_width"] = dodoe::Serializer::write(obj->map_width);
        j["map_height"] = dodoe::Serializer::write(obj->map_height);
        j["tile_width"] = dodoe::Serializer::write(obj->tile_width);
        j["tile_height"] = dodoe::Serializer::write(obj->tile_height);
        j["pixels_per_unit"] = dodoe::Serializer::write(obj->pixels_per_unit);
        j["tilesets"] = dodoe::Serializer::write(obj->tilesets);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<TilemapComponent*>(instance)->map_width)>>;
                    static_cast<TilemapComponent*>(instance)->map_width = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<TilemapComponent*>(instance)->map_width);
                },
                []() -> const char* { return "TilemapComponent"; },
                []() -> const char* { return "map_width"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<TilemapComponent*>(instance)->map_height)>>;
                    static_cast<TilemapComponent*>(instance)->map_height = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<TilemapComponent*>(instance)->map_height);
                },
                []() -> const char* { return "TilemapComponent"; },
                []() -> const char* { return "map_height"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<TilemapComponent*>(instance)->tile_width)>>;
                    static_cast<TilemapComponent*>(instance)->tile_width = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<TilemapComponent*>(instance)->tile_width);
                },
                []() -> const char* { return "TilemapComponent"; },
                []() -> const char* { return "tile_width"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<TilemapComponent*>(instance)->tile_height)>>;
                    static_cast<TilemapComponent*>(instance)->tile_height = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<TilemapComponent*>(instance)->tile_height);
                },
                []() -> const char* { return "TilemapComponent"; },
                []() -> const char* { return "tile_height"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<TilemapComponent*>(instance)->pixels_per_unit)>>;
                    static_cast<TilemapComponent*>(instance)->pixels_per_unit = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<TilemapComponent*>(instance)->pixels_per_unit);
                },
                []() -> const char* { return "TilemapComponent"; },
                []() -> const char* { return "pixels_per_unit"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<TilemapComponent*>(instance)->tilesets)>>;
                    static_cast<TilemapComponent*>(instance)->tilesets = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<TilemapComponent*>(instance)->tilesets);
                },
                []() -> const char* { return "TilemapComponent"; },
                []() -> const char* { return "tilesets"; },
                []() -> const char* { return "DynamicArray<PPtr<Tileset>>"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Struct; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );

        

        
    }
};

inline void RegisterAllTilemapComponentReflection() {
    TypeTilemapComponentOperator::Register();

}

} // namespace dodoe::TypeFieldReflectionOperator


