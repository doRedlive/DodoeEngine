#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\function\world\components\tilemap\tile_layer_component.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeTileLayerComponentOperator {
public:
    static const char* TypeName() { return "TileLayerComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new TileLayerComponent();
        if (json_context.is_object()) {
            if (json_context.contains("layer_name")) {
                dodoe::Serializer::read(json_context.at("layer_name"), obj->layer_name);
            }
            if (json_context.contains("layer_width")) {
                dodoe::Serializer::read(json_context.at("layer_width"), obj->layer_width);
            }
            if (json_context.contains("layer_height")) {
                dodoe::Serializer::read(json_context.at("layer_height"), obj->layer_height);
            }
            if (json_context.contains("tiles")) {
                dodoe::Serializer::read(json_context.at("tiles"), obj->tiles);
            }
            if (json_context.contains("visible")) {
                dodoe::Serializer::read(json_context.at("visible"), obj->visible);
            }
            if (json_context.contains("opacity")) {
                dodoe::Serializer::read(json_context.at("opacity"), obj->opacity);
            }
            if (json_context.contains("offset_x")) {
                dodoe::Serializer::read(json_context.at("offset_x"), obj->offset_x);
            }
            if (json_context.contains("offset_y")) {
                dodoe::Serializer::read(json_context.at("offset_y"), obj->offset_y);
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
        auto* obj = static_cast<TileLayerComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["layer_name"] = dodoe::Serializer::write(obj->layer_name);
        j["layer_width"] = dodoe::Serializer::write(obj->layer_width);
        j["layer_height"] = dodoe::Serializer::write(obj->layer_height);
        j["tiles"] = dodoe::Serializer::write(obj->tiles);
        j["visible"] = dodoe::Serializer::write(obj->visible);
        j["opacity"] = dodoe::Serializer::write(obj->opacity);
        j["offset_x"] = dodoe::Serializer::write(obj->offset_x);
        j["offset_y"] = dodoe::Serializer::write(obj->offset_y);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<TileLayerComponent*>(instance)->layer_name)>>;
                    static_cast<TileLayerComponent*>(instance)->layer_name = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<TileLayerComponent*>(instance)->layer_name);
                },
                []() -> const char* { return "TileLayerComponent"; },
                []() -> const char* { return "layer_name"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<TileLayerComponent*>(instance)->layer_width)>>;
                    static_cast<TileLayerComponent*>(instance)->layer_width = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<TileLayerComponent*>(instance)->layer_width);
                },
                []() -> const char* { return "TileLayerComponent"; },
                []() -> const char* { return "layer_width"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<TileLayerComponent*>(instance)->layer_height)>>;
                    static_cast<TileLayerComponent*>(instance)->layer_height = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<TileLayerComponent*>(instance)->layer_height);
                },
                []() -> const char* { return "TileLayerComponent"; },
                []() -> const char* { return "layer_height"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<TileLayerComponent*>(instance)->tiles)>>;
                    static_cast<TileLayerComponent*>(instance)->tiles = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<TileLayerComponent*>(instance)->tiles);
                },
                []() -> const char* { return "TileLayerComponent"; },
                []() -> const char* { return "tiles"; },
                []() -> const char* { return "DynamicArray<UInt32>"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<TileLayerComponent*>(instance)->visible)>>;
                    static_cast<TileLayerComponent*>(instance)->visible = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<TileLayerComponent*>(instance)->visible);
                },
                []() -> const char* { return "TileLayerComponent"; },
                []() -> const char* { return "visible"; },
                []() -> const char* { return "Bool"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<TileLayerComponent*>(instance)->opacity)>>;
                    static_cast<TileLayerComponent*>(instance)->opacity = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<TileLayerComponent*>(instance)->opacity);
                },
                []() -> const char* { return "TileLayerComponent"; },
                []() -> const char* { return "opacity"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<TileLayerComponent*>(instance)->offset_x)>>;
                    static_cast<TileLayerComponent*>(instance)->offset_x = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<TileLayerComponent*>(instance)->offset_x);
                },
                []() -> const char* { return "TileLayerComponent"; },
                []() -> const char* { return "offset_x"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<TileLayerComponent*>(instance)->offset_y)>>;
                    static_cast<TileLayerComponent*>(instance)->offset_y = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<TileLayerComponent*>(instance)->offset_y);
                },
                []() -> const char* { return "TileLayerComponent"; },
                []() -> const char* { return "offset_y"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<TileLayerComponent*>(instance)->sorting_layer)>>;
                    static_cast<TileLayerComponent*>(instance)->sorting_layer = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<TileLayerComponent*>(instance)->sorting_layer);
                },
                []() -> const char* { return "TileLayerComponent"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<TileLayerComponent*>(instance)->order_in_layer)>>;
                    static_cast<TileLayerComponent*>(instance)->order_in_layer = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<TileLayerComponent*>(instance)->order_in_layer);
                },
                []() -> const char* { return "TileLayerComponent"; },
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

inline void RegisterAllTileLayerComponentReflection() {
    TypeTileLayerComponentOperator::Register();

}

} // namespace dodoe::TypeFieldReflectionOperator


