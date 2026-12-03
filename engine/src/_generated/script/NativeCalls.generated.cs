using System;
using System.Runtime.InteropServices;

namespace GreenCake;

internal static unsafe partial class NativeCalls
{
    internal static bool AnimationDriveModeComponent_Enabled_Get(ulong entityId)
    {
        return b->native_AnimationDriveModeComponent_enabled_get(entityId);
    }

    internal static void AnimationDriveModeComponent_Enabled_Set(ulong entityId, bool v)
    {
        b->native_AnimationDriveModeComponent_enabled_set(entityId, v);
    }

    internal static int AnimatorComponent_Controller_Get(ulong entityId)
    {
        return b->native_AnimatorComponent_controller_get(entityId);
    }

    internal static void AnimatorComponent_Controller_Set(ulong entityId, int v)
    {
        b->native_AnimatorComponent_controller_set(entityId, v);
    }

    internal static float AnimatorComponent_Speed_Get(ulong entityId)
    {
        return b->native_AnimatorComponent_speed_get(entityId);
    }

    internal static void AnimatorComponent_Speed_Set(ulong entityId, float v)
    {
        b->native_AnimatorComponent_speed_set(entityId, v);
    }

    internal static bool AnimatorComponent_PlayOnAwake_Get(ulong entityId)
    {
        return b->native_AnimatorComponent_play_on_awake_get(entityId);
    }

    internal static void AnimatorComponent_PlayOnAwake_Set(ulong entityId, bool v)
    {
        b->native_AnimatorComponent_play_on_awake_set(entityId, v);
    }

    internal static int AudioSourceComponent_Clip_Get(ulong entityId)
    {
        return b->native_AudioSourceComponent_clip_get(entityId);
    }

    internal static void AudioSourceComponent_Clip_Set(ulong entityId, int v)
    {
        b->native_AudioSourceComponent_clip_set(entityId, v);
    }

    internal static float AudioSourceComponent_Volume_Get(ulong entityId)
    {
        return b->native_AudioSourceComponent_volume_get(entityId);
    }

    internal static void AudioSourceComponent_Volume_Set(ulong entityId, float v)
    {
        b->native_AudioSourceComponent_volume_set(entityId, v);
    }

    internal static float AudioSourceComponent_Pitch_Get(ulong entityId)
    {
        return b->native_AudioSourceComponent_pitch_get(entityId);
    }

    internal static void AudioSourceComponent_Pitch_Set(ulong entityId, float v)
    {
        b->native_AudioSourceComponent_pitch_set(entityId, v);
    }

    internal static bool AudioSourceComponent_Loop_Get(ulong entityId)
    {
        return b->native_AudioSourceComponent_loop_get(entityId);
    }

    internal static void AudioSourceComponent_Loop_Set(ulong entityId, bool v)
    {
        b->native_AudioSourceComponent_loop_set(entityId, v);
    }

    internal static bool AudioSourceComponent_PlayOnAwake_Get(ulong entityId)
    {
        return b->native_AudioSourceComponent_play_on_awake_get(entityId);
    }

    internal static void AudioSourceComponent_PlayOnAwake_Set(ulong entityId, bool v)
    {
        b->native_AudioSourceComponent_play_on_awake_set(entityId, v);
    }

    internal static float AudioSourceComponent_SpatialBlend_Get(ulong entityId)
    {
        return b->native_AudioSourceComponent_spatial_blend_get(entityId);
    }

    internal static void AudioSourceComponent_SpatialBlend_Set(ulong entityId, float v)
    {
        b->native_AudioSourceComponent_spatial_blend_set(entityId, v);
    }

    internal static string BoneAttachmentComponent_BoneName_Get(ulong entityId)
    {
        return PtrToStr(b->native_BoneAttachmentComponent_bone_name_get(entityId));
    }

    internal static void BoneAttachmentComponent_BoneName_Set(ulong entityId, string v)
    {
        var ptr = StrToPtr(v); try { b->native_BoneAttachmentComponent_bone_name_set(entityId, ptr); } finally { Marshal.FreeCoTaskMem((IntPtr)ptr); }
    }

    internal static Vector3f BoneAttachmentComponent_LocalOffset_Get(ulong entityId)
    {
        float x, y, z; b->native_BoneAttachmentComponent_local_offset_get(entityId, &x, &y, &z); return new Vector3f(x, y, z);
    }

    internal static void BoneAttachmentComponent_LocalOffset_Set(ulong entityId, ref Vector3f v)
    {
        b->native_BoneAttachmentComponent_local_offset_set(entityId, v.x, v.y, v.z);
    }

    internal static bool BoneAttachmentComponent_FollowRotation_Get(ulong entityId)
    {
        return b->native_BoneAttachmentComponent_follow_rotation_get(entityId);
    }

    internal static void BoneAttachmentComponent_FollowRotation_Set(ulong entityId, bool v)
    {
        b->native_BoneAttachmentComponent_follow_rotation_set(entityId, v);
    }

    internal static Vector3f BoxColliderComponent_Offset_Get(ulong entityId)
    {
        float x, y, z; b->native_BoxColliderComponent_offset_get(entityId, &x, &y, &z); return new Vector3f(x, y, z);
    }

    internal static void BoxColliderComponent_Offset_Set(ulong entityId, ref Vector3f v)
    {
        b->native_BoxColliderComponent_offset_set(entityId, v.x, v.y, v.z);
    }

    internal static Vector3f BoxColliderComponent_Rotation_Get(ulong entityId)
    {
        float x, y, z; b->native_BoxColliderComponent_rotation_get(entityId, &x, &y, &z); return new Vector3f(x, y, z);
    }

    internal static void BoxColliderComponent_Rotation_Set(ulong entityId, ref Vector3f v)
    {
        b->native_BoxColliderComponent_rotation_set(entityId, v.x, v.y, v.z);
    }

    internal static Vector3f BoxColliderComponent_Size_Get(ulong entityId)
    {
        float x, y, z; b->native_BoxColliderComponent_size_get(entityId, &x, &y, &z); return new Vector3f(x, y, z);
    }

    internal static void BoxColliderComponent_Size_Set(ulong entityId, ref Vector3f v)
    {
        b->native_BoxColliderComponent_size_set(entityId, v.x, v.y, v.z);
    }

    internal static bool BoxColliderComponent_IsSensor_Get(ulong entityId)
    {
        return b->native_BoxColliderComponent_is_sensor_get(entityId);
    }

    internal static void BoxColliderComponent_IsSensor_Set(ulong entityId, bool v)
    {
        b->native_BoxColliderComponent_is_sensor_set(entityId, v);
    }

    internal static uint BoxColliderComponent_Layer_Get(ulong entityId)
    {
        return b->native_BoxColliderComponent_layer_get(entityId);
    }

    internal static void BoxColliderComponent_Layer_Set(ulong entityId, uint v)
    {
        b->native_BoxColliderComponent_layer_set(entityId, v);
    }

    internal static uint BoxColliderComponent_Mask_Get(ulong entityId)
    {
        return b->native_BoxColliderComponent_mask_get(entityId);
    }

    internal static void BoxColliderComponent_Mask_Set(ulong entityId, uint v)
    {
        b->native_BoxColliderComponent_mask_set(entityId, v);
    }

    internal static float BoxColliderComponent_Density_Get(ulong entityId)
    {
        return b->native_BoxColliderComponent_density_get(entityId);
    }

    internal static void BoxColliderComponent_Density_Set(ulong entityId, float v)
    {
        b->native_BoxColliderComponent_density_set(entityId, v);
    }

    internal static float BoxColliderComponent_Friction_Get(ulong entityId)
    {
        return b->native_BoxColliderComponent_friction_get(entityId);
    }

    internal static void BoxColliderComponent_Friction_Set(ulong entityId, float v)
    {
        b->native_BoxColliderComponent_friction_set(entityId, v);
    }

    internal static float BoxColliderComponent_Restitution_Get(ulong entityId)
    {
        return b->native_BoxColliderComponent_restitution_get(entityId);
    }

    internal static void BoxColliderComponent_Restitution_Set(ulong entityId, float v)
    {
        b->native_BoxColliderComponent_restitution_set(entityId, v);
    }

    internal static float CameraComponent_Zoom_Get(ulong entityId)
    {
        return b->native_CameraComponent_zoom_get(entityId);
    }

    internal static void CameraComponent_Zoom_Set(ulong entityId, float v)
    {
        b->native_CameraComponent_zoom_set(entityId, v);
    }

    internal static float CameraComponent_Fov_Get(ulong entityId)
    {
        return b->native_CameraComponent_fov_get(entityId);
    }

    internal static void CameraComponent_Fov_Set(ulong entityId, float v)
    {
        b->native_CameraComponent_fov_set(entityId, v);
    }

    internal static float CameraComponent_NearPlane_Get(ulong entityId)
    {
        return b->native_CameraComponent_near_plane_get(entityId);
    }

    internal static void CameraComponent_NearPlane_Set(ulong entityId, float v)
    {
        b->native_CameraComponent_near_plane_set(entityId, v);
    }

    internal static float CameraComponent_FarPlane_Get(ulong entityId)
    {
        return b->native_CameraComponent_far_plane_get(entityId);
    }

    internal static void CameraComponent_FarPlane_Set(ulong entityId, float v)
    {
        b->native_CameraComponent_far_plane_set(entityId, v);
    }

    internal static float CameraComponent_AspectRatio_Get(ulong entityId)
    {
        return b->native_CameraComponent_aspect_ratio_get(entityId);
    }

    internal static void CameraComponent_AspectRatio_Set(ulong entityId, float v)
    {
        b->native_CameraComponent_aspect_ratio_set(entityId, v);
    }

    internal static Color CameraComponent_Background_Get(ulong entityId)
    {
        float r, g, bl, a; b->native_CameraComponent_background_get(entityId, &r, &g, &bl, &a); return new Color(r, g, bl, a);
    }

    internal static void CameraComponent_Background_Set(ulong entityId, ref Color v)
    {
        b->native_CameraComponent_background_set(entityId, v.r, v.g, v.b, v.a);
    }

    internal static Vector3f CapsuleColliderComponent_Offset_Get(ulong entityId)
    {
        float x, y, z; b->native_CapsuleColliderComponent_offset_get(entityId, &x, &y, &z); return new Vector3f(x, y, z);
    }

    internal static void CapsuleColliderComponent_Offset_Set(ulong entityId, ref Vector3f v)
    {
        b->native_CapsuleColliderComponent_offset_set(entityId, v.x, v.y, v.z);
    }

    internal static Vector3f CapsuleColliderComponent_Rotation_Get(ulong entityId)
    {
        float x, y, z; b->native_CapsuleColliderComponent_rotation_get(entityId, &x, &y, &z); return new Vector3f(x, y, z);
    }

    internal static void CapsuleColliderComponent_Rotation_Set(ulong entityId, ref Vector3f v)
    {
        b->native_CapsuleColliderComponent_rotation_set(entityId, v.x, v.y, v.z);
    }

    internal static float CapsuleColliderComponent_Radius_Get(ulong entityId)
    {
        return b->native_CapsuleColliderComponent_radius_get(entityId);
    }

    internal static void CapsuleColliderComponent_Radius_Set(ulong entityId, float v)
    {
        b->native_CapsuleColliderComponent_radius_set(entityId, v);
    }

    internal static float CapsuleColliderComponent_HalfHeight_Get(ulong entityId)
    {
        return b->native_CapsuleColliderComponent_half_height_get(entityId);
    }

    internal static void CapsuleColliderComponent_HalfHeight_Set(ulong entityId, float v)
    {
        b->native_CapsuleColliderComponent_half_height_set(entityId, v);
    }

    internal static bool CapsuleColliderComponent_IsSensor_Get(ulong entityId)
    {
        return b->native_CapsuleColliderComponent_is_sensor_get(entityId);
    }

    internal static void CapsuleColliderComponent_IsSensor_Set(ulong entityId, bool v)
    {
        b->native_CapsuleColliderComponent_is_sensor_set(entityId, v);
    }

    internal static uint CapsuleColliderComponent_Layer_Get(ulong entityId)
    {
        return b->native_CapsuleColliderComponent_layer_get(entityId);
    }

    internal static void CapsuleColliderComponent_Layer_Set(ulong entityId, uint v)
    {
        b->native_CapsuleColliderComponent_layer_set(entityId, v);
    }

    internal static uint CapsuleColliderComponent_Mask_Get(ulong entityId)
    {
        return b->native_CapsuleColliderComponent_mask_get(entityId);
    }

    internal static void CapsuleColliderComponent_Mask_Set(ulong entityId, uint v)
    {
        b->native_CapsuleColliderComponent_mask_set(entityId, v);
    }

    internal static float CapsuleColliderComponent_Density_Get(ulong entityId)
    {
        return b->native_CapsuleColliderComponent_density_get(entityId);
    }

    internal static void CapsuleColliderComponent_Density_Set(ulong entityId, float v)
    {
        b->native_CapsuleColliderComponent_density_set(entityId, v);
    }

    internal static float CapsuleColliderComponent_Friction_Get(ulong entityId)
    {
        return b->native_CapsuleColliderComponent_friction_get(entityId);
    }

    internal static void CapsuleColliderComponent_Friction_Set(ulong entityId, float v)
    {
        b->native_CapsuleColliderComponent_friction_set(entityId, v);
    }

    internal static float CapsuleColliderComponent_Restitution_Get(ulong entityId)
    {
        return b->native_CapsuleColliderComponent_restitution_get(entityId);
    }

    internal static void CapsuleColliderComponent_Restitution_Set(ulong entityId, float v)
    {
        b->native_CapsuleColliderComponent_restitution_set(entityId, v);
    }

    internal static float CircleRendererComponent_Radius_Get(ulong entityId)
    {
        return b->native_CircleRendererComponent_radius_get(entityId);
    }

    internal static void CircleRendererComponent_Radius_Set(ulong entityId, float v)
    {
        b->native_CircleRendererComponent_radius_set(entityId, v);
    }

    internal static Color CircleRendererComponent_Color_Get(ulong entityId)
    {
        float r, g, bl, a; b->native_CircleRendererComponent_color_get(entityId, &r, &g, &bl, &a); return new Color(r, g, bl, a);
    }

    internal static void CircleRendererComponent_Color_Set(ulong entityId, ref Color v)
    {
        b->native_CircleRendererComponent_color_set(entityId, v.r, v.g, v.b, v.a);
    }

    internal static uint CircleRendererComponent_Segments_Get(ulong entityId)
    {
        return b->native_CircleRendererComponent_segments_get(entityId);
    }

    internal static void CircleRendererComponent_Segments_Set(ulong entityId, uint v)
    {
        b->native_CircleRendererComponent_segments_set(entityId, v);
    }

    internal static float CircleRendererComponent_Thickness_Get(ulong entityId)
    {
        return b->native_CircleRendererComponent_thickness_get(entityId);
    }

    internal static void CircleRendererComponent_Thickness_Set(ulong entityId, float v)
    {
        b->native_CircleRendererComponent_thickness_set(entityId, v);
    }

    internal static Vector2f BoxCollider2DComponent_Offset_Get(ulong entityId)
    {
        float x, y; b->native_BoxCollider2DComponent_offset_get(entityId, &x, &y); return new Vector2f(x, y);
    }

    internal static void BoxCollider2DComponent_Offset_Set(ulong entityId, ref Vector2f v)
    {
        b->native_BoxCollider2DComponent_offset_set(entityId, v.x, v.y);
    }

    internal static Vector2f BoxCollider2DComponent_Size_Get(ulong entityId)
    {
        float x, y; b->native_BoxCollider2DComponent_size_get(entityId, &x, &y); return new Vector2f(x, y);
    }

    internal static void BoxCollider2DComponent_Size_Set(ulong entityId, ref Vector2f v)
    {
        b->native_BoxCollider2DComponent_size_set(entityId, v.x, v.y);
    }

    internal static bool BoxCollider2DComponent_IsSensor_Get(ulong entityId)
    {
        return b->native_BoxCollider2DComponent_is_sensor_get(entityId);
    }

    internal static void BoxCollider2DComponent_IsSensor_Set(ulong entityId, bool v)
    {
        b->native_BoxCollider2DComponent_is_sensor_set(entityId, v);
    }

    internal static uint BoxCollider2DComponent_Layer_Get(ulong entityId)
    {
        return b->native_BoxCollider2DComponent_layer_get(entityId);
    }

    internal static void BoxCollider2DComponent_Layer_Set(ulong entityId, uint v)
    {
        b->native_BoxCollider2DComponent_layer_set(entityId, v);
    }

    internal static uint BoxCollider2DComponent_Mask_Get(ulong entityId)
    {
        return b->native_BoxCollider2DComponent_mask_get(entityId);
    }

    internal static void BoxCollider2DComponent_Mask_Set(ulong entityId, uint v)
    {
        b->native_BoxCollider2DComponent_mask_set(entityId, v);
    }

    internal static float BoxCollider2DComponent_Density_Get(ulong entityId)
    {
        return b->native_BoxCollider2DComponent_density_get(entityId);
    }

    internal static void BoxCollider2DComponent_Density_Set(ulong entityId, float v)
    {
        b->native_BoxCollider2DComponent_density_set(entityId, v);
    }

    internal static float BoxCollider2DComponent_Friction_Get(ulong entityId)
    {
        return b->native_BoxCollider2DComponent_friction_get(entityId);
    }

    internal static void BoxCollider2DComponent_Friction_Set(ulong entityId, float v)
    {
        b->native_BoxCollider2DComponent_friction_set(entityId, v);
    }

    internal static float BoxCollider2DComponent_Restitution_Get(ulong entityId)
    {
        return b->native_BoxCollider2DComponent_restitution_get(entityId);
    }

    internal static void BoxCollider2DComponent_Restitution_Set(ulong entityId, float v)
    {
        b->native_BoxCollider2DComponent_restitution_set(entityId, v);
    }

    internal static float BoxCollider2DComponent_RestitutionThreshold_Get(ulong entityId)
    {
        return b->native_BoxCollider2DComponent_restitution_threshold_get(entityId);
    }

    internal static void BoxCollider2DComponent_RestitutionThreshold_Set(ulong entityId, float v)
    {
        b->native_BoxCollider2DComponent_restitution_threshold_set(entityId, v);
    }

    internal static Vector2f CircleCollider2DComponent_Offset_Get(ulong entityId)
    {
        float x, y; b->native_CircleCollider2DComponent_offset_get(entityId, &x, &y); return new Vector2f(x, y);
    }

    internal static void CircleCollider2DComponent_Offset_Set(ulong entityId, ref Vector2f v)
    {
        b->native_CircleCollider2DComponent_offset_set(entityId, v.x, v.y);
    }

    internal static float CircleCollider2DComponent_Radius_Get(ulong entityId)
    {
        return b->native_CircleCollider2DComponent_radius_get(entityId);
    }

    internal static void CircleCollider2DComponent_Radius_Set(ulong entityId, float v)
    {
        b->native_CircleCollider2DComponent_radius_set(entityId, v);
    }

    internal static bool CircleCollider2DComponent_IsSensor_Get(ulong entityId)
    {
        return b->native_CircleCollider2DComponent_is_sensor_get(entityId);
    }

    internal static void CircleCollider2DComponent_IsSensor_Set(ulong entityId, bool v)
    {
        b->native_CircleCollider2DComponent_is_sensor_set(entityId, v);
    }

    internal static uint CircleCollider2DComponent_Layer_Get(ulong entityId)
    {
        return b->native_CircleCollider2DComponent_layer_get(entityId);
    }

    internal static void CircleCollider2DComponent_Layer_Set(ulong entityId, uint v)
    {
        b->native_CircleCollider2DComponent_layer_set(entityId, v);
    }

    internal static uint CircleCollider2DComponent_Mask_Get(ulong entityId)
    {
        return b->native_CircleCollider2DComponent_mask_get(entityId);
    }

    internal static void CircleCollider2DComponent_Mask_Set(ulong entityId, uint v)
    {
        b->native_CircleCollider2DComponent_mask_set(entityId, v);
    }

    internal static float CircleCollider2DComponent_Density_Get(ulong entityId)
    {
        return b->native_CircleCollider2DComponent_density_get(entityId);
    }

    internal static void CircleCollider2DComponent_Density_Set(ulong entityId, float v)
    {
        b->native_CircleCollider2DComponent_density_set(entityId, v);
    }

    internal static float CircleCollider2DComponent_Friction_Get(ulong entityId)
    {
        return b->native_CircleCollider2DComponent_friction_get(entityId);
    }

    internal static void CircleCollider2DComponent_Friction_Set(ulong entityId, float v)
    {
        b->native_CircleCollider2DComponent_friction_set(entityId, v);
    }

    internal static float CircleCollider2DComponent_Restitution_Get(ulong entityId)
    {
        return b->native_CircleCollider2DComponent_restitution_get(entityId);
    }

    internal static void CircleCollider2DComponent_Restitution_Set(ulong entityId, float v)
    {
        b->native_CircleCollider2DComponent_restitution_set(entityId, v);
    }

    internal static float CircleCollider2DComponent_RestitutionThreshold_Get(ulong entityId)
    {
        return b->native_CircleCollider2DComponent_restitution_threshold_get(entityId);
    }

    internal static void CircleCollider2DComponent_RestitutionThreshold_Set(ulong entityId, float v)
    {
        b->native_CircleCollider2DComponent_restitution_threshold_set(entityId, v);
    }

    internal static Vector2f CapsuleCollider2DComponent_Offset_Get(ulong entityId)
    {
        float x, y; b->native_CapsuleCollider2DComponent_offset_get(entityId, &x, &y); return new Vector2f(x, y);
    }

    internal static void CapsuleCollider2DComponent_Offset_Set(ulong entityId, ref Vector2f v)
    {
        b->native_CapsuleCollider2DComponent_offset_set(entityId, v.x, v.y);
    }

    internal static Vector2f CapsuleCollider2DComponent_Size_Get(ulong entityId)
    {
        float x, y; b->native_CapsuleCollider2DComponent_size_get(entityId, &x, &y); return new Vector2f(x, y);
    }

    internal static void CapsuleCollider2DComponent_Size_Set(ulong entityId, ref Vector2f v)
    {
        b->native_CapsuleCollider2DComponent_size_set(entityId, v.x, v.y);
    }

    internal static float CapsuleCollider2DComponent_Radius_Get(ulong entityId)
    {
        return b->native_CapsuleCollider2DComponent_radius_get(entityId);
    }

    internal static void CapsuleCollider2DComponent_Radius_Set(ulong entityId, float v)
    {
        b->native_CapsuleCollider2DComponent_radius_set(entityId, v);
    }

    internal static bool CapsuleCollider2DComponent_IsSensor_Get(ulong entityId)
    {
        return b->native_CapsuleCollider2DComponent_is_sensor_get(entityId);
    }

    internal static void CapsuleCollider2DComponent_IsSensor_Set(ulong entityId, bool v)
    {
        b->native_CapsuleCollider2DComponent_is_sensor_set(entityId, v);
    }

    internal static uint CapsuleCollider2DComponent_Layer_Get(ulong entityId)
    {
        return b->native_CapsuleCollider2DComponent_layer_get(entityId);
    }

    internal static void CapsuleCollider2DComponent_Layer_Set(ulong entityId, uint v)
    {
        b->native_CapsuleCollider2DComponent_layer_set(entityId, v);
    }

    internal static uint CapsuleCollider2DComponent_Mask_Get(ulong entityId)
    {
        return b->native_CapsuleCollider2DComponent_mask_get(entityId);
    }

    internal static void CapsuleCollider2DComponent_Mask_Set(ulong entityId, uint v)
    {
        b->native_CapsuleCollider2DComponent_mask_set(entityId, v);
    }

    internal static float CapsuleCollider2DComponent_Density_Get(ulong entityId)
    {
        return b->native_CapsuleCollider2DComponent_density_get(entityId);
    }

    internal static void CapsuleCollider2DComponent_Density_Set(ulong entityId, float v)
    {
        b->native_CapsuleCollider2DComponent_density_set(entityId, v);
    }

    internal static float CapsuleCollider2DComponent_Friction_Get(ulong entityId)
    {
        return b->native_CapsuleCollider2DComponent_friction_get(entityId);
    }

    internal static void CapsuleCollider2DComponent_Friction_Set(ulong entityId, float v)
    {
        b->native_CapsuleCollider2DComponent_friction_set(entityId, v);
    }

    internal static float CapsuleCollider2DComponent_Restitution_Get(ulong entityId)
    {
        return b->native_CapsuleCollider2DComponent_restitution_get(entityId);
    }

    internal static void CapsuleCollider2DComponent_Restitution_Set(ulong entityId, float v)
    {
        b->native_CapsuleCollider2DComponent_restitution_set(entityId, v);
    }

    internal static float CapsuleCollider2DComponent_RestitutionThreshold_Get(ulong entityId)
    {
        return b->native_CapsuleCollider2DComponent_restitution_threshold_get(entityId);
    }

    internal static void CapsuleCollider2DComponent_RestitutionThreshold_Set(ulong entityId, float v)
    {
        b->native_CapsuleCollider2DComponent_restitution_threshold_set(entityId, v);
    }

    internal static Vector2f EdgeCollider2DComponent_Offset_Get(ulong entityId)
    {
        float x, y; b->native_EdgeCollider2DComponent_offset_get(entityId, &x, &y); return new Vector2f(x, y);
    }

    internal static void EdgeCollider2DComponent_Offset_Set(ulong entityId, ref Vector2f v)
    {
        b->native_EdgeCollider2DComponent_offset_set(entityId, v.x, v.y);
    }

    internal static bool EdgeCollider2DComponent_IsSensor_Get(ulong entityId)
    {
        return b->native_EdgeCollider2DComponent_is_sensor_get(entityId);
    }

    internal static void EdgeCollider2DComponent_IsSensor_Set(ulong entityId, bool v)
    {
        b->native_EdgeCollider2DComponent_is_sensor_set(entityId, v);
    }

    internal static uint EdgeCollider2DComponent_Layer_Get(ulong entityId)
    {
        return b->native_EdgeCollider2DComponent_layer_get(entityId);
    }

    internal static void EdgeCollider2DComponent_Layer_Set(ulong entityId, uint v)
    {
        b->native_EdgeCollider2DComponent_layer_set(entityId, v);
    }

    internal static uint EdgeCollider2DComponent_Mask_Get(ulong entityId)
    {
        return b->native_EdgeCollider2DComponent_mask_get(entityId);
    }

    internal static void EdgeCollider2DComponent_Mask_Set(ulong entityId, uint v)
    {
        b->native_EdgeCollider2DComponent_mask_set(entityId, v);
    }

    internal static float EdgeCollider2DComponent_Friction_Get(ulong entityId)
    {
        return b->native_EdgeCollider2DComponent_friction_get(entityId);
    }

    internal static void EdgeCollider2DComponent_Friction_Set(ulong entityId, float v)
    {
        b->native_EdgeCollider2DComponent_friction_set(entityId, v);
    }

    internal static float EdgeCollider2DComponent_Restitution_Get(ulong entityId)
    {
        return b->native_EdgeCollider2DComponent_restitution_get(entityId);
    }

    internal static void EdgeCollider2DComponent_Restitution_Set(ulong entityId, float v)
    {
        b->native_EdgeCollider2DComponent_restitution_set(entityId, v);
    }

    internal static Vector2f PolygonCollider2DComponent_Offset_Get(ulong entityId)
    {
        float x, y; b->native_PolygonCollider2DComponent_offset_get(entityId, &x, &y); return new Vector2f(x, y);
    }

    internal static void PolygonCollider2DComponent_Offset_Set(ulong entityId, ref Vector2f v)
    {
        b->native_PolygonCollider2DComponent_offset_set(entityId, v.x, v.y);
    }

    internal static bool PolygonCollider2DComponent_IsSensor_Get(ulong entityId)
    {
        return b->native_PolygonCollider2DComponent_is_sensor_get(entityId);
    }

    internal static void PolygonCollider2DComponent_IsSensor_Set(ulong entityId, bool v)
    {
        b->native_PolygonCollider2DComponent_is_sensor_set(entityId, v);
    }

    internal static uint PolygonCollider2DComponent_Layer_Get(ulong entityId)
    {
        return b->native_PolygonCollider2DComponent_layer_get(entityId);
    }

    internal static void PolygonCollider2DComponent_Layer_Set(ulong entityId, uint v)
    {
        b->native_PolygonCollider2DComponent_layer_set(entityId, v);
    }

    internal static uint PolygonCollider2DComponent_Mask_Get(ulong entityId)
    {
        return b->native_PolygonCollider2DComponent_mask_get(entityId);
    }

    internal static void PolygonCollider2DComponent_Mask_Set(ulong entityId, uint v)
    {
        b->native_PolygonCollider2DComponent_mask_set(entityId, v);
    }

    internal static float PolygonCollider2DComponent_Density_Get(ulong entityId)
    {
        return b->native_PolygonCollider2DComponent_density_get(entityId);
    }

    internal static void PolygonCollider2DComponent_Density_Set(ulong entityId, float v)
    {
        b->native_PolygonCollider2DComponent_density_set(entityId, v);
    }

    internal static float PolygonCollider2DComponent_Friction_Get(ulong entityId)
    {
        return b->native_PolygonCollider2DComponent_friction_get(entityId);
    }

    internal static void PolygonCollider2DComponent_Friction_Set(ulong entityId, float v)
    {
        b->native_PolygonCollider2DComponent_friction_set(entityId, v);
    }

    internal static float PolygonCollider2DComponent_Restitution_Get(ulong entityId)
    {
        return b->native_PolygonCollider2DComponent_restitution_get(entityId);
    }

    internal static void PolygonCollider2DComponent_Restitution_Set(ulong entityId, float v)
    {
        b->native_PolygonCollider2DComponent_restitution_set(entityId, v);
    }

    internal static float PolygonCollider2DComponent_RestitutionThreshold_Get(ulong entityId)
    {
        return b->native_PolygonCollider2DComponent_restitution_threshold_get(entityId);
    }

    internal static void PolygonCollider2DComponent_RestitutionThreshold_Set(ulong entityId, float v)
    {
        b->native_PolygonCollider2DComponent_restitution_threshold_set(entityId, v);
    }

    internal static Vector3f FoliageRendererInstance_Position_Get(ulong entityId)
    {
        float x, y, z; b->native_FoliageRendererInstance_position_get(entityId, &x, &y, &z); return new Vector3f(x, y, z);
    }

    internal static void FoliageRendererInstance_Position_Set(ulong entityId, ref Vector3f v)
    {
        b->native_FoliageRendererInstance_position_set(entityId, v.x, v.y, v.z);
    }

    internal static Vector3f FoliageRendererInstance_Rotation_Get(ulong entityId)
    {
        float x, y, z; b->native_FoliageRendererInstance_rotation_get(entityId, &x, &y, &z); return new Vector3f(x, y, z);
    }

    internal static void FoliageRendererInstance_Rotation_Set(ulong entityId, ref Vector3f v)
    {
        b->native_FoliageRendererInstance_rotation_set(entityId, v.x, v.y, v.z);
    }

    internal static Vector3f FoliageRendererInstance_Scale_Get(ulong entityId)
    {
        float x, y, z; b->native_FoliageRendererInstance_scale_get(entityId, &x, &y, &z); return new Vector3f(x, y, z);
    }

    internal static void FoliageRendererInstance_Scale_Set(ulong entityId, ref Vector3f v)
    {
        b->native_FoliageRendererInstance_scale_set(entityId, v.x, v.y, v.z);
    }

    internal static Color FoliageRendererInstance_ColorTint_Get(ulong entityId)
    {
        float r, g, bl, a; b->native_FoliageRendererInstance_color_tint_get(entityId, &r, &g, &bl, &a); return new Color(r, g, bl, a);
    }

    internal static void FoliageRendererInstance_ColorTint_Set(ulong entityId, ref Color v)
    {
        b->native_FoliageRendererInstance_color_tint_set(entityId, v.r, v.g, v.b, v.a);
    }

    internal static float FoliageRendererInstance_WindPhase_Get(ulong entityId)
    {
        return b->native_FoliageRendererInstance_wind_phase_get(entityId);
    }

    internal static void FoliageRendererInstance_WindPhase_Set(ulong entityId, float v)
    {
        b->native_FoliageRendererInstance_wind_phase_set(entityId, v);
    }

    internal static float FoliageRendererInstance_Variation_Get(ulong entityId)
    {
        return b->native_FoliageRendererInstance_variation_get(entityId);
    }

    internal static void FoliageRendererInstance_Variation_Set(ulong entityId, float v)
    {
        b->native_FoliageRendererInstance_variation_set(entityId, v);
    }

    internal static int FoliageRendererComponent_Mesh_Get(ulong entityId)
    {
        return b->native_FoliageRendererComponent_mesh_get(entityId);
    }

    internal static void FoliageRendererComponent_Mesh_Set(ulong entityId, int v)
    {
        b->native_FoliageRendererComponent_mesh_set(entityId, v);
    }

    internal static bool FoliageRendererComponent_Visible_Get(ulong entityId)
    {
        return b->native_FoliageRendererComponent_visible_get(entityId);
    }

    internal static void FoliageRendererComponent_Visible_Set(ulong entityId, bool v)
    {
        b->native_FoliageRendererComponent_visible_set(entityId, v);
    }

    internal static bool FoliageRendererComponent_CastShadow_Get(ulong entityId)
    {
        return b->native_FoliageRendererComponent_cast_shadow_get(entityId);
    }

    internal static void FoliageRendererComponent_CastShadow_Set(ulong entityId, bool v)
    {
        b->native_FoliageRendererComponent_cast_shadow_set(entityId, v);
    }

    internal static Vector3f FoliageRendererComponent_InstanceBoundsExtent_Get(ulong entityId)
    {
        float x, y, z; b->native_FoliageRendererComponent_instance_bounds_extent_get(entityId, &x, &y, &z); return new Vector3f(x, y, z);
    }

    internal static void FoliageRendererComponent_InstanceBoundsExtent_Set(ulong entityId, ref Vector3f v)
    {
        b->native_FoliageRendererComponent_instance_bounds_extent_set(entityId, v.x, v.y, v.z);
    }

    internal static ulong HierarchyComponent_ParentUuid_Get(ulong entityId)
    {
        return b->native_HierarchyComponent_parent_uuid_get(entityId);
    }

    internal static void HierarchyComponent_ParentUuid_Set(ulong entityId, ulong v)
    {
        b->native_HierarchyComponent_parent_uuid_set(entityId, v);
    }

    internal static int HierarchyComponent_ChildCount_Get(ulong entityId)
    {
        return b->native_HierarchyComponent_child_count_get(entityId);
    }

    internal static void HierarchyComponent_ChildCount_Set(ulong entityId, int v)
    {
        b->native_HierarchyComponent_child_count_set(entityId, v);
    }

    internal static ulong DistanceJoint2DComponent_TargetEntity_Get(ulong entityId)
    {
        return b->native_DistanceJoint2DComponent_target_entity_get(entityId);
    }

    internal static void DistanceJoint2DComponent_TargetEntity_Set(ulong entityId, ulong v)
    {
        b->native_DistanceJoint2DComponent_target_entity_set(entityId, v);
    }

    internal static Vector2f DistanceJoint2DComponent_LocalAnchorA_Get(ulong entityId)
    {
        float x, y; b->native_DistanceJoint2DComponent_local_anchor_a_get(entityId, &x, &y); return new Vector2f(x, y);
    }

    internal static void DistanceJoint2DComponent_LocalAnchorA_Set(ulong entityId, ref Vector2f v)
    {
        b->native_DistanceJoint2DComponent_local_anchor_a_set(entityId, v.x, v.y);
    }

    internal static Vector2f DistanceJoint2DComponent_LocalAnchorB_Get(ulong entityId)
    {
        float x, y; b->native_DistanceJoint2DComponent_local_anchor_b_get(entityId, &x, &y); return new Vector2f(x, y);
    }

    internal static void DistanceJoint2DComponent_LocalAnchorB_Set(ulong entityId, ref Vector2f v)
    {
        b->native_DistanceJoint2DComponent_local_anchor_b_set(entityId, v.x, v.y);
    }

    internal static float DistanceJoint2DComponent_Length_Get(ulong entityId)
    {
        return b->native_DistanceJoint2DComponent_length_get(entityId);
    }

    internal static void DistanceJoint2DComponent_Length_Set(ulong entityId, float v)
    {
        b->native_DistanceJoint2DComponent_length_set(entityId, v);
    }

    internal static float DistanceJoint2DComponent_Frequency_Get(ulong entityId)
    {
        return b->native_DistanceJoint2DComponent_frequency_get(entityId);
    }

    internal static void DistanceJoint2DComponent_Frequency_Set(ulong entityId, float v)
    {
        b->native_DistanceJoint2DComponent_frequency_set(entityId, v);
    }

    internal static float DistanceJoint2DComponent_DampingRatio_Get(ulong entityId)
    {
        return b->native_DistanceJoint2DComponent_damping_ratio_get(entityId);
    }

    internal static void DistanceJoint2DComponent_DampingRatio_Set(ulong entityId, float v)
    {
        b->native_DistanceJoint2DComponent_damping_ratio_set(entityId, v);
    }

    internal static ulong FixedJoint2DComponent_TargetEntity_Get(ulong entityId)
    {
        return b->native_FixedJoint2DComponent_target_entity_get(entityId);
    }

    internal static void FixedJoint2DComponent_TargetEntity_Set(ulong entityId, ulong v)
    {
        b->native_FixedJoint2DComponent_target_entity_set(entityId, v);
    }

    internal static Vector2f FixedJoint2DComponent_LocalAnchorA_Get(ulong entityId)
    {
        float x, y; b->native_FixedJoint2DComponent_local_anchor_a_get(entityId, &x, &y); return new Vector2f(x, y);
    }

    internal static void FixedJoint2DComponent_LocalAnchorA_Set(ulong entityId, ref Vector2f v)
    {
        b->native_FixedJoint2DComponent_local_anchor_a_set(entityId, v.x, v.y);
    }

    internal static Vector2f FixedJoint2DComponent_LocalAnchorB_Get(ulong entityId)
    {
        float x, y; b->native_FixedJoint2DComponent_local_anchor_b_get(entityId, &x, &y); return new Vector2f(x, y);
    }

    internal static void FixedJoint2DComponent_LocalAnchorB_Set(ulong entityId, ref Vector2f v)
    {
        b->native_FixedJoint2DComponent_local_anchor_b_set(entityId, v.x, v.y);
    }

    internal static float FixedJoint2DComponent_Frequency_Get(ulong entityId)
    {
        return b->native_FixedJoint2DComponent_frequency_get(entityId);
    }

    internal static void FixedJoint2DComponent_Frequency_Set(ulong entityId, float v)
    {
        b->native_FixedJoint2DComponent_frequency_set(entityId, v);
    }

    internal static float FixedJoint2DComponent_DampingRatio_Get(ulong entityId)
    {
        return b->native_FixedJoint2DComponent_damping_ratio_get(entityId);
    }

    internal static void FixedJoint2DComponent_DampingRatio_Set(ulong entityId, float v)
    {
        b->native_FixedJoint2DComponent_damping_ratio_set(entityId, v);
    }

    internal static ulong RevoluteJoint2DComponent_TargetEntity_Get(ulong entityId)
    {
        return b->native_RevoluteJoint2DComponent_target_entity_get(entityId);
    }

    internal static void RevoluteJoint2DComponent_TargetEntity_Set(ulong entityId, ulong v)
    {
        b->native_RevoluteJoint2DComponent_target_entity_set(entityId, v);
    }

    internal static Vector2f RevoluteJoint2DComponent_LocalAnchorA_Get(ulong entityId)
    {
        float x, y; b->native_RevoluteJoint2DComponent_local_anchor_a_get(entityId, &x, &y); return new Vector2f(x, y);
    }

    internal static void RevoluteJoint2DComponent_LocalAnchorA_Set(ulong entityId, ref Vector2f v)
    {
        b->native_RevoluteJoint2DComponent_local_anchor_a_set(entityId, v.x, v.y);
    }

    internal static Vector2f RevoluteJoint2DComponent_LocalAnchorB_Get(ulong entityId)
    {
        float x, y; b->native_RevoluteJoint2DComponent_local_anchor_b_get(entityId, &x, &y); return new Vector2f(x, y);
    }

    internal static void RevoluteJoint2DComponent_LocalAnchorB_Set(ulong entityId, ref Vector2f v)
    {
        b->native_RevoluteJoint2DComponent_local_anchor_b_set(entityId, v.x, v.y);
    }

    internal static bool RevoluteJoint2DComponent_EnableLimit_Get(ulong entityId)
    {
        return b->native_RevoluteJoint2DComponent_enable_limit_get(entityId);
    }

    internal static void RevoluteJoint2DComponent_EnableLimit_Set(ulong entityId, bool v)
    {
        b->native_RevoluteJoint2DComponent_enable_limit_set(entityId, v);
    }

    internal static float RevoluteJoint2DComponent_LowerAngle_Get(ulong entityId)
    {
        return b->native_RevoluteJoint2DComponent_lower_angle_get(entityId);
    }

    internal static void RevoluteJoint2DComponent_LowerAngle_Set(ulong entityId, float v)
    {
        b->native_RevoluteJoint2DComponent_lower_angle_set(entityId, v);
    }

    internal static float RevoluteJoint2DComponent_UpperAngle_Get(ulong entityId)
    {
        return b->native_RevoluteJoint2DComponent_upper_angle_get(entityId);
    }

    internal static void RevoluteJoint2DComponent_UpperAngle_Set(ulong entityId, float v)
    {
        b->native_RevoluteJoint2DComponent_upper_angle_set(entityId, v);
    }

    internal static bool RevoluteJoint2DComponent_EnableMotor_Get(ulong entityId)
    {
        return b->native_RevoluteJoint2DComponent_enable_motor_get(entityId);
    }

    internal static void RevoluteJoint2DComponent_EnableMotor_Set(ulong entityId, bool v)
    {
        b->native_RevoluteJoint2DComponent_enable_motor_set(entityId, v);
    }

    internal static float RevoluteJoint2DComponent_MotorSpeed_Get(ulong entityId)
    {
        return b->native_RevoluteJoint2DComponent_motor_speed_get(entityId);
    }

    internal static void RevoluteJoint2DComponent_MotorSpeed_Set(ulong entityId, float v)
    {
        b->native_RevoluteJoint2DComponent_motor_speed_set(entityId, v);
    }

    internal static float RevoluteJoint2DComponent_MaxMotorTorque_Get(ulong entityId)
    {
        return b->native_RevoluteJoint2DComponent_max_motor_torque_get(entityId);
    }

    internal static void RevoluteJoint2DComponent_MaxMotorTorque_Set(ulong entityId, float v)
    {
        b->native_RevoluteJoint2DComponent_max_motor_torque_set(entityId, v);
    }

    internal static ulong SliderJoint2DComponent_TargetEntity_Get(ulong entityId)
    {
        return b->native_SliderJoint2DComponent_target_entity_get(entityId);
    }

    internal static void SliderJoint2DComponent_TargetEntity_Set(ulong entityId, ulong v)
    {
        b->native_SliderJoint2DComponent_target_entity_set(entityId, v);
    }

    internal static Vector2f SliderJoint2DComponent_LocalAnchorA_Get(ulong entityId)
    {
        float x, y; b->native_SliderJoint2DComponent_local_anchor_a_get(entityId, &x, &y); return new Vector2f(x, y);
    }

    internal static void SliderJoint2DComponent_LocalAnchorA_Set(ulong entityId, ref Vector2f v)
    {
        b->native_SliderJoint2DComponent_local_anchor_a_set(entityId, v.x, v.y);
    }

    internal static Vector2f SliderJoint2DComponent_LocalAnchorB_Get(ulong entityId)
    {
        float x, y; b->native_SliderJoint2DComponent_local_anchor_b_get(entityId, &x, &y); return new Vector2f(x, y);
    }

    internal static void SliderJoint2DComponent_LocalAnchorB_Set(ulong entityId, ref Vector2f v)
    {
        b->native_SliderJoint2DComponent_local_anchor_b_set(entityId, v.x, v.y);
    }

    internal static Vector2f SliderJoint2DComponent_Axis_Get(ulong entityId)
    {
        float x, y; b->native_SliderJoint2DComponent_axis_get(entityId, &x, &y); return new Vector2f(x, y);
    }

    internal static void SliderJoint2DComponent_Axis_Set(ulong entityId, ref Vector2f v)
    {
        b->native_SliderJoint2DComponent_axis_set(entityId, v.x, v.y);
    }

    internal static bool SliderJoint2DComponent_EnableLimit_Get(ulong entityId)
    {
        return b->native_SliderJoint2DComponent_enable_limit_get(entityId);
    }

    internal static void SliderJoint2DComponent_EnableLimit_Set(ulong entityId, bool v)
    {
        b->native_SliderJoint2DComponent_enable_limit_set(entityId, v);
    }

    internal static float SliderJoint2DComponent_LowerTranslation_Get(ulong entityId)
    {
        return b->native_SliderJoint2DComponent_lower_translation_get(entityId);
    }

    internal static void SliderJoint2DComponent_LowerTranslation_Set(ulong entityId, float v)
    {
        b->native_SliderJoint2DComponent_lower_translation_set(entityId, v);
    }

    internal static float SliderJoint2DComponent_UpperTranslation_Get(ulong entityId)
    {
        return b->native_SliderJoint2DComponent_upper_translation_get(entityId);
    }

    internal static void SliderJoint2DComponent_UpperTranslation_Set(ulong entityId, float v)
    {
        b->native_SliderJoint2DComponent_upper_translation_set(entityId, v);
    }

    internal static bool SliderJoint2DComponent_EnableMotor_Get(ulong entityId)
    {
        return b->native_SliderJoint2DComponent_enable_motor_get(entityId);
    }

    internal static void SliderJoint2DComponent_EnableMotor_Set(ulong entityId, bool v)
    {
        b->native_SliderJoint2DComponent_enable_motor_set(entityId, v);
    }

    internal static float SliderJoint2DComponent_MotorSpeed_Get(ulong entityId)
    {
        return b->native_SliderJoint2DComponent_motor_speed_get(entityId);
    }

    internal static void SliderJoint2DComponent_MotorSpeed_Set(ulong entityId, float v)
    {
        b->native_SliderJoint2DComponent_motor_speed_set(entityId, v);
    }

    internal static float SliderJoint2DComponent_MaxMotorForce_Get(ulong entityId)
    {
        return b->native_SliderJoint2DComponent_max_motor_force_get(entityId);
    }

    internal static void SliderJoint2DComponent_MaxMotorForce_Set(ulong entityId, float v)
    {
        b->native_SliderJoint2DComponent_max_motor_force_set(entityId, v);
    }

    internal static ulong WheelJoint2DComponent_TargetEntity_Get(ulong entityId)
    {
        return b->native_WheelJoint2DComponent_target_entity_get(entityId);
    }

    internal static void WheelJoint2DComponent_TargetEntity_Set(ulong entityId, ulong v)
    {
        b->native_WheelJoint2DComponent_target_entity_set(entityId, v);
    }

    internal static Vector2f WheelJoint2DComponent_LocalAnchorA_Get(ulong entityId)
    {
        float x, y; b->native_WheelJoint2DComponent_local_anchor_a_get(entityId, &x, &y); return new Vector2f(x, y);
    }

    internal static void WheelJoint2DComponent_LocalAnchorA_Set(ulong entityId, ref Vector2f v)
    {
        b->native_WheelJoint2DComponent_local_anchor_a_set(entityId, v.x, v.y);
    }

    internal static Vector2f WheelJoint2DComponent_LocalAnchorB_Get(ulong entityId)
    {
        float x, y; b->native_WheelJoint2DComponent_local_anchor_b_get(entityId, &x, &y); return new Vector2f(x, y);
    }

    internal static void WheelJoint2DComponent_LocalAnchorB_Set(ulong entityId, ref Vector2f v)
    {
        b->native_WheelJoint2DComponent_local_anchor_b_set(entityId, v.x, v.y);
    }

    internal static Vector2f WheelJoint2DComponent_Axis_Get(ulong entityId)
    {
        float x, y; b->native_WheelJoint2DComponent_axis_get(entityId, &x, &y); return new Vector2f(x, y);
    }

    internal static void WheelJoint2DComponent_Axis_Set(ulong entityId, ref Vector2f v)
    {
        b->native_WheelJoint2DComponent_axis_set(entityId, v.x, v.y);
    }

    internal static float WheelJoint2DComponent_Frequency_Get(ulong entityId)
    {
        return b->native_WheelJoint2DComponent_frequency_get(entityId);
    }

    internal static void WheelJoint2DComponent_Frequency_Set(ulong entityId, float v)
    {
        b->native_WheelJoint2DComponent_frequency_set(entityId, v);
    }

    internal static float WheelJoint2DComponent_DampingRatio_Get(ulong entityId)
    {
        return b->native_WheelJoint2DComponent_damping_ratio_get(entityId);
    }

    internal static void WheelJoint2DComponent_DampingRatio_Set(ulong entityId, float v)
    {
        b->native_WheelJoint2DComponent_damping_ratio_set(entityId, v);
    }

    internal static bool WheelJoint2DComponent_EnableLimit_Get(ulong entityId)
    {
        return b->native_WheelJoint2DComponent_enable_limit_get(entityId);
    }

    internal static void WheelJoint2DComponent_EnableLimit_Set(ulong entityId, bool v)
    {
        b->native_WheelJoint2DComponent_enable_limit_set(entityId, v);
    }

    internal static float WheelJoint2DComponent_LowerTranslation_Get(ulong entityId)
    {
        return b->native_WheelJoint2DComponent_lower_translation_get(entityId);
    }

    internal static void WheelJoint2DComponent_LowerTranslation_Set(ulong entityId, float v)
    {
        b->native_WheelJoint2DComponent_lower_translation_set(entityId, v);
    }

    internal static float WheelJoint2DComponent_UpperTranslation_Get(ulong entityId)
    {
        return b->native_WheelJoint2DComponent_upper_translation_get(entityId);
    }

    internal static void WheelJoint2DComponent_UpperTranslation_Set(ulong entityId, float v)
    {
        b->native_WheelJoint2DComponent_upper_translation_set(entityId, v);
    }

    internal static bool WheelJoint2DComponent_EnableMotor_Get(ulong entityId)
    {
        return b->native_WheelJoint2DComponent_enable_motor_get(entityId);
    }

    internal static void WheelJoint2DComponent_EnableMotor_Set(ulong entityId, bool v)
    {
        b->native_WheelJoint2DComponent_enable_motor_set(entityId, v);
    }

    internal static float WheelJoint2DComponent_MotorSpeed_Get(ulong entityId)
    {
        return b->native_WheelJoint2DComponent_motor_speed_get(entityId);
    }

    internal static void WheelJoint2DComponent_MotorSpeed_Set(ulong entityId, float v)
    {
        b->native_WheelJoint2DComponent_motor_speed_set(entityId, v);
    }

    internal static float WheelJoint2DComponent_MaxMotorTorque_Get(ulong entityId)
    {
        return b->native_WheelJoint2DComponent_max_motor_torque_get(entityId);
    }

    internal static void WheelJoint2DComponent_MaxMotorTorque_Set(ulong entityId, float v)
    {
        b->native_WheelJoint2DComponent_max_motor_torque_set(entityId, v);
    }

    internal static Color DirectionalLightComponent_Color_Get(ulong entityId)
    {
        float r, g, bl, a; b->native_DirectionalLightComponent_color_get(entityId, &r, &g, &bl, &a); return new Color(r, g, bl, a);
    }

    internal static void DirectionalLightComponent_Color_Set(ulong entityId, ref Color v)
    {
        b->native_DirectionalLightComponent_color_set(entityId, v.r, v.g, v.b, v.a);
    }

    internal static float DirectionalLightComponent_Intensity_Get(ulong entityId)
    {
        return b->native_DirectionalLightComponent_intensity_get(entityId);
    }

    internal static void DirectionalLightComponent_Intensity_Set(ulong entityId, float v)
    {
        b->native_DirectionalLightComponent_intensity_set(entityId, v);
    }

    internal static Color PointLightComponent_Color_Get(ulong entityId)
    {
        float r, g, bl, a; b->native_PointLightComponent_color_get(entityId, &r, &g, &bl, &a); return new Color(r, g, bl, a);
    }

    internal static void PointLightComponent_Color_Set(ulong entityId, ref Color v)
    {
        b->native_PointLightComponent_color_set(entityId, v.r, v.g, v.b, v.a);
    }

    internal static float PointLightComponent_Intensity_Get(ulong entityId)
    {
        return b->native_PointLightComponent_intensity_get(entityId);
    }

    internal static void PointLightComponent_Intensity_Set(ulong entityId, float v)
    {
        b->native_PointLightComponent_intensity_set(entityId, v);
    }

    internal static float PointLightComponent_Radius_Get(ulong entityId)
    {
        return b->native_PointLightComponent_radius_get(entityId);
    }

    internal static void PointLightComponent_Radius_Set(ulong entityId, float v)
    {
        b->native_PointLightComponent_radius_set(entityId, v);
    }

    internal static float PointLightComponent_Range_Get(ulong entityId)
    {
        return b->native_PointLightComponent_range_get(entityId);
    }

    internal static void PointLightComponent_Range_Set(ulong entityId, float v)
    {
        b->native_PointLightComponent_range_set(entityId, v);
    }

    internal static Color SpotLightComponent_Color_Get(ulong entityId)
    {
        float r, g, bl, a; b->native_SpotLightComponent_color_get(entityId, &r, &g, &bl, &a); return new Color(r, g, bl, a);
    }

    internal static void SpotLightComponent_Color_Set(ulong entityId, ref Color v)
    {
        b->native_SpotLightComponent_color_set(entityId, v.r, v.g, v.b, v.a);
    }

    internal static float SpotLightComponent_Intensity_Get(ulong entityId)
    {
        return b->native_SpotLightComponent_intensity_get(entityId);
    }

    internal static void SpotLightComponent_Intensity_Set(ulong entityId, float v)
    {
        b->native_SpotLightComponent_intensity_set(entityId, v);
    }

    internal static float SpotLightComponent_Radius_Get(ulong entityId)
    {
        return b->native_SpotLightComponent_radius_get(entityId);
    }

    internal static void SpotLightComponent_Radius_Set(ulong entityId, float v)
    {
        b->native_SpotLightComponent_radius_set(entityId, v);
    }

    internal static float SpotLightComponent_Range_Get(ulong entityId)
    {
        return b->native_SpotLightComponent_range_get(entityId);
    }

    internal static void SpotLightComponent_Range_Set(ulong entityId, float v)
    {
        b->native_SpotLightComponent_range_set(entityId, v);
    }

    internal static float SpotLightComponent_InnerAngle_Get(ulong entityId)
    {
        return b->native_SpotLightComponent_inner_angle_get(entityId);
    }

    internal static void SpotLightComponent_InnerAngle_Set(ulong entityId, float v)
    {
        b->native_SpotLightComponent_inner_angle_set(entityId, v);
    }

    internal static float SpotLightComponent_OuterAngle_Get(ulong entityId)
    {
        return b->native_SpotLightComponent_outer_angle_get(entityId);
    }

    internal static void SpotLightComponent_OuterAngle_Set(ulong entityId, float v)
    {
        b->native_SpotLightComponent_outer_angle_set(entityId, v);
    }

    internal static Vector2f LineRendererComponent_Direction_Get(ulong entityId)
    {
        float x, y; b->native_LineRendererComponent_direction_get(entityId, &x, &y); return new Vector2f(x, y);
    }

    internal static void LineRendererComponent_Direction_Set(ulong entityId, ref Vector2f v)
    {
        b->native_LineRendererComponent_direction_set(entityId, v.x, v.y);
    }

    internal static float LineRendererComponent_Length_Get(ulong entityId)
    {
        return b->native_LineRendererComponent_length_get(entityId);
    }

    internal static void LineRendererComponent_Length_Set(ulong entityId, float v)
    {
        b->native_LineRendererComponent_length_set(entityId, v);
    }

    internal static float LineRendererComponent_Thickness_Get(ulong entityId)
    {
        return b->native_LineRendererComponent_thickness_get(entityId);
    }

    internal static void LineRendererComponent_Thickness_Set(ulong entityId, float v)
    {
        b->native_LineRendererComponent_thickness_set(entityId, v);
    }

    internal static Color LineRendererComponent_Color_Get(ulong entityId)
    {
        float r, g, bl, a; b->native_LineRendererComponent_color_get(entityId, &r, &g, &bl, &a); return new Color(r, g, bl, a);
    }

    internal static void LineRendererComponent_Color_Set(ulong entityId, ref Color v)
    {
        b->native_LineRendererComponent_color_set(entityId, v.r, v.g, v.b, v.a);
    }

    internal static int MeshRendererComponent_Mesh_Get(ulong entityId)
    {
        return b->native_MeshRendererComponent_mesh_get(entityId);
    }

    internal static void MeshRendererComponent_Mesh_Set(ulong entityId, int v)
    {
        b->native_MeshRendererComponent_mesh_set(entityId, v);
    }

    internal static int MeshRendererComponent_SectionIndex_Get(ulong entityId)
    {
        return b->native_MeshRendererComponent_section_index_get(entityId);
    }

    internal static void MeshRendererComponent_SectionIndex_Set(ulong entityId, int v)
    {
        b->native_MeshRendererComponent_section_index_set(entityId, v);
    }

    internal static bool MeshRendererComponent_Visible_Get(ulong entityId)
    {
        return b->native_MeshRendererComponent_visible_get(entityId);
    }

    internal static void MeshRendererComponent_Visible_Set(ulong entityId, bool v)
    {
        b->native_MeshRendererComponent_visible_set(entityId, v);
    }

    internal static bool MeshRendererComponent_CastShadow_Get(ulong entityId)
    {
        return b->native_MeshRendererComponent_cast_shadow_get(entityId);
    }

    internal static void MeshRendererComponent_CastShadow_Set(ulong entityId, bool v)
    {
        b->native_MeshRendererComponent_cast_shadow_set(entityId, v);
    }

    internal static int PrefabInstanceComponent_Prefab_Get(ulong entityId)
    {
        return b->native_PrefabInstanceComponent_prefab_get(entityId);
    }

    internal static void PrefabInstanceComponent_Prefab_Set(ulong entityId, int v)
    {
        b->native_PrefabInstanceComponent_prefab_set(entityId, v);
    }

    internal static Vector3f PrefabInstanceComponent_Position_Get(ulong entityId)
    {
        float x, y, z; b->native_PrefabInstanceComponent_position_get(entityId, &x, &y, &z); return new Vector3f(x, y, z);
    }

    internal static void PrefabInstanceComponent_Position_Set(ulong entityId, ref Vector3f v)
    {
        b->native_PrefabInstanceComponent_position_set(entityId, v.x, v.y, v.z);
    }

    internal static Vector3f PrefabInstanceComponent_Rotation_Get(ulong entityId)
    {
        float x, y, z; b->native_PrefabInstanceComponent_rotation_get(entityId, &x, &y, &z); return new Vector3f(x, y, z);
    }

    internal static void PrefabInstanceComponent_Rotation_Set(ulong entityId, ref Vector3f v)
    {
        b->native_PrefabInstanceComponent_rotation_set(entityId, v.x, v.y, v.z);
    }

    internal static Vector3f PrefabInstanceComponent_Scale_Get(ulong entityId)
    {
        float x, y, z; b->native_PrefabInstanceComponent_scale_get(entityId, &x, &y, &z); return new Vector3f(x, y, z);
    }

    internal static void PrefabInstanceComponent_Scale_Set(ulong entityId, ref Vector3f v)
    {
        b->native_PrefabInstanceComponent_scale_set(entityId, v.x, v.y, v.z);
    }

    internal static string PrefabInstanceComponent_Overrides_Get(ulong entityId)
    {
        return PtrToStr(b->native_PrefabInstanceComponent_overrides_get(entityId));
    }

    internal static void PrefabInstanceComponent_Overrides_Set(ulong entityId, string v)
    {
        var ptr = StrToPtr(v); try { b->native_PrefabInstanceComponent_overrides_set(entityId, ptr); } finally { Marshal.FreeCoTaskMem((IntPtr)ptr); }
    }

    internal static Vector2f RectRendererComponent_Size_Get(ulong entityId)
    {
        float x, y; b->native_RectRendererComponent_size_get(entityId, &x, &y); return new Vector2f(x, y);
    }

    internal static void RectRendererComponent_Size_Set(ulong entityId, ref Vector2f v)
    {
        b->native_RectRendererComponent_size_set(entityId, v.x, v.y);
    }

    internal static Color RectRendererComponent_Color_Get(ulong entityId)
    {
        float r, g, bl, a; b->native_RectRendererComponent_color_get(entityId, &r, &g, &bl, &a); return new Color(r, g, bl, a);
    }

    internal static void RectRendererComponent_Color_Set(ulong entityId, ref Color v)
    {
        b->native_RectRendererComponent_color_set(entityId, v.r, v.g, v.b, v.a);
    }

    internal static float RectRendererComponent_Thickness_Get(ulong entityId)
    {
        return b->native_RectRendererComponent_thickness_get(entityId);
    }

    internal static void RectRendererComponent_Thickness_Set(ulong entityId, float v)
    {
        b->native_RectRendererComponent_thickness_set(entityId, v);
    }

    internal static float Rigidbody2DComponent_GravityScale_Get(ulong entityId)
    {
        return b->native_Rigidbody2DComponent_gravity_scale_get(entityId);
    }

    internal static void Rigidbody2DComponent_GravityScale_Set(ulong entityId, float v)
    {
        b->native_Rigidbody2DComponent_gravity_scale_set(entityId, v);
    }

    internal static float Rigidbody2DComponent_LinearDrag_Get(ulong entityId)
    {
        return b->native_Rigidbody2DComponent_linear_drag_get(entityId);
    }

    internal static void Rigidbody2DComponent_LinearDrag_Set(ulong entityId, float v)
    {
        b->native_Rigidbody2DComponent_linear_drag_set(entityId, v);
    }

    internal static float Rigidbody2DComponent_AngularDrag_Get(ulong entityId)
    {
        return b->native_Rigidbody2DComponent_angular_drag_get(entityId);
    }

    internal static void Rigidbody2DComponent_AngularDrag_Set(ulong entityId, float v)
    {
        b->native_Rigidbody2DComponent_angular_drag_set(entityId, v);
    }

    internal static bool Rigidbody2DComponent_FixedRotation_Get(ulong entityId)
    {
        return b->native_Rigidbody2DComponent_fixed_rotation_get(entityId);
    }

    internal static void Rigidbody2DComponent_FixedRotation_Set(ulong entityId, bool v)
    {
        b->native_Rigidbody2DComponent_fixed_rotation_set(entityId, v);
    }

    internal static float RigidbodyComponent_GravityScale_Get(ulong entityId)
    {
        return b->native_RigidbodyComponent_gravity_scale_get(entityId);
    }

    internal static void RigidbodyComponent_GravityScale_Set(ulong entityId, float v)
    {
        b->native_RigidbodyComponent_gravity_scale_set(entityId, v);
    }

    internal static float RigidbodyComponent_LinearDamping_Get(ulong entityId)
    {
        return b->native_RigidbodyComponent_linear_damping_get(entityId);
    }

    internal static void RigidbodyComponent_LinearDamping_Set(ulong entityId, float v)
    {
        b->native_RigidbodyComponent_linear_damping_set(entityId, v);
    }

    internal static float RigidbodyComponent_AngularDamping_Get(ulong entityId)
    {
        return b->native_RigidbodyComponent_angular_damping_get(entityId);
    }

    internal static void RigidbodyComponent_AngularDamping_Set(ulong entityId, float v)
    {
        b->native_RigidbodyComponent_angular_damping_set(entityId, v);
    }

    internal static float RigidbodyComponent_MassOverride_Get(ulong entityId)
    {
        return b->native_RigidbodyComponent_mass_override_get(entityId);
    }

    internal static void RigidbodyComponent_MassOverride_Set(ulong entityId, float v)
    {
        b->native_RigidbodyComponent_mass_override_set(entityId, v);
    }

    internal static bool RigidbodyComponent_LockRotation_Get(ulong entityId)
    {
        return b->native_RigidbodyComponent_lock_rotation_get(entityId);
    }

    internal static void RigidbodyComponent_LockRotation_Set(ulong entityId, bool v)
    {
        b->native_RigidbodyComponent_lock_rotation_set(entityId, v);
    }

    internal static bool RigidbodyComponent_IsBullet_Get(ulong entityId)
    {
        return b->native_RigidbodyComponent_is_bullet_get(entityId);
    }

    internal static void RigidbodyComponent_IsBullet_Set(ulong entityId, bool v)
    {
        b->native_RigidbodyComponent_is_bullet_set(entityId, v);
    }

    internal static bool RigidbodyComponent_Enabled_Get(ulong entityId)
    {
        return b->native_RigidbodyComponent_enabled_get(entityId);
    }

    internal static void RigidbodyComponent_Enabled_Set(ulong entityId, bool v)
    {
        b->native_RigidbodyComponent_enabled_set(entityId, v);
    }

    internal static int SkyLightComponent_Cubemap_Get(ulong entityId)
    {
        return b->native_SkyLightComponent_cubemap_get(entityId);
    }

    internal static void SkyLightComponent_Cubemap_Set(ulong entityId, int v)
    {
        b->native_SkyLightComponent_cubemap_set(entityId, v);
    }

    internal static float SkyLightComponent_Intensity_Get(ulong entityId)
    {
        return b->native_SkyLightComponent_intensity_get(entityId);
    }

    internal static void SkyLightComponent_Intensity_Set(ulong entityId, float v)
    {
        b->native_SkyLightComponent_intensity_set(entityId, v);
    }

    internal static Vector3f SphereColliderComponent_Offset_Get(ulong entityId)
    {
        float x, y, z; b->native_SphereColliderComponent_offset_get(entityId, &x, &y, &z); return new Vector3f(x, y, z);
    }

    internal static void SphereColliderComponent_Offset_Set(ulong entityId, ref Vector3f v)
    {
        b->native_SphereColliderComponent_offset_set(entityId, v.x, v.y, v.z);
    }

    internal static Vector3f SphereColliderComponent_Rotation_Get(ulong entityId)
    {
        float x, y, z; b->native_SphereColliderComponent_rotation_get(entityId, &x, &y, &z); return new Vector3f(x, y, z);
    }

    internal static void SphereColliderComponent_Rotation_Set(ulong entityId, ref Vector3f v)
    {
        b->native_SphereColliderComponent_rotation_set(entityId, v.x, v.y, v.z);
    }

    internal static float SphereColliderComponent_Radius_Get(ulong entityId)
    {
        return b->native_SphereColliderComponent_radius_get(entityId);
    }

    internal static void SphereColliderComponent_Radius_Set(ulong entityId, float v)
    {
        b->native_SphereColliderComponent_radius_set(entityId, v);
    }

    internal static bool SphereColliderComponent_IsSensor_Get(ulong entityId)
    {
        return b->native_SphereColliderComponent_is_sensor_get(entityId);
    }

    internal static void SphereColliderComponent_IsSensor_Set(ulong entityId, bool v)
    {
        b->native_SphereColliderComponent_is_sensor_set(entityId, v);
    }

    internal static uint SphereColliderComponent_Layer_Get(ulong entityId)
    {
        return b->native_SphereColliderComponent_layer_get(entityId);
    }

    internal static void SphereColliderComponent_Layer_Set(ulong entityId, uint v)
    {
        b->native_SphereColliderComponent_layer_set(entityId, v);
    }

    internal static uint SphereColliderComponent_Mask_Get(ulong entityId)
    {
        return b->native_SphereColliderComponent_mask_get(entityId);
    }

    internal static void SphereColliderComponent_Mask_Set(ulong entityId, uint v)
    {
        b->native_SphereColliderComponent_mask_set(entityId, v);
    }

    internal static float SphereColliderComponent_Density_Get(ulong entityId)
    {
        return b->native_SphereColliderComponent_density_get(entityId);
    }

    internal static void SphereColliderComponent_Density_Set(ulong entityId, float v)
    {
        b->native_SphereColliderComponent_density_set(entityId, v);
    }

    internal static float SphereColliderComponent_Friction_Get(ulong entityId)
    {
        return b->native_SphereColliderComponent_friction_get(entityId);
    }

    internal static void SphereColliderComponent_Friction_Set(ulong entityId, float v)
    {
        b->native_SphereColliderComponent_friction_set(entityId, v);
    }

    internal static float SphereColliderComponent_Restitution_Get(ulong entityId)
    {
        return b->native_SphereColliderComponent_restitution_get(entityId);
    }

    internal static void SphereColliderComponent_Restitution_Set(ulong entityId, float v)
    {
        b->native_SphereColliderComponent_restitution_set(entityId, v);
    }

    internal static int SpriteRendererComponent_Sprite_Get(ulong entityId)
    {
        return b->native_SpriteRendererComponent_sprite_get(entityId);
    }

    internal static void SpriteRendererComponent_Sprite_Set(ulong entityId, int v)
    {
        b->native_SpriteRendererComponent_sprite_set(entityId, v);
    }

    internal static bool SpriteRendererComponent_Flip_Get(ulong entityId)
    {
        return b->native_SpriteRendererComponent_flip_get(entityId);
    }

    internal static void SpriteRendererComponent_Flip_Set(ulong entityId, bool v)
    {
        b->native_SpriteRendererComponent_flip_set(entityId, v);
    }

    internal static Vector2f SpriteRendererComponent_Pivot_Get(ulong entityId)
    {
        float x, y; b->native_SpriteRendererComponent_pivot_get(entityId, &x, &y); return new Vector2f(x, y);
    }

    internal static void SpriteRendererComponent_Pivot_Set(ulong entityId, ref Vector2f v)
    {
        b->native_SpriteRendererComponent_pivot_set(entityId, v.x, v.y);
    }

    internal static float SpriteRendererComponent_Depth_Get(ulong entityId)
    {
        return b->native_SpriteRendererComponent_depth_get(entityId);
    }

    internal static void SpriteRendererComponent_Depth_Set(ulong entityId, float v)
    {
        b->native_SpriteRendererComponent_depth_set(entityId, v);
    }

    internal static Color SpriteRendererComponent_Color_Get(ulong entityId)
    {
        float r, g, bl, a; b->native_SpriteRendererComponent_color_get(entityId, &r, &g, &bl, &a); return new Color(r, g, bl, a);
    }

    internal static void SpriteRendererComponent_Color_Set(ulong entityId, ref Color v)
    {
        b->native_SpriteRendererComponent_color_set(entityId, v.r, v.g, v.b, v.a);
    }

    internal static int SpriteRendererComponent_SortingLayer_Get(ulong entityId)
    {
        return b->native_SpriteRendererComponent_sorting_layer_get(entityId);
    }

    internal static void SpriteRendererComponent_SortingLayer_Set(ulong entityId, int v)
    {
        b->native_SpriteRendererComponent_sorting_layer_set(entityId, v);
    }

    internal static int SpriteRendererComponent_OrderInLayer_Get(ulong entityId)
    {
        return b->native_SpriteRendererComponent_order_in_layer_get(entityId);
    }

    internal static void SpriteRendererComponent_OrderInLayer_Set(ulong entityId, int v)
    {
        b->native_SpriteRendererComponent_order_in_layer_set(entityId, v);
    }

    internal static string TagComponent_Tag_Get(ulong entityId)
    {
        return PtrToStr(b->native_TagComponent_tag_get(entityId));
    }

    internal static void TagComponent_Tag_Set(ulong entityId, string v)
    {
        var ptr = StrToPtr(v); try { b->native_TagComponent_tag_set(entityId, ptr); } finally { Marshal.FreeCoTaskMem((IntPtr)ptr); }
    }

    internal static string TileLayerComponent_LayerName_Get(ulong entityId)
    {
        return PtrToStr(b->native_TileLayerComponent_layer_name_get(entityId));
    }

    internal static void TileLayerComponent_LayerName_Set(ulong entityId, string v)
    {
        var ptr = StrToPtr(v); try { b->native_TileLayerComponent_layer_name_set(entityId, ptr); } finally { Marshal.FreeCoTaskMem((IntPtr)ptr); }
    }

    internal static uint TileLayerComponent_LayerWidth_Get(ulong entityId)
    {
        return b->native_TileLayerComponent_layer_width_get(entityId);
    }

    internal static void TileLayerComponent_LayerWidth_Set(ulong entityId, uint v)
    {
        b->native_TileLayerComponent_layer_width_set(entityId, v);
    }

    internal static uint TileLayerComponent_LayerHeight_Get(ulong entityId)
    {
        return b->native_TileLayerComponent_layer_height_get(entityId);
    }

    internal static void TileLayerComponent_LayerHeight_Set(ulong entityId, uint v)
    {
        b->native_TileLayerComponent_layer_height_set(entityId, v);
    }

    internal static bool TileLayerComponent_Visible_Get(ulong entityId)
    {
        return b->native_TileLayerComponent_visible_get(entityId);
    }

    internal static void TileLayerComponent_Visible_Set(ulong entityId, bool v)
    {
        b->native_TileLayerComponent_visible_set(entityId, v);
    }

    internal static float TileLayerComponent_Opacity_Get(ulong entityId)
    {
        return b->native_TileLayerComponent_opacity_get(entityId);
    }

    internal static void TileLayerComponent_Opacity_Set(ulong entityId, float v)
    {
        b->native_TileLayerComponent_opacity_set(entityId, v);
    }

    internal static int TileLayerComponent_OffsetX_Get(ulong entityId)
    {
        return b->native_TileLayerComponent_offset_x_get(entityId);
    }

    internal static void TileLayerComponent_OffsetX_Set(ulong entityId, int v)
    {
        b->native_TileLayerComponent_offset_x_set(entityId, v);
    }

    internal static int TileLayerComponent_OffsetY_Get(ulong entityId)
    {
        return b->native_TileLayerComponent_offset_y_get(entityId);
    }

    internal static void TileLayerComponent_OffsetY_Set(ulong entityId, int v)
    {
        b->native_TileLayerComponent_offset_y_set(entityId, v);
    }

    internal static int TileLayerComponent_SortingLayer_Get(ulong entityId)
    {
        return b->native_TileLayerComponent_sorting_layer_get(entityId);
    }

    internal static void TileLayerComponent_SortingLayer_Set(ulong entityId, int v)
    {
        b->native_TileLayerComponent_sorting_layer_set(entityId, v);
    }

    internal static int TileLayerComponent_OrderInLayer_Get(ulong entityId)
    {
        return b->native_TileLayerComponent_order_in_layer_get(entityId);
    }

    internal static void TileLayerComponent_OrderInLayer_Set(ulong entityId, int v)
    {
        b->native_TileLayerComponent_order_in_layer_set(entityId, v);
    }

    internal static uint TilemapComponent_MapWidth_Get(ulong entityId)
    {
        return b->native_TilemapComponent_map_width_get(entityId);
    }

    internal static void TilemapComponent_MapWidth_Set(ulong entityId, uint v)
    {
        b->native_TilemapComponent_map_width_set(entityId, v);
    }

    internal static uint TilemapComponent_MapHeight_Get(ulong entityId)
    {
        return b->native_TilemapComponent_map_height_get(entityId);
    }

    internal static void TilemapComponent_MapHeight_Set(ulong entityId, uint v)
    {
        b->native_TilemapComponent_map_height_set(entityId, v);
    }

    internal static uint TilemapComponent_TileWidth_Get(ulong entityId)
    {
        return b->native_TilemapComponent_tile_width_get(entityId);
    }

    internal static void TilemapComponent_TileWidth_Set(ulong entityId, uint v)
    {
        b->native_TilemapComponent_tile_width_set(entityId, v);
    }

    internal static uint TilemapComponent_TileHeight_Get(ulong entityId)
    {
        return b->native_TilemapComponent_tile_height_get(entityId);
    }

    internal static void TilemapComponent_TileHeight_Set(ulong entityId, uint v)
    {
        b->native_TilemapComponent_tile_height_set(entityId, v);
    }

    internal static float TilemapComponent_PixelsPerUnit_Get(ulong entityId)
    {
        return b->native_TilemapComponent_pixels_per_unit_get(entityId);
    }

    internal static void TilemapComponent_PixelsPerUnit_Set(ulong entityId, float v)
    {
        b->native_TilemapComponent_pixels_per_unit_set(entityId, v);
    }

    internal static Vector3f TransformComponent_Position_Get(ulong entityId)
    {
        float x, y, z; b->native_TransformComponent_position_get(entityId, &x, &y, &z); return new Vector3f(x, y, z);
    }

    internal static void TransformComponent_Position_Set(ulong entityId, ref Vector3f v)
    {
        b->native_TransformComponent_position_set(entityId, v.x, v.y, v.z);
    }

    internal static Vector3f TransformComponent_Rotation_Get(ulong entityId)
    {
        float x, y, z; b->native_TransformComponent_rotation_get(entityId, &x, &y, &z); return new Vector3f(x, y, z);
    }

    internal static void TransformComponent_Rotation_Set(ulong entityId, ref Vector3f v)
    {
        b->native_TransformComponent_rotation_set(entityId, v.x, v.y, v.z);
    }

    internal static Vector3f TransformComponent_Scale_Get(ulong entityId)
    {
        float x, y, z; b->native_TransformComponent_scale_get(entityId, &x, &y, &z); return new Vector3f(x, y, z);
    }

    internal static void TransformComponent_Scale_Set(ulong entityId, ref Vector3f v)
    {
        b->native_TransformComponent_scale_set(entityId, v.x, v.y, v.z);
    }

}

