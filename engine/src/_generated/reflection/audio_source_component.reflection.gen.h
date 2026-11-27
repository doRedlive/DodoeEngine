#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\function\world\components\audio_source_component.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeAudioSourceComponentOperator {
public:
    static const char* TypeName() { return "AudioSourceComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new AudioSourceComponent();
        if (json_context.is_object()) {
            if (json_context.contains("clip")) {
                dodoe::Serializer::read(json_context.at("clip"), obj->clip);
            }
            if (json_context.contains("volume")) {
                dodoe::Serializer::read(json_context.at("volume"), obj->volume);
            }
            if (json_context.contains("pitch")) {
                dodoe::Serializer::read(json_context.at("pitch"), obj->pitch);
            }
            if (json_context.contains("loop")) {
                dodoe::Serializer::read(json_context.at("loop"), obj->loop);
            }
            if (json_context.contains("play_on_awake")) {
                dodoe::Serializer::read(json_context.at("play_on_awake"), obj->play_on_awake);
            }
            if (json_context.contains("spatial_blend")) {
                dodoe::Serializer::read(json_context.at("spatial_blend"), obj->spatial_blend);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<AudioSourceComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["clip"] = dodoe::Serializer::write(obj->clip);
        j["volume"] = dodoe::Serializer::write(obj->volume);
        j["pitch"] = dodoe::Serializer::write(obj->pitch);
        j["loop"] = dodoe::Serializer::write(obj->loop);
        j["play_on_awake"] = dodoe::Serializer::write(obj->play_on_awake);
        j["spatial_blend"] = dodoe::Serializer::write(obj->spatial_blend);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<AudioSourceComponent*>(instance)->clip)>>;
                    static_cast<AudioSourceComponent*>(instance)->clip = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<AudioSourceComponent*>(instance)->clip);
                },
                []() -> const char* { return "AudioSourceComponent"; },
                []() -> const char* { return "clip"; },
                []() -> const char* { return "PPtr<AudioClip>"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<AudioSourceComponent*>(instance)->volume)>>;
                    static_cast<AudioSourceComponent*>(instance)->volume = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<AudioSourceComponent*>(instance)->volume);
                },
                []() -> const char* { return "AudioSourceComponent"; },
                []() -> const char* { return "volume"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<AudioSourceComponent*>(instance)->pitch)>>;
                    static_cast<AudioSourceComponent*>(instance)->pitch = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<AudioSourceComponent*>(instance)->pitch);
                },
                []() -> const char* { return "AudioSourceComponent"; },
                []() -> const char* { return "pitch"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<AudioSourceComponent*>(instance)->loop)>>;
                    static_cast<AudioSourceComponent*>(instance)->loop = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<AudioSourceComponent*>(instance)->loop);
                },
                []() -> const char* { return "AudioSourceComponent"; },
                []() -> const char* { return "loop"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<AudioSourceComponent*>(instance)->play_on_awake)>>;
                    static_cast<AudioSourceComponent*>(instance)->play_on_awake = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<AudioSourceComponent*>(instance)->play_on_awake);
                },
                []() -> const char* { return "AudioSourceComponent"; },
                []() -> const char* { return "play_on_awake"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<AudioSourceComponent*>(instance)->spatial_blend)>>;
                    static_cast<AudioSourceComponent*>(instance)->spatial_blend = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<AudioSourceComponent*>(instance)->spatial_blend);
                },
                []() -> const char* { return "AudioSourceComponent"; },
                []() -> const char* { return "spatial_blend"; },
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

inline void RegisterAllAudioSourceComponentReflection() {
    TypeAudioSourceComponentOperator::Register();

}

} // namespace dodoe::TypeFieldReflectionOperator


