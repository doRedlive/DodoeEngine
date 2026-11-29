// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/core/math/math.h"
#include "runtime/function/render/render_view/camera_provider.h"

namespace dodoe {

    class DODOE_API FlyCamera {
    public:
        FlyCamera();

        void setViewportSize(Float width, Float height);
        void update(Float delta_time);
        void focusOn(const Vector3f& target, Float distance = 10.0f);

        [[nodiscard]] Matrix4f view() const;
        [[nodiscard]] Matrix4f projection() const;

        [[nodiscard]] Vector3f position() const { return m_position; }
        void setPosition(const Vector3f& position) { m_position = position; }

    private:
        [[nodiscard]] Vector3f forward() const;
        [[nodiscard]] Vector3f right() const;
        [[nodiscard]] Vector3f up() const;

        Vector3f m_position{0.0f, 5.0f, 10.0f};
        Vector3f m_pivot{0.0f, 0.0f, 0.0f};
        Float m_yaw{-90.0f};
        Float m_pitch{-20.0f};
        Float m_fov{60.0f};

        Float m_distance{15.0f};
        Float m_speed{10.0f};
        Float m_look_speed{0.15f};
        Float m_orbit_speed{0.15f};

        Float m_viewport_width{1280.0f};
        Float m_viewport_height{720.0f};

        static constexpr Float kPitchLimit{89.0f};
        static constexpr Float kMinSpeed{1.0f};
        static constexpr Float kMaxSpeed{2000.0f};
        static constexpr Float kPanScale{0.0015f};
        static constexpr Float kZoomScale{0.1f};
        static constexpr Float kMinDistance{0.5f};
    };

    class DODOE_API FlyCameraProvider final : public ICameraProvider {
    public:
        explicit FlyCameraProvider(FlyCamera* camera) : m_camera(camera) {}

        [[nodiscard]] Matrix4f getView() const override;
        [[nodiscard]] Matrix4f getProj() const override;

    private:
        FlyCamera* m_camera{nullptr};
    };

} // namespace dodoe
