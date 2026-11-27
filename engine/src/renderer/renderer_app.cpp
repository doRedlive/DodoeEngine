// do@Redlive

#include "runtime/core/application.h"
#include "runtime/function/render/render_settings.h"

#include "runtime/service/reference/render_reference_layer.h"

namespace cutie {

    class RendererApp final : public dodoe::Application {
    public:
        explicit RendererApp(const dodoe::ApplicationSpecification& spec)
            : dodoe::Application(spec) {
                m_context->getLayerStack().pushLayer(DODOE_NEW(dodoe::RenderReferenceLayer, dodoe::AllocCategory::Object, "Renderer"));
        }

        ~RendererApp() override = default;
    };

} // cutie

namespace dodoe {

    Application* CreateApplication(ApplicationCommandLineArgs cli_args) {
        ApplicationSpecification renderer_spec;
        renderer_spec.name = "DodoeRenderer";
        renderer_spec.app_mode = dodoe::AppMode::Sandbox;
        renderer_spec.engine_mode = dodoe::EngineMode::TwoD;
        renderer_spec.window_resizeable = true;
        renderer_spec.width = 1600;
        renderer_spec.height = 900;
        renderer_spec.render_settings.api = RenderBackendApiType::D3D12;
        renderer_spec.render_settings.pipeline = RenderingPipelineType::Deferred;
        renderer_spec.render_settings.enable_baseline_renderer = true;
        renderer_spec.cli_args = cli_args;

        return new cutie::RendererApp(renderer_spec);
    }

} // dodoe
