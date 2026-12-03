#include "ui_document_run_sys.h"

#include "runtime/core/context/system_context.h"
#include "runtime/function/ui/ui_manager.h"
#include "runtime/function/world/components/active_component.h"
#include "runtime/function/world/components/ui_document_component.h"
#include "runtime/function/world/entity.h"
#include "runtime/resource/resource_manager.h"

namespace dodoe {

    void UIDocumentRunSystem::start(Registry& reg) {
        UIManager* ui_manager = GetUIManager();
        if (!ui_manager) return;
        auto documents = reg.view<UIDocumentComponent>();
        documents.each([&](Entity entity, UIDocumentComponent& document) {
            if (entity.hasComponent<ActiveComponent>() &&
                !entity.getComponent<ActiveComponent>().isActiveSelf()) return;
            if (m_loaded_registry) {
                if (m_loaded_registry != &reg) {
                    DO_WARN("UIDocumentRunSystem: only one scene-owned UI document can be active at a time");
                }
                return;
            }

            UIDocument* resolved = ResourceManager::Self().resolveUIDocument(document.document);
            if (!resolved) {
                return;
            }

            if (ui_manager->loadDocument(*resolved)) {
                m_loaded_registry = &reg;
            } else {
                DO_WARN("UIDocumentRunSystem: failed to load UIDocument '{}'", resolved->getName());
            }
        });
    }

    void UIDocumentRunSystem::finalize(Registry& reg) {
        if (m_loaded_registry != &reg) return;
        if (UIManager* ui_manager = GetUIManager()) ui_manager->clearAll();
        m_loaded_registry = nullptr;
    }

} // namespace dodoe
