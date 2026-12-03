#pragma once

#include "runtime/core/meta/reflection/reflection.h"
#include "runtime/core/utils/json.h"
#include "runtime/core/meta/serializer/serializer.h"

#include "runtime\function\world\components\ui_document_component.h"

namespace dodoe::TypeFieldReflectionOperator {

class TypeUIDocumentComponentOperator {
public:
    static const char* TypeName() { return "UIDocumentComponent"; }

    static int GetBaseClassReflectionInstanceList(dodoe::ReflectionInstance*& out_list, void* instance) {
        
        out_list = nullptr;
        return 0;
    }

    static void* ConstructorWithJson(const dodoe::Json& json_context) {
        auto* obj = new UIDocumentComponent();
        if (json_context.is_object()) {
            if (json_context.contains("document")) {
                dodoe::Serializer::read(json_context.at("document"), obj->document);
            }
        }
        return obj;
    }

    static dodoe::Json WriteJsonByName(void* instance) {
        auto* obj = static_cast<UIDocumentComponent*>(instance);
        dodoe::Json j = dodoe::Json::object();
        j["document"] = dodoe::Serializer::write(obj->document);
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
                    using FieldType = std::remove_cv_t<std::remove_reference_t<decltype(static_cast<UIDocumentComponent*>(instance)->document)>>;
                    static_cast<UIDocumentComponent*>(instance)->document = *static_cast<FieldType*>(value);
                },
                [](void* instance) -> void* {
                    return &(static_cast<UIDocumentComponent*>(instance)->document);
                },
                []() -> const char* { return "UIDocumentComponent"; },
                []() -> const char* { return "document"; },
                []() -> const char* { return "PPtr<UIDocument>"; },
                []() -> bool { return false; },
                []() -> dodoe::FieldType { return dodoe::FieldType::Ptr; },
                [](std::vector<std::pair<const char*, const char*>>& out) {
                    out.emplace_back("Enable", "");
                }
            )
        );

        

        
    }
};

inline void RegisterAllUiDocumentComponentReflection() {
    TypeUIDocumentComponentOperator::Register();

}

} // namespace dodoe::TypeFieldReflectionOperator


