// do@Redlive

#include "fly_camera_layer.h"

#include "runtime/core/context/system_context.h"
#include "runtime/function/input/input_types.h"
#include "runtime/function/input/key_code.h"
#include "runtime/function/input/mouse_code.h"
#include "runtime/function/world/world.h"

namespace dodoe {

    FlyCameraLayer::FlyCameraLayer(const String& name) :
        Layer(name),
        m_camera(create_scope<FlyCamera>()),
        m_provider(m_camera.get()) {
    }

    void FlyCameraLayer::attach() {
        auto* input = GetInputManager();
        if (!input) {
            return;
        }

        input->registerActionMap(kInputMap);
        input->pushInputContext(kInputMap);

        input->registerAction(kInputMap, "Move", InputActionValueType::Axis2D);
        input->bindKey2D(kInputMap, "Move", KeyCode::W, {0.0f, 1.0f});
        input->bindKey2D(kInputMap, "Move", KeyCode::S, {0.0f, -1.0f});
        input->bindKey2D(kInputMap, "Move", KeyCode::A, {-1.0f, 0.0f});
        input->bindKey2D(kInputMap, "Move", KeyCode::D, {1.0f, 0.0f});

        input->registerAction(kInputMap, "Look", InputActionValueType::Button);
        input->bindMouseButton(kInputMap, "Look", MouseCode::ButtonRight);

        input->registerAction(kInputMap, "Orbit", InputActionValueType::Button);
        input->bindMouseButton(kInputMap, "Orbit", MouseCode::ButtonLeft);

        input->registerAction(kInputMap, "Pan", InputActionValueType::Button);
        input->bindMouseButton(kInputMap, "Pan", MouseCode::ButtonMiddle);

        input->registerAction(kInputMap, "Alt", InputActionValueType::Button);
        input->bindKey(kInputMap, "Alt", KeyCode::LeftAlt);

        input->registerAction(kInputMap, "Up", InputActionValueType::Button);
        input->bindKey(kInputMap, "Up", KeyCode::E);

        input->registerAction(kInputMap, "Down", InputActionValueType::Button);
        input->bindKey(kInputMap, "Down", KeyCode::Q);

        if (auto* render_system = GetRenderSystem()) {
            if (auto* view_manager = render_system->getViewManager()) {
                for (auto& target : view_manager->getTargets()) {
                    target->setCamera(&m_provider);
                }
            }
        }
    }

    void FlyCameraLayer::detach() {
        if (auto* input = GetInputManager()) {
            input->popInputContext(kInputMap);
        }
        if (auto* render_system = GetRenderSystem()) {
            if (auto* view_manager = render_system->getViewManager()) {
                for (auto& target : view_manager->getTargets()) {
                    if (target->getCamera() == &m_provider || target->getCamera() == &m_runtime_provider) {
                        target->setCamera(nullptr);
                    }
                }
            }
        }
    }

    void FlyCameraLayer::RequestFocus(const Vector3f& target) {
        s_focus_target = target;
        s_focus_requested = true;
    }

    void FlyCameraLayer::updateTick(const float delta_time) {
        if (s_focus_requested) {
            s_focus_requested = false;
            m_camera->focusOn(s_focus_target);
        }
        const auto* world = GetWorld();
        const Bool editing = world && world->getState() == WorldState::Simulation;
        if (auto* input = GetInputManager()) {
            input->setActionMapEnabled(kInputMap, editing);
        }
        if (auto* render_system = GetRenderSystem()) {
            if (auto* view_manager = render_system->getViewManager()) {
                for (auto& target : view_manager->getTargets()) {
                    target->setCamera(editing
                        ? static_cast<ICameraProvider*>(&m_provider)
                        : static_cast<ICameraProvider*>(&m_runtime_provider));
                }
            }
        }
        if (!editing) {
            return;
        }
        if (auto* window_manager = GetWindowManager()) {
            if (auto* window = window_manager->getWindow()) {
                m_camera->setViewportSize(
                    static_cast<Float>(window->getWidth()),
                    static_cast<Float>(window->getHeight()));
            }
        }
        m_camera->update(delta_time);
    }

} // namespace dodoe
