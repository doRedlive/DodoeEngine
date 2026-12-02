// do@Redlive

#pragma once

#include "dopch.h"

#include "runtime/core/container/deferred_deletion.h"
#include "runtime/function/render/shader/descriptor_table_manager.h"
#include "runtime/function/render/shader/global_samplers.h"
#include "runtime/function/render/shader/shader_library.h"
#include "runtime/function/render/texture/texture_manager.h"
#include "runtime/function/render/render_service/render_target_system.h"
#include "runtime/function/render/render_service/binding_resource_cache.h"
#include "runtime/function/render/render_service/render_resource_service.h"
#include "runtime/function/render/material/material_system.h"
#include "runtime/function/render/mesh_draw/mesh_pass_registry.h"
#include "runtime/function/graphics/gfx_context.h"

namespace dodoe {

    struct SharedRenderServiceCreateInfo {
        GfxContext* gfx_context{nullptr};
    };

    class SharedRenderService : public Managed<SharedRenderService, SharedRenderServiceCreateInfo> {
        friend class Managed<SharedRenderService, SharedRenderServiceCreateInfo>;

        GfxContext* m_gfx_context{nullptr};
        Scope<RenderResourceService> m_resource_service{nullptr};
        Scope<DescriptorTableManager> m_descriptor_table{nullptr};
        Scope<TextureManager> m_texture_manager{nullptr};
        Scope<DeferredDeletionQueue> m_deletion_queue{nullptr};
        Scope<ShaderLibrary> m_shader_library{nullptr};
        Scope<RenderTargetSystem> m_render_target_system{nullptr};
        Scope<BindingResourceCache> m_binding_resource_cache{nullptr};
        Scope<MaterialSystem> m_material_system{nullptr};
        Scope<MeshPassRegistry> m_mesh_pass_registry{nullptr};

    public:

        [[nodiscard]] GfxContext* getGfxContext() const { return m_gfx_context; }
        [[nodiscard]] RenderResourceService* getResourceService() const { return m_resource_service.get(); }
        [[nodiscard]] DescriptorTableManager* getDescriptorTable() const { return m_descriptor_table.get(); }
        [[nodiscard]] TextureManager* getTextureManager() const { return m_texture_manager.get(); }
        [[nodiscard]] DeferredDeletionQueue* getDeletionQueue() const { return m_deletion_queue.get(); }
        [[nodiscard]] ShaderLibrary* getShaderLibrary() const { return m_shader_library.get(); }
        [[nodiscard]] GfxPipelineCache* getPipelineCache() const { return m_gfx_context ? m_gfx_context->getPipelineCache() : nullptr; }
        [[nodiscard]] RenderTargetSystem* getRenderTargetSystem() const { return m_render_target_system.get(); }
        [[nodiscard]] BindingResourceCache* getBindingResourceCache() const { return m_binding_resource_cache.get(); }
        [[nodiscard]] MaterialSystem* getMaterialSystem() const { return m_material_system.get(); }
        [[nodiscard]] MeshPassRegistry* getMeshPassRegistry() const { return m_mesh_pass_registry.get(); }
        [[nodiscard]] GfxTextureHandle resolveTextureBySlot(UInt32 slot) const;
        void processDeferredDeletions(UInt64 last_completed_frame);

    private:
        Bool initialize(const SharedRenderServiceCreateInfo& info);
        void shutdown();
    };

} // dodoe
