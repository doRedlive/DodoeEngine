// do@Redlive

#include "lit_mesh_processor.h"

#include "mesh_draw_types.h"
#include "mesh_draw_list.h"
#include "runtime/core/math/math.h"
#include "../render_scene/primitive_render_object.h"
#include "../material/material_system.h"
#include "runtime/function/graphics/gfx_context.h"
#include "runtime/function/render/render_settings.h"
#include "runtime/function/render/render_service/binding_layout_cache.h"
#include "runtime/function/render/render_service/binding_set_cache.h"
#include "runtime/function/render/shader/shader_parameter.h"
#include "runtime/function/render/shader/descriptor_table_manager.h"

namespace dodoe {
    namespace {
        constexpr UInt32 kVolatileConstantBufferVersions = 4096;

        GfxGraphicsPipelineDesc MakeLitPipelineDesc(const MeshPassPipelineContext& context,
                                                    const GfxBindingLayoutHandle& global_binding_layout,
                                                    const GfxBindingLayoutHandle& view_binding_layout,
                                                    const GfxBindingLayoutHandle& primitive_binding_layout,
                                                    const GfxBindingLayoutHandle& sampler_binding_layout) {
        auto pipeline_desc = GfxGraphicsPipelineDesc()
            .setVertexShader(context.vertex_shader)
            .setPixelShader(context.pixel_shader)
            .setInputLayout(context.input_layout)
            .addBindingLayout(global_binding_layout)
            .addBindingLayout(view_binding_layout)
            .setPrimType(GfxPrimitiveType::TriangleList);
        if (context.pass_binding_layout) {
            pipeline_desc.addBindingLayout(context.pass_binding_layout);
        }
        if (RenderSettings::IsBindlessActive()) {
            pipeline_desc.addBindingLayout(sampler_binding_layout);
        } else if (context.binding_layout_cache) {
            auto material_layout = context.binding_layout_cache->getOrCreate(
                GfxBindingLayoutDesc()
                    .setVisibility(GfxShaderType::Pixel)
                    .setRegisterSpaceIsDescriptorSet(true)
                    .setRegisterSpace(static_cast<UInt32>(ShaderParameterSet::Material))
                    .addItem(GfxBindingLayoutItem::Sampler(1))
                    .addItem(GfxBindingLayoutItem::Texture_SRV(2))
                    .addItem(GfxBindingLayoutItem::Texture_SRV(3)));
            pipeline_desc.addBindingLayout(material_layout);
        }
        pipeline_desc.addBindingLayout(primitive_binding_layout);
            if (RenderSettings::IsBindlessActive() && context.descriptor_table &&
                context.descriptor_table->getDescriptorTable()) {
                pipeline_desc.addBindingLayout(context.descriptor_table->getDescriptorTable()->getLayout());
            }
            return pipeline_desc;
        }
    }

    GfxGraphicsPipelineDesc LitMeshProcessor::buildPipelineDescription(
        const MeshPassPipelineContext& context) const {
        auto pipeline_desc = MakeLitPipelineDesc(context, m_global_binding_layout,
            m_view_binding_layout, m_primitive_binding_layout, m_sampler_binding_layout);
        GfxDepthStencilState depth_stencil_state;
        GfxRasterState raster_state;
        raster_state.setFrontCounterClockwise(true);
        GfxRenderState render_state;
        render_state.setRasterState(raster_state);
        if (getMeshPassType() == MeshPassType::Transparent) {
            depth_stencil_state.disableDepthTest().disableDepthWrite().disableStencil();
            GfxBlendState blend_state;
            GfxBlendState::RenderTarget blend_target;
            blend_target.enableBlend()
                .setSrcBlend(GfxBlendFactor::SrcAlpha)
                .setDestBlend(GfxBlendFactor::OneMinusSrcAlpha)
                .setSrcBlendAlpha(GfxBlendFactor::One)
                .setDestBlendAlpha(GfxBlendFactor::OneMinusSrcAlpha);
            blend_state.setRenderTarget(0, blend_target);
            render_state.setDepthStencilState(depth_stencil_state).setBlendState(blend_state);
        } else {
            depth_stencil_state.enableDepthTest().enableDepthWrite().setDepthFunc(GfxComparisonFunc::Less).disableStencil();
            render_state.setDepthStencilState(depth_stencil_state);
        }
        pipeline_desc.setRenderState(render_state);
        return pipeline_desc;
    }

    LitMeshProcessor::LitMeshProcessor(const MeshPassType pass_type,
                                       GfxBindingSetHandle descriptor_binding_set,
                                       BindingLayoutCache& binding_layout_cache,
                                       BindingSetCache& binding_set_cache)
        : MeshPassProcessor(pass_type),
          m_descriptor_binding_set(std::move(descriptor_binding_set)) {
        m_sampler = GDrawCommandList.createSampler(GfxSamplerDesc());
        m_global_binding_layout = binding_layout_cache.getOrCreate(
            GfxBindingLayoutDesc()
                .setVisibility(GfxShaderType::All)
                .setRegisterSpaceIsDescriptorSet(true)
                .setRegisterSpace(static_cast<UInt32>(ShaderParameterSet::Global))
                .addItem(GfxBindingLayoutItem::VolatileConstantBuffer(shader_bindings::kGlobalBindingConstants)));
        m_view_binding_layout = binding_layout_cache.getOrCreate(
            GfxBindingLayoutDesc()
                .setVisibility(GfxShaderType::All)
                .setRegisterSpaceIsDescriptorSet(true)
                .setRegisterSpace(static_cast<UInt32>(ShaderParameterSet::View))
                .addItem(GfxBindingLayoutItem::VolatileConstantBuffer(shader_bindings::kViewBindingConstants))
                .addItem(GfxBindingLayoutItem::StructuredBuffer_SRV(shader_bindings::kViewBindingSkinning)));
        m_primitive_binding_layout = binding_layout_cache.getOrCreate(
            GfxBindingLayoutDesc()
                .setVisibility(GfxShaderType::All)
                .setRegisterSpaceIsDescriptorSet(true)
                .setRegisterSpace(static_cast<UInt32>(ShaderParameterSet::Primitive))
                .addItem(GfxBindingLayoutItem::VolatileConstantBuffer(shader_bindings::kPrimitiveBindingConstants)));
        m_sampler_binding_layout = binding_layout_cache.getOrCreate(
            GfxBindingLayoutDesc()
                .setVisibility(GfxShaderType::All)
                .setRegisterSpaceIsDescriptorSet(true)
                .setRegisterSpace(static_cast<UInt32>(ShaderParameterSet::Material))
                .addItem(GfxBindingLayoutItem::Sampler(shader_bindings::kMaterialBindingSampler)));
        m_global_constant_buffer = GDrawCommandList.createBuffer(
            GfxBufferDesc()
                .setByteSize(static_cast<UInt32>(sizeof(GlobalMeshShaderData)))
                .setIsConstantBuffer(true)
                .setIsVolatile(true)
                .setMaxVersions(kVolatileConstantBufferVersions)
                .setDebugName("LitMeshProcessor Global ConstantBuffer"));
        m_view_constant_buffer = GDrawCommandList.createBuffer(
            GfxBufferDesc()
                .setByteSize(static_cast<UInt32>(sizeof(ViewMeshShaderData)))
                .setIsConstantBuffer(true)
                .setIsVolatile(true)
                .setMaxVersions(kVolatileConstantBufferVersions)
                .setDebugName("LitMeshProcessor View ConstantBuffer"));
        m_skinning_buffer = GDrawCommandList.createBuffer(
            GfxBufferDesc()
                .setByteSize(256 * static_cast<UInt32>(sizeof(Matrix4f)))
                .setStructStride(sizeof(Matrix4f))
                .enableAutomaticStateTracking(GfxResourceStates::ShaderResource)
                .setDebugName("LitMeshProcessor Skinning Placeholder"));
        m_binding_set_cache = &binding_set_cache;
        m_view_layout_generation = binding_layout_cache.getLayoutGeneration(m_view_binding_layout);
        m_primitive_constant_buffer = GDrawCommandList.createBuffer(
            GfxBufferDesc()
                .setByteSize(static_cast<UInt32>(sizeof(PrimitiveMeshDrawShaderData)))
                .setIsConstantBuffer(true)
                .setIsVolatile(true)
                .setMaxVersions(kVolatileConstantBufferVersions)
                .setDebugName("LitMeshProcessor Primitive ConstantBuffer"));
        m_global_binding_set = binding_set_cache.getOrCreate(
            GDrawCommandList,
            GfxLogicalBindingSetDesc()
                .addItem(GfxLogicalBindingItem::ConstantBuffer(shader_bindings::kGlobalBindingConstants, m_global_constant_buffer)),
            m_global_binding_layout,
            binding_layout_cache.getLayoutGeneration(m_global_binding_layout));
        m_view_binding_set = binding_set_cache.getOrCreate(
            GDrawCommandList,
            GfxLogicalBindingSetDesc()
                .addItem(GfxLogicalBindingItem::ConstantBuffer(shader_bindings::kViewBindingConstants, m_view_constant_buffer))
                .addItem(GfxLogicalBindingItem::StructuredBuffer_SRV(shader_bindings::kViewBindingSkinning, m_skinning_buffer)),
            m_view_binding_layout,
            binding_layout_cache.getLayoutGeneration(m_view_binding_layout));
        m_primitive_binding_set = binding_set_cache.getOrCreate(
            GDrawCommandList,
            GfxLogicalBindingSetDesc()
                .addItem(GfxLogicalBindingItem::ConstantBuffer(shader_bindings::kPrimitiveBindingConstants, m_primitive_constant_buffer)),
            m_primitive_binding_layout,
            binding_layout_cache.getLayoutGeneration(m_primitive_binding_layout));
        m_sampler_binding_set = binding_set_cache.getOrCreate(
            GDrawCommandList,
            GfxLogicalBindingSetDesc()
                .addItem(GfxLogicalBindingItem::Sampler(shader_bindings::kMaterialBindingSampler, m_sampler)),
            m_sampler_binding_layout,
            binding_layout_cache.getLayoutGeneration(m_sampler_binding_layout));
    }

    void LitMeshProcessor::reset() {
        m_global_constant_buffer = nullptr;
        m_view_constant_buffer = nullptr;
        m_primitive_constant_buffer = nullptr;
        m_skinning_buffer = nullptr;
        m_binding_set_cache = nullptr;
        m_global_binding_set = nullptr;
        m_view_binding_set = nullptr;
        m_primitive_binding_set = nullptr;
        m_sampler_binding_set = nullptr;
        m_global_binding_layout = nullptr;
        m_view_binding_layout = nullptr;
        m_primitive_binding_layout = nullptr;
        m_sampler_binding_layout = nullptr;
        m_sampler = nullptr;
    }

    void LitMeshProcessor::setSkinningBuffer(const GfxBufferHandle& buffer) {
        if (!buffer || buffer.get() == m_skinning_buffer.get() || !m_binding_set_cache) {
            return;
        }
        m_skinning_buffer = buffer;
        m_view_binding_set = m_binding_set_cache->getOrCreate(
            GDrawCommandList,
            GfxLogicalBindingSetDesc()
                .addItem(GfxLogicalBindingItem::ConstantBuffer(shader_bindings::kViewBindingConstants, m_view_constant_buffer))
                .addItem(GfxLogicalBindingItem::StructuredBuffer_SRV(shader_bindings::kViewBindingSkinning, m_skinning_buffer)),
            m_view_binding_layout,
            m_view_layout_generation);
    }

    Bool LitMeshProcessor::shouldDrawPrimitive(const PrimitiveSceneInfo& primitive) const {
        return primitive.isVisible();
    }

    Bool LitMeshProcessor::setupMeshDrawCommand(
        const MeshBatch& batch,
        const MeshBatchElement&,
        MeshDrawCommand& command,
        PrimitiveMeshDrawShaderData& shader_data) const {
        const auto* material = batch.getMaterialInstance();
        if (!material || !material->gpu_ready) {
            return false;
        }
        const auto& descriptor_indices = material->texture_descriptor_indices;
        shader_data.draw_data.x = descriptor_indices.empty()
            ? 0 : descriptor_indices[0];
        shader_data.draw_data.y = descriptor_indices.size() > 1
            ? descriptor_indices[1] : -1;
        shader_data.draw_data.z = descriptor_indices.size() > 1 
            ? 1 : 0;
        shader_data.draw_data.w = descriptor_indices.size() > 2
            ? static_cast<Int32>(descriptor_indices[2]) : -1;
        shader_data.material_data = Vector4f(material->metallic, material->roughness, material->ao, 0.0f);
        shader_data.emissive_data = Vector4f(
            material->emissive.x, material->emissive.y, material->emissive.z,
            descriptor_indices.size() > 3
                ? static_cast<Float>(descriptor_indices[3]) + 1.0f : 0.0f);
        command.setBindingSet(ShaderParameterSet::Global, m_global_binding_set);
        command.setBindingSet(ShaderParameterSet::View, m_view_binding_set);
        command.setBindingSet(ShaderParameterSet::Primitive, m_primitive_binding_set);
        if (RenderSettings::IsBindlessActive()) {
            command.setBindingSet(ShaderParameterSet::Material, m_sampler_binding_set);
            command.setBindingSet(ShaderParameterSet::Bindless, m_descriptor_binding_set);
        } else {
            command.setBindingSet(ShaderParameterSet::Material, material->texture_binding_set);
        }
        return true;
    }

} // namespace dodoe
