// do@Redlive

#include "render_pipeline.h"

#include "deferred_renderer.h"
#include "forward_renderer.h"
#include "only_2d_renderer.h"
#include "only_gui_renderer.h"
#include "runtime/function/render/render_settings.h"

namespace dodoe {

    Bool RenderPipeline::initialize(const RendererCreateInfo& info) {
        DO_PROFILE_SCOPE_CATEGORY("RenderPipeline::initialize", "startup");
        m_create_info = info;
        return switchRenderer(RenderSettings::GetRenderingPipelineType());
    }

    Bool RenderPipeline::switchRenderer(const RenderingPipelineType type) {
        if (type == m_active_type && m_active_renderer) {
            return true;
        }
        if (m_create_info.gfx_context) {
            m_create_info.gfx_context->waitForIdle();
        }
        if (m_active_renderer) {
            m_active_renderer->shutdown();
            m_active_renderer.reset();
        }
        m_active_type = RenderingPipelineType::None;

        Scope<BaseRenderer> renderer;
        switch (type) {
        case RenderingPipelineType::Deferred:
            renderer = create_scope<DeferredRenderer>();
            break;
        case RenderingPipelineType::Forward:
            renderer = create_scope<ForwardRenderer>();
            break;
        case RenderingPipelineType::Only2D:
            renderer = create_scope<Only2DRenderer>();
            break;
        case RenderingPipelineType::OnlyGUI:
            renderer = create_scope<OnlyGUIRenderer>();
            break;
        default:
            DO_ASSERT(false, "RenderPipeline unsupported pipeline type");
            return false;
        }
        if (!renderer->initialize(m_create_info)) {
            return false;
        }
        m_active_renderer = std::move(renderer);
        m_active_type = type;
        return true;
    }

    void RenderPipeline::shutdown() {
        if (m_active_renderer) {
            m_active_renderer->shutdown();
            m_active_renderer.reset();
        }
        m_active_type = RenderingPipelineType::None;
    }

    void RenderPipeline::onResize(UInt32 width, UInt32 height) {
        if (m_active_renderer) {
            m_active_renderer->onResize(width, height);
        }
    }

    void RenderPipeline::render(RenderViewFamily& view_family, RenderScene& scene,
        const UInt32 swapchain_image_index, DrawCommandList& out_commands, FrameStagingAllocator* frame_staging_allocator,
        RenderGraphTransientPool* transient_resource_pool) 
    {
        DO_ASSERT(m_active_renderer != nullptr, "RenderPipeline has no active renderer");
        m_active_renderer->render(
            view_family, scene, swapchain_image_index, out_commands,
            frame_staging_allocator, transient_resource_pool);
    }

} // dodoe
