#pragma once

#include "_generated\reflection\active_component.reflection.gen.h"
#include "_generated\reflection\anim2d_clip_asset.reflection.gen.h"
#include "_generated\reflection\animation_drive_mode_component.reflection.gen.h"
#include "_generated\reflection\animator_component.reflection.gen.h"
#include "_generated\reflection\application.reflection.gen.h"
#include "_generated\reflection\audio_listener_component.reflection.gen.h"
#include "_generated\reflection\audio_source_component.reflection.gen.h"
#include "_generated\reflection\bone_attachment_component.reflection.gen.h"
#include "_generated\reflection\box_collider_component.reflection.gen.h"
#include "_generated\reflection\camera_component.reflection.gen.h"
#include "_generated\reflection\capsule_collider_component.reflection.gen.h"
#include "_generated\reflection\circle_renderer_component.reflection.gen.h"
#include "_generated\reflection\collider2d_component.reflection.gen.h"
#include "_generated\reflection\component_res.reflection.gen.h"
#include "_generated\reflection\entity_res.reflection.gen.h"
#include "_generated\reflection\foliage_renderer_component.reflection.gen.h"
#include "_generated\reflection\hierarchy_component.reflection.gen.h"
#include "_generated\reflection\id_component.reflection.gen.h"
#include "_generated\reflection\joint2d_component.reflection.gen.h"
#include "_generated\reflection\light_component.reflection.gen.h"
#include "_generated\reflection\line_renderer_component.reflection.gen.h"
#include "_generated\reflection\material_asset.reflection.gen.h"
#include "_generated\reflection\mesh_renderer_component.reflection.gen.h"
#include "_generated\reflection\prefab_instance_component.reflection.gen.h"
#include "_generated\reflection\rect_renderer_component.reflection.gen.h"
#include "_generated\reflection\render_settings.reflection.gen.h"
#include "_generated\reflection\rigidbody2d_component.reflection.gen.h"
#include "_generated\reflection\rigidbody_component.reflection.gen.h"
#include "_generated\reflection\scene_res.reflection.gen.h"
#include "_generated\reflection\sky_light_component.reflection.gen.h"
#include "_generated\reflection\sphere_collider_component.reflection.gen.h"
#include "_generated\reflection\sprite_renderer_component.reflection.gen.h"
#include "_generated\reflection\tag_component.reflection.gen.h"
#include "_generated\reflection\tile_layer_component.reflection.gen.h"
#include "_generated\reflection\tilemap_component.reflection.gen.h"
#include "_generated\reflection\tileset_asset.reflection.gen.h"
#include "_generated\reflection\transform_component.reflection.gen.h"
#include "_generated\reflection\ui_document_component.reflection.gen.h"

namespace dodoe::TypeFieldReflectionOperator {

inline void RegisterAllReflection() {
    RegisterAllActiveComponentReflection();
    RegisterAllAnim2dClipAssetReflection();
    RegisterAllAnimationDriveModeComponentReflection();
    RegisterAllAnimatorComponentReflection();
    RegisterAllApplicationReflection();
    RegisterAllAudioListenerComponentReflection();
    RegisterAllAudioSourceComponentReflection();
    RegisterAllBoneAttachmentComponentReflection();
    RegisterAllBoxColliderComponentReflection();
    RegisterAllCameraComponentReflection();
    RegisterAllCapsuleColliderComponentReflection();
    RegisterAllCircleRendererComponentReflection();
    RegisterAllCollider2dComponentReflection();
    RegisterAllComponentResReflection();
    RegisterAllEntityResReflection();
    RegisterAllFoliageRendererComponentReflection();
    RegisterAllHierarchyComponentReflection();
    RegisterAllIdComponentReflection();
    RegisterAllJoint2dComponentReflection();
    RegisterAllLightComponentReflection();
    RegisterAllLineRendererComponentReflection();
    RegisterAllMaterialAssetReflection();
    RegisterAllMeshRendererComponentReflection();
    RegisterAllPrefabInstanceComponentReflection();
    RegisterAllRectRendererComponentReflection();
    RegisterAllRenderSettingsReflection();
    RegisterAllRigidbody2dComponentReflection();
    RegisterAllRigidbodyComponentReflection();
    RegisterAllSceneResReflection();
    RegisterAllSkyLightComponentReflection();
    RegisterAllSphereColliderComponentReflection();
    RegisterAllSpriteRendererComponentReflection();
    RegisterAllTagComponentReflection();
    RegisterAllTileLayerComponentReflection();
    RegisterAllTilemapComponentReflection();
    RegisterAllTilesetAssetReflection();
    RegisterAllTransformComponentReflection();
    RegisterAllUiDocumentComponentReflection();
}

} // namespace dodoe::TypeFieldReflectionOperator


