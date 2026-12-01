#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\function\world\components\animation2d_component.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeAnimation2dComponentOperator {
public:
    static const char* TypeName() { return "Animation2dComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new Animation2dComponent();
        if (json_context.is_object()) {
            if (json_context.contains("anim_clip_umap")) {
                dodoe::Serializer::read(json_context.at("anim_clip_umap"), obj->anim_clip_umap);
            }
            if (json_context.contains("cur_anim_id")) {
                dodoe::Serializer::read(json_context.at("cur_anim_id"), obj->cur_anim_id);
            }
            if (json_context.contains("cur_frame_id")) {
                dodoe::Serializer::read(json_context.at("cur_frame_id"), obj->cur_frame_id);
            }
            if (json_context.contains("cur_time_duration")) {
                dodoe::Serializer::read(json_context.at("cur_time_duration"), obj->cur_time_duration);
            }
            if (json_context.contains("speed")) {
                dodoe::Serializer::read(json_context.at("speed"), obj->speed);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<Animation2dComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["anim_clip_umap"] = dodoe::Serializer::write(obj->anim_clip_umap);
        j["cur_anim_id"] = dodoe::Serializer::write(obj->cur_anim_id);
        j["cur_frame_id"] = dodoe::Serializer::write(obj->cur_frame_id);
        j["cur_time_duration"] = dodoe::Serializer::write(obj->cur_time_duration);
        j["speed"] = dodoe::Serializer::write(obj->speed);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<Animation2dComponent*>(instance)->anim_clip_umap)>>;
                    static_cast<Animation2dComponent*>(instance)->anim_clip_umap = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<Animation2dComponent*>(instance)->anim_clip_umap);
                },
                []() -> const char* { return "Animation2dComponent"; },
                []() -> const char* { return "anim_clip_umap"; },
                []() -> const char* { return "std::unordered_map<InstanceID,Ref<AnimClip2D>>"; },
                []() -> bool { return false; }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<Animation2dComponent*>(instance)->cur_anim_id)>>;
                    static_cast<Animation2dComponent*>(instance)->cur_anim_id = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<Animation2dComponent*>(instance)->cur_anim_id);
                },
                []() -> const char* { return "Animation2dComponent"; },
                []() -> const char* { return "cur_anim_id"; },
                []() -> const char* { return "InstanceID"; },
                []() -> bool { return false; }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<Animation2dComponent*>(instance)->cur_frame_id)>>;
                    static_cast<Animation2dComponent*>(instance)->cur_frame_id = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<Animation2dComponent*>(instance)->cur_frame_id);
                },
                []() -> const char* { return "Animation2dComponent"; },
                []() -> const char* { return "cur_frame_id"; },
                []() -> const char* { return "size_t"; },
                []() -> bool { return false; }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<Animation2dComponent*>(instance)->cur_time_duration)>>;
                    static_cast<Animation2dComponent*>(instance)->cur_time_duration = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<Animation2dComponent*>(instance)->cur_time_duration);
                },
                []() -> const char* { return "Animation2dComponent"; },
                []() -> const char* { return "cur_time_duration"; },
                []() -> const char* { return "float"; },
                []() -> bool { return false; }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<Animation2dComponent*>(instance)->speed)>>;
                    static_cast<Animation2dComponent*>(instance)->speed = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<Animation2dComponent*>(instance)->speed);
                },
                []() -> const char* { return "Animation2dComponent"; },
                []() -> const char* { return "speed"; },
                []() -> const char* { return "float"; },
                []() -> bool { return false; }
            )
        );

        

        
    }
};

inline void RegisterAllAnimation2dComponentReflection() {
    TypeAnimation2dComponentOperator::Register();
}

} // namespace dodoe::TypeFieldReflectionOperator


