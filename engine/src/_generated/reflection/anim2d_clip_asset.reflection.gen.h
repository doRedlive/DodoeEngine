#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\resource\asset\types\anim2d_clip_asset.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeAnim2DClipAssetOperator {
public:
    static const char* TypeName() { return "Anim2DClipAsset"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        out_list = new dodoe::ReflectionInstance[1];
        out_list[0] = dodoe::ReflectionInstance(
            dodoe::TypeMeta::newMetaFromName("Asset"),
            static_cast<Asset*>(static_cast<Anim2DClipAsset*>(instance))
        );
        return 1;
        
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new Anim2DClipAsset();
        if (json_context.is_object()) {
            if (json_context.contains("m_loop")) {
                dodoe::Serializer::read(json_context.at("m_loop"), obj->m_loop);
            }
            if (json_context.contains("m_frame_ms")) {
                dodoe::Serializer::read(json_context.at("m_frame_ms"), obj->m_frame_ms);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<Anim2DClipAsset*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["m_loop"] = dodoe::Serializer::write(obj->m_loop);
        j["m_frame_ms"] = dodoe::Serializer::write(obj->m_frame_ms);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<Anim2DClipAsset*>(instance)->m_loop)>>;
                    static_cast<Anim2DClipAsset*>(instance)->m_loop = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<Anim2DClipAsset*>(instance)->m_loop);
                },
                []() -> const char* { return "Anim2DClipAsset"; },
                []() -> const char* { return "m_loop"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<Anim2DClipAsset*>(instance)->m_frame_ms)>>;
                    static_cast<Anim2DClipAsset*>(instance)->m_frame_ms = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<Anim2DClipAsset*>(instance)->m_frame_ms);
                },
                []() -> const char* { return "Anim2DClipAsset"; },
                []() -> const char* { return "m_frame_ms"; },
                []() -> const char* { return "Float"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::F32; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );

        

        
    }
};

inline void RegisterAllAnim2dClipAssetReflection() {
    TypeAnim2DClipAssetOperator::Register();

}

} // namespace dodoe::TypeFieldReflectionOperator


