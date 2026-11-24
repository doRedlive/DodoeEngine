// do@Redlive

#include "input_backend_qt.h"

namespace dodoe {

    Bool InputBackendQt::initialize(InputRawState& raw_state, void* native_window) {
        m_host_handle = native_window;
        m_raw_state = &raw_state;
        return true;
    }

    void InputBackendQt::shutdown() {
        m_raw_state = nullptr;
        m_host_handle = nullptr;
    }

    void InputBackendQt::poll(InputRawState& raw_state) {
        raw_state.keys = m_pending.keys;
        raw_state.mouse_buttons = m_pending.mouse_buttons;
        raw_state.mouse_position = m_pending.mouse_position;
        raw_state.mouse_delta = m_pending.mouse_delta;
        raw_state.mouse_wheel = m_pending.mouse_wheel;
        for (auto& [key, state] : m_pending.keys) {
            state.pressed_this_frame = state.released_this_frame = false;
        }
        for (auto& state : m_pending.mouse_buttons) {
            state.pressed_this_frame = state.released_this_frame = false;
        }
        m_pending.mouse_delta = m_pending.mouse_wheel = Vector2f(0.0f);
    }

    void InputBackendQt::setFocused(Bool focused) {
        m_focused = focused;
        if (focused) return;
        for (auto& [key, state] : m_pending.keys) {
            state.released_this_frame = state.released_this_frame || state.down;
            state.down = state.pressed_this_frame = false;
        }
        for (auto& state : m_pending.mouse_buttons) {
            state.released_this_frame = state.released_this_frame || state.down;
            state.down = state.pressed_this_frame = false;
        }
        m_pending.mouse_delta = m_pending.mouse_wheel = Vector2f(0.0f);
        m_has_position = false;
    }

    void InputBackendQt::key(KeyCode key, Bool down) {
        if (!m_focused) return;
        auto& state = m_pending.keys[key];
        if (down && !state.down) state.pressed_this_frame = true;
        if (!down && state.down) state.released_this_frame = true;
        state.down = down;
    }

    void InputBackendQt::mouseButton(MouseCode button, Bool down) {
        const Size_t index = static_cast<Size_t>(button);
        if (!m_focused || index >= m_pending.mouse_buttons.size()) return;
        auto& state = m_pending.mouse_buttons[index];
        if (down && !state.down) state.pressed_this_frame = true;
        if (!down && state.down) state.released_this_frame = true;
        state.down = down;
    }

    void InputBackendQt::mousePosition(Vector2f position) {
        if (!m_focused) return;
        if (m_has_position) m_pending.mouse_delta += position - m_pending.mouse_position;
        m_pending.mouse_position = position;
        m_has_position = true;
    }

    void InputBackendQt::mouseWheel(Vector2f delta) {
        if (m_focused) m_pending.mouse_wheel += delta;
    }

} // namespace dodoe
