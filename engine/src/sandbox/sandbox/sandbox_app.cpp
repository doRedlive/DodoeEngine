// do@Redlive

#include "sandbox_layer.h"

#include "runtime/core/application.h"
#include "runtime/core/context/system_context.h"
#include "runtime/function/render/render_settings.h"

#include "runtime/service/camera/fly_camera_layer.h"
#include "runtime/service/reference/render_reference_layer.h"

namespace sandbox {

    class SandboxApp final : public dodoe::Application {
    public:
        explicit SandboxApp(const dodoe::ApplicationSpecification& spec)
            : dodoe::Application(spec) {
                if (getAppMode() == dodoe::AppMode::Sandbox) {
                    m_context->getLayerStack().pushLayer(DODOE_NEW(SandboxLayer, dodoe::AllocCategory::Object, "Sandbox"));
                }
                m_context->getLayerStack().pushLayer(DODOE_NEW(dodoe::FlyCameraLayer, dodoe::AllocCategory::Object, "FlyCamera"));

                if (dodoe::RenderSettings::IsEnableBaselineRender() ||
                    specification().render_settings.enable_baseline_renderer) {
                    m_context->getLayerStack().pushLayer(DODOE_NEW(dodoe::RenderReferenceLayer, dodoe::AllocCategory::Object, "RenderDebug"));
                }
        }

        ~SandboxApp() override = default;
    };

} // sandbox

namespace dodoe {

    Application* CreateApplication(ApplicationCommandLineArgs cli_args) {
        ApplicationSpecification sandbox_spec;
        sandbox_spec.name = "DodoeSandbox";
        sandbox_spec.app_mode = dodoe::AppMode::Sandbox;
        sandbox_spec.engine_mode = dodoe::EngineMode::TwoD;
        sandbox_spec.window_resizeable = true;
        sandbox_spec.width = 1600;
        sandbox_spec.height = 900;
        sandbox_spec.render_settings.api = RenderBackendApiType::D3D12;
        sandbox_spec.render_settings.pipeline = RenderingPipelineType::Deferred;
        sandbox_spec.render_settings.enable_baseline_renderer = false;
        sandbox_spec.cli_args = cli_args;

        return new sandbox::SandboxApp(sandbox_spec);
    }

} // dodoe
