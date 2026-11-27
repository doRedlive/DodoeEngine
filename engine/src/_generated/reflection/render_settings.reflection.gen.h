#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\function\render\render_settings.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeRenderSettingsInitInfoOperator {
public:
    static const char* TypeName() { return "RenderSettingsInitInfo"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new RenderSettingsInitInfo();
        if (json_context.is_object()) {
            if (json_context.contains("api")) {
                dodoe::Serializer::read(json_context.at("api"), obj->api);
            }
            if (json_context.contains("pipeline")) {
                dodoe::Serializer::read(json_context.at("pipeline"), obj->pipeline);
            }
            if (json_context.contains("enable_single_thread")) {
                dodoe::Serializer::read(json_context.at("enable_single_thread"), obj->enable_single_thread);
            }
            if (json_context.contains("enable_baseline_renderer")) {
                dodoe::Serializer::read(json_context.at("enable_baseline_renderer"), obj->enable_baseline_renderer);
            }
            if (json_context.contains("present_mode")) {
                dodoe::Serializer::read(json_context.at("present_mode"), obj->present_mode);
            }
            if (json_context.contains("aa_mode")) {
                dodoe::Serializer::read(json_context.at("aa_mode"), obj->aa_mode);
            }
            if (json_context.contains("msaa_sample_count")) {
                dodoe::Serializer::read(json_context.at("msaa_sample_count"), obj->msaa_sample_count);
            }
            if (json_context.contains("windowless")) {
                dodoe::Serializer::read(json_context.at("windowless"), obj->windowless);
            }
            if (json_context.contains("enable_gpu_driven")) {
                dodoe::Serializer::read(json_context.at("enable_gpu_driven"), obj->enable_gpu_driven);
            }
            if (json_context.contains("enable_async_compute")) {
                dodoe::Serializer::read(json_context.at("enable_async_compute"), obj->enable_async_compute);
            }
            if (json_context.contains("enable_bindless")) {
                dodoe::Serializer::read(json_context.at("enable_bindless"), obj->enable_bindless);
            }
            if (json_context.contains("culling_path")) {
                dodoe::Serializer::read(json_context.at("culling_path"), obj->culling_path);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<RenderSettingsInitInfo*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["api"] = dodoe::Serializer::write(obj->api);
        j["pipeline"] = dodoe::Serializer::write(obj->pipeline);
        j["enable_single_thread"] = dodoe::Serializer::write(obj->enable_single_thread);
        j["enable_baseline_renderer"] = dodoe::Serializer::write(obj->enable_baseline_renderer);
        j["present_mode"] = dodoe::Serializer::write(obj->present_mode);
        j["aa_mode"] = dodoe::Serializer::write(obj->aa_mode);
        j["msaa_sample_count"] = dodoe::Serializer::write(obj->msaa_sample_count);
        j["windowless"] = dodoe::Serializer::write(obj->windowless);
        j["enable_gpu_driven"] = dodoe::Serializer::write(obj->enable_gpu_driven);
        j["enable_async_compute"] = dodoe::Serializer::write(obj->enable_async_compute);
        j["enable_bindless"] = dodoe::Serializer::write(obj->enable_bindless);
        j["culling_path"] = dodoe::Serializer::write(obj->culling_path);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<RenderSettingsInitInfo*>(instance)->api)>>;
                    static_cast<RenderSettingsInitInfo*>(instance)->api = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<RenderSettingsInitInfo*>(instance)->api);
                },
                []() -> const char* { return "RenderSettingsInitInfo"; },
                []() -> const char* { return "api"; },
                []() -> const char* { return "RenderBackendApiType"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<RenderSettingsInitInfo*>(instance)->pipeline)>>;
                    static_cast<RenderSettingsInitInfo*>(instance)->pipeline = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<RenderSettingsInitInfo*>(instance)->pipeline);
                },
                []() -> const char* { return "RenderSettingsInitInfo"; },
                []() -> const char* { return "pipeline"; },
                []() -> const char* { return "RenderingPipelineType"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<RenderSettingsInitInfo*>(instance)->enable_single_thread)>>;
                    static_cast<RenderSettingsInitInfo*>(instance)->enable_single_thread = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<RenderSettingsInitInfo*>(instance)->enable_single_thread);
                },
                []() -> const char* { return "RenderSettingsInitInfo"; },
                []() -> const char* { return "enable_single_thread"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<RenderSettingsInitInfo*>(instance)->enable_baseline_renderer)>>;
                    static_cast<RenderSettingsInitInfo*>(instance)->enable_baseline_renderer = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<RenderSettingsInitInfo*>(instance)->enable_baseline_renderer);
                },
                []() -> const char* { return "RenderSettingsInitInfo"; },
                []() -> const char* { return "enable_baseline_renderer"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<RenderSettingsInitInfo*>(instance)->present_mode)>>;
                    static_cast<RenderSettingsInitInfo*>(instance)->present_mode = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<RenderSettingsInitInfo*>(instance)->present_mode);
                },
                []() -> const char* { return "RenderSettingsInitInfo"; },
                []() -> const char* { return "present_mode"; },
                []() -> const char* { return "PresentMode"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<RenderSettingsInitInfo*>(instance)->aa_mode)>>;
                    static_cast<RenderSettingsInitInfo*>(instance)->aa_mode = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<RenderSettingsInitInfo*>(instance)->aa_mode);
                },
                []() -> const char* { return "RenderSettingsInitInfo"; },
                []() -> const char* { return "aa_mode"; },
                []() -> const char* { return "AntialiasingMode"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<RenderSettingsInitInfo*>(instance)->msaa_sample_count)>>;
                    static_cast<RenderSettingsInitInfo*>(instance)->msaa_sample_count = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<RenderSettingsInitInfo*>(instance)->msaa_sample_count);
                },
                []() -> const char* { return "RenderSettingsInitInfo"; },
                []() -> const char* { return "msaa_sample_count"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<RenderSettingsInitInfo*>(instance)->windowless)>>;
                    static_cast<RenderSettingsInitInfo*>(instance)->windowless = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<RenderSettingsInitInfo*>(instance)->windowless);
                },
                []() -> const char* { return "RenderSettingsInitInfo"; },
                []() -> const char* { return "windowless"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<RenderSettingsInitInfo*>(instance)->enable_gpu_driven)>>;
                    static_cast<RenderSettingsInitInfo*>(instance)->enable_gpu_driven = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<RenderSettingsInitInfo*>(instance)->enable_gpu_driven);
                },
                []() -> const char* { return "RenderSettingsInitInfo"; },
                []() -> const char* { return "enable_gpu_driven"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<RenderSettingsInitInfo*>(instance)->enable_async_compute)>>;
                    static_cast<RenderSettingsInitInfo*>(instance)->enable_async_compute = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<RenderSettingsInitInfo*>(instance)->enable_async_compute);
                },
                []() -> const char* { return "RenderSettingsInitInfo"; },
                []() -> const char* { return "enable_async_compute"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<RenderSettingsInitInfo*>(instance)->enable_bindless)>>;
                    static_cast<RenderSettingsInitInfo*>(instance)->enable_bindless = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<RenderSettingsInitInfo*>(instance)->enable_bindless);
                },
                []() -> const char* { return "RenderSettingsInitInfo"; },
                []() -> const char* { return "enable_bindless"; },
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<RenderSettingsInitInfo*>(instance)->culling_path)>>;
                    static_cast<RenderSettingsInitInfo*>(instance)->culling_path = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<RenderSettingsInitInfo*>(instance)->culling_path);
                },
                []() -> const char* { return "RenderSettingsInitInfo"; },
                []() -> const char* { return "culling_path"; },
                []() -> const char* { return "CullingPath"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Enum; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );

        

        
    }
};

inline void RegisterAllRenderSettingsReflection() {
    TypeRenderSettingsInitInfoOperator::Register();
        dodoe::TypeMetaRegisterInterface::register2enummap(
            "AntialiasingMode",
            dodoe::EnumValueList{
                { "None", 0 },
                { "MSAA", 1 },
                { "FXAA", 2 },
                { "TAA", 3 },
            });
        dodoe::TypeMetaRegisterInterface::register2enummap(
            "CullingPath",
            dodoe::EnumValueList{
                { "CpuOnly", 0 },
                { "GpuOnly", 1 },
                { "CpuThenGpuVerify", 2 },
            });
        dodoe::TypeMetaRegisterInterface::register2enummap(
            "PresentMode",
            dodoe::EnumValueList{
                { "VSync", 0 },
                { "Mailbox", 1 },
                { "Immediate", 2 },
            });
        dodoe::TypeMetaRegisterInterface::register2enummap(
            "RenderBackendApiType",
            dodoe::EnumValueList{
                { "None", 0 },
                { "OpenGL", 1 },
                { "Vulkan", 2 },
                { "D3D12", 3 },
            });
        dodoe::TypeMetaRegisterInterface::register2enummap(
            "RenderingPipelineType",
            dodoe::EnumValueList{
                { "None", 0 },
                { "Forward", 1 },
                { "ForwardPlus", 2 },
                { "Deferred", 3 },
                { "DeferredPlus", 4 },
                { "Only2D", 5 },
                { "OnlyGUI", 6 },
            });
}

} // namespace dodoe::TypeFieldReflectionOperator


