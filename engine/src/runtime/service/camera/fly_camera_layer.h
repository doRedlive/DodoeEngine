// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/core/layer/layer.h"

#include "fly_camera.h"

namespace dodoe {

    class DODOE_API FlyCameraLayer final : public Layer {
        Scope<FlyCamera> m_camera{nullptr};
        FlyCameraProvider m_provider{nullptr};
        IndexedCameraProvider m_runtime_provider{0};

    public:
        explicit FlyCameraLayer(const String& name);
        ~FlyCameraLayer() override = default;

        static void RequestFocus(const Vector3f& target);

        void attach() override;
        void detach() override;
        void updateTick(float delta_time) override;
        void renderTick() override {}

    private:
        static constexpr const char* kInputMap = "FlyCamera";

        static inline bool s_focus_requested{false};
        static inline Vector3f s_focus_target{};
    };

} // namespace dodoe
