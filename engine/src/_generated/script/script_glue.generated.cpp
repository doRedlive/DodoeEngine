static bool native_AnimationDriveModeComponent_enabled_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<AnimationDriveModeComponent>(uuid)) return c->enabled; return {};
}

static void native_AnimationDriveModeComponent_enabled_set(uint64_t uuid, bool v) {
    if (auto* c = TryGetComponent<AnimationDriveModeComponent>(uuid)) c->enabled = v; else if (TryBufferComponentWrite([uuid, v] { native_AnimationDriveModeComponent_enabled_set(uuid, v); })) {}
}

static int native_AnimatorComponent_controller_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<AnimatorComponent>(uuid)) { if (auto* obj = c->controller.get()) return (int)obj->getInstanceID(); } return 0;
}

static void native_AnimatorComponent_controller_set(uint64_t uuid, int v) {
    if (auto* c = TryGetComponent<AnimatorComponent>(uuid)) {
    if (v == 0) {
        c->controller = {};
        return;
    }
    if (auto* obj = Object::FindObjectFromInstanceID((InstanceID)v)) {
        c->controller = PPtr<AnimatorController>(static_cast<AnimatorController*>(obj));
        return;
    }
    DO_ERROR("AnimatorComponent.controller: invalid object instance id {}", v);
    c->controller = {};
} else if (TryBufferComponentWrite([uuid, v] { native_AnimatorComponent_controller_set(uuid, v); })) {}
}

static float native_AnimatorComponent_speed_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<AnimatorComponent>(uuid)) return c->speed; return {};
}

static void native_AnimatorComponent_speed_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<AnimatorComponent>(uuid)) c->speed = v; else if (TryBufferComponentWrite([uuid, v] { native_AnimatorComponent_speed_set(uuid, v); })) {}
}

static bool native_AnimatorComponent_play_on_awake_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<AnimatorComponent>(uuid)) return c->play_on_awake; return {};
}

static void native_AnimatorComponent_play_on_awake_set(uint64_t uuid, bool v) {
    if (auto* c = TryGetComponent<AnimatorComponent>(uuid)) c->play_on_awake = v; else if (TryBufferComponentWrite([uuid, v] { native_AnimatorComponent_play_on_awake_set(uuid, v); })) {}
}

static int native_AudioSourceComponent_clip_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<AudioSourceComponent>(uuid)) { if (auto* obj = c->clip.get()) return (int)obj->getInstanceID(); } return 0;
}

static void native_AudioSourceComponent_clip_set(uint64_t uuid, int v) {
    if (auto* c = TryGetComponent<AudioSourceComponent>(uuid)) {
    if (v == 0) {
        c->clip = {};
        c->dirty = true;
        return;
    }
    if (auto* obj = Object::FindObjectFromInstanceID((InstanceID)v)) {
        c->clip = PPtr<AudioClip>(static_cast<AudioClip*>(obj));
        c->dirty = true;
        return;
    }
    DO_ERROR("AudioSourceComponent.clip: invalid object instance id {}", v);
    c->clip = {};
        c->dirty = true;
} else if (TryBufferComponentWrite([uuid, v] { native_AudioSourceComponent_clip_set(uuid, v); })) {}
}

static float native_AudioSourceComponent_volume_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<AudioSourceComponent>(uuid)) return c->volume; return {};
}

static void native_AudioSourceComponent_volume_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<AudioSourceComponent>(uuid)) c->setVolume(v); else if (TryBufferComponentWrite([uuid, v] { native_AudioSourceComponent_volume_set(uuid, v); })) {}
}

static float native_AudioSourceComponent_pitch_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<AudioSourceComponent>(uuid)) return c->pitch; return {};
}

static void native_AudioSourceComponent_pitch_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<AudioSourceComponent>(uuid)) c->setPitch(v); else if (TryBufferComponentWrite([uuid, v] { native_AudioSourceComponent_pitch_set(uuid, v); })) {}
}

static bool native_AudioSourceComponent_loop_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<AudioSourceComponent>(uuid)) return c->loop; return {};
}

static void native_AudioSourceComponent_loop_set(uint64_t uuid, bool v) {
    if (auto* c = TryGetComponent<AudioSourceComponent>(uuid)) c->setLoop(v); else if (TryBufferComponentWrite([uuid, v] { native_AudioSourceComponent_loop_set(uuid, v); })) {}
}

static bool native_AudioSourceComponent_play_on_awake_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<AudioSourceComponent>(uuid)) return c->play_on_awake; return {};
}

static void native_AudioSourceComponent_play_on_awake_set(uint64_t uuid, bool v) {
    if (auto* c = TryGetComponent<AudioSourceComponent>(uuid)) c->play_on_awake = v; else if (TryBufferComponentWrite([uuid, v] { native_AudioSourceComponent_play_on_awake_set(uuid, v); })) {}
}

static float native_AudioSourceComponent_spatial_blend_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<AudioSourceComponent>(uuid)) return c->spatial_blend; return {};
}

static void native_AudioSourceComponent_spatial_blend_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<AudioSourceComponent>(uuid)) c->setSpatialBlend(v); else if (TryBufferComponentWrite([uuid, v] { native_AudioSourceComponent_spatial_blend_set(uuid, v); })) {}
}

static const char* native_BoneAttachmentComponent_bone_name_get(uint64_t uuid) {
    DEF_STR_RET(BoneAttachmentComponent_bone_name); auto* c = TryGetComponent<BoneAttachmentComponent>(uuid); if (c) { _s_BoneAttachmentComponent_bone_name = c->bone_name; return _s_BoneAttachmentComponent_bone_name.c_str(); } return "";
}

static void native_BoneAttachmentComponent_bone_name_set(uint64_t uuid, const char* v) {
    if (auto* c = TryGetComponent<BoneAttachmentComponent>(uuid)) { if (v) c->bone_name = v; } else if (TryBufferComponentWrite([uuid, _v = std::string(v ? v : "")] { native_BoneAttachmentComponent_bone_name_set(uuid, _v.c_str()); })) {}
}

static void native_BoneAttachmentComponent_local_offset_get(uint64_t uuid, float* x, float* y, float* z) {
    if (x) *x = 0; if (y) *y = 0; if (z) *z = 0; if (auto* c = TryGetComponent<BoneAttachmentComponent>(uuid)) { auto v = c->local_offset; if (x) *x = v.x; if (y) *y = v.y; if (z) *z = v.z; }
}

static void native_BoneAttachmentComponent_local_offset_set(uint64_t uuid, float x, float y, float z) {
    if (auto* c = TryGetComponent<BoneAttachmentComponent>(uuid)) c->local_offset = {x, y, z}; else if (TryBufferComponentWrite([uuid, x, y, z] { native_BoneAttachmentComponent_local_offset_set(uuid, x, y, z); })) {}
}

static bool native_BoneAttachmentComponent_follow_rotation_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<BoneAttachmentComponent>(uuid)) return c->follow_rotation; return {};
}

static void native_BoneAttachmentComponent_follow_rotation_set(uint64_t uuid, bool v) {
    if (auto* c = TryGetComponent<BoneAttachmentComponent>(uuid)) c->follow_rotation = v; else if (TryBufferComponentWrite([uuid, v] { native_BoneAttachmentComponent_follow_rotation_set(uuid, v); })) {}
}

static void native_BoxColliderComponent_offset_get(uint64_t uuid, float* x, float* y, float* z) {
    if (x) *x = 0; if (y) *y = 0; if (z) *z = 0; if (auto* c = TryGetComponent<BoxColliderComponent>(uuid)) { auto v = c->offset; if (x) *x = v.x; if (y) *y = v.y; if (z) *z = v.z; }
}

static void native_BoxColliderComponent_offset_set(uint64_t uuid, float x, float y, float z) {
    if (auto* c = TryGetComponent<BoxColliderComponent>(uuid)) c->offset = {x, y, z}; else if (TryBufferComponentWrite([uuid, x, y, z] { native_BoxColliderComponent_offset_set(uuid, x, y, z); })) {}
}

static void native_BoxColliderComponent_rotation_get(uint64_t uuid, float* x, float* y, float* z) {
    if (x) *x = 0; if (y) *y = 0; if (z) *z = 0; if (auto* c = TryGetComponent<BoxColliderComponent>(uuid)) { auto v = c->rotation; if (x) *x = v.x; if (y) *y = v.y; if (z) *z = v.z; }
}

static void native_BoxColliderComponent_rotation_set(uint64_t uuid, float x, float y, float z) {
    if (auto* c = TryGetComponent<BoxColliderComponent>(uuid)) c->rotation = {x, y, z}; else if (TryBufferComponentWrite([uuid, x, y, z] { native_BoxColliderComponent_rotation_set(uuid, x, y, z); })) {}
}

static void native_BoxColliderComponent_size_get(uint64_t uuid, float* x, float* y, float* z) {
    if (x) *x = 0; if (y) *y = 0; if (z) *z = 0; if (auto* c = TryGetComponent<BoxColliderComponent>(uuid)) { auto v = c->size; if (x) *x = v.x; if (y) *y = v.y; if (z) *z = v.z; }
}

static void native_BoxColliderComponent_size_set(uint64_t uuid, float x, float y, float z) {
    if (auto* c = TryGetComponent<BoxColliderComponent>(uuid)) c->size = {x, y, z}; else if (TryBufferComponentWrite([uuid, x, y, z] { native_BoxColliderComponent_size_set(uuid, x, y, z); })) {}
}

static bool native_BoxColliderComponent_is_sensor_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<BoxColliderComponent>(uuid)) return c->is_sensor; return {};
}

static void native_BoxColliderComponent_is_sensor_set(uint64_t uuid, bool v) {
    if (auto* c = TryGetComponent<BoxColliderComponent>(uuid)) c->is_sensor = v; else if (TryBufferComponentWrite([uuid, v] { native_BoxColliderComponent_is_sensor_set(uuid, v); })) {}
}

static uint native_BoxColliderComponent_layer_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<BoxColliderComponent>(uuid)) return c->layer; return {};
}

static void native_BoxColliderComponent_layer_set(uint64_t uuid, uint v) {
    if (auto* c = TryGetComponent<BoxColliderComponent>(uuid)) c->layer = v; else if (TryBufferComponentWrite([uuid, v] { native_BoxColliderComponent_layer_set(uuid, v); })) {}
}

static uint native_BoxColliderComponent_mask_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<BoxColliderComponent>(uuid)) return c->mask; return {};
}

static void native_BoxColliderComponent_mask_set(uint64_t uuid, uint v) {
    if (auto* c = TryGetComponent<BoxColliderComponent>(uuid)) c->mask = v; else if (TryBufferComponentWrite([uuid, v] { native_BoxColliderComponent_mask_set(uuid, v); })) {}
}

static float native_BoxColliderComponent_density_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<BoxColliderComponent>(uuid)) return c->density; return {};
}

static void native_BoxColliderComponent_density_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<BoxColliderComponent>(uuid)) c->density = v; else if (TryBufferComponentWrite([uuid, v] { native_BoxColliderComponent_density_set(uuid, v); })) {}
}

static float native_BoxColliderComponent_friction_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<BoxColliderComponent>(uuid)) return c->friction; return {};
}

static void native_BoxColliderComponent_friction_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<BoxColliderComponent>(uuid)) c->friction = v; else if (TryBufferComponentWrite([uuid, v] { native_BoxColliderComponent_friction_set(uuid, v); })) {}
}

static float native_BoxColliderComponent_restitution_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<BoxColliderComponent>(uuid)) return c->restitution; return {};
}

static void native_BoxColliderComponent_restitution_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<BoxColliderComponent>(uuid)) c->restitution = v; else if (TryBufferComponentWrite([uuid, v] { native_BoxColliderComponent_restitution_set(uuid, v); })) {}
}

static float native_CameraComponent_zoom_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<CameraComponent>(uuid)) return c->zoom; return {};
}

static void native_CameraComponent_zoom_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<CameraComponent>(uuid)) c->setZoom(v); else if (TryBufferComponentWrite([uuid, v] { native_CameraComponent_zoom_set(uuid, v); })) {}
}

static float native_CameraComponent_fov_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<CameraComponent>(uuid)) return c->fov; return {};
}

static void native_CameraComponent_fov_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<CameraComponent>(uuid)) c->fov = v; else if (TryBufferComponentWrite([uuid, v] { native_CameraComponent_fov_set(uuid, v); })) {}
}

static float native_CameraComponent_near_plane_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<CameraComponent>(uuid)) return c->near_plane; return {};
}

static void native_CameraComponent_near_plane_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<CameraComponent>(uuid)) c->near_plane = v; else if (TryBufferComponentWrite([uuid, v] { native_CameraComponent_near_plane_set(uuid, v); })) {}
}

static float native_CameraComponent_far_plane_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<CameraComponent>(uuid)) return c->far_plane; return {};
}

static void native_CameraComponent_far_plane_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<CameraComponent>(uuid)) c->far_plane = v; else if (TryBufferComponentWrite([uuid, v] { native_CameraComponent_far_plane_set(uuid, v); })) {}
}

static float native_CameraComponent_aspect_ratio_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<CameraComponent>(uuid)) return c->aspect_ratio; return {};
}

static void native_CameraComponent_aspect_ratio_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<CameraComponent>(uuid)) c->aspect_ratio = v; else if (TryBufferComponentWrite([uuid, v] { native_CameraComponent_aspect_ratio_set(uuid, v); })) {}
}

static void native_CameraComponent_background_get(uint64_t uuid, float* r, float* g, float* b, float* a) {
    if (r) *r = 1; if (g) *g = 1; if (b) *b = 1; if (a) *a = 1; if (auto* c = TryGetComponent<CameraComponent>(uuid)) { auto v = c->background; if (r) *r = v.r; if (g) *g = v.g; if (b) *b = v.b; if (a) *a = v.a; }
}

static void native_CameraComponent_background_set(uint64_t uuid, float r, float g, float b, float a) {
    if (auto* c = TryGetComponent<CameraComponent>(uuid)) c->background = {r, g, b, a}; else if (TryBufferComponentWrite([uuid, r, g, b, a] { native_CameraComponent_background_set(uuid, r, g, b, a); })) {}
}

static void native_CapsuleColliderComponent_offset_get(uint64_t uuid, float* x, float* y, float* z) {
    if (x) *x = 0; if (y) *y = 0; if (z) *z = 0; if (auto* c = TryGetComponent<CapsuleColliderComponent>(uuid)) { auto v = c->offset; if (x) *x = v.x; if (y) *y = v.y; if (z) *z = v.z; }
}

static void native_CapsuleColliderComponent_offset_set(uint64_t uuid, float x, float y, float z) {
    if (auto* c = TryGetComponent<CapsuleColliderComponent>(uuid)) c->offset = {x, y, z}; else if (TryBufferComponentWrite([uuid, x, y, z] { native_CapsuleColliderComponent_offset_set(uuid, x, y, z); })) {}
}

static void native_CapsuleColliderComponent_rotation_get(uint64_t uuid, float* x, float* y, float* z) {
    if (x) *x = 0; if (y) *y = 0; if (z) *z = 0; if (auto* c = TryGetComponent<CapsuleColliderComponent>(uuid)) { auto v = c->rotation; if (x) *x = v.x; if (y) *y = v.y; if (z) *z = v.z; }
}

static void native_CapsuleColliderComponent_rotation_set(uint64_t uuid, float x, float y, float z) {
    if (auto* c = TryGetComponent<CapsuleColliderComponent>(uuid)) c->rotation = {x, y, z}; else if (TryBufferComponentWrite([uuid, x, y, z] { native_CapsuleColliderComponent_rotation_set(uuid, x, y, z); })) {}
}

static float native_CapsuleColliderComponent_radius_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<CapsuleColliderComponent>(uuid)) return c->radius; return {};
}

static void native_CapsuleColliderComponent_radius_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<CapsuleColliderComponent>(uuid)) c->radius = v; else if (TryBufferComponentWrite([uuid, v] { native_CapsuleColliderComponent_radius_set(uuid, v); })) {}
}

static float native_CapsuleColliderComponent_half_height_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<CapsuleColliderComponent>(uuid)) return c->half_height; return {};
}

static void native_CapsuleColliderComponent_half_height_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<CapsuleColliderComponent>(uuid)) c->half_height = v; else if (TryBufferComponentWrite([uuid, v] { native_CapsuleColliderComponent_half_height_set(uuid, v); })) {}
}

static bool native_CapsuleColliderComponent_is_sensor_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<CapsuleColliderComponent>(uuid)) return c->is_sensor; return {};
}

static void native_CapsuleColliderComponent_is_sensor_set(uint64_t uuid, bool v) {
    if (auto* c = TryGetComponent<CapsuleColliderComponent>(uuid)) c->is_sensor = v; else if (TryBufferComponentWrite([uuid, v] { native_CapsuleColliderComponent_is_sensor_set(uuid, v); })) {}
}

static uint native_CapsuleColliderComponent_layer_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<CapsuleColliderComponent>(uuid)) return c->layer; return {};
}

static void native_CapsuleColliderComponent_layer_set(uint64_t uuid, uint v) {
    if (auto* c = TryGetComponent<CapsuleColliderComponent>(uuid)) c->layer = v; else if (TryBufferComponentWrite([uuid, v] { native_CapsuleColliderComponent_layer_set(uuid, v); })) {}
}

static uint native_CapsuleColliderComponent_mask_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<CapsuleColliderComponent>(uuid)) return c->mask; return {};
}

static void native_CapsuleColliderComponent_mask_set(uint64_t uuid, uint v) {
    if (auto* c = TryGetComponent<CapsuleColliderComponent>(uuid)) c->mask = v; else if (TryBufferComponentWrite([uuid, v] { native_CapsuleColliderComponent_mask_set(uuid, v); })) {}
}

static float native_CapsuleColliderComponent_density_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<CapsuleColliderComponent>(uuid)) return c->density; return {};
}

static void native_CapsuleColliderComponent_density_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<CapsuleColliderComponent>(uuid)) c->density = v; else if (TryBufferComponentWrite([uuid, v] { native_CapsuleColliderComponent_density_set(uuid, v); })) {}
}

static float native_CapsuleColliderComponent_friction_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<CapsuleColliderComponent>(uuid)) return c->friction; return {};
}

static void native_CapsuleColliderComponent_friction_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<CapsuleColliderComponent>(uuid)) c->friction = v; else if (TryBufferComponentWrite([uuid, v] { native_CapsuleColliderComponent_friction_set(uuid, v); })) {}
}

static float native_CapsuleColliderComponent_restitution_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<CapsuleColliderComponent>(uuid)) return c->restitution; return {};
}

static void native_CapsuleColliderComponent_restitution_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<CapsuleColliderComponent>(uuid)) c->restitution = v; else if (TryBufferComponentWrite([uuid, v] { native_CapsuleColliderComponent_restitution_set(uuid, v); })) {}
}

static float native_CircleRendererComponent_radius_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<CircleRendererComponent>(uuid)) return c->radius; return {};
}

static void native_CircleRendererComponent_radius_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<CircleRendererComponent>(uuid)) c->radius = v; else if (TryBufferComponentWrite([uuid, v] { native_CircleRendererComponent_radius_set(uuid, v); })) {}
}

static void native_CircleRendererComponent_color_get(uint64_t uuid, float* r, float* g, float* b, float* a) {
    if (r) *r = 1; if (g) *g = 1; if (b) *b = 1; if (a) *a = 1; if (auto* c = TryGetComponent<CircleRendererComponent>(uuid)) { auto v = c->color; if (r) *r = v.r; if (g) *g = v.g; if (b) *b = v.b; if (a) *a = v.a; }
}

static void native_CircleRendererComponent_color_set(uint64_t uuid, float r, float g, float b, float a) {
    if (auto* c = TryGetComponent<CircleRendererComponent>(uuid)) c->color = {r, g, b, a}; else if (TryBufferComponentWrite([uuid, r, g, b, a] { native_CircleRendererComponent_color_set(uuid, r, g, b, a); })) {}
}

static uint native_CircleRendererComponent_segments_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<CircleRendererComponent>(uuid)) return c->segments; return {};
}

static void native_CircleRendererComponent_segments_set(uint64_t uuid, uint v) {
    if (auto* c = TryGetComponent<CircleRendererComponent>(uuid)) c->segments = v; else if (TryBufferComponentWrite([uuid, v] { native_CircleRendererComponent_segments_set(uuid, v); })) {}
}

static float native_CircleRendererComponent_thickness_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<CircleRendererComponent>(uuid)) return c->thickness; return {};
}

static void native_CircleRendererComponent_thickness_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<CircleRendererComponent>(uuid)) c->thickness = v; else if (TryBufferComponentWrite([uuid, v] { native_CircleRendererComponent_thickness_set(uuid, v); })) {}
}

static void native_BoxCollider2DComponent_offset_get(uint64_t uuid, float* x, float* y) {
    if (x) *x = 0; if (y) *y = 0; if (auto* c = TryGetComponent<BoxCollider2DComponent>(uuid)) { auto v = c->offset; if (x) *x = v.x; if (y) *y = v.y; }
}

static void native_BoxCollider2DComponent_offset_set(uint64_t uuid, float x, float y) {
    if (auto* c = TryGetComponent<BoxCollider2DComponent>(uuid)) c->offset = {x, y}; else if (TryBufferComponentWrite([uuid, x, y] { native_BoxCollider2DComponent_offset_set(uuid, x, y); })) {}
}

static void native_BoxCollider2DComponent_size_get(uint64_t uuid, float* x, float* y) {
    if (x) *x = 0; if (y) *y = 0; if (auto* c = TryGetComponent<BoxCollider2DComponent>(uuid)) { auto v = c->size; if (x) *x = v.x; if (y) *y = v.y; }
}

static void native_BoxCollider2DComponent_size_set(uint64_t uuid, float x, float y) {
    if (auto* c = TryGetComponent<BoxCollider2DComponent>(uuid)) c->size = {x, y}; else if (TryBufferComponentWrite([uuid, x, y] { native_BoxCollider2DComponent_size_set(uuid, x, y); })) {}
}

static bool native_BoxCollider2DComponent_is_sensor_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<BoxCollider2DComponent>(uuid)) return c->is_sensor; return {};
}

static void native_BoxCollider2DComponent_is_sensor_set(uint64_t uuid, bool v) {
    if (auto* c = TryGetComponent<BoxCollider2DComponent>(uuid)) c->is_sensor = v; else if (TryBufferComponentWrite([uuid, v] { native_BoxCollider2DComponent_is_sensor_set(uuid, v); })) {}
}

static uint native_BoxCollider2DComponent_layer_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<BoxCollider2DComponent>(uuid)) return c->layer; return {};
}

static void native_BoxCollider2DComponent_layer_set(uint64_t uuid, uint v) {
    if (auto* c = TryGetComponent<BoxCollider2DComponent>(uuid)) c->layer = v; else if (TryBufferComponentWrite([uuid, v] { native_BoxCollider2DComponent_layer_set(uuid, v); })) {}
}

static uint native_BoxCollider2DComponent_mask_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<BoxCollider2DComponent>(uuid)) return c->mask; return {};
}

static void native_BoxCollider2DComponent_mask_set(uint64_t uuid, uint v) {
    if (auto* c = TryGetComponent<BoxCollider2DComponent>(uuid)) c->mask = v; else if (TryBufferComponentWrite([uuid, v] { native_BoxCollider2DComponent_mask_set(uuid, v); })) {}
}

static float native_BoxCollider2DComponent_density_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<BoxCollider2DComponent>(uuid)) return c->density; return {};
}

static void native_BoxCollider2DComponent_density_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<BoxCollider2DComponent>(uuid)) c->density = v; else if (TryBufferComponentWrite([uuid, v] { native_BoxCollider2DComponent_density_set(uuid, v); })) {}
}

static float native_BoxCollider2DComponent_friction_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<BoxCollider2DComponent>(uuid)) return c->friction; return {};
}

static void native_BoxCollider2DComponent_friction_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<BoxCollider2DComponent>(uuid)) c->friction = v; else if (TryBufferComponentWrite([uuid, v] { native_BoxCollider2DComponent_friction_set(uuid, v); })) {}
}

static float native_BoxCollider2DComponent_restitution_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<BoxCollider2DComponent>(uuid)) return c->restitution; return {};
}

static void native_BoxCollider2DComponent_restitution_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<BoxCollider2DComponent>(uuid)) c->restitution = v; else if (TryBufferComponentWrite([uuid, v] { native_BoxCollider2DComponent_restitution_set(uuid, v); })) {}
}

static float native_BoxCollider2DComponent_restitution_threshold_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<BoxCollider2DComponent>(uuid)) return c->restitution_threshold; return {};
}

static void native_BoxCollider2DComponent_restitution_threshold_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<BoxCollider2DComponent>(uuid)) c->restitution_threshold = v; else if (TryBufferComponentWrite([uuid, v] { native_BoxCollider2DComponent_restitution_threshold_set(uuid, v); })) {}
}

static void native_CircleCollider2DComponent_offset_get(uint64_t uuid, float* x, float* y) {
    if (x) *x = 0; if (y) *y = 0; if (auto* c = TryGetComponent<CircleCollider2DComponent>(uuid)) { auto v = c->offset; if (x) *x = v.x; if (y) *y = v.y; }
}

static void native_CircleCollider2DComponent_offset_set(uint64_t uuid, float x, float y) {
    if (auto* c = TryGetComponent<CircleCollider2DComponent>(uuid)) c->offset = {x, y}; else if (TryBufferComponentWrite([uuid, x, y] { native_CircleCollider2DComponent_offset_set(uuid, x, y); })) {}
}

static float native_CircleCollider2DComponent_radius_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<CircleCollider2DComponent>(uuid)) return c->radius; return {};
}

static void native_CircleCollider2DComponent_radius_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<CircleCollider2DComponent>(uuid)) c->radius = v; else if (TryBufferComponentWrite([uuid, v] { native_CircleCollider2DComponent_radius_set(uuid, v); })) {}
}

static bool native_CircleCollider2DComponent_is_sensor_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<CircleCollider2DComponent>(uuid)) return c->is_sensor; return {};
}

static void native_CircleCollider2DComponent_is_sensor_set(uint64_t uuid, bool v) {
    if (auto* c = TryGetComponent<CircleCollider2DComponent>(uuid)) c->is_sensor = v; else if (TryBufferComponentWrite([uuid, v] { native_CircleCollider2DComponent_is_sensor_set(uuid, v); })) {}
}

static uint native_CircleCollider2DComponent_layer_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<CircleCollider2DComponent>(uuid)) return c->layer; return {};
}

static void native_CircleCollider2DComponent_layer_set(uint64_t uuid, uint v) {
    if (auto* c = TryGetComponent<CircleCollider2DComponent>(uuid)) c->layer = v; else if (TryBufferComponentWrite([uuid, v] { native_CircleCollider2DComponent_layer_set(uuid, v); })) {}
}

static uint native_CircleCollider2DComponent_mask_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<CircleCollider2DComponent>(uuid)) return c->mask; return {};
}

static void native_CircleCollider2DComponent_mask_set(uint64_t uuid, uint v) {
    if (auto* c = TryGetComponent<CircleCollider2DComponent>(uuid)) c->mask = v; else if (TryBufferComponentWrite([uuid, v] { native_CircleCollider2DComponent_mask_set(uuid, v); })) {}
}

static float native_CircleCollider2DComponent_density_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<CircleCollider2DComponent>(uuid)) return c->density; return {};
}

static void native_CircleCollider2DComponent_density_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<CircleCollider2DComponent>(uuid)) c->density = v; else if (TryBufferComponentWrite([uuid, v] { native_CircleCollider2DComponent_density_set(uuid, v); })) {}
}

static float native_CircleCollider2DComponent_friction_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<CircleCollider2DComponent>(uuid)) return c->friction; return {};
}

static void native_CircleCollider2DComponent_friction_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<CircleCollider2DComponent>(uuid)) c->friction = v; else if (TryBufferComponentWrite([uuid, v] { native_CircleCollider2DComponent_friction_set(uuid, v); })) {}
}

static float native_CircleCollider2DComponent_restitution_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<CircleCollider2DComponent>(uuid)) return c->restitution; return {};
}

static void native_CircleCollider2DComponent_restitution_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<CircleCollider2DComponent>(uuid)) c->restitution = v; else if (TryBufferComponentWrite([uuid, v] { native_CircleCollider2DComponent_restitution_set(uuid, v); })) {}
}

static float native_CircleCollider2DComponent_restitution_threshold_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<CircleCollider2DComponent>(uuid)) return c->restitution_threshold; return {};
}

static void native_CircleCollider2DComponent_restitution_threshold_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<CircleCollider2DComponent>(uuid)) c->restitution_threshold = v; else if (TryBufferComponentWrite([uuid, v] { native_CircleCollider2DComponent_restitution_threshold_set(uuid, v); })) {}
}

static void native_CapsuleCollider2DComponent_offset_get(uint64_t uuid, float* x, float* y) {
    if (x) *x = 0; if (y) *y = 0; if (auto* c = TryGetComponent<CapsuleCollider2DComponent>(uuid)) { auto v = c->offset; if (x) *x = v.x; if (y) *y = v.y; }
}

static void native_CapsuleCollider2DComponent_offset_set(uint64_t uuid, float x, float y) {
    if (auto* c = TryGetComponent<CapsuleCollider2DComponent>(uuid)) c->offset = {x, y}; else if (TryBufferComponentWrite([uuid, x, y] { native_CapsuleCollider2DComponent_offset_set(uuid, x, y); })) {}
}

static void native_CapsuleCollider2DComponent_size_get(uint64_t uuid, float* x, float* y) {
    if (x) *x = 0; if (y) *y = 0; if (auto* c = TryGetComponent<CapsuleCollider2DComponent>(uuid)) { auto v = c->size; if (x) *x = v.x; if (y) *y = v.y; }
}

static void native_CapsuleCollider2DComponent_size_set(uint64_t uuid, float x, float y) {
    if (auto* c = TryGetComponent<CapsuleCollider2DComponent>(uuid)) c->size = {x, y}; else if (TryBufferComponentWrite([uuid, x, y] { native_CapsuleCollider2DComponent_size_set(uuid, x, y); })) {}
}

static float native_CapsuleCollider2DComponent_radius_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<CapsuleCollider2DComponent>(uuid)) return c->radius; return {};
}

static void native_CapsuleCollider2DComponent_radius_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<CapsuleCollider2DComponent>(uuid)) c->radius = v; else if (TryBufferComponentWrite([uuid, v] { native_CapsuleCollider2DComponent_radius_set(uuid, v); })) {}
}

static bool native_CapsuleCollider2DComponent_is_sensor_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<CapsuleCollider2DComponent>(uuid)) return c->is_sensor; return {};
}

static void native_CapsuleCollider2DComponent_is_sensor_set(uint64_t uuid, bool v) {
    if (auto* c = TryGetComponent<CapsuleCollider2DComponent>(uuid)) c->is_sensor = v; else if (TryBufferComponentWrite([uuid, v] { native_CapsuleCollider2DComponent_is_sensor_set(uuid, v); })) {}
}

static uint native_CapsuleCollider2DComponent_layer_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<CapsuleCollider2DComponent>(uuid)) return c->layer; return {};
}

static void native_CapsuleCollider2DComponent_layer_set(uint64_t uuid, uint v) {
    if (auto* c = TryGetComponent<CapsuleCollider2DComponent>(uuid)) c->layer = v; else if (TryBufferComponentWrite([uuid, v] { native_CapsuleCollider2DComponent_layer_set(uuid, v); })) {}
}

static uint native_CapsuleCollider2DComponent_mask_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<CapsuleCollider2DComponent>(uuid)) return c->mask; return {};
}

static void native_CapsuleCollider2DComponent_mask_set(uint64_t uuid, uint v) {
    if (auto* c = TryGetComponent<CapsuleCollider2DComponent>(uuid)) c->mask = v; else if (TryBufferComponentWrite([uuid, v] { native_CapsuleCollider2DComponent_mask_set(uuid, v); })) {}
}

static float native_CapsuleCollider2DComponent_density_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<CapsuleCollider2DComponent>(uuid)) return c->density; return {};
}

static void native_CapsuleCollider2DComponent_density_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<CapsuleCollider2DComponent>(uuid)) c->density = v; else if (TryBufferComponentWrite([uuid, v] { native_CapsuleCollider2DComponent_density_set(uuid, v); })) {}
}

static float native_CapsuleCollider2DComponent_friction_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<CapsuleCollider2DComponent>(uuid)) return c->friction; return {};
}

static void native_CapsuleCollider2DComponent_friction_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<CapsuleCollider2DComponent>(uuid)) c->friction = v; else if (TryBufferComponentWrite([uuid, v] { native_CapsuleCollider2DComponent_friction_set(uuid, v); })) {}
}

static float native_CapsuleCollider2DComponent_restitution_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<CapsuleCollider2DComponent>(uuid)) return c->restitution; return {};
}

static void native_CapsuleCollider2DComponent_restitution_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<CapsuleCollider2DComponent>(uuid)) c->restitution = v; else if (TryBufferComponentWrite([uuid, v] { native_CapsuleCollider2DComponent_restitution_set(uuid, v); })) {}
}

static float native_CapsuleCollider2DComponent_restitution_threshold_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<CapsuleCollider2DComponent>(uuid)) return c->restitution_threshold; return {};
}

static void native_CapsuleCollider2DComponent_restitution_threshold_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<CapsuleCollider2DComponent>(uuid)) c->restitution_threshold = v; else if (TryBufferComponentWrite([uuid, v] { native_CapsuleCollider2DComponent_restitution_threshold_set(uuid, v); })) {}
}

static void native_EdgeCollider2DComponent_offset_get(uint64_t uuid, float* x, float* y) {
    if (x) *x = 0; if (y) *y = 0; if (auto* c = TryGetComponent<EdgeCollider2DComponent>(uuid)) { auto v = c->offset; if (x) *x = v.x; if (y) *y = v.y; }
}

static void native_EdgeCollider2DComponent_offset_set(uint64_t uuid, float x, float y) {
    if (auto* c = TryGetComponent<EdgeCollider2DComponent>(uuid)) c->offset = {x, y}; else if (TryBufferComponentWrite([uuid, x, y] { native_EdgeCollider2DComponent_offset_set(uuid, x, y); })) {}
}

static bool native_EdgeCollider2DComponent_is_sensor_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<EdgeCollider2DComponent>(uuid)) return c->is_sensor; return {};
}

static void native_EdgeCollider2DComponent_is_sensor_set(uint64_t uuid, bool v) {
    if (auto* c = TryGetComponent<EdgeCollider2DComponent>(uuid)) c->is_sensor = v; else if (TryBufferComponentWrite([uuid, v] { native_EdgeCollider2DComponent_is_sensor_set(uuid, v); })) {}
}

static uint native_EdgeCollider2DComponent_layer_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<EdgeCollider2DComponent>(uuid)) return c->layer; return {};
}

static void native_EdgeCollider2DComponent_layer_set(uint64_t uuid, uint v) {
    if (auto* c = TryGetComponent<EdgeCollider2DComponent>(uuid)) c->layer = v; else if (TryBufferComponentWrite([uuid, v] { native_EdgeCollider2DComponent_layer_set(uuid, v); })) {}
}

static uint native_EdgeCollider2DComponent_mask_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<EdgeCollider2DComponent>(uuid)) return c->mask; return {};
}

static void native_EdgeCollider2DComponent_mask_set(uint64_t uuid, uint v) {
    if (auto* c = TryGetComponent<EdgeCollider2DComponent>(uuid)) c->mask = v; else if (TryBufferComponentWrite([uuid, v] { native_EdgeCollider2DComponent_mask_set(uuid, v); })) {}
}

static float native_EdgeCollider2DComponent_friction_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<EdgeCollider2DComponent>(uuid)) return c->friction; return {};
}

static void native_EdgeCollider2DComponent_friction_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<EdgeCollider2DComponent>(uuid)) c->friction = v; else if (TryBufferComponentWrite([uuid, v] { native_EdgeCollider2DComponent_friction_set(uuid, v); })) {}
}

static float native_EdgeCollider2DComponent_restitution_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<EdgeCollider2DComponent>(uuid)) return c->restitution; return {};
}

static void native_EdgeCollider2DComponent_restitution_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<EdgeCollider2DComponent>(uuid)) c->restitution = v; else if (TryBufferComponentWrite([uuid, v] { native_EdgeCollider2DComponent_restitution_set(uuid, v); })) {}
}

static void native_PolygonCollider2DComponent_offset_get(uint64_t uuid, float* x, float* y) {
    if (x) *x = 0; if (y) *y = 0; if (auto* c = TryGetComponent<PolygonCollider2DComponent>(uuid)) { auto v = c->offset; if (x) *x = v.x; if (y) *y = v.y; }
}

static void native_PolygonCollider2DComponent_offset_set(uint64_t uuid, float x, float y) {
    if (auto* c = TryGetComponent<PolygonCollider2DComponent>(uuid)) c->offset = {x, y}; else if (TryBufferComponentWrite([uuid, x, y] { native_PolygonCollider2DComponent_offset_set(uuid, x, y); })) {}
}

static bool native_PolygonCollider2DComponent_is_sensor_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<PolygonCollider2DComponent>(uuid)) return c->is_sensor; return {};
}

static void native_PolygonCollider2DComponent_is_sensor_set(uint64_t uuid, bool v) {
    if (auto* c = TryGetComponent<PolygonCollider2DComponent>(uuid)) c->is_sensor = v; else if (TryBufferComponentWrite([uuid, v] { native_PolygonCollider2DComponent_is_sensor_set(uuid, v); })) {}
}

static uint native_PolygonCollider2DComponent_layer_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<PolygonCollider2DComponent>(uuid)) return c->layer; return {};
}

static void native_PolygonCollider2DComponent_layer_set(uint64_t uuid, uint v) {
    if (auto* c = TryGetComponent<PolygonCollider2DComponent>(uuid)) c->layer = v; else if (TryBufferComponentWrite([uuid, v] { native_PolygonCollider2DComponent_layer_set(uuid, v); })) {}
}

static uint native_PolygonCollider2DComponent_mask_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<PolygonCollider2DComponent>(uuid)) return c->mask; return {};
}

static void native_PolygonCollider2DComponent_mask_set(uint64_t uuid, uint v) {
    if (auto* c = TryGetComponent<PolygonCollider2DComponent>(uuid)) c->mask = v; else if (TryBufferComponentWrite([uuid, v] { native_PolygonCollider2DComponent_mask_set(uuid, v); })) {}
}

static float native_PolygonCollider2DComponent_density_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<PolygonCollider2DComponent>(uuid)) return c->density; return {};
}

static void native_PolygonCollider2DComponent_density_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<PolygonCollider2DComponent>(uuid)) c->density = v; else if (TryBufferComponentWrite([uuid, v] { native_PolygonCollider2DComponent_density_set(uuid, v); })) {}
}

static float native_PolygonCollider2DComponent_friction_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<PolygonCollider2DComponent>(uuid)) return c->friction; return {};
}

static void native_PolygonCollider2DComponent_friction_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<PolygonCollider2DComponent>(uuid)) c->friction = v; else if (TryBufferComponentWrite([uuid, v] { native_PolygonCollider2DComponent_friction_set(uuid, v); })) {}
}

static float native_PolygonCollider2DComponent_restitution_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<PolygonCollider2DComponent>(uuid)) return c->restitution; return {};
}

static void native_PolygonCollider2DComponent_restitution_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<PolygonCollider2DComponent>(uuid)) c->restitution = v; else if (TryBufferComponentWrite([uuid, v] { native_PolygonCollider2DComponent_restitution_set(uuid, v); })) {}
}

static float native_PolygonCollider2DComponent_restitution_threshold_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<PolygonCollider2DComponent>(uuid)) return c->restitution_threshold; return {};
}

static void native_PolygonCollider2DComponent_restitution_threshold_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<PolygonCollider2DComponent>(uuid)) c->restitution_threshold = v; else if (TryBufferComponentWrite([uuid, v] { native_PolygonCollider2DComponent_restitution_threshold_set(uuid, v); })) {}
}

static void native_FoliageRendererInstance_position_get(uint64_t uuid, float* x, float* y, float* z) {
    if (x) *x = 0; if (y) *y = 0; if (z) *z = 0; if (auto* c = TryGetComponent<FoliageRendererInstance>(uuid)) { auto v = c->position; if (x) *x = v.x; if (y) *y = v.y; if (z) *z = v.z; }
}

static void native_FoliageRendererInstance_position_set(uint64_t uuid, float x, float y, float z) {
    if (auto* c = TryGetComponent<FoliageRendererInstance>(uuid)) c->position = {x, y, z}; else if (TryBufferComponentWrite([uuid, x, y, z] { native_FoliageRendererInstance_position_set(uuid, x, y, z); })) {}
}

static void native_FoliageRendererInstance_rotation_get(uint64_t uuid, float* x, float* y, float* z) {
    if (x) *x = 0; if (y) *y = 0; if (z) *z = 0; if (auto* c = TryGetComponent<FoliageRendererInstance>(uuid)) { auto v = c->rotation; if (x) *x = v.x; if (y) *y = v.y; if (z) *z = v.z; }
}

static void native_FoliageRendererInstance_rotation_set(uint64_t uuid, float x, float y, float z) {
    if (auto* c = TryGetComponent<FoliageRendererInstance>(uuid)) c->rotation = {x, y, z}; else if (TryBufferComponentWrite([uuid, x, y, z] { native_FoliageRendererInstance_rotation_set(uuid, x, y, z); })) {}
}

static void native_FoliageRendererInstance_scale_get(uint64_t uuid, float* x, float* y, float* z) {
    if (x) *x = 0; if (y) *y = 0; if (z) *z = 0; if (auto* c = TryGetComponent<FoliageRendererInstance>(uuid)) { auto v = c->scale; if (x) *x = v.x; if (y) *y = v.y; if (z) *z = v.z; }
}

static void native_FoliageRendererInstance_scale_set(uint64_t uuid, float x, float y, float z) {
    if (auto* c = TryGetComponent<FoliageRendererInstance>(uuid)) c->scale = {x, y, z}; else if (TryBufferComponentWrite([uuid, x, y, z] { native_FoliageRendererInstance_scale_set(uuid, x, y, z); })) {}
}

static void native_FoliageRendererInstance_color_tint_get(uint64_t uuid, float* r, float* g, float* b, float* a) {
    if (r) *r = 1; if (g) *g = 1; if (b) *b = 1; if (a) *a = 1; if (auto* c = TryGetComponent<FoliageRendererInstance>(uuid)) { auto v = c->color_tint; if (r) *r = v.r; if (g) *g = v.g; if (b) *b = v.b; if (a) *a = v.a; }
}

static void native_FoliageRendererInstance_color_tint_set(uint64_t uuid, float r, float g, float b, float a) {
    if (auto* c = TryGetComponent<FoliageRendererInstance>(uuid)) c->color_tint = {r, g, b, a}; else if (TryBufferComponentWrite([uuid, r, g, b, a] { native_FoliageRendererInstance_color_tint_set(uuid, r, g, b, a); })) {}
}

static float native_FoliageRendererInstance_wind_phase_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<FoliageRendererInstance>(uuid)) return c->wind_phase; return {};
}

static void native_FoliageRendererInstance_wind_phase_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<FoliageRendererInstance>(uuid)) c->wind_phase = v; else if (TryBufferComponentWrite([uuid, v] { native_FoliageRendererInstance_wind_phase_set(uuid, v); })) {}
}

static float native_FoliageRendererInstance_variation_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<FoliageRendererInstance>(uuid)) return c->variation; return {};
}

static void native_FoliageRendererInstance_variation_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<FoliageRendererInstance>(uuid)) c->variation = v; else if (TryBufferComponentWrite([uuid, v] { native_FoliageRendererInstance_variation_set(uuid, v); })) {}
}

static int native_FoliageRendererComponent_mesh_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<FoliageRendererComponent>(uuid)) { if (auto* obj = c->mesh.get()) return (int)obj->getInstanceID(); } return 0;
}

static void native_FoliageRendererComponent_mesh_set(uint64_t uuid, int v) {
    if (auto* c = TryGetComponent<FoliageRendererComponent>(uuid)) {
    if (v == 0) {
        c->mesh = {};
        c->dirty = true;
        return;
    }
    if (auto* obj = Object::FindObjectFromInstanceID((InstanceID)v)) {
        c->mesh = PPtr<Mesh>(static_cast<Mesh*>(obj));
        c->dirty = true;
        return;
    }
    DO_ERROR("FoliageRendererComponent.mesh: invalid object instance id {}", v);
    c->mesh = {};
        c->dirty = true;
} else if (TryBufferComponentWrite([uuid, v] { native_FoliageRendererComponent_mesh_set(uuid, v); })) {}
}

static bool native_FoliageRendererComponent_visible_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<FoliageRendererComponent>(uuid)) return c->visible; return {};
}

static void native_FoliageRendererComponent_visible_set(uint64_t uuid, bool v) {
    if (auto* c = TryGetComponent<FoliageRendererComponent>(uuid)) c->visible = v; else if (TryBufferComponentWrite([uuid, v] { native_FoliageRendererComponent_visible_set(uuid, v); })) {}
}

static bool native_FoliageRendererComponent_cast_shadow_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<FoliageRendererComponent>(uuid)) return c->cast_shadow; return {};
}

static void native_FoliageRendererComponent_cast_shadow_set(uint64_t uuid, bool v) {
    if (auto* c = TryGetComponent<FoliageRendererComponent>(uuid)) c->cast_shadow = v; else if (TryBufferComponentWrite([uuid, v] { native_FoliageRendererComponent_cast_shadow_set(uuid, v); })) {}
}

static void native_FoliageRendererComponent_instance_bounds_extent_get(uint64_t uuid, float* x, float* y, float* z) {
    if (x) *x = 0; if (y) *y = 0; if (z) *z = 0; if (auto* c = TryGetComponent<FoliageRendererComponent>(uuid)) { auto v = c->instance_bounds_extent; if (x) *x = v.x; if (y) *y = v.y; if (z) *z = v.z; }
}

static void native_FoliageRendererComponent_instance_bounds_extent_set(uint64_t uuid, float x, float y, float z) {
    if (auto* c = TryGetComponent<FoliageRendererComponent>(uuid)) c->instance_bounds_extent = {x, y, z}; else if (TryBufferComponentWrite([uuid, x, y, z] { native_FoliageRendererComponent_instance_bounds_extent_set(uuid, x, y, z); })) {}
}

static uint64_t native_HierarchyComponent_parent_uuid_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<HierarchyComponent>(uuid)) return (uint64_t)c->parent_uuid; return 0;
}

static void native_HierarchyComponent_parent_uuid_set(uint64_t uuid, uint64_t v) {
    if (auto* c = TryGetComponent<HierarchyComponent>(uuid)) c->parent_uuid = UUID(v); else if (TryBufferComponentWrite([uuid, v] { native_HierarchyComponent_parent_uuid_set(uuid, v); })) {}
}

static int native_HierarchyComponent_child_count_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<HierarchyComponent>(uuid)) return c->child_count; return {};
}

static void native_HierarchyComponent_child_count_set(uint64_t uuid, int v) {
    if (auto* c = TryGetComponent<HierarchyComponent>(uuid)) c->child_count = v; else if (TryBufferComponentWrite([uuid, v] { native_HierarchyComponent_child_count_set(uuid, v); })) {}
}

static uint64_t native_DistanceJoint2DComponent_target_entity_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<DistanceJoint2DComponent>(uuid)) return (uint64_t)c->target_entity; return 0;
}

static void native_DistanceJoint2DComponent_target_entity_set(uint64_t uuid, uint64_t v) {
    if (auto* c = TryGetComponent<DistanceJoint2DComponent>(uuid)) c->target_entity = UUID(v); else if (TryBufferComponentWrite([uuid, v] { native_DistanceJoint2DComponent_target_entity_set(uuid, v); })) {}
}

static void native_DistanceJoint2DComponent_local_anchor_a_get(uint64_t uuid, float* x, float* y) {
    if (x) *x = 0; if (y) *y = 0; if (auto* c = TryGetComponent<DistanceJoint2DComponent>(uuid)) { auto v = c->local_anchor_a; if (x) *x = v.x; if (y) *y = v.y; }
}

static void native_DistanceJoint2DComponent_local_anchor_a_set(uint64_t uuid, float x, float y) {
    if (auto* c = TryGetComponent<DistanceJoint2DComponent>(uuid)) c->local_anchor_a = {x, y}; else if (TryBufferComponentWrite([uuid, x, y] { native_DistanceJoint2DComponent_local_anchor_a_set(uuid, x, y); })) {}
}

static void native_DistanceJoint2DComponent_local_anchor_b_get(uint64_t uuid, float* x, float* y) {
    if (x) *x = 0; if (y) *y = 0; if (auto* c = TryGetComponent<DistanceJoint2DComponent>(uuid)) { auto v = c->local_anchor_b; if (x) *x = v.x; if (y) *y = v.y; }
}

static void native_DistanceJoint2DComponent_local_anchor_b_set(uint64_t uuid, float x, float y) {
    if (auto* c = TryGetComponent<DistanceJoint2DComponent>(uuid)) c->local_anchor_b = {x, y}; else if (TryBufferComponentWrite([uuid, x, y] { native_DistanceJoint2DComponent_local_anchor_b_set(uuid, x, y); })) {}
}

static float native_DistanceJoint2DComponent_length_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<DistanceJoint2DComponent>(uuid)) return c->length; return {};
}

static void native_DistanceJoint2DComponent_length_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<DistanceJoint2DComponent>(uuid)) c->length = v; else if (TryBufferComponentWrite([uuid, v] { native_DistanceJoint2DComponent_length_set(uuid, v); })) {}
}

static float native_DistanceJoint2DComponent_frequency_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<DistanceJoint2DComponent>(uuid)) return c->frequency; return {};
}

static void native_DistanceJoint2DComponent_frequency_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<DistanceJoint2DComponent>(uuid)) c->frequency = v; else if (TryBufferComponentWrite([uuid, v] { native_DistanceJoint2DComponent_frequency_set(uuid, v); })) {}
}

static float native_DistanceJoint2DComponent_damping_ratio_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<DistanceJoint2DComponent>(uuid)) return c->damping_ratio; return {};
}

static void native_DistanceJoint2DComponent_damping_ratio_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<DistanceJoint2DComponent>(uuid)) c->damping_ratio = v; else if (TryBufferComponentWrite([uuid, v] { native_DistanceJoint2DComponent_damping_ratio_set(uuid, v); })) {}
}

static uint64_t native_FixedJoint2DComponent_target_entity_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<FixedJoint2DComponent>(uuid)) return (uint64_t)c->target_entity; return 0;
}

static void native_FixedJoint2DComponent_target_entity_set(uint64_t uuid, uint64_t v) {
    if (auto* c = TryGetComponent<FixedJoint2DComponent>(uuid)) c->target_entity = UUID(v); else if (TryBufferComponentWrite([uuid, v] { native_FixedJoint2DComponent_target_entity_set(uuid, v); })) {}
}

static void native_FixedJoint2DComponent_local_anchor_a_get(uint64_t uuid, float* x, float* y) {
    if (x) *x = 0; if (y) *y = 0; if (auto* c = TryGetComponent<FixedJoint2DComponent>(uuid)) { auto v = c->local_anchor_a; if (x) *x = v.x; if (y) *y = v.y; }
}

static void native_FixedJoint2DComponent_local_anchor_a_set(uint64_t uuid, float x, float y) {
    if (auto* c = TryGetComponent<FixedJoint2DComponent>(uuid)) c->local_anchor_a = {x, y}; else if (TryBufferComponentWrite([uuid, x, y] { native_FixedJoint2DComponent_local_anchor_a_set(uuid, x, y); })) {}
}

static void native_FixedJoint2DComponent_local_anchor_b_get(uint64_t uuid, float* x, float* y) {
    if (x) *x = 0; if (y) *y = 0; if (auto* c = TryGetComponent<FixedJoint2DComponent>(uuid)) { auto v = c->local_anchor_b; if (x) *x = v.x; if (y) *y = v.y; }
}

static void native_FixedJoint2DComponent_local_anchor_b_set(uint64_t uuid, float x, float y) {
    if (auto* c = TryGetComponent<FixedJoint2DComponent>(uuid)) c->local_anchor_b = {x, y}; else if (TryBufferComponentWrite([uuid, x, y] { native_FixedJoint2DComponent_local_anchor_b_set(uuid, x, y); })) {}
}

static float native_FixedJoint2DComponent_frequency_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<FixedJoint2DComponent>(uuid)) return c->frequency; return {};
}

static void native_FixedJoint2DComponent_frequency_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<FixedJoint2DComponent>(uuid)) c->frequency = v; else if (TryBufferComponentWrite([uuid, v] { native_FixedJoint2DComponent_frequency_set(uuid, v); })) {}
}

static float native_FixedJoint2DComponent_damping_ratio_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<FixedJoint2DComponent>(uuid)) return c->damping_ratio; return {};
}

static void native_FixedJoint2DComponent_damping_ratio_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<FixedJoint2DComponent>(uuid)) c->damping_ratio = v; else if (TryBufferComponentWrite([uuid, v] { native_FixedJoint2DComponent_damping_ratio_set(uuid, v); })) {}
}

static uint64_t native_RevoluteJoint2DComponent_target_entity_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<RevoluteJoint2DComponent>(uuid)) return (uint64_t)c->target_entity; return 0;
}

static void native_RevoluteJoint2DComponent_target_entity_set(uint64_t uuid, uint64_t v) {
    if (auto* c = TryGetComponent<RevoluteJoint2DComponent>(uuid)) c->target_entity = UUID(v); else if (TryBufferComponentWrite([uuid, v] { native_RevoluteJoint2DComponent_target_entity_set(uuid, v); })) {}
}

static void native_RevoluteJoint2DComponent_local_anchor_a_get(uint64_t uuid, float* x, float* y) {
    if (x) *x = 0; if (y) *y = 0; if (auto* c = TryGetComponent<RevoluteJoint2DComponent>(uuid)) { auto v = c->local_anchor_a; if (x) *x = v.x; if (y) *y = v.y; }
}

static void native_RevoluteJoint2DComponent_local_anchor_a_set(uint64_t uuid, float x, float y) {
    if (auto* c = TryGetComponent<RevoluteJoint2DComponent>(uuid)) c->local_anchor_a = {x, y}; else if (TryBufferComponentWrite([uuid, x, y] { native_RevoluteJoint2DComponent_local_anchor_a_set(uuid, x, y); })) {}
}

static void native_RevoluteJoint2DComponent_local_anchor_b_get(uint64_t uuid, float* x, float* y) {
    if (x) *x = 0; if (y) *y = 0; if (auto* c = TryGetComponent<RevoluteJoint2DComponent>(uuid)) { auto v = c->local_anchor_b; if (x) *x = v.x; if (y) *y = v.y; }
}

static void native_RevoluteJoint2DComponent_local_anchor_b_set(uint64_t uuid, float x, float y) {
    if (auto* c = TryGetComponent<RevoluteJoint2DComponent>(uuid)) c->local_anchor_b = {x, y}; else if (TryBufferComponentWrite([uuid, x, y] { native_RevoluteJoint2DComponent_local_anchor_b_set(uuid, x, y); })) {}
}

static bool native_RevoluteJoint2DComponent_enable_limit_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<RevoluteJoint2DComponent>(uuid)) return c->enable_limit; return {};
}

static void native_RevoluteJoint2DComponent_enable_limit_set(uint64_t uuid, bool v) {
    if (auto* c = TryGetComponent<RevoluteJoint2DComponent>(uuid)) c->enable_limit = v; else if (TryBufferComponentWrite([uuid, v] { native_RevoluteJoint2DComponent_enable_limit_set(uuid, v); })) {}
}

static float native_RevoluteJoint2DComponent_lower_angle_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<RevoluteJoint2DComponent>(uuid)) return c->lower_angle; return {};
}

static void native_RevoluteJoint2DComponent_lower_angle_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<RevoluteJoint2DComponent>(uuid)) c->lower_angle = v; else if (TryBufferComponentWrite([uuid, v] { native_RevoluteJoint2DComponent_lower_angle_set(uuid, v); })) {}
}

static float native_RevoluteJoint2DComponent_upper_angle_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<RevoluteJoint2DComponent>(uuid)) return c->upper_angle; return {};
}

static void native_RevoluteJoint2DComponent_upper_angle_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<RevoluteJoint2DComponent>(uuid)) c->upper_angle = v; else if (TryBufferComponentWrite([uuid, v] { native_RevoluteJoint2DComponent_upper_angle_set(uuid, v); })) {}
}

static bool native_RevoluteJoint2DComponent_enable_motor_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<RevoluteJoint2DComponent>(uuid)) return c->enable_motor; return {};
}

static void native_RevoluteJoint2DComponent_enable_motor_set(uint64_t uuid, bool v) {
    if (auto* c = TryGetComponent<RevoluteJoint2DComponent>(uuid)) c->enable_motor = v; else if (TryBufferComponentWrite([uuid, v] { native_RevoluteJoint2DComponent_enable_motor_set(uuid, v); })) {}
}

static float native_RevoluteJoint2DComponent_motor_speed_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<RevoluteJoint2DComponent>(uuid)) return c->motor_speed; return {};
}

static void native_RevoluteJoint2DComponent_motor_speed_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<RevoluteJoint2DComponent>(uuid)) c->motor_speed = v; else if (TryBufferComponentWrite([uuid, v] { native_RevoluteJoint2DComponent_motor_speed_set(uuid, v); })) {}
}

static float native_RevoluteJoint2DComponent_max_motor_torque_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<RevoluteJoint2DComponent>(uuid)) return c->max_motor_torque; return {};
}

static void native_RevoluteJoint2DComponent_max_motor_torque_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<RevoluteJoint2DComponent>(uuid)) c->max_motor_torque = v; else if (TryBufferComponentWrite([uuid, v] { native_RevoluteJoint2DComponent_max_motor_torque_set(uuid, v); })) {}
}

static uint64_t native_SliderJoint2DComponent_target_entity_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<SliderJoint2DComponent>(uuid)) return (uint64_t)c->target_entity; return 0;
}

static void native_SliderJoint2DComponent_target_entity_set(uint64_t uuid, uint64_t v) {
    if (auto* c = TryGetComponent<SliderJoint2DComponent>(uuid)) c->target_entity = UUID(v); else if (TryBufferComponentWrite([uuid, v] { native_SliderJoint2DComponent_target_entity_set(uuid, v); })) {}
}

static void native_SliderJoint2DComponent_local_anchor_a_get(uint64_t uuid, float* x, float* y) {
    if (x) *x = 0; if (y) *y = 0; if (auto* c = TryGetComponent<SliderJoint2DComponent>(uuid)) { auto v = c->local_anchor_a; if (x) *x = v.x; if (y) *y = v.y; }
}

static void native_SliderJoint2DComponent_local_anchor_a_set(uint64_t uuid, float x, float y) {
    if (auto* c = TryGetComponent<SliderJoint2DComponent>(uuid)) c->local_anchor_a = {x, y}; else if (TryBufferComponentWrite([uuid, x, y] { native_SliderJoint2DComponent_local_anchor_a_set(uuid, x, y); })) {}
}

static void native_SliderJoint2DComponent_local_anchor_b_get(uint64_t uuid, float* x, float* y) {
    if (x) *x = 0; if (y) *y = 0; if (auto* c = TryGetComponent<SliderJoint2DComponent>(uuid)) { auto v = c->local_anchor_b; if (x) *x = v.x; if (y) *y = v.y; }
}

static void native_SliderJoint2DComponent_local_anchor_b_set(uint64_t uuid, float x, float y) {
    if (auto* c = TryGetComponent<SliderJoint2DComponent>(uuid)) c->local_anchor_b = {x, y}; else if (TryBufferComponentWrite([uuid, x, y] { native_SliderJoint2DComponent_local_anchor_b_set(uuid, x, y); })) {}
}

static void native_SliderJoint2DComponent_axis_get(uint64_t uuid, float* x, float* y) {
    if (x) *x = 0; if (y) *y = 0; if (auto* c = TryGetComponent<SliderJoint2DComponent>(uuid)) { auto v = c->axis; if (x) *x = v.x; if (y) *y = v.y; }
}

static void native_SliderJoint2DComponent_axis_set(uint64_t uuid, float x, float y) {
    if (auto* c = TryGetComponent<SliderJoint2DComponent>(uuid)) c->axis = {x, y}; else if (TryBufferComponentWrite([uuid, x, y] { native_SliderJoint2DComponent_axis_set(uuid, x, y); })) {}
}

static bool native_SliderJoint2DComponent_enable_limit_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<SliderJoint2DComponent>(uuid)) return c->enable_limit; return {};
}

static void native_SliderJoint2DComponent_enable_limit_set(uint64_t uuid, bool v) {
    if (auto* c = TryGetComponent<SliderJoint2DComponent>(uuid)) c->enable_limit = v; else if (TryBufferComponentWrite([uuid, v] { native_SliderJoint2DComponent_enable_limit_set(uuid, v); })) {}
}

static float native_SliderJoint2DComponent_lower_translation_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<SliderJoint2DComponent>(uuid)) return c->lower_translation; return {};
}

static void native_SliderJoint2DComponent_lower_translation_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<SliderJoint2DComponent>(uuid)) c->lower_translation = v; else if (TryBufferComponentWrite([uuid, v] { native_SliderJoint2DComponent_lower_translation_set(uuid, v); })) {}
}

static float native_SliderJoint2DComponent_upper_translation_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<SliderJoint2DComponent>(uuid)) return c->upper_translation; return {};
}

static void native_SliderJoint2DComponent_upper_translation_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<SliderJoint2DComponent>(uuid)) c->upper_translation = v; else if (TryBufferComponentWrite([uuid, v] { native_SliderJoint2DComponent_upper_translation_set(uuid, v); })) {}
}

static bool native_SliderJoint2DComponent_enable_motor_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<SliderJoint2DComponent>(uuid)) return c->enable_motor; return {};
}

static void native_SliderJoint2DComponent_enable_motor_set(uint64_t uuid, bool v) {
    if (auto* c = TryGetComponent<SliderJoint2DComponent>(uuid)) c->enable_motor = v; else if (TryBufferComponentWrite([uuid, v] { native_SliderJoint2DComponent_enable_motor_set(uuid, v); })) {}
}

static float native_SliderJoint2DComponent_motor_speed_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<SliderJoint2DComponent>(uuid)) return c->motor_speed; return {};
}

static void native_SliderJoint2DComponent_motor_speed_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<SliderJoint2DComponent>(uuid)) c->motor_speed = v; else if (TryBufferComponentWrite([uuid, v] { native_SliderJoint2DComponent_motor_speed_set(uuid, v); })) {}
}

static float native_SliderJoint2DComponent_max_motor_force_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<SliderJoint2DComponent>(uuid)) return c->max_motor_force; return {};
}

static void native_SliderJoint2DComponent_max_motor_force_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<SliderJoint2DComponent>(uuid)) c->max_motor_force = v; else if (TryBufferComponentWrite([uuid, v] { native_SliderJoint2DComponent_max_motor_force_set(uuid, v); })) {}
}

static uint64_t native_WheelJoint2DComponent_target_entity_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<WheelJoint2DComponent>(uuid)) return (uint64_t)c->target_entity; return 0;
}

static void native_WheelJoint2DComponent_target_entity_set(uint64_t uuid, uint64_t v) {
    if (auto* c = TryGetComponent<WheelJoint2DComponent>(uuid)) c->target_entity = UUID(v); else if (TryBufferComponentWrite([uuid, v] { native_WheelJoint2DComponent_target_entity_set(uuid, v); })) {}
}

static void native_WheelJoint2DComponent_local_anchor_a_get(uint64_t uuid, float* x, float* y) {
    if (x) *x = 0; if (y) *y = 0; if (auto* c = TryGetComponent<WheelJoint2DComponent>(uuid)) { auto v = c->local_anchor_a; if (x) *x = v.x; if (y) *y = v.y; }
}

static void native_WheelJoint2DComponent_local_anchor_a_set(uint64_t uuid, float x, float y) {
    if (auto* c = TryGetComponent<WheelJoint2DComponent>(uuid)) c->local_anchor_a = {x, y}; else if (TryBufferComponentWrite([uuid, x, y] { native_WheelJoint2DComponent_local_anchor_a_set(uuid, x, y); })) {}
}

static void native_WheelJoint2DComponent_local_anchor_b_get(uint64_t uuid, float* x, float* y) {
    if (x) *x = 0; if (y) *y = 0; if (auto* c = TryGetComponent<WheelJoint2DComponent>(uuid)) { auto v = c->local_anchor_b; if (x) *x = v.x; if (y) *y = v.y; }
}

static void native_WheelJoint2DComponent_local_anchor_b_set(uint64_t uuid, float x, float y) {
    if (auto* c = TryGetComponent<WheelJoint2DComponent>(uuid)) c->local_anchor_b = {x, y}; else if (TryBufferComponentWrite([uuid, x, y] { native_WheelJoint2DComponent_local_anchor_b_set(uuid, x, y); })) {}
}

static void native_WheelJoint2DComponent_axis_get(uint64_t uuid, float* x, float* y) {
    if (x) *x = 0; if (y) *y = 0; if (auto* c = TryGetComponent<WheelJoint2DComponent>(uuid)) { auto v = c->axis; if (x) *x = v.x; if (y) *y = v.y; }
}

static void native_WheelJoint2DComponent_axis_set(uint64_t uuid, float x, float y) {
    if (auto* c = TryGetComponent<WheelJoint2DComponent>(uuid)) c->axis = {x, y}; else if (TryBufferComponentWrite([uuid, x, y] { native_WheelJoint2DComponent_axis_set(uuid, x, y); })) {}
}

static float native_WheelJoint2DComponent_frequency_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<WheelJoint2DComponent>(uuid)) return c->frequency; return {};
}

static void native_WheelJoint2DComponent_frequency_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<WheelJoint2DComponent>(uuid)) c->frequency = v; else if (TryBufferComponentWrite([uuid, v] { native_WheelJoint2DComponent_frequency_set(uuid, v); })) {}
}

static float native_WheelJoint2DComponent_damping_ratio_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<WheelJoint2DComponent>(uuid)) return c->damping_ratio; return {};
}

static void native_WheelJoint2DComponent_damping_ratio_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<WheelJoint2DComponent>(uuid)) c->damping_ratio = v; else if (TryBufferComponentWrite([uuid, v] { native_WheelJoint2DComponent_damping_ratio_set(uuid, v); })) {}
}

static bool native_WheelJoint2DComponent_enable_limit_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<WheelJoint2DComponent>(uuid)) return c->enable_limit; return {};
}

static void native_WheelJoint2DComponent_enable_limit_set(uint64_t uuid, bool v) {
    if (auto* c = TryGetComponent<WheelJoint2DComponent>(uuid)) c->enable_limit = v; else if (TryBufferComponentWrite([uuid, v] { native_WheelJoint2DComponent_enable_limit_set(uuid, v); })) {}
}

static float native_WheelJoint2DComponent_lower_translation_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<WheelJoint2DComponent>(uuid)) return c->lower_translation; return {};
}

static void native_WheelJoint2DComponent_lower_translation_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<WheelJoint2DComponent>(uuid)) c->lower_translation = v; else if (TryBufferComponentWrite([uuid, v] { native_WheelJoint2DComponent_lower_translation_set(uuid, v); })) {}
}

static float native_WheelJoint2DComponent_upper_translation_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<WheelJoint2DComponent>(uuid)) return c->upper_translation; return {};
}

static void native_WheelJoint2DComponent_upper_translation_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<WheelJoint2DComponent>(uuid)) c->upper_translation = v; else if (TryBufferComponentWrite([uuid, v] { native_WheelJoint2DComponent_upper_translation_set(uuid, v); })) {}
}

static bool native_WheelJoint2DComponent_enable_motor_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<WheelJoint2DComponent>(uuid)) return c->enable_motor; return {};
}

static void native_WheelJoint2DComponent_enable_motor_set(uint64_t uuid, bool v) {
    if (auto* c = TryGetComponent<WheelJoint2DComponent>(uuid)) c->enable_motor = v; else if (TryBufferComponentWrite([uuid, v] { native_WheelJoint2DComponent_enable_motor_set(uuid, v); })) {}
}

static float native_WheelJoint2DComponent_motor_speed_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<WheelJoint2DComponent>(uuid)) return c->motor_speed; return {};
}

static void native_WheelJoint2DComponent_motor_speed_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<WheelJoint2DComponent>(uuid)) c->motor_speed = v; else if (TryBufferComponentWrite([uuid, v] { native_WheelJoint2DComponent_motor_speed_set(uuid, v); })) {}
}

static float native_WheelJoint2DComponent_max_motor_torque_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<WheelJoint2DComponent>(uuid)) return c->max_motor_torque; return {};
}

static void native_WheelJoint2DComponent_max_motor_torque_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<WheelJoint2DComponent>(uuid)) c->max_motor_torque = v; else if (TryBufferComponentWrite([uuid, v] { native_WheelJoint2DComponent_max_motor_torque_set(uuid, v); })) {}
}

static void native_DirectionalLightComponent_color_get(uint64_t uuid, float* r, float* g, float* b, float* a) {
    if (r) *r = 1; if (g) *g = 1; if (b) *b = 1; if (a) *a = 1; if (auto* c = TryGetComponent<DirectionalLightComponent>(uuid)) { auto v = c->color; if (r) *r = v.r; if (g) *g = v.g; if (b) *b = v.b; if (a) *a = v.a; }
}

static void native_DirectionalLightComponent_color_set(uint64_t uuid, float r, float g, float b, float a) {
    if (auto* c = TryGetComponent<DirectionalLightComponent>(uuid)) c->color = {r, g, b, a}; else if (TryBufferComponentWrite([uuid, r, g, b, a] { native_DirectionalLightComponent_color_set(uuid, r, g, b, a); })) {}
}

static float native_DirectionalLightComponent_intensity_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<DirectionalLightComponent>(uuid)) return c->intensity; return {};
}

static void native_DirectionalLightComponent_intensity_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<DirectionalLightComponent>(uuid)) c->intensity = v; else if (TryBufferComponentWrite([uuid, v] { native_DirectionalLightComponent_intensity_set(uuid, v); })) {}
}

static void native_PointLightComponent_color_get(uint64_t uuid, float* r, float* g, float* b, float* a) {
    if (r) *r = 1; if (g) *g = 1; if (b) *b = 1; if (a) *a = 1; if (auto* c = TryGetComponent<PointLightComponent>(uuid)) { auto v = c->color; if (r) *r = v.r; if (g) *g = v.g; if (b) *b = v.b; if (a) *a = v.a; }
}

static void native_PointLightComponent_color_set(uint64_t uuid, float r, float g, float b, float a) {
    if (auto* c = TryGetComponent<PointLightComponent>(uuid)) c->color = {r, g, b, a}; else if (TryBufferComponentWrite([uuid, r, g, b, a] { native_PointLightComponent_color_set(uuid, r, g, b, a); })) {}
}

static float native_PointLightComponent_intensity_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<PointLightComponent>(uuid)) return c->intensity; return {};
}

static void native_PointLightComponent_intensity_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<PointLightComponent>(uuid)) c->intensity = v; else if (TryBufferComponentWrite([uuid, v] { native_PointLightComponent_intensity_set(uuid, v); })) {}
}

static float native_PointLightComponent_radius_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<PointLightComponent>(uuid)) return c->radius; return {};
}

static void native_PointLightComponent_radius_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<PointLightComponent>(uuid)) c->radius = v; else if (TryBufferComponentWrite([uuid, v] { native_PointLightComponent_radius_set(uuid, v); })) {}
}

static float native_PointLightComponent_range_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<PointLightComponent>(uuid)) return c->range; return {};
}

static void native_PointLightComponent_range_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<PointLightComponent>(uuid)) c->range = v; else if (TryBufferComponentWrite([uuid, v] { native_PointLightComponent_range_set(uuid, v); })) {}
}

static void native_SpotLightComponent_color_get(uint64_t uuid, float* r, float* g, float* b, float* a) {
    if (r) *r = 1; if (g) *g = 1; if (b) *b = 1; if (a) *a = 1; if (auto* c = TryGetComponent<SpotLightComponent>(uuid)) { auto v = c->color; if (r) *r = v.r; if (g) *g = v.g; if (b) *b = v.b; if (a) *a = v.a; }
}

static void native_SpotLightComponent_color_set(uint64_t uuid, float r, float g, float b, float a) {
    if (auto* c = TryGetComponent<SpotLightComponent>(uuid)) c->color = {r, g, b, a}; else if (TryBufferComponentWrite([uuid, r, g, b, a] { native_SpotLightComponent_color_set(uuid, r, g, b, a); })) {}
}

static float native_SpotLightComponent_intensity_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<SpotLightComponent>(uuid)) return c->intensity; return {};
}

static void native_SpotLightComponent_intensity_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<SpotLightComponent>(uuid)) c->intensity = v; else if (TryBufferComponentWrite([uuid, v] { native_SpotLightComponent_intensity_set(uuid, v); })) {}
}

static float native_SpotLightComponent_radius_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<SpotLightComponent>(uuid)) return c->radius; return {};
}

static void native_SpotLightComponent_radius_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<SpotLightComponent>(uuid)) c->radius = v; else if (TryBufferComponentWrite([uuid, v] { native_SpotLightComponent_radius_set(uuid, v); })) {}
}

static float native_SpotLightComponent_range_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<SpotLightComponent>(uuid)) return c->range; return {};
}

static void native_SpotLightComponent_range_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<SpotLightComponent>(uuid)) c->range = v; else if (TryBufferComponentWrite([uuid, v] { native_SpotLightComponent_range_set(uuid, v); })) {}
}

static float native_SpotLightComponent_inner_angle_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<SpotLightComponent>(uuid)) return c->inner_angle; return {};
}

static void native_SpotLightComponent_inner_angle_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<SpotLightComponent>(uuid)) c->inner_angle = v; else if (TryBufferComponentWrite([uuid, v] { native_SpotLightComponent_inner_angle_set(uuid, v); })) {}
}

static float native_SpotLightComponent_outer_angle_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<SpotLightComponent>(uuid)) return c->outer_angle; return {};
}

static void native_SpotLightComponent_outer_angle_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<SpotLightComponent>(uuid)) c->outer_angle = v; else if (TryBufferComponentWrite([uuid, v] { native_SpotLightComponent_outer_angle_set(uuid, v); })) {}
}

static void native_LineRendererComponent_direction_get(uint64_t uuid, float* x, float* y) {
    if (x) *x = 0; if (y) *y = 0; if (auto* c = TryGetComponent<LineRendererComponent>(uuid)) { auto v = c->direction; if (x) *x = v.x; if (y) *y = v.y; }
}

static void native_LineRendererComponent_direction_set(uint64_t uuid, float x, float y) {
    if (auto* c = TryGetComponent<LineRendererComponent>(uuid)) c->direction = {x, y}; else if (TryBufferComponentWrite([uuid, x, y] { native_LineRendererComponent_direction_set(uuid, x, y); })) {}
}

static float native_LineRendererComponent_length_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<LineRendererComponent>(uuid)) return c->length; return {};
}

static void native_LineRendererComponent_length_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<LineRendererComponent>(uuid)) c->length = v; else if (TryBufferComponentWrite([uuid, v] { native_LineRendererComponent_length_set(uuid, v); })) {}
}

static float native_LineRendererComponent_thickness_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<LineRendererComponent>(uuid)) return c->thickness; return {};
}

static void native_LineRendererComponent_thickness_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<LineRendererComponent>(uuid)) c->thickness = v; else if (TryBufferComponentWrite([uuid, v] { native_LineRendererComponent_thickness_set(uuid, v); })) {}
}

static void native_LineRendererComponent_color_get(uint64_t uuid, float* r, float* g, float* b, float* a) {
    if (r) *r = 1; if (g) *g = 1; if (b) *b = 1; if (a) *a = 1; if (auto* c = TryGetComponent<LineRendererComponent>(uuid)) { auto v = c->color; if (r) *r = v.r; if (g) *g = v.g; if (b) *b = v.b; if (a) *a = v.a; }
}

static void native_LineRendererComponent_color_set(uint64_t uuid, float r, float g, float b, float a) {
    if (auto* c = TryGetComponent<LineRendererComponent>(uuid)) c->color = {r, g, b, a}; else if (TryBufferComponentWrite([uuid, r, g, b, a] { native_LineRendererComponent_color_set(uuid, r, g, b, a); })) {}
}

static int native_MeshRendererComponent_mesh_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<MeshRendererComponent>(uuid)) { if (auto* obj = c->mesh.get()) return (int)obj->getInstanceID(); } return 0;
}

static void native_MeshRendererComponent_mesh_set(uint64_t uuid, int v) {
    if (auto* c = TryGetComponent<MeshRendererComponent>(uuid)) {
    if (v == 0) {
        c->mesh = {};
        c->dirty = true;
        return;
    }
    if (auto* obj = Object::FindObjectFromInstanceID((InstanceID)v)) {
        c->mesh = PPtr<Mesh>(static_cast<Mesh*>(obj));
        c->dirty = true;
        return;
    }
    DO_ERROR("MeshRendererComponent.mesh: invalid object instance id {}", v);
    c->mesh = {};
        c->dirty = true;
} else if (TryBufferComponentWrite([uuid, v] { native_MeshRendererComponent_mesh_set(uuid, v); })) {}
}

static int native_MeshRendererComponent_section_index_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<MeshRendererComponent>(uuid)) return c->section_index; return {};
}

static void native_MeshRendererComponent_section_index_set(uint64_t uuid, int v) {
    if (auto* c = TryGetComponent<MeshRendererComponent>(uuid)) c->section_index = v; else if (TryBufferComponentWrite([uuid, v] { native_MeshRendererComponent_section_index_set(uuid, v); })) {}
}

static bool native_MeshRendererComponent_visible_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<MeshRendererComponent>(uuid)) return c->visible; return {};
}

static void native_MeshRendererComponent_visible_set(uint64_t uuid, bool v) {
    if (auto* c = TryGetComponent<MeshRendererComponent>(uuid)) c->visible = v; else if (TryBufferComponentWrite([uuid, v] { native_MeshRendererComponent_visible_set(uuid, v); })) {}
}

static bool native_MeshRendererComponent_cast_shadow_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<MeshRendererComponent>(uuid)) return c->cast_shadow; return {};
}

static void native_MeshRendererComponent_cast_shadow_set(uint64_t uuid, bool v) {
    if (auto* c = TryGetComponent<MeshRendererComponent>(uuid)) c->cast_shadow = v; else if (TryBufferComponentWrite([uuid, v] { native_MeshRendererComponent_cast_shadow_set(uuid, v); })) {}
}

static int native_PrefabInstanceComponent_prefab_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<PrefabInstanceComponent>(uuid)) { if (auto* obj = c->prefab.get()) return (int)obj->getInstanceID(); } return 0;
}

static void native_PrefabInstanceComponent_prefab_set(uint64_t uuid, int v) {
    if (auto* c = TryGetComponent<PrefabInstanceComponent>(uuid)) {
    if (v == 0) {
        c->prefab = {};
        return;
    }
    if (auto* obj = Object::FindObjectFromInstanceID((InstanceID)v)) {
        c->prefab = PPtr<Prefab>(static_cast<Prefab*>(obj));
        return;
    }
    DO_ERROR("PrefabInstanceComponent.prefab: invalid object instance id {}", v);
    c->prefab = {};
} else if (TryBufferComponentWrite([uuid, v] { native_PrefabInstanceComponent_prefab_set(uuid, v); })) {}
}

static void native_PrefabInstanceComponent_position_get(uint64_t uuid, float* x, float* y, float* z) {
    if (x) *x = 0; if (y) *y = 0; if (z) *z = 0; if (auto* c = TryGetComponent<PrefabInstanceComponent>(uuid)) { auto v = c->position; if (x) *x = v.x; if (y) *y = v.y; if (z) *z = v.z; }
}

static void native_PrefabInstanceComponent_position_set(uint64_t uuid, float x, float y, float z) {
    if (auto* c = TryGetComponent<PrefabInstanceComponent>(uuid)) c->position = {x, y, z}; else if (TryBufferComponentWrite([uuid, x, y, z] { native_PrefabInstanceComponent_position_set(uuid, x, y, z); })) {}
}

static void native_PrefabInstanceComponent_rotation_get(uint64_t uuid, float* x, float* y, float* z) {
    if (x) *x = 0; if (y) *y = 0; if (z) *z = 0; if (auto* c = TryGetComponent<PrefabInstanceComponent>(uuid)) { auto v = c->rotation; if (x) *x = v.x; if (y) *y = v.y; if (z) *z = v.z; }
}

static void native_PrefabInstanceComponent_rotation_set(uint64_t uuid, float x, float y, float z) {
    if (auto* c = TryGetComponent<PrefabInstanceComponent>(uuid)) c->rotation = {x, y, z}; else if (TryBufferComponentWrite([uuid, x, y, z] { native_PrefabInstanceComponent_rotation_set(uuid, x, y, z); })) {}
}

static void native_PrefabInstanceComponent_scale_get(uint64_t uuid, float* x, float* y, float* z) {
    if (x) *x = 0; if (y) *y = 0; if (z) *z = 0; if (auto* c = TryGetComponent<PrefabInstanceComponent>(uuid)) { auto v = c->scale; if (x) *x = v.x; if (y) *y = v.y; if (z) *z = v.z; }
}

static void native_PrefabInstanceComponent_scale_set(uint64_t uuid, float x, float y, float z) {
    if (auto* c = TryGetComponent<PrefabInstanceComponent>(uuid)) c->scale = {x, y, z}; else if (TryBufferComponentWrite([uuid, x, y, z] { native_PrefabInstanceComponent_scale_set(uuid, x, y, z); })) {}
}

static const char* native_PrefabInstanceComponent_overrides_get(uint64_t uuid) {
    DEF_STR_RET(PrefabInstanceComponent_overrides); auto* c = TryGetComponent<PrefabInstanceComponent>(uuid); if (c) { _s_PrefabInstanceComponent_overrides = c->overrides; return _s_PrefabInstanceComponent_overrides.c_str(); } return "";
}

static void native_PrefabInstanceComponent_overrides_set(uint64_t uuid, const char* v) {
    if (auto* c = TryGetComponent<PrefabInstanceComponent>(uuid)) { if (v) c->overrides = v; } else if (TryBufferComponentWrite([uuid, _v = std::string(v ? v : "")] { native_PrefabInstanceComponent_overrides_set(uuid, _v.c_str()); })) {}
}

static void native_RectRendererComponent_size_get(uint64_t uuid, float* x, float* y) {
    if (x) *x = 0; if (y) *y = 0; if (auto* c = TryGetComponent<RectRendererComponent>(uuid)) { auto v = c->size; if (x) *x = v.x; if (y) *y = v.y; }
}

static void native_RectRendererComponent_size_set(uint64_t uuid, float x, float y) {
    if (auto* c = TryGetComponent<RectRendererComponent>(uuid)) c->size = {x, y}; else if (TryBufferComponentWrite([uuid, x, y] { native_RectRendererComponent_size_set(uuid, x, y); })) {}
}

static void native_RectRendererComponent_color_get(uint64_t uuid, float* r, float* g, float* b, float* a) {
    if (r) *r = 1; if (g) *g = 1; if (b) *b = 1; if (a) *a = 1; if (auto* c = TryGetComponent<RectRendererComponent>(uuid)) { auto v = c->color; if (r) *r = v.r; if (g) *g = v.g; if (b) *b = v.b; if (a) *a = v.a; }
}

static void native_RectRendererComponent_color_set(uint64_t uuid, float r, float g, float b, float a) {
    if (auto* c = TryGetComponent<RectRendererComponent>(uuid)) c->color = {r, g, b, a}; else if (TryBufferComponentWrite([uuid, r, g, b, a] { native_RectRendererComponent_color_set(uuid, r, g, b, a); })) {}
}

static float native_RectRendererComponent_thickness_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<RectRendererComponent>(uuid)) return c->thickness; return {};
}

static void native_RectRendererComponent_thickness_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<RectRendererComponent>(uuid)) c->thickness = v; else if (TryBufferComponentWrite([uuid, v] { native_RectRendererComponent_thickness_set(uuid, v); })) {}
}

static float native_Rigidbody2DComponent_gravity_scale_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<Rigidbody2DComponent>(uuid)) return c->gravity_scale; return {};
}

static void native_Rigidbody2DComponent_gravity_scale_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<Rigidbody2DComponent>(uuid)) c->gravity_scale = v; else if (TryBufferComponentWrite([uuid, v] { native_Rigidbody2DComponent_gravity_scale_set(uuid, v); })) {}
}

static float native_Rigidbody2DComponent_linear_drag_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<Rigidbody2DComponent>(uuid)) return c->linear_drag; return {};
}

static void native_Rigidbody2DComponent_linear_drag_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<Rigidbody2DComponent>(uuid)) c->linear_drag = v; else if (TryBufferComponentWrite([uuid, v] { native_Rigidbody2DComponent_linear_drag_set(uuid, v); })) {}
}

static float native_Rigidbody2DComponent_angular_drag_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<Rigidbody2DComponent>(uuid)) return c->angular_drag; return {};
}

static void native_Rigidbody2DComponent_angular_drag_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<Rigidbody2DComponent>(uuid)) c->angular_drag = v; else if (TryBufferComponentWrite([uuid, v] { native_Rigidbody2DComponent_angular_drag_set(uuid, v); })) {}
}

static bool native_Rigidbody2DComponent_fixed_rotation_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<Rigidbody2DComponent>(uuid)) return c->fixed_rotation; return {};
}

static void native_Rigidbody2DComponent_fixed_rotation_set(uint64_t uuid, bool v) {
    if (auto* c = TryGetComponent<Rigidbody2DComponent>(uuid)) c->fixed_rotation = v; else if (TryBufferComponentWrite([uuid, v] { native_Rigidbody2DComponent_fixed_rotation_set(uuid, v); })) {}
}

static float native_RigidbodyComponent_gravity_scale_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<RigidbodyComponent>(uuid)) return c->gravity_scale; return {};
}

static void native_RigidbodyComponent_gravity_scale_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<RigidbodyComponent>(uuid)) c->gravity_scale = v; else if (TryBufferComponentWrite([uuid, v] { native_RigidbodyComponent_gravity_scale_set(uuid, v); })) {}
}

static float native_RigidbodyComponent_linear_damping_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<RigidbodyComponent>(uuid)) return c->linear_damping; return {};
}

static void native_RigidbodyComponent_linear_damping_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<RigidbodyComponent>(uuid)) c->linear_damping = v; else if (TryBufferComponentWrite([uuid, v] { native_RigidbodyComponent_linear_damping_set(uuid, v); })) {}
}

static float native_RigidbodyComponent_angular_damping_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<RigidbodyComponent>(uuid)) return c->angular_damping; return {};
}

static void native_RigidbodyComponent_angular_damping_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<RigidbodyComponent>(uuid)) c->angular_damping = v; else if (TryBufferComponentWrite([uuid, v] { native_RigidbodyComponent_angular_damping_set(uuid, v); })) {}
}

static float native_RigidbodyComponent_mass_override_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<RigidbodyComponent>(uuid)) return c->mass_override; return {};
}

static void native_RigidbodyComponent_mass_override_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<RigidbodyComponent>(uuid)) c->mass_override = v; else if (TryBufferComponentWrite([uuid, v] { native_RigidbodyComponent_mass_override_set(uuid, v); })) {}
}

static bool native_RigidbodyComponent_lock_rotation_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<RigidbodyComponent>(uuid)) return c->lock_rotation; return {};
}

static void native_RigidbodyComponent_lock_rotation_set(uint64_t uuid, bool v) {
    if (auto* c = TryGetComponent<RigidbodyComponent>(uuid)) c->lock_rotation = v; else if (TryBufferComponentWrite([uuid, v] { native_RigidbodyComponent_lock_rotation_set(uuid, v); })) {}
}

static bool native_RigidbodyComponent_is_bullet_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<RigidbodyComponent>(uuid)) return c->is_bullet; return {};
}

static void native_RigidbodyComponent_is_bullet_set(uint64_t uuid, bool v) {
    if (auto* c = TryGetComponent<RigidbodyComponent>(uuid)) c->is_bullet = v; else if (TryBufferComponentWrite([uuid, v] { native_RigidbodyComponent_is_bullet_set(uuid, v); })) {}
}

static bool native_RigidbodyComponent_enabled_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<RigidbodyComponent>(uuid)) return c->enabled; return {};
}

static void native_RigidbodyComponent_enabled_set(uint64_t uuid, bool v) {
    if (auto* c = TryGetComponent<RigidbodyComponent>(uuid)) c->enabled = v; else if (TryBufferComponentWrite([uuid, v] { native_RigidbodyComponent_enabled_set(uuid, v); })) {}
}

static int native_SkyLightComponent_cubemap_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<SkyLightComponent>(uuid)) { if (auto* obj = c->cubemap.get()) return (int)obj->getInstanceID(); } return 0;
}

static void native_SkyLightComponent_cubemap_set(uint64_t uuid, int v) {
    if (auto* c = TryGetComponent<SkyLightComponent>(uuid)) {
    if (v == 0) {
        c->cubemap = {};
        c->dirty = true;
        return;
    }
    if (auto* obj = Object::FindObjectFromInstanceID((InstanceID)v)) {
        c->cubemap = PPtr<TextureCubemap>(static_cast<TextureCubemap*>(obj));
        c->dirty = true;
        return;
    }
    DO_ERROR("SkyLightComponent.cubemap: invalid object instance id {}", v);
    c->cubemap = {};
        c->dirty = true;
} else if (TryBufferComponentWrite([uuid, v] { native_SkyLightComponent_cubemap_set(uuid, v); })) {}
}

static float native_SkyLightComponent_intensity_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<SkyLightComponent>(uuid)) return c->intensity; return {};
}

static void native_SkyLightComponent_intensity_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<SkyLightComponent>(uuid)) c->intensity = v; else if (TryBufferComponentWrite([uuid, v] { native_SkyLightComponent_intensity_set(uuid, v); })) {}
}

static void native_SphereColliderComponent_offset_get(uint64_t uuid, float* x, float* y, float* z) {
    if (x) *x = 0; if (y) *y = 0; if (z) *z = 0; if (auto* c = TryGetComponent<SphereColliderComponent>(uuid)) { auto v = c->offset; if (x) *x = v.x; if (y) *y = v.y; if (z) *z = v.z; }
}

static void native_SphereColliderComponent_offset_set(uint64_t uuid, float x, float y, float z) {
    if (auto* c = TryGetComponent<SphereColliderComponent>(uuid)) c->offset = {x, y, z}; else if (TryBufferComponentWrite([uuid, x, y, z] { native_SphereColliderComponent_offset_set(uuid, x, y, z); })) {}
}

static void native_SphereColliderComponent_rotation_get(uint64_t uuid, float* x, float* y, float* z) {
    if (x) *x = 0; if (y) *y = 0; if (z) *z = 0; if (auto* c = TryGetComponent<SphereColliderComponent>(uuid)) { auto v = c->rotation; if (x) *x = v.x; if (y) *y = v.y; if (z) *z = v.z; }
}

static void native_SphereColliderComponent_rotation_set(uint64_t uuid, float x, float y, float z) {
    if (auto* c = TryGetComponent<SphereColliderComponent>(uuid)) c->rotation = {x, y, z}; else if (TryBufferComponentWrite([uuid, x, y, z] { native_SphereColliderComponent_rotation_set(uuid, x, y, z); })) {}
}

static float native_SphereColliderComponent_radius_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<SphereColliderComponent>(uuid)) return c->radius; return {};
}

static void native_SphereColliderComponent_radius_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<SphereColliderComponent>(uuid)) c->radius = v; else if (TryBufferComponentWrite([uuid, v] { native_SphereColliderComponent_radius_set(uuid, v); })) {}
}

static bool native_SphereColliderComponent_is_sensor_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<SphereColliderComponent>(uuid)) return c->is_sensor; return {};
}

static void native_SphereColliderComponent_is_sensor_set(uint64_t uuid, bool v) {
    if (auto* c = TryGetComponent<SphereColliderComponent>(uuid)) c->is_sensor = v; else if (TryBufferComponentWrite([uuid, v] { native_SphereColliderComponent_is_sensor_set(uuid, v); })) {}
}

static uint native_SphereColliderComponent_layer_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<SphereColliderComponent>(uuid)) return c->layer; return {};
}

static void native_SphereColliderComponent_layer_set(uint64_t uuid, uint v) {
    if (auto* c = TryGetComponent<SphereColliderComponent>(uuid)) c->layer = v; else if (TryBufferComponentWrite([uuid, v] { native_SphereColliderComponent_layer_set(uuid, v); })) {}
}

static uint native_SphereColliderComponent_mask_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<SphereColliderComponent>(uuid)) return c->mask; return {};
}

static void native_SphereColliderComponent_mask_set(uint64_t uuid, uint v) {
    if (auto* c = TryGetComponent<SphereColliderComponent>(uuid)) c->mask = v; else if (TryBufferComponentWrite([uuid, v] { native_SphereColliderComponent_mask_set(uuid, v); })) {}
}

static float native_SphereColliderComponent_density_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<SphereColliderComponent>(uuid)) return c->density; return {};
}

static void native_SphereColliderComponent_density_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<SphereColliderComponent>(uuid)) c->density = v; else if (TryBufferComponentWrite([uuid, v] { native_SphereColliderComponent_density_set(uuid, v); })) {}
}

static float native_SphereColliderComponent_friction_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<SphereColliderComponent>(uuid)) return c->friction; return {};
}

static void native_SphereColliderComponent_friction_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<SphereColliderComponent>(uuid)) c->friction = v; else if (TryBufferComponentWrite([uuid, v] { native_SphereColliderComponent_friction_set(uuid, v); })) {}
}

static float native_SphereColliderComponent_restitution_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<SphereColliderComponent>(uuid)) return c->restitution; return {};
}

static void native_SphereColliderComponent_restitution_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<SphereColliderComponent>(uuid)) c->restitution = v; else if (TryBufferComponentWrite([uuid, v] { native_SphereColliderComponent_restitution_set(uuid, v); })) {}
}

static int native_SpriteRendererComponent_sprite_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<SpriteRendererComponent>(uuid)) { if (auto* obj = c->sprite.get()) return (int)obj->getInstanceID(); } return 0;
}

static void native_SpriteRendererComponent_sprite_set(uint64_t uuid, int v) {
    if (auto* c = TryGetComponent<SpriteRendererComponent>(uuid)) {
    if (v == 0) {
        c->sprite = {};
        c->dirty = true;
        return;
    }
    if (auto* obj = Object::FindObjectFromInstanceID((InstanceID)v)) {
        c->sprite = PPtr<Sprite>(static_cast<Sprite*>(obj));
        c->dirty = true;
        return;
    }
    DO_ERROR("SpriteRendererComponent.sprite: invalid object instance id {}", v);
    c->sprite = {};
        c->dirty = true;
} else if (TryBufferComponentWrite([uuid, v] { native_SpriteRendererComponent_sprite_set(uuid, v); })) {}
}

static bool native_SpriteRendererComponent_flip_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<SpriteRendererComponent>(uuid)) return c->flip; return {};
}

static void native_SpriteRendererComponent_flip_set(uint64_t uuid, bool v) {
    if (auto* c = TryGetComponent<SpriteRendererComponent>(uuid)) c->flip = v; else if (TryBufferComponentWrite([uuid, v] { native_SpriteRendererComponent_flip_set(uuid, v); })) {}
}

static void native_SpriteRendererComponent_pivot_get(uint64_t uuid, float* x, float* y) {
    if (x) *x = 0; if (y) *y = 0; if (auto* c = TryGetComponent<SpriteRendererComponent>(uuid)) { auto v = c->pivot; if (x) *x = v.x; if (y) *y = v.y; }
}

static void native_SpriteRendererComponent_pivot_set(uint64_t uuid, float x, float y) {
    if (auto* c = TryGetComponent<SpriteRendererComponent>(uuid)) c->pivot = {x, y}; else if (TryBufferComponentWrite([uuid, x, y] { native_SpriteRendererComponent_pivot_set(uuid, x, y); })) {}
}

static float native_SpriteRendererComponent_depth_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<SpriteRendererComponent>(uuid)) return c->depth; return {};
}

static void native_SpriteRendererComponent_depth_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<SpriteRendererComponent>(uuid)) c->depth = v; else if (TryBufferComponentWrite([uuid, v] { native_SpriteRendererComponent_depth_set(uuid, v); })) {}
}

static void native_SpriteRendererComponent_color_get(uint64_t uuid, float* r, float* g, float* b, float* a) {
    if (r) *r = 1; if (g) *g = 1; if (b) *b = 1; if (a) *a = 1; if (auto* c = TryGetComponent<SpriteRendererComponent>(uuid)) { auto v = c->color; if (r) *r = v.r; if (g) *g = v.g; if (b) *b = v.b; if (a) *a = v.a; }
}

static void native_SpriteRendererComponent_color_set(uint64_t uuid, float r, float g, float b, float a) {
    if (auto* c = TryGetComponent<SpriteRendererComponent>(uuid)) c->color = {r, g, b, a}; else if (TryBufferComponentWrite([uuid, r, g, b, a] { native_SpriteRendererComponent_color_set(uuid, r, g, b, a); })) {}
}

static int native_SpriteRendererComponent_sorting_layer_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<SpriteRendererComponent>(uuid)) return c->sorting_layer; return {};
}

static void native_SpriteRendererComponent_sorting_layer_set(uint64_t uuid, int v) {
    if (auto* c = TryGetComponent<SpriteRendererComponent>(uuid)) c->sorting_layer = v; else if (TryBufferComponentWrite([uuid, v] { native_SpriteRendererComponent_sorting_layer_set(uuid, v); })) {}
}

static int native_SpriteRendererComponent_order_in_layer_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<SpriteRendererComponent>(uuid)) return c->order_in_layer; return {};
}

static void native_SpriteRendererComponent_order_in_layer_set(uint64_t uuid, int v) {
    if (auto* c = TryGetComponent<SpriteRendererComponent>(uuid)) c->order_in_layer = v; else if (TryBufferComponentWrite([uuid, v] { native_SpriteRendererComponent_order_in_layer_set(uuid, v); })) {}
}

static const char* native_TagComponent_tag_get(uint64_t uuid) {
    DEF_STR_RET(TagComponent_tag); auto* c = TryGetComponent<TagComponent>(uuid); if (c) { _s_TagComponent_tag = c->getTag(); return _s_TagComponent_tag.c_str(); } return "";
}

static void native_TagComponent_tag_set(uint64_t uuid, const char* v) {
    if (auto* c = TryGetComponent<TagComponent>(uuid)) { if (v) c->setTag(v); } else if (TryBufferComponentWrite([uuid, _v = std::string(v ? v : "")] { native_TagComponent_tag_set(uuid, _v.c_str()); })) {}
}

static const char* native_TileLayerComponent_layer_name_get(uint64_t uuid) {
    DEF_STR_RET(TileLayerComponent_layer_name); auto* c = TryGetComponent<TileLayerComponent>(uuid); if (c) { _s_TileLayerComponent_layer_name = c->layer_name; return _s_TileLayerComponent_layer_name.c_str(); } return "";
}

static void native_TileLayerComponent_layer_name_set(uint64_t uuid, const char* v) {
    if (auto* c = TryGetComponent<TileLayerComponent>(uuid)) { if (v) c->layer_name = v; } else if (TryBufferComponentWrite([uuid, _v = std::string(v ? v : "")] { native_TileLayerComponent_layer_name_set(uuid, _v.c_str()); })) {}
}

static uint native_TileLayerComponent_layer_width_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<TileLayerComponent>(uuid)) return c->layer_width; return {};
}

static void native_TileLayerComponent_layer_width_set(uint64_t uuid, uint v) {
    if (auto* c = TryGetComponent<TileLayerComponent>(uuid)) c->layer_width = v; else if (TryBufferComponentWrite([uuid, v] { native_TileLayerComponent_layer_width_set(uuid, v); })) {}
}

static uint native_TileLayerComponent_layer_height_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<TileLayerComponent>(uuid)) return c->layer_height; return {};
}

static void native_TileLayerComponent_layer_height_set(uint64_t uuid, uint v) {
    if (auto* c = TryGetComponent<TileLayerComponent>(uuid)) c->layer_height = v; else if (TryBufferComponentWrite([uuid, v] { native_TileLayerComponent_layer_height_set(uuid, v); })) {}
}

static bool native_TileLayerComponent_visible_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<TileLayerComponent>(uuid)) return c->visible; return {};
}

static void native_TileLayerComponent_visible_set(uint64_t uuid, bool v) {
    if (auto* c = TryGetComponent<TileLayerComponent>(uuid)) c->visible = v; else if (TryBufferComponentWrite([uuid, v] { native_TileLayerComponent_visible_set(uuid, v); })) {}
}

static float native_TileLayerComponent_opacity_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<TileLayerComponent>(uuid)) return c->opacity; return {};
}

static void native_TileLayerComponent_opacity_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<TileLayerComponent>(uuid)) c->opacity = v; else if (TryBufferComponentWrite([uuid, v] { native_TileLayerComponent_opacity_set(uuid, v); })) {}
}

static int native_TileLayerComponent_offset_x_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<TileLayerComponent>(uuid)) return c->offset_x; return {};
}

static void native_TileLayerComponent_offset_x_set(uint64_t uuid, int v) {
    if (auto* c = TryGetComponent<TileLayerComponent>(uuid)) c->offset_x = v; else if (TryBufferComponentWrite([uuid, v] { native_TileLayerComponent_offset_x_set(uuid, v); })) {}
}

static int native_TileLayerComponent_offset_y_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<TileLayerComponent>(uuid)) return c->offset_y; return {};
}

static void native_TileLayerComponent_offset_y_set(uint64_t uuid, int v) {
    if (auto* c = TryGetComponent<TileLayerComponent>(uuid)) c->offset_y = v; else if (TryBufferComponentWrite([uuid, v] { native_TileLayerComponent_offset_y_set(uuid, v); })) {}
}

static int native_TileLayerComponent_sorting_layer_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<TileLayerComponent>(uuid)) return c->sorting_layer; return {};
}

static void native_TileLayerComponent_sorting_layer_set(uint64_t uuid, int v) {
    if (auto* c = TryGetComponent<TileLayerComponent>(uuid)) c->sorting_layer = v; else if (TryBufferComponentWrite([uuid, v] { native_TileLayerComponent_sorting_layer_set(uuid, v); })) {}
}

static int native_TileLayerComponent_order_in_layer_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<TileLayerComponent>(uuid)) return c->order_in_layer; return {};
}

static void native_TileLayerComponent_order_in_layer_set(uint64_t uuid, int v) {
    if (auto* c = TryGetComponent<TileLayerComponent>(uuid)) c->order_in_layer = v; else if (TryBufferComponentWrite([uuid, v] { native_TileLayerComponent_order_in_layer_set(uuid, v); })) {}
}

static uint native_TilemapComponent_map_width_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<TilemapComponent>(uuid)) return c->map_width; return {};
}

static void native_TilemapComponent_map_width_set(uint64_t uuid, uint v) {
    if (auto* c = TryGetComponent<TilemapComponent>(uuid)) c->map_width = v; else if (TryBufferComponentWrite([uuid, v] { native_TilemapComponent_map_width_set(uuid, v); })) {}
}

static uint native_TilemapComponent_map_height_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<TilemapComponent>(uuid)) return c->map_height; return {};
}

static void native_TilemapComponent_map_height_set(uint64_t uuid, uint v) {
    if (auto* c = TryGetComponent<TilemapComponent>(uuid)) c->map_height = v; else if (TryBufferComponentWrite([uuid, v] { native_TilemapComponent_map_height_set(uuid, v); })) {}
}

static uint native_TilemapComponent_tile_width_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<TilemapComponent>(uuid)) return c->tile_width; return {};
}

static void native_TilemapComponent_tile_width_set(uint64_t uuid, uint v) {
    if (auto* c = TryGetComponent<TilemapComponent>(uuid)) c->tile_width = v; else if (TryBufferComponentWrite([uuid, v] { native_TilemapComponent_tile_width_set(uuid, v); })) {}
}

static uint native_TilemapComponent_tile_height_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<TilemapComponent>(uuid)) return c->tile_height; return {};
}

static void native_TilemapComponent_tile_height_set(uint64_t uuid, uint v) {
    if (auto* c = TryGetComponent<TilemapComponent>(uuid)) c->tile_height = v; else if (TryBufferComponentWrite([uuid, v] { native_TilemapComponent_tile_height_set(uuid, v); })) {}
}

static float native_TilemapComponent_pixels_per_unit_get(uint64_t uuid) {
    if (auto* c = TryGetComponent<TilemapComponent>(uuid)) return c->getPixelsPerUnit(); return {};
}

static void native_TilemapComponent_pixels_per_unit_set(uint64_t uuid, float v) {
    if (auto* c = TryGetComponent<TilemapComponent>(uuid)) c->pixels_per_unit = v; else if (TryBufferComponentWrite([uuid, v] { native_TilemapComponent_pixels_per_unit_set(uuid, v); })) {}
}

static void native_TransformComponent_position_get(uint64_t uuid, float* x, float* y, float* z) {
    if (x) *x = 0; if (y) *y = 0; if (z) *z = 0; if (auto* c = TryGetComponent<TransformComponent>(uuid)) { auto v = c->getPosition(); if (x) *x = v.x; if (y) *y = v.y; if (z) *z = v.z; }
}

static void native_TransformComponent_position_set(uint64_t uuid, float x, float y, float z) {
    if (auto* c = TryGetComponent<TransformComponent>(uuid)) c->setPosition({x, y, z}); else if (TryBufferComponentWrite([uuid, x, y, z] { native_TransformComponent_position_set(uuid, x, y, z); })) {}
}

static void native_TransformComponent_rotation_get(uint64_t uuid, float* x, float* y, float* z) {
    if (x) *x = 0; if (y) *y = 0; if (z) *z = 0; if (auto* c = TryGetComponent<TransformComponent>(uuid)) { auto v = c->getRotation(); if (x) *x = v.x; if (y) *y = v.y; if (z) *z = v.z; }
}

static void native_TransformComponent_rotation_set(uint64_t uuid, float x, float y, float z) {
    if (auto* c = TryGetComponent<TransformComponent>(uuid)) c->setRotation({x, y, z}); else if (TryBufferComponentWrite([uuid, x, y, z] { native_TransformComponent_rotation_set(uuid, x, y, z); })) {}
}

static void native_TransformComponent_scale_get(uint64_t uuid, float* x, float* y, float* z) {
    if (x) *x = 0; if (y) *y = 0; if (z) *z = 0; if (auto* c = TryGetComponent<TransformComponent>(uuid)) { auto v = c->getScale(); if (x) *x = v.x; if (y) *y = v.y; if (z) *z = v.z; }
}

static void native_TransformComponent_scale_set(uint64_t uuid, float x, float y, float z) {
    if (auto* c = TryGetComponent<TransformComponent>(uuid)) c->setScale({x, y, z}); else if (TryBufferComponentWrite([uuid, x, y, z] { native_TransformComponent_scale_set(uuid, x, y, z); })) {}
}


