// do@Redlive

#include "mono_run_sys.h"

namespace dodoe {

    MonoRunSystem::~MonoRunSystem() = default;

    SystemAccess MonoRunSystem::getAccess() const {
        return {};
    }

    void MonoRunSystem::start(Registry& reg) {
        (void)reg;
        getScriptRuntime()->onRuntimeStart();
    }

    void MonoRunSystem::update(Registry& reg, float dt) {
        (void)reg;
        (void)dt;
        getScriptRuntime()->onRuntimeUpdate();
    }

    void MonoRunSystem::finalize(Registry& reg) {
        (void)reg;
        getScriptRuntime()->onRuntimeFinalize();
    }

    ScriptRuntime* MonoRunSystem::getScriptRuntime() {
        return GetScriptSystem()->getScriptRuntime();
    }

} // dodoe
