#pragma once

#include "runtime/function/world/systems/system.h"

namespace dodoe {

    class UIDocumentRunSystem final : public System {
    public:
        void start(Registry& reg) override;
        void finalize(Registry& reg) override;

    private:
        Registry* m_loaded_registry{nullptr};
    };

} // namespace dodoe
