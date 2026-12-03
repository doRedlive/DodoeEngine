#include "baseline_ui_pass.h"

#include "runtime/service/reference/baseline_shaders.h"
#include "runtime/function/render/render_frame/frame_telemetry.h"
#include "runtime/function/render/render_scene/render_scene.h"
#include "runtime/function/render/render_scene/sprite_scene_info.h"
#include "runtime/function/render/render_service/binding_resource_cache.h"
#include "runtime/function/render/render_service/shared_render_service.h"
#include "runtime/function/render/shader/shader_library.h"
#include "runtime/function/render/shader/shader_parameter.h"
#include "runtime/function/render/texture/texture.h"
#include "runtime/core/math/math.h"

namespace dodoe {

    Bool BaselineUIPass::initialize(const BaselinePassContext& context) {
        m_device = context.device;
        m_command_list = context.command_list;
        m_shader_library = context.shader_library;
        m_shared_render_service = context.shared_render_service;
        m_sampler = context.sampler;
        if (!m_device || !m_shader_library || !m_shared_render_service) {
            DO_ERROR("BaselineUIPass: required render services are unavailable");
            return false;
        }

        GfxBindingLayoutDesc view_layout;
        view_layout.setVisibility(GfxShaderType::Vertex)
            .setRegisterSpaceIsDescriptorSet(true)
            .setRegisterSpace(static_cast<UInt32>(ShaderParameterSet::View))
            .addItem(GfxBindingLayoutItem::ConstantBuffer(0));
        m_view_binding_layout = m_device->createBindingLayout(view_layout);

        GfxBindingLayoutDesc material_layout;
        material_layout.setVisibility(GfxShaderType::Pixel)
            .setRegisterSpaceIsDescriptorSet(true)
            .setRegisterSpace(static_cast<UInt32>(ShaderParameterSet::Material))
            .addItem(GfxBindingLayoutItem::Texture_SRV(2))
            .addItem(GfxBindingLayoutItem::Sampler(1));
        m_material_binding_layout = m_device->createBindingLayout(material_layout);

        auto* binding_cache = m_shared_render_service->getBindingResourceCache();
        if (!binding_cache) {
            DO_ERROR("BaselineUIPass: binding resource cache is unavailable");
            return false;
        }
        const DynamicArray<GfxVertexAttributeDesc> attributes = {
            GfxVertexAttributeDesc().setName("POSITION").setFormat(GfxFormat::RGB32_FLOAT)
                .setOffset(0).setElementStride(sizeof(QuadVertex)),
            GfxVertexAttributeDesc().setName("TEXCOORD").setFormat(GfxFormat::RG32_FLOAT)
                .setOffset(sizeof(Vector3f)).setElementStride(sizeof(QuadVertex)),
            GfxVertexAttributeDesc().setName("COLOR").setFormat(GfxFormat::RGBA8_UNORM)
                .setOffset(sizeof(Vector3f) + sizeof(Vector2f)).setElementStride(sizeof(QuadVertex)),
            GfxVertexAttributeDesc().setName("TEXINDEX").setFormat(GfxFormat::R32_UINT)
                .setOffset(sizeof(Vector3f) + sizeof(Vector2f) + sizeof(UInt32)).setElementStride(sizeof(QuadVertex)),
            GfxVertexAttributeDesc().setName("TEXCOORD1").setFormat(GfxFormat::RGBA32_FLOAT)
                .setBufferIndex(1).setOffset(offsetof(UIInstance, position)).setElementStride(sizeof(UIInstance)).setIsInstanced(true),
            GfxVertexAttributeDesc().setName("TEXCOORD2").setFormat(GfxFormat::RGBA32_FLOAT)
                .setBufferIndex(1).setOffset(offsetof(UIInstance, uv_min)).setElementStride(sizeof(UIInstance)).setIsInstanced(true),
            GfxVertexAttributeDesc().setName("TEXCOORD3").setFormat(GfxFormat::RGBA32_FLOAT)
                .setBufferIndex(1).setOffset(offsetof(UIInstance, color)).setElementStride(sizeof(UIInstance)).setIsInstanced(true),
            GfxVertexAttributeDesc().setName("TEXCOORD4").setFormat(GfxFormat::RGBA32_FLOAT)
                .setBufferIndex(1).setOffset(offsetof(UIInstance, clip_rect)).setElementStride(sizeof(UIInstance)).setIsInstanced(true),
        };
        m_input_layout = binding_cache->getOrCreate(
            attributes, baseline::FindShader(m_shader_library, "UIVS"));

        GfxBufferDesc instance_desc;
        instance_desc.setByteSize(sizeof(UIInstance) * 256)
            .setIsVertexBuffer(true)
            .enableAutomaticStateTracking(GfxResourceStates::CopyDest)
            .setDebugName("BaselineUIInstances");
        m_instance_buffer = m_device->createBuffer(instance_desc);
        m_instance_capacity = 256;

        GfxBufferDesc vp_desc;
        vp_desc.setByteSize(sizeof(Matrix4f))
            .setIsConstantBuffer(true)
            .enableAutomaticStateTracking(GfxResourceStates::CopyDest)
            .setDebugName("BaselineUIVP");
        m_vp_buffer = m_device->createBuffer(vp_desc);

        GfxBufferDesc quad_vertex_desc;
        quad_vertex_desc.setByteSize(sizeof(kQuadVertices))
            .setIsVertexBuffer(true)
            .enableAutomaticStateTracking(GfxResourceStates::CopyDest)
            .setDebugName("BaselineUIQuadVB");
        m_quad_vertex_buffer = m_device->createBuffer(quad_vertex_desc);

        GfxBufferDesc quad_index_desc;
        quad_index_desc.setByteSize(sizeof(kQuadIndices))
            .setIsIndexBuffer(true)
            .enableAutomaticStateTracking(GfxResourceStates::CopyDest)
            .setDebugName("BaselineUIQuadIB");
        m_quad_index_buffer = m_device->createBuffer(quad_index_desc);
        return m_view_binding_layout && m_material_binding_layout && m_input_layout &&
               m_instance_buffer && m_vp_buffer && m_quad_vertex_buffer && m_quad_index_buffer;
    }

    void BaselineUIPass::shutdown() {
        m_pipeline = nullptr;
        m_view_binding_layout = nullptr;
        m_material_binding_layout = nullptr;
        m_input_layout = nullptr;
        m_instance_buffer = nullptr;
        m_vp_buffer = nullptr;
        m_quad_vertex_buffer = nullptr;
        m_quad_index_buffer = nullptr;
        m_instance_capacity = 0;
        m_quad_buffers_initialized = false;
        m_sampler = nullptr;
        m_shader_library = nullptr;
        m_shared_render_service = nullptr;
        m_command_list = nullptr;
        m_device = nullptr;
    }

    void BaselineUIPass::ensurePipeline(const cutie::FramebufferInfo& framebuffer_info) {
        if (m_pipeline || !m_device || !m_shader_library) return;

        const auto vertex_shader = baseline::FindShader(m_shader_library, "UIVS");
        const auto pixel_shader = baseline::FindShader(m_shader_library, "UIPSArray");
        if (!vertex_shader || !pixel_shader) {
            DO_ERROR("BaselineUIPass: UI shaders are unavailable");
            return;
        }

        GfxGraphicsPipelineDesc pipeline_desc;
        pipeline_desc.setPrimType(GfxPrimitiveType::TriangleList)
            .setVertexShader(vertex_shader.Get())
            .setPixelShader(pixel_shader.Get())
            .setInputLayout(m_input_layout.Get())
            .addBindingLayout(m_view_binding_layout.Get())
            .addBindingLayout(m_material_binding_layout.Get());

        GfxDepthStencilState depth_stencil;
        depth_stencil.disableDepthTest().disableDepthWrite().disableStencil();
        GfxRasterState raster;
        raster.setCullNone();
        GfxBlendState blend;
        GfxBlendState::RenderTarget blend_target;
        blend_target.enableBlend()
            .setSrcBlend(GfxBlendFactor::SrcAlpha)
            .setDestBlend(GfxBlendFactor::OneMinusSrcAlpha)
            .setSrcBlendAlpha(GfxBlendFactor::One)
            .setDestBlendAlpha(GfxBlendFactor::OneMinusSrcAlpha);
        blend.setRenderTarget(0, blend_target);
        GfxRenderState render_state;
        render_state.setDepthStencilState(depth_stencil).setRasterState(raster).setBlendState(blend);
        pipeline_desc.setRenderState(render_state);

        m_pipeline = m_device->createGraphicsPipeline(pipeline_desc, framebuffer_info);
        if (!m_pipeline) DO_ERROR("BaselineUIPass: failed to create UI graphics pipeline");
    }

    void BaselineUIPass::ensureInstanceCapacity(const UInt32 instance_count) {
        if (instance_count <= m_instance_capacity) return;
        UInt32 capacity = m_instance_capacity > 0 ? m_instance_capacity : 256;
        while (capacity < instance_count) capacity *= 2;

        GfxBufferDesc desc;
        desc.setByteSize(static_cast<UInt64>(capacity) * sizeof(UIInstance))
            .setIsVertexBuffer(true)
            .enableAutomaticStateTracking(GfxResourceStates::CopyDest)
            .setDebugName("BaselineUIInstances");
        m_instance_buffer = m_device->createBuffer(desc);
        m_instance_capacity = capacity;
    }

    void BaselineUIPass::render(RenderScene& scene, cutie::IFramebuffer* framebuffer, const Vector2i& extent) {
        if (!framebuffer || !m_pipeline || !m_shared_render_service) return;
        const auto& ui_infos = scene.getUISceneInfo();
        if (ui_infos.empty()) return;

        m_command_list->beginMarker("Baseline.UI");
        DynamicArray<UIInstance> instances;
        DynamicArray<UInt32> texture_slots;
        instances.reserve(ui_infos.size());
        texture_slots.reserve(ui_infos.size());
        for (const UISceneInfo& info : ui_infos) {
            UIInstance instance = info.toInstance();
            texture_slots.push_back(instance.atlas_index);
            instance.atlas_index = 0;
            instances.push_back(instance);
        }
        ensureInstanceCapacity(static_cast<UInt32>(instances.size()));

        Matrix4f projection = Math::OrthoRH_ZO(
            0.0f, static_cast<Float>(extent.x), static_cast<Float>(extent.y), 0.0f, 0.0f, 1.0f);

        m_command_list->setBufferState(m_instance_buffer.Get(), GfxResourceStates::CopyDest);
        m_command_list->setBufferState(m_vp_buffer.Get(), GfxResourceStates::CopyDest);
        if (!m_quad_buffers_initialized) {
            m_command_list->setBufferState(m_quad_vertex_buffer.Get(), GfxResourceStates::CopyDest);
            m_command_list->setBufferState(m_quad_index_buffer.Get(), GfxResourceStates::CopyDest);
        }
        RenderFrameCounters::Self().addBarrier();
        m_command_list->commitBarriers();
        m_command_list->writeBuffer(m_instance_buffer.Get(), instances.data(), instances.size() * sizeof(UIInstance));
        m_command_list->writeBuffer(m_vp_buffer.Get(), &projection, sizeof(projection));
        if (!m_quad_buffers_initialized) {
            m_command_list->writeBuffer(m_quad_vertex_buffer.Get(), kQuadVertices, sizeof(kQuadVertices));
            m_command_list->writeBuffer(m_quad_index_buffer.Get(), kQuadIndices, sizeof(kQuadIndices));
            m_quad_buffers_initialized = true;
        }

        m_command_list->setBufferState(m_instance_buffer.Get(), GfxResourceStates::VertexBuffer);
        m_command_list->setBufferState(m_vp_buffer.Get(), GfxResourceStates::ConstantBuffer);
        m_command_list->setBufferState(m_quad_vertex_buffer.Get(), GfxResourceStates::VertexBuffer);
        m_command_list->setBufferState(m_quad_index_buffer.Get(), GfxResourceStates::IndexBuffer);
        RenderFrameCounters::Self().addBarrier();
        m_command_list->commitBarriers();

        GfxViewportState viewport_state;
        viewport_state.addViewportAndScissorRect(GfxViewport(
            0.0f, static_cast<Float>(extent.x), 0.0f, static_cast<Float>(extent.y), 0.0f, 1.0f));
        Size_t start = 0;
        while (start < instances.size()) {
            Size_t end = start + 1;
            while (end < instances.size() && texture_slots[end] == texture_slots[start]) ++end;

            const auto texture = m_shared_render_service->resolveTextureBySlot(texture_slots[start]);
            if (!texture || !texture->isGpuReady()) {
                start = end;
                continue;
            }

            auto view_set = m_device->createBindingSet(
                GfxBindingSetDesc().addItem(GfxBindingSetItem::ConstantBuffer(0, m_vp_buffer.Get())),
                m_view_binding_layout.Get());
            auto material_set = m_device->createBindingSet(
                GfxBindingSetDesc()
                    .addItem(GfxBindingSetItem::Texture_SRV(2, texture->getRHIHandle().Get()))
                    .addItem(GfxBindingSetItem::Sampler(1, m_sampler.Get())),
                m_material_binding_layout.Get());
            if (!view_set || !material_set) {
                start = end;
                continue;
            }

            GfxGraphicsState graphics_state;
            graphics_state.setPipeline(m_pipeline.Get());
            graphics_state.setFramebuffer(framebuffer);
            graphics_state.setViewport(viewport_state);
            graphics_state.addBindingSet(view_set.Get());
            graphics_state.addBindingSet(material_set.Get());
            graphics_state.addVertexBuffer(
                GfxVertexBufferBinding().setBuffer(m_quad_vertex_buffer.Get()).setSlot(0).setOffset(0));
            graphics_state.addVertexBuffer(
                GfxVertexBufferBinding().setBuffer(m_instance_buffer.Get()).setSlot(1).setOffset(0));
            graphics_state.setIndexBuffer(GfxIndexBufferBinding()
                .setBuffer(m_quad_index_buffer.Get()).setFormat(GfxFormat::R16_UINT).setOffset(0));

            m_command_list->setGraphicsState(graphics_state);
            RenderFrameCounters::Self().addDrawCall(1);
            m_command_list->drawIndexed(GfxDrawArguments()
                .setVertexCount(6)
                .setInstanceCount(static_cast<UInt32>(end - start))
                .setStartInstanceLocation(static_cast<UInt32>(start)));
            start = end;
        }
        m_command_list->endMarker();
    }

} // namespace dodoe
