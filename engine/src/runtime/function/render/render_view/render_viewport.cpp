// do@Redlive

#include "render_viewport.h"

#include "runtime/core/math/math.h"
#include "runtime/function/render/render_settings.h"
#include "runtime/function/render/render_view/render_view.h"
#include "runtime/function/render/render_scene/render_scene.h"
#include "runtime/function/render/render_view/taa_view_extension.h"
#include "runtime/service/reference/baseline_common.h"

namespace dodoe {

    namespace {
        constexpr Identifier MakeIdentifier(const char* str) {
            UInt32 hash = 2166136261u;
            for (; *str != '\0'; ++str) {
                hash = (hash ^ static_cast<UInt32>(static_cast<unsigned char>(*str))) * 16777619u;
            }
            return hash;
        }

        constexpr UInt32 kTaaJitterPhaseCount = 8;

        Float HaltonSequence(UInt32 index, UInt32 base) {
            Float f = 1.0f;
            Float r = 0.0f;
            while (index > 0) {
                f /= static_cast<Float>(base);
                r += f * static_cast<Float>(index % base);
                index /= base;
            }
            return r;
        }
    }

    RenderViewport::RenderViewport(Vector2f logical, Vector2i window, Vector2i pixel) {
        m_logical_size = Math::Max(Vector2f(1.0f, 1.0f), logical);
        m_window_size  = Math::Max(Vector2i(1, 1), window);
        m_pixel_size   = Math::Max(Vector2i(1, 1), pixel);
        m_viewport_size = Vector2f(static_cast<float>(m_pixel_size.x), static_cast<float>(m_pixel_size.y));

        const auto metrics = computeLetterboxMetrics(m_pixel_size, m_logical_size);
        m_viewport = metrics.viewport;
        m_geometry_dirty = true;
    }

    void RenderViewport::resize(Vector2i window_size, Vector2i pixel_size) {
        const Vector2i clamped_window = Math::Max(Vector2i(1, 1), window_size);
        const Vector2i clamped_pixel  = Math::Max(Vector2i(1, 1), pixel_size);

        if (clamped_window.x != m_window_size.x || clamped_window.y != m_window_size.y) {
            setWindowSize(clamped_window);
        }
        if (clamped_pixel.x != m_pixel_size.x || clamped_pixel.y != m_pixel_size.y) {
            setPixelSize(clamped_pixel);
        }

        if (m_geometry_dirty) {
            const auto metrics = computeLetterboxMetrics(m_pixel_size, m_logical_size);
            m_viewport = metrics.viewport;
        }
    }

    void RenderViewport::setLogicalSize(const Vector2f& logical) {
        const Vector2f clamped = Math::Max(Vector2f(1.0f, 1.0f), logical);
        if (clamped.x == m_logical_size.x && clamped.y == m_logical_size.y) {
            return;
        }

        m_logical_size = clamped;
        m_geometry_dirty = true;

        const auto metrics = computeLetterboxMetrics(m_pixel_size, m_logical_size);
        m_viewport = metrics.viewport;
    }

    void RenderViewport::setWindowSize(const Vector2i& window) {
        const Vector2i clamped = Math::Max(Vector2i(1, 1), window);
        if (clamped.x == m_window_size.x && clamped.y == m_window_size.y) {
            return;
        }

        m_window_size = clamped;
        m_geometry_dirty = true;
    }

    void RenderViewport::setPixelSize(const Vector2i& pixel) {
        const Vector2i clamped = Math::Max(Vector2i(1, 1), pixel);
        if (clamped.x == m_pixel_size.x && clamped.y == m_pixel_size.y) {
            return;
        }

        m_pixel_size = clamped;
        m_geometry_dirty = true;
    }

    void RenderViewport::setViewportRect(const Rect& viewport_rect) {
        const Vector2f clamped_size = Math::Max(Vector2f(1.0f, 1.0f), viewport_rect.size);
        const Vector2f window_size_f(
            static_cast<float>((std::max)(1, m_window_size.x)),
            static_cast<float>((std::max)(1, m_window_size.y))
        );
        const Vector2f pixel_size_f(
            static_cast<float>((std::max)(1, m_pixel_size.x)),
            static_cast<float>((std::max)(1, m_pixel_size.y))
        );
        const Vector2f pixel_scale(
            pixel_size_f.x / window_size_f.x,
            pixel_size_f.y / window_size_f.y
        );

        Rect pixel_rect{};
        pixel_rect.pos = Vector2f(
            std::floor(viewport_rect.pos.x * pixel_scale.x),
            std::floor(viewport_rect.pos.y * pixel_scale.y)
        );
        pixel_rect.size = Math::Max(
            Vector2f(1.0f, 1.0f),
            Vector2f(
                std::floor(clamped_size.x * pixel_scale.x),
                std::floor(clamped_size.y * pixel_scale.y)
            )
        );

        if (pixel_rect.pos.x == m_viewport.pos.x && pixel_rect.pos.y == m_viewport.pos.y &&
            pixel_rect.size.x == m_viewport.size.x && pixel_rect.size.y == m_viewport.size.y) {
            return;
        }

        m_viewport = pixel_rect;
        m_viewport_size = pixel_rect.size;
        m_geometry_dirty = true;
    }

    RenderViewport::LetterboxMetrics RenderViewport::computeLetterboxMetrics(const Vector2i& pixel_size_i, const Vector2f& logical_size) {
        LetterboxMetrics result{};

        const Vector2f pixel_size(static_cast<float>(pixel_size_i.x), static_cast<float>(pixel_size_i.y));

        if (logical_size.x <= 0.0f || logical_size.y <= 0.0f ||
            pixel_size.x <= 0.0f || pixel_size.y <= 0.0f) {
            result.viewport = Rect(Vector2f(0.0f), Math::Max(Vector2f(1.0f), pixel_size));
            result.scale = 1.0f;
            return result;
        }

        result.scale = std::min(pixel_size.x / logical_size.x, pixel_size.y / logical_size.y);
        result.viewport = Rect(Vector2f(0.0f), pixel_size);
        return result;
    }

    RenderViewFamily RenderViewport::buildViewFamily(const RenderScene& scene, Float time, Float delta,
        const Matrix4f& view_mat, const Matrix4f& proj_mat, Bool show_editor_primitives,
        const Vector4f& background) const {
        RenderViewFamily family{};
        family.setFrameTime(time, delta);

        Matrix4f jittered_proj = proj_mat;
        Matrix4f unjittered_proj = proj_mat;
        Vector2f jitter_ndc{0.0f, 0.0f};
        if (RenderSettings::IsEnableBaselineRender() && RenderSettings::IsReversedZ()) {
            jittered_proj = baseline::MakeReversedZProjection(jittered_proj);
            unjittered_proj = baseline::MakeReversedZProjection(unjittered_proj);
        }
        if (RenderSettings::IsTaaEnabled() && m_viewport_size.x > 0.0f && m_viewport_size.y > 0.0f) {
            const UInt32 sample = (m_jitter_sequence++ % kTaaJitterPhaseCount) + 1;
            const Float jitter_x = HaltonSequence(sample, 2) - 0.5f;
            const Float jitter_y = HaltonSequence(sample, 3) - 0.5f;
            jitter_ndc = Vector2f(2.0f * jitter_x / m_viewport_size.x,
                                  -2.0f * jitter_y / m_viewport_size.y);
            jittered_proj[2][0] += jitter_ndc.x;
            jittered_proj[2][1] += jitter_ndc.y;
        } else {
            m_jitter_sequence = 0;
        }

        auto& view = family.createView(MakeIdentifier("main_view"));
        view.setMatrices(view_mat, jittered_proj);
        view.setJitterData(jitter_ndc, unjittered_proj * view_mat);
        view.setBackground(background);

        auto& taa_extension = view.getOrCreateExtension<TaaViewExtension>();
        taa_extension.jitter_ndc = jitter_ndc;
        taa_extension.unjittered_view_projection = unjittered_proj * view_mat;
        taa_extension.unjittered_valid = true;

        view.setViewportRect(Vector4i(
            static_cast<int>(m_viewport.pos.x),
            static_cast<int>(m_viewport.pos.y),
            static_cast<int>(m_viewport.size.x),
            static_cast<int>(m_viewport.size.y)
        ));
        if (show_editor_primitives) {
            view.enableViewFlag(RenderView::kShowEditorPrimitives);
        }
        return family;
    }

    Vector2f RenderViewport::Window2World(const Vector2f& window_pos, const Matrix4f& view_proj) const {
        if (m_window_size.x <= 0 || m_window_size.y <= 0
            || m_pixel_size.x <= 0 || m_pixel_size.y <= 0
            || m_viewport.size.x <= 0.0f || m_viewport.size.y <= 0.0f) {
            return window_pos;
        }

        const Vector2f pixel_pos{
            window_pos.x * (static_cast<float>(m_pixel_size.x) / static_cast<float>(m_window_size.x)),
            window_pos.y * (static_cast<float>(m_pixel_size.y) / static_cast<float>(m_window_size.y))
        };

        const float normalized_x = (pixel_pos.x - m_viewport.pos.x) / m_viewport.size.x;
        const float normalized_y = (pixel_pos.y - m_viewport.pos.y) / m_viewport.size.y;

        const float logical_y = normalized_y * m_logical_size.y;
        const Vector3f logical_pos{
            normalized_x * m_logical_size.x,
            logical_y,
            0.0f
        };

        const Vector4f clip_pos{
            logical_pos.x / m_logical_size.x * 2.0f - 1.0f,
            logical_pos.y / m_logical_size.y * 2.0f - 1.0f,
            0.0f,
            1.0f
        };
        Vector4f world_pos = Math::Inverse(view_proj) * clip_pos;
        if (std::abs(world_pos.w) > 0.00001f) {
            world_pos /= world_pos.w;
        }
        return Vector2f(world_pos.x, world_pos.y);
    }

} // namespace dodoe
