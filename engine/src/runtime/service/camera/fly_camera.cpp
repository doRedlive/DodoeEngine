// do@Redlive

#include "fly_camera.h"

#include "runtime/core/context/system_context.h"

#include <algorithm>
#include <cmath>

namespace dodoe {

    FlyCamera::FlyCamera() {
        m_pivot = m_position + forward() * m_distance;
    }

    void FlyCamera::setViewportSize(const Float width, const Float height) {
        m_viewport_width = width;
        m_viewport_height = height;
    }

    void FlyCamera::update(const Float delta_time) {
        auto* input = GetInputManager();
        if (!input) {
            return;
        }

        const Vector2f delta = input->getMouseDelta();
        const Bool looking = input->isActionDown("FlyCamera/Look");
        const Bool orbiting = input->isActionDown("FlyCamera/Orbit") && input->isActionDown("FlyCamera/Alt");
        const Bool panning = input->isActionDown("FlyCamera/Pan");

        if (orbiting) {
            m_yaw += delta.x * m_orbit_speed;
            m_pitch -= delta.y * m_orbit_speed;
            m_pitch = std::clamp(m_pitch, -kPitchLimit, kPitchLimit);
            m_position = m_pivot - forward() * m_distance;
        } else if (looking) {
            m_yaw += delta.x * m_look_speed;
            m_pitch -= delta.y * m_look_speed;
            m_pitch = std::clamp(m_pitch, -kPitchLimit, kPitchLimit);
        } else if (panning) {
            const Vector3f offset =
                (-right() * delta.x + up() * delta.y) * (m_distance * kPanScale);
            m_position += offset;
            m_pivot += offset;
        }

        if (looking) {
            const Vector2f move = input->getActionVector2("FlyCamera/Move");
            if (move.x != 0.0f || move.y != 0.0f) {
                m_position += forward() * (move.y * m_speed * delta_time);
                m_position += right() * (move.x * m_speed * delta_time);
            }
            if (input->isActionDown("FlyCamera/Up")) {
                m_position.y += m_speed * delta_time;
            }
            if (input->isActionDown("FlyCamera/Down")) {
                m_position.y -= m_speed * delta_time;
            }
            m_pivot = m_position + forward() * m_distance;
        }

        const Vector2f wheel = input->getMouseWheel();
        if (wheel.y != 0.0f) {
            if (looking) {
                m_speed = std::clamp(m_speed + wheel.y * 8.0f, kMinSpeed, kMaxSpeed);
            } else {
                const Float amount = wheel.y * m_distance * kZoomScale;
                m_position += forward() * amount;
                m_distance = std::max(m_distance - amount, kMinDistance);
                m_pivot = m_position + forward() * m_distance;
            }
        }
    }

    void FlyCamera::focusOn(const Vector3f& target, const Float distance) {
        m_distance = distance;
        m_position = target - forward() * m_distance;
        m_pivot = target;
    }

    Vector3f FlyCamera::forward() const {
        const Float pitch_rad = Math::Radians(m_pitch);
        const Float yaw_rad = Math::Radians(m_yaw);
        return {
            std::cos(pitch_rad) * std::cos(yaw_rad),
            std::sin(pitch_rad),
            std::cos(pitch_rad) * std::sin(yaw_rad)
        };
    }

    Vector3f FlyCamera::right() const {
        const Float yaw_rad = Math::Radians(m_yaw);
        return {
            -std::sin(yaw_rad),
            0.0f,
            std::cos(yaw_rad)
        };
    }

    Vector3f FlyCamera::up() const {
        const Float pitch_rad = Math::Radians(m_pitch);
        const Float yaw_rad = Math::Radians(m_yaw);
        return {
            -std::cos(yaw_rad) * std::sin(pitch_rad),
            std::cos(pitch_rad),
            -std::sin(yaw_rad) * std::sin(pitch_rad)
        };
    }

    Matrix4f FlyCamera::view() const {
        return Math::LookAt(m_position, m_position + forward(), Vector3f(0.0f, 1.0f, 0.0f));
    }

    Matrix4f FlyCamera::projection() const {
        const Float aspect = (m_viewport_height > 0.0f) ? (m_viewport_width / m_viewport_height) : 1.0f;
        return Math::Perspective(Math::Radians(m_fov), aspect, 0.1f, 10000.0f);
    }

    Matrix4f FlyCameraProvider::getView() const {
        return m_camera ? m_camera->view() : Matrix4f(1.0f);
    }

    Matrix4f FlyCameraProvider::getProj() const {
        return m_camera ? m_camera->projection() : Matrix4f(1.0f);
    }

} // namespace dodoe
