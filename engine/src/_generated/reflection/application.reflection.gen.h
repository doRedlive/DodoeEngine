#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\core\application.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeApplicationSpecificationOperator {
public:
    static const char* TypeName() { return "ApplicationSpecification"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new ApplicationSpecification();
        if (json_context.is_object()) {
            if (json_context.contains("name")) {
                dodoe::Serializer::read(json_context.at("name"), obj->name);
            }
            if (json_context.contains("app_mode")) {
                dodoe::Serializer::read(json_context.at("app_mode"), obj->app_mode);
            }
            if (json_context.contains("engine_mode")) {
                dodoe::Serializer::read(json_context.at("engine_mode"), obj->engine_mode);
            }
            if (json_context.contains("enable_script_system")) {
                dodoe::Serializer::read(json_context.at("enable_script_system"), obj->enable_script_system);
            }
            if (json_context.contains("width")) {
                dodoe::Serializer::read(json_context.at("width"), obj->width);
            }
            if (json_context.contains("height")) {
                dodoe::Serializer::read(json_context.at("height"), obj->height);
            }
            if (json_context.contains("window_resizeable")) {
                dodoe::Serializer::read(json_context.at("window_resizeable"), obj->window_resizeable);
            }
            if (json_context.contains("render_settings")) {
                dodoe::Serializer::read(json_context.at("render_settings"), obj->render_settings);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<ApplicationSpecification*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["name"] = dodoe::Serializer::write(obj->name);
        j["app_mode"] = dodoe::Serializer::write(obj->app_mode);
        j["engine_mode"] = dodoe::Serializer::write(obj->engine_mode);
        j["enable_script_system"] = dodoe::Serializer::write(obj->enable_script_system);
        j["width"] = dodoe::Serializer::write(obj->width);
        j["height"] = dodoe::Serializer::write(obj->height);
        j["window_resizeable"] = dodoe::Serializer::write(obj->window_resizeable);
        j["render_settings"] = dodoe::Serializer::write(obj->render_settings);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<ApplicationSpecification*>(instance)->name)>>;
                    static_cast<ApplicationSpecification*>(instance)->name = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<ApplicationSpecification*>(instance)->name);
                },
                []() -> const char* { return "ApplicationSpecification"; },
                []() -> const char* { return "name"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<ApplicationSpecification*>(instance)->app_mode)>>;
                    static_cast<ApplicationSpecification*>(instance)->app_mode = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<ApplicationSpecification*>(instance)->app_mode);
                },
                []() -> const char* { return "ApplicationSpecification"; },
                []() -> const char* { return "app_mode"; },
                []() -> const char* { return "AppMode"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Enum; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<ApplicationSpecification*>(instance)->engine_mode)>>;
                    static_cast<ApplicationSpecification*>(instance)->engine_mode = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<ApplicationSpecification*>(instance)->engine_mode);
                },
                []() -> const char* { return "ApplicationSpecification"; },
                []() -> const char* { return "engine_mode"; },
                []() -> const char* { return "EngineMode"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Enum; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );
        dodoe::TypeMetaRegisterInterface::register2fieldmap(
            TypeName(),
            new dodoe::FieldFuncTuple(
                [](void* instance, void* value) {
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<ApplicationSpecification*>(instance)->enable_script_system)>>;
                    static_cast<ApplicationSpecification*>(instance)->enable_script_system = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<ApplicationSpecification*>(instance)->enable_script_system);
                },
                []() -> const char* { return "ApplicationSpecification"; },
                []() -> const char* { return "enable_script_system"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<ApplicationSpecification*>(instance)->width)>>;
                    static_cast<ApplicationSpecification*>(instance)->width = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<ApplicationSpecification*>(instance)->width);
                },
                []() -> const char* { return "ApplicationSpecification"; },
                []() -> const char* { return "width"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<ApplicationSpecification*>(instance)->height)>>;
                    static_cast<ApplicationSpecification*>(instance)->height = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<ApplicationSpecification*>(instance)->height);
                },
                []() -> const char* { return "ApplicationSpecification"; },
                []() -> const char* { return "height"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<ApplicationSpecification*>(instance)->window_resizeable)>>;
                    static_cast<ApplicationSpecification*>(instance)->window_resizeable = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<ApplicationSpecification*>(instance)->window_resizeable);
                },
                []() -> const char* { return "ApplicationSpecification"; },
                []() -> const char* { return "window_resizeable"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<ApplicationSpecification*>(instance)->render_settings)>>;
                    static_cast<ApplicationSpecification*>(instance)->render_settings = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<ApplicationSpecification*>(instance)->render_settings);
                },
                []() -> const char* { return "ApplicationSpecification"; },
                []() -> const char* { return "render_settings"; },
                []() -> const char* { return "RenderSettingsInitInfo"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Struct; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );

        

        
    }
};

inline void RegisterAllApplicationReflection() {
    TypeApplicationSpecificationOperator::Register();
        dodoe::TypeMetaRegisterInterface::register2enummap(
            "AppMode",
            dodoe::EnumValueList{
                { "Game", 0 },
                { "Sandbox", 1 },
                { "Editor", 2 },
                { "Server", 3 },
            });
        dodoe::TypeMetaRegisterInterface::register2enummap(
            "EngineMode",
            dodoe::EnumValueList{
                { "Full", 0 },
                { "TwoD", 1 },
                { "GUI", 2 },
            });
}

} // namespace dodoe::TypeFieldReflectionOperator


