// do@Redlive

#pragma once

#include "runtime/dopch.h"

#include "runtime/function/input/backend/input_backend.h"

namespace dodoe {

    class InputBackendQt final : public InputBackend {
    public:
        Bool initialize(InputRawState& raw_state, void* native_window) override;
        void shutdown() override;
        void poll(InputRawState& raw_state) override;
        void setFocused(Bool focused);
        void key(KeyCode key, Bool down);
        void mouseButton(MouseCode button, Bool down);
        void mousePosition(Vector2f position);
        void mouseWheel(Vector2f delta);

    private:
        void* m_host_handle{nullptr};
        InputRawState* m_raw_state{nullptr};
        InputRawState m_pending;
        Bool m_focused{false};
        Bool m_has_position{false};
    };

} // namespace dodoe
