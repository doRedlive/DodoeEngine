namespace GreenCake;

using System;

public sealed class AnimationDriveModeComponent : NativeComponent
{
    static AnimationDriveModeComponent()
    {
        NativeProxyFactory.Register<AnimationDriveModeComponent>(e => new AnimationDriveModeComponent { Entity = e });
    }

    public bool Enabled
    {
        get
        {
            return NativeCalls.AnimationDriveModeComponent_Enabled_Get(Entity.ID);
        }
        set
        {
            NativeCalls.AnimationDriveModeComponent_Enabled_Set(Entity.ID, value);
        }
    }

}
public sealed class AnimatorComponent : NativeComponent
{
    static AnimatorComponent()
    {
        NativeProxyFactory.Register<AnimatorComponent>(e => new AnimatorComponent { Entity = e });
    }

    public AnimatorController Controller
    {
        get
        {
            return Object.FindObjectFromInstanceID<AnimatorController>(NativeCalls.AnimatorComponent_Controller_Get(Entity.ID))!;
        }
        set
        {
            NativeCalls.AnimatorComponent_Controller_Set(Entity.ID, value?.InstanceID ?? 0);
        }
    }

    public float Speed
    {
        get
        {
            return NativeCalls.AnimatorComponent_Speed_Get(Entity.ID);
        }
        set
        {
            NativeCalls.AnimatorComponent_Speed_Set(Entity.ID, value);
        }
    }

    public bool PlayOnAwake
    {
        get
        {
            return NativeCalls.AnimatorComponent_PlayOnAwake_Get(Entity.ID);
        }
        set
        {
            NativeCalls.AnimatorComponent_PlayOnAwake_Set(Entity.ID, value);
        }
    }

}
public sealed class AudioSourceComponent : NativeComponent
{
    static AudioSourceComponent()
    {
        NativeProxyFactory.Register<AudioSourceComponent>(e => new AudioSourceComponent { Entity = e });
    }

    public AudioClip Clip
    {
        get
        {
            return Object.FindObjectFromInstanceID<AudioClip>(NativeCalls.AudioSourceComponent_Clip_Get(Entity.ID))!;
        }
        set
        {
            NativeCalls.AudioSourceComponent_Clip_Set(Entity.ID, value?.InstanceID ?? 0);
        }
    }

    public float Volume
    {
        get
        {
            return NativeCalls.AudioSourceComponent_Volume_Get(Entity.ID);
        }
        set
        {
            NativeCalls.AudioSourceComponent_Volume_Set(Entity.ID, value);
        }
    }

    public float Pitch
    {
        get
        {
            return NativeCalls.AudioSourceComponent_Pitch_Get(Entity.ID);
        }
        set
        {
            NativeCalls.AudioSourceComponent_Pitch_Set(Entity.ID, value);
        }
    }

    public bool Loop
    {
        get
        {
            return NativeCalls.AudioSourceComponent_Loop_Get(Entity.ID);
        }
        set
        {
            NativeCalls.AudioSourceComponent_Loop_Set(Entity.ID, value);
        }
    }

    public bool PlayOnAwake
    {
        get
        {
            return NativeCalls.AudioSourceComponent_PlayOnAwake_Get(Entity.ID);
        }
        set
        {
            NativeCalls.AudioSourceComponent_PlayOnAwake_Set(Entity.ID, value);
        }
    }

    public float SpatialBlend
    {
        get
        {
            return NativeCalls.AudioSourceComponent_SpatialBlend_Get(Entity.ID);
        }
        set
        {
            NativeCalls.AudioSourceComponent_SpatialBlend_Set(Entity.ID, value);
        }
    }

}
public sealed class BoneAttachmentComponent : NativeComponent
{
    static BoneAttachmentComponent()
    {
        NativeProxyFactory.Register<BoneAttachmentComponent>(e => new BoneAttachmentComponent { Entity = e });
    }

    public string BoneName
    {
        get
        {
            return NativeCalls.BoneAttachmentComponent_BoneName_Get(Entity.ID);
        }
        set
        {
            NativeCalls.BoneAttachmentComponent_BoneName_Set(Entity.ID, value);
        }
    }

    public Vector3f LocalOffset
    {
        get
        {
            return NativeCalls.BoneAttachmentComponent_LocalOffset_Get(Entity.ID);
        }
        set
        {
            NativeCalls.BoneAttachmentComponent_LocalOffset_Set(Entity.ID, ref value);
        }
    }

    public bool FollowRotation
    {
        get
        {
            return NativeCalls.BoneAttachmentComponent_FollowRotation_Get(Entity.ID);
        }
        set
        {
            NativeCalls.BoneAttachmentComponent_FollowRotation_Set(Entity.ID, value);
        }
    }

}
public sealed class BoxColliderComponent : NativeComponent
{
    static BoxColliderComponent()
    {
        NativeProxyFactory.Register<BoxColliderComponent>(e => new BoxColliderComponent { Entity = e });
    }

    public Vector3f Offset
    {
        get
        {
            return NativeCalls.BoxColliderComponent_Offset_Get(Entity.ID);
        }
        set
        {
            NativeCalls.BoxColliderComponent_Offset_Set(Entity.ID, ref value);
        }
    }

    public Vector3f Rotation
    {
        get
        {
            return NativeCalls.BoxColliderComponent_Rotation_Get(Entity.ID);
        }
        set
        {
            NativeCalls.BoxColliderComponent_Rotation_Set(Entity.ID, ref value);
        }
    }

    public Vector3f Size
    {
        get
        {
            return NativeCalls.BoxColliderComponent_Size_Get(Entity.ID);
        }
        set
        {
            NativeCalls.BoxColliderComponent_Size_Set(Entity.ID, ref value);
        }
    }

    public bool IsSensor
    {
        get
        {
            return NativeCalls.BoxColliderComponent_IsSensor_Get(Entity.ID);
        }
        set
        {
            NativeCalls.BoxColliderComponent_IsSensor_Set(Entity.ID, value);
        }
    }

    public uint Layer
    {
        get
        {
            return NativeCalls.BoxColliderComponent_Layer_Get(Entity.ID);
        }
        set
        {
            NativeCalls.BoxColliderComponent_Layer_Set(Entity.ID, value);
        }
    }

    public uint Mask
    {
        get
        {
            return NativeCalls.BoxColliderComponent_Mask_Get(Entity.ID);
        }
        set
        {
            NativeCalls.BoxColliderComponent_Mask_Set(Entity.ID, value);
        }
    }

    public float Density
    {
        get
        {
            return NativeCalls.BoxColliderComponent_Density_Get(Entity.ID);
        }
        set
        {
            NativeCalls.BoxColliderComponent_Density_Set(Entity.ID, value);
        }
    }

    public float Friction
    {
        get
        {
            return NativeCalls.BoxColliderComponent_Friction_Get(Entity.ID);
        }
        set
        {
            NativeCalls.BoxColliderComponent_Friction_Set(Entity.ID, value);
        }
    }

    public float Restitution
    {
        get
        {
            return NativeCalls.BoxColliderComponent_Restitution_Get(Entity.ID);
        }
        set
        {
            NativeCalls.BoxColliderComponent_Restitution_Set(Entity.ID, value);
        }
    }

}
public sealed class CameraComponent : NativeComponent
{
    static CameraComponent()
    {
        NativeProxyFactory.Register<CameraComponent>(e => new CameraComponent { Entity = e });
    }

    public float Zoom
    {
        get
        {
            return NativeCalls.CameraComponent_Zoom_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CameraComponent_Zoom_Set(Entity.ID, value);
        }
    }

    public float Fov
    {
        get
        {
            return NativeCalls.CameraComponent_Fov_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CameraComponent_Fov_Set(Entity.ID, value);
        }
    }

    public float NearPlane
    {
        get
        {
            return NativeCalls.CameraComponent_NearPlane_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CameraComponent_NearPlane_Set(Entity.ID, value);
        }
    }

    public float FarPlane
    {
        get
        {
            return NativeCalls.CameraComponent_FarPlane_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CameraComponent_FarPlane_Set(Entity.ID, value);
        }
    }

    public float AspectRatio
    {
        get
        {
            return NativeCalls.CameraComponent_AspectRatio_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CameraComponent_AspectRatio_Set(Entity.ID, value);
        }
    }

    public Color Background
    {
        get
        {
            return NativeCalls.CameraComponent_Background_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CameraComponent_Background_Set(Entity.ID, ref value);
        }
    }

}
public sealed class CapsuleColliderComponent : NativeComponent
{
    static CapsuleColliderComponent()
    {
        NativeProxyFactory.Register<CapsuleColliderComponent>(e => new CapsuleColliderComponent { Entity = e });
    }

    public Vector3f Offset
    {
        get
        {
            return NativeCalls.CapsuleColliderComponent_Offset_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CapsuleColliderComponent_Offset_Set(Entity.ID, ref value);
        }
    }

    public Vector3f Rotation
    {
        get
        {
            return NativeCalls.CapsuleColliderComponent_Rotation_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CapsuleColliderComponent_Rotation_Set(Entity.ID, ref value);
        }
    }

    public float Radius
    {
        get
        {
            return NativeCalls.CapsuleColliderComponent_Radius_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CapsuleColliderComponent_Radius_Set(Entity.ID, value);
        }
    }

    public float HalfHeight
    {
        get
        {
            return NativeCalls.CapsuleColliderComponent_HalfHeight_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CapsuleColliderComponent_HalfHeight_Set(Entity.ID, value);
        }
    }

    public bool IsSensor
    {
        get
        {
            return NativeCalls.CapsuleColliderComponent_IsSensor_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CapsuleColliderComponent_IsSensor_Set(Entity.ID, value);
        }
    }

    public uint Layer
    {
        get
        {
            return NativeCalls.CapsuleColliderComponent_Layer_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CapsuleColliderComponent_Layer_Set(Entity.ID, value);
        }
    }

    public uint Mask
    {
        get
        {
            return NativeCalls.CapsuleColliderComponent_Mask_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CapsuleColliderComponent_Mask_Set(Entity.ID, value);
        }
    }

    public float Density
    {
        get
        {
            return NativeCalls.CapsuleColliderComponent_Density_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CapsuleColliderComponent_Density_Set(Entity.ID, value);
        }
    }

    public float Friction
    {
        get
        {
            return NativeCalls.CapsuleColliderComponent_Friction_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CapsuleColliderComponent_Friction_Set(Entity.ID, value);
        }
    }

    public float Restitution
    {
        get
        {
            return NativeCalls.CapsuleColliderComponent_Restitution_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CapsuleColliderComponent_Restitution_Set(Entity.ID, value);
        }
    }

}
public sealed class CircleRendererComponent : NativeComponent
{
    static CircleRendererComponent()
    {
        NativeProxyFactory.Register<CircleRendererComponent>(e => new CircleRendererComponent { Entity = e });
    }

    public float Radius
    {
        get
        {
            return NativeCalls.CircleRendererComponent_Radius_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CircleRendererComponent_Radius_Set(Entity.ID, value);
        }
    }

    public Color Color
    {
        get
        {
            return NativeCalls.CircleRendererComponent_Color_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CircleRendererComponent_Color_Set(Entity.ID, ref value);
        }
    }

    public uint Segments
    {
        get
        {
            return NativeCalls.CircleRendererComponent_Segments_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CircleRendererComponent_Segments_Set(Entity.ID, value);
        }
    }

    public float Thickness
    {
        get
        {
            return NativeCalls.CircleRendererComponent_Thickness_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CircleRendererComponent_Thickness_Set(Entity.ID, value);
        }
    }

}
public sealed class BoxCollider2DComponent : NativeComponent
{
    static BoxCollider2DComponent()
    {
        NativeProxyFactory.Register<BoxCollider2DComponent>(e => new BoxCollider2DComponent { Entity = e });
    }

    public Vector2f Offset
    {
        get
        {
            return NativeCalls.BoxCollider2DComponent_Offset_Get(Entity.ID);
        }
        set
        {
            NativeCalls.BoxCollider2DComponent_Offset_Set(Entity.ID, ref value);
        }
    }

    public Vector2f Size
    {
        get
        {
            return NativeCalls.BoxCollider2DComponent_Size_Get(Entity.ID);
        }
        set
        {
            NativeCalls.BoxCollider2DComponent_Size_Set(Entity.ID, ref value);
        }
    }

    public bool IsSensor
    {
        get
        {
            return NativeCalls.BoxCollider2DComponent_IsSensor_Get(Entity.ID);
        }
        set
        {
            NativeCalls.BoxCollider2DComponent_IsSensor_Set(Entity.ID, value);
        }
    }

    public uint Layer
    {
        get
        {
            return NativeCalls.BoxCollider2DComponent_Layer_Get(Entity.ID);
        }
        set
        {
            NativeCalls.BoxCollider2DComponent_Layer_Set(Entity.ID, value);
        }
    }

    public uint Mask
    {
        get
        {
            return NativeCalls.BoxCollider2DComponent_Mask_Get(Entity.ID);
        }
        set
        {
            NativeCalls.BoxCollider2DComponent_Mask_Set(Entity.ID, value);
        }
    }

    public float Density
    {
        get
        {
            return NativeCalls.BoxCollider2DComponent_Density_Get(Entity.ID);
        }
        set
        {
            NativeCalls.BoxCollider2DComponent_Density_Set(Entity.ID, value);
        }
    }

    public float Friction
    {
        get
        {
            return NativeCalls.BoxCollider2DComponent_Friction_Get(Entity.ID);
        }
        set
        {
            NativeCalls.BoxCollider2DComponent_Friction_Set(Entity.ID, value);
        }
    }

    public float Restitution
    {
        get
        {
            return NativeCalls.BoxCollider2DComponent_Restitution_Get(Entity.ID);
        }
        set
        {
            NativeCalls.BoxCollider2DComponent_Restitution_Set(Entity.ID, value);
        }
    }

    public float RestitutionThreshold
    {
        get
        {
            return NativeCalls.BoxCollider2DComponent_RestitutionThreshold_Get(Entity.ID);
        }
        set
        {
            NativeCalls.BoxCollider2DComponent_RestitutionThreshold_Set(Entity.ID, value);
        }
    }

}
public sealed class CircleCollider2DComponent : NativeComponent
{
    static CircleCollider2DComponent()
    {
        NativeProxyFactory.Register<CircleCollider2DComponent>(e => new CircleCollider2DComponent { Entity = e });
    }

    public Vector2f Offset
    {
        get
        {
            return NativeCalls.CircleCollider2DComponent_Offset_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CircleCollider2DComponent_Offset_Set(Entity.ID, ref value);
        }
    }

    public float Radius
    {
        get
        {
            return NativeCalls.CircleCollider2DComponent_Radius_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CircleCollider2DComponent_Radius_Set(Entity.ID, value);
        }
    }

    public bool IsSensor
    {
        get
        {
            return NativeCalls.CircleCollider2DComponent_IsSensor_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CircleCollider2DComponent_IsSensor_Set(Entity.ID, value);
        }
    }

    public uint Layer
    {
        get
        {
            return NativeCalls.CircleCollider2DComponent_Layer_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CircleCollider2DComponent_Layer_Set(Entity.ID, value);
        }
    }

    public uint Mask
    {
        get
        {
            return NativeCalls.CircleCollider2DComponent_Mask_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CircleCollider2DComponent_Mask_Set(Entity.ID, value);
        }
    }

    public float Density
    {
        get
        {
            return NativeCalls.CircleCollider2DComponent_Density_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CircleCollider2DComponent_Density_Set(Entity.ID, value);
        }
    }

    public float Friction
    {
        get
        {
            return NativeCalls.CircleCollider2DComponent_Friction_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CircleCollider2DComponent_Friction_Set(Entity.ID, value);
        }
    }

    public float Restitution
    {
        get
        {
            return NativeCalls.CircleCollider2DComponent_Restitution_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CircleCollider2DComponent_Restitution_Set(Entity.ID, value);
        }
    }

    public float RestitutionThreshold
    {
        get
        {
            return NativeCalls.CircleCollider2DComponent_RestitutionThreshold_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CircleCollider2DComponent_RestitutionThreshold_Set(Entity.ID, value);
        }
    }

}
public sealed class CapsuleCollider2DComponent : NativeComponent
{
    static CapsuleCollider2DComponent()
    {
        NativeProxyFactory.Register<CapsuleCollider2DComponent>(e => new CapsuleCollider2DComponent { Entity = e });
    }

    public Vector2f Offset
    {
        get
        {
            return NativeCalls.CapsuleCollider2DComponent_Offset_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CapsuleCollider2DComponent_Offset_Set(Entity.ID, ref value);
        }
    }

    public Vector2f Size
    {
        get
        {
            return NativeCalls.CapsuleCollider2DComponent_Size_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CapsuleCollider2DComponent_Size_Set(Entity.ID, ref value);
        }
    }

    public float Radius
    {
        get
        {
            return NativeCalls.CapsuleCollider2DComponent_Radius_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CapsuleCollider2DComponent_Radius_Set(Entity.ID, value);
        }
    }

    public bool IsSensor
    {
        get
        {
            return NativeCalls.CapsuleCollider2DComponent_IsSensor_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CapsuleCollider2DComponent_IsSensor_Set(Entity.ID, value);
        }
    }

    public uint Layer
    {
        get
        {
            return NativeCalls.CapsuleCollider2DComponent_Layer_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CapsuleCollider2DComponent_Layer_Set(Entity.ID, value);
        }
    }

    public uint Mask
    {
        get
        {
            return NativeCalls.CapsuleCollider2DComponent_Mask_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CapsuleCollider2DComponent_Mask_Set(Entity.ID, value);
        }
    }

    public float Density
    {
        get
        {
            return NativeCalls.CapsuleCollider2DComponent_Density_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CapsuleCollider2DComponent_Density_Set(Entity.ID, value);
        }
    }

    public float Friction
    {
        get
        {
            return NativeCalls.CapsuleCollider2DComponent_Friction_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CapsuleCollider2DComponent_Friction_Set(Entity.ID, value);
        }
    }

    public float Restitution
    {
        get
        {
            return NativeCalls.CapsuleCollider2DComponent_Restitution_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CapsuleCollider2DComponent_Restitution_Set(Entity.ID, value);
        }
    }

    public float RestitutionThreshold
    {
        get
        {
            return NativeCalls.CapsuleCollider2DComponent_RestitutionThreshold_Get(Entity.ID);
        }
        set
        {
            NativeCalls.CapsuleCollider2DComponent_RestitutionThreshold_Set(Entity.ID, value);
        }
    }

}
public sealed class EdgeCollider2DComponent : NativeComponent
{
    static EdgeCollider2DComponent()
    {
        NativeProxyFactory.Register<EdgeCollider2DComponent>(e => new EdgeCollider2DComponent { Entity = e });
    }

    public Vector2f Offset
    {
        get
        {
            return NativeCalls.EdgeCollider2DComponent_Offset_Get(Entity.ID);
        }
        set
        {
            NativeCalls.EdgeCollider2DComponent_Offset_Set(Entity.ID, ref value);
        }
    }

    public bool IsSensor
    {
        get
        {
            return NativeCalls.EdgeCollider2DComponent_IsSensor_Get(Entity.ID);
        }
        set
        {
            NativeCalls.EdgeCollider2DComponent_IsSensor_Set(Entity.ID, value);
        }
    }

    public uint Layer
    {
        get
        {
            return NativeCalls.EdgeCollider2DComponent_Layer_Get(Entity.ID);
        }
        set
        {
            NativeCalls.EdgeCollider2DComponent_Layer_Set(Entity.ID, value);
        }
    }

    public uint Mask
    {
        get
        {
            return NativeCalls.EdgeCollider2DComponent_Mask_Get(Entity.ID);
        }
        set
        {
            NativeCalls.EdgeCollider2DComponent_Mask_Set(Entity.ID, value);
        }
    }

    public float Friction
    {
        get
        {
            return NativeCalls.EdgeCollider2DComponent_Friction_Get(Entity.ID);
        }
        set
        {
            NativeCalls.EdgeCollider2DComponent_Friction_Set(Entity.ID, value);
        }
    }

    public float Restitution
    {
        get
        {
            return NativeCalls.EdgeCollider2DComponent_Restitution_Get(Entity.ID);
        }
        set
        {
            NativeCalls.EdgeCollider2DComponent_Restitution_Set(Entity.ID, value);
        }
    }

}
public sealed class PolygonCollider2DComponent : NativeComponent
{
    static PolygonCollider2DComponent()
    {
        NativeProxyFactory.Register<PolygonCollider2DComponent>(e => new PolygonCollider2DComponent { Entity = e });
    }

    public Vector2f Offset
    {
        get
        {
            return NativeCalls.PolygonCollider2DComponent_Offset_Get(Entity.ID);
        }
        set
        {
            NativeCalls.PolygonCollider2DComponent_Offset_Set(Entity.ID, ref value);
        }
    }

    public bool IsSensor
    {
        get
        {
            return NativeCalls.PolygonCollider2DComponent_IsSensor_Get(Entity.ID);
        }
        set
        {
            NativeCalls.PolygonCollider2DComponent_IsSensor_Set(Entity.ID, value);
        }
    }

    public uint Layer
    {
        get
        {
            return NativeCalls.PolygonCollider2DComponent_Layer_Get(Entity.ID);
        }
        set
        {
            NativeCalls.PolygonCollider2DComponent_Layer_Set(Entity.ID, value);
        }
    }

    public uint Mask
    {
        get
        {
            return NativeCalls.PolygonCollider2DComponent_Mask_Get(Entity.ID);
        }
        set
        {
            NativeCalls.PolygonCollider2DComponent_Mask_Set(Entity.ID, value);
        }
    }

    public float Density
    {
        get
        {
            return NativeCalls.PolygonCollider2DComponent_Density_Get(Entity.ID);
        }
        set
        {
            NativeCalls.PolygonCollider2DComponent_Density_Set(Entity.ID, value);
        }
    }

    public float Friction
    {
        get
        {
            return NativeCalls.PolygonCollider2DComponent_Friction_Get(Entity.ID);
        }
        set
        {
            NativeCalls.PolygonCollider2DComponent_Friction_Set(Entity.ID, value);
        }
    }

    public float Restitution
    {
        get
        {
            return NativeCalls.PolygonCollider2DComponent_Restitution_Get(Entity.ID);
        }
        set
        {
            NativeCalls.PolygonCollider2DComponent_Restitution_Set(Entity.ID, value);
        }
    }

    public float RestitutionThreshold
    {
        get
        {
            return NativeCalls.PolygonCollider2DComponent_RestitutionThreshold_Get(Entity.ID);
        }
        set
        {
            NativeCalls.PolygonCollider2DComponent_RestitutionThreshold_Set(Entity.ID, value);
        }
    }

}
public sealed class FoliageRendererInstance : NativeComponent
{
    static FoliageRendererInstance()
    {
        NativeProxyFactory.Register<FoliageRendererInstance>(e => new FoliageRendererInstance { Entity = e });
    }

    public Vector3f Position
    {
        get
        {
            return NativeCalls.FoliageRendererInstance_Position_Get(Entity.ID);
        }
        set
        {
            NativeCalls.FoliageRendererInstance_Position_Set(Entity.ID, ref value);
        }
    }

    public Vector3f Rotation
    {
        get
        {
            return NativeCalls.FoliageRendererInstance_Rotation_Get(Entity.ID);
        }
        set
        {
            NativeCalls.FoliageRendererInstance_Rotation_Set(Entity.ID, ref value);
        }
    }

    public Vector3f Scale
    {
        get
        {
            return NativeCalls.FoliageRendererInstance_Scale_Get(Entity.ID);
        }
        set
        {
            NativeCalls.FoliageRendererInstance_Scale_Set(Entity.ID, ref value);
        }
    }

    public Color ColorTint
    {
        get
        {
            return NativeCalls.FoliageRendererInstance_ColorTint_Get(Entity.ID);
        }
        set
        {
            NativeCalls.FoliageRendererInstance_ColorTint_Set(Entity.ID, ref value);
        }
    }

    public float WindPhase
    {
        get
        {
            return NativeCalls.FoliageRendererInstance_WindPhase_Get(Entity.ID);
        }
        set
        {
            NativeCalls.FoliageRendererInstance_WindPhase_Set(Entity.ID, value);
        }
    }

    public float Variation
    {
        get
        {
            return NativeCalls.FoliageRendererInstance_Variation_Get(Entity.ID);
        }
        set
        {
            NativeCalls.FoliageRendererInstance_Variation_Set(Entity.ID, value);
        }
    }

}
public sealed class FoliageRendererComponent : NativeComponent
{
    static FoliageRendererComponent()
    {
        NativeProxyFactory.Register<FoliageRendererComponent>(e => new FoliageRendererComponent { Entity = e });
    }

    public Mesh Mesh
    {
        get
        {
            return Object.FindObjectFromInstanceID<Mesh>(NativeCalls.FoliageRendererComponent_Mesh_Get(Entity.ID))!;
        }
        set
        {
            NativeCalls.FoliageRendererComponent_Mesh_Set(Entity.ID, value?.InstanceID ?? 0);
        }
    }

    public bool Visible
    {
        get
        {
            return NativeCalls.FoliageRendererComponent_Visible_Get(Entity.ID);
        }
        set
        {
            NativeCalls.FoliageRendererComponent_Visible_Set(Entity.ID, value);
        }
    }

    public bool CastShadow
    {
        get
        {
            return NativeCalls.FoliageRendererComponent_CastShadow_Get(Entity.ID);
        }
        set
        {
            NativeCalls.FoliageRendererComponent_CastShadow_Set(Entity.ID, value);
        }
    }

    public Vector3f InstanceBoundsExtent
    {
        get
        {
            return NativeCalls.FoliageRendererComponent_InstanceBoundsExtent_Get(Entity.ID);
        }
        set
        {
            NativeCalls.FoliageRendererComponent_InstanceBoundsExtent_Set(Entity.ID, ref value);
        }
    }

}
public sealed class HierarchyComponent : NativeComponent
{
    static HierarchyComponent()
    {
        NativeProxyFactory.Register<HierarchyComponent>(e => new HierarchyComponent { Entity = e });
    }

    public ulong ParentUuid
    {
        get
        {
            return NativeCalls.HierarchyComponent_ParentUuid_Get(Entity.ID);
        }
        set
        {
            NativeCalls.HierarchyComponent_ParentUuid_Set(Entity.ID, value);
        }
    }

    public int ChildCount
    {
        get
        {
            return NativeCalls.HierarchyComponent_ChildCount_Get(Entity.ID);
        }
        set
        {
            NativeCalls.HierarchyComponent_ChildCount_Set(Entity.ID, value);
        }
    }

}
public sealed class DistanceJoint2DComponent : NativeComponent
{
    static DistanceJoint2DComponent()
    {
        NativeProxyFactory.Register<DistanceJoint2DComponent>(e => new DistanceJoint2DComponent { Entity = e });
    }

    public ulong TargetEntity
    {
        get
        {
            return NativeCalls.DistanceJoint2DComponent_TargetEntity_Get(Entity.ID);
        }
        set
        {
            NativeCalls.DistanceJoint2DComponent_TargetEntity_Set(Entity.ID, value);
        }
    }

    public Vector2f LocalAnchorA
    {
        get
        {
            return NativeCalls.DistanceJoint2DComponent_LocalAnchorA_Get(Entity.ID);
        }
        set
        {
            NativeCalls.DistanceJoint2DComponent_LocalAnchorA_Set(Entity.ID, ref value);
        }
    }

    public Vector2f LocalAnchorB
    {
        get
        {
            return NativeCalls.DistanceJoint2DComponent_LocalAnchorB_Get(Entity.ID);
        }
        set
        {
            NativeCalls.DistanceJoint2DComponent_LocalAnchorB_Set(Entity.ID, ref value);
        }
    }

    public float Length
    {
        get
        {
            return NativeCalls.DistanceJoint2DComponent_Length_Get(Entity.ID);
        }
        set
        {
            NativeCalls.DistanceJoint2DComponent_Length_Set(Entity.ID, value);
        }
    }

    public float Frequency
    {
        get
        {
            return NativeCalls.DistanceJoint2DComponent_Frequency_Get(Entity.ID);
        }
        set
        {
            NativeCalls.DistanceJoint2DComponent_Frequency_Set(Entity.ID, value);
        }
    }

    public float DampingRatio
    {
        get
        {
            return NativeCalls.DistanceJoint2DComponent_DampingRatio_Get(Entity.ID);
        }
        set
        {
            NativeCalls.DistanceJoint2DComponent_DampingRatio_Set(Entity.ID, value);
        }
    }

}
public sealed class FixedJoint2DComponent : NativeComponent
{
    static FixedJoint2DComponent()
    {
        NativeProxyFactory.Register<FixedJoint2DComponent>(e => new FixedJoint2DComponent { Entity = e });
    }

    public ulong TargetEntity
    {
        get
        {
            return NativeCalls.FixedJoint2DComponent_TargetEntity_Get(Entity.ID);
        }
        set
        {
            NativeCalls.FixedJoint2DComponent_TargetEntity_Set(Entity.ID, value);
        }
    }

    public Vector2f LocalAnchorA
    {
        get
        {
            return NativeCalls.FixedJoint2DComponent_LocalAnchorA_Get(Entity.ID);
        }
        set
        {
            NativeCalls.FixedJoint2DComponent_LocalAnchorA_Set(Entity.ID, ref value);
        }
    }

    public Vector2f LocalAnchorB
    {
        get
        {
            return NativeCalls.FixedJoint2DComponent_LocalAnchorB_Get(Entity.ID);
        }
        set
        {
            NativeCalls.FixedJoint2DComponent_LocalAnchorB_Set(Entity.ID, ref value);
        }
    }

    public float Frequency
    {
        get
        {
            return NativeCalls.FixedJoint2DComponent_Frequency_Get(Entity.ID);
        }
        set
        {
            NativeCalls.FixedJoint2DComponent_Frequency_Set(Entity.ID, value);
        }
    }

    public float DampingRatio
    {
        get
        {
            return NativeCalls.FixedJoint2DComponent_DampingRatio_Get(Entity.ID);
        }
        set
        {
            NativeCalls.FixedJoint2DComponent_DampingRatio_Set(Entity.ID, value);
        }
    }

}
public sealed class RevoluteJoint2DComponent : NativeComponent
{
    static RevoluteJoint2DComponent()
    {
        NativeProxyFactory.Register<RevoluteJoint2DComponent>(e => new RevoluteJoint2DComponent { Entity = e });
    }

    public ulong TargetEntity
    {
        get
        {
            return NativeCalls.RevoluteJoint2DComponent_TargetEntity_Get(Entity.ID);
        }
        set
        {
            NativeCalls.RevoluteJoint2DComponent_TargetEntity_Set(Entity.ID, value);
        }
    }

    public Vector2f LocalAnchorA
    {
        get
        {
            return NativeCalls.RevoluteJoint2DComponent_LocalAnchorA_Get(Entity.ID);
        }
        set
        {
            NativeCalls.RevoluteJoint2DComponent_LocalAnchorA_Set(Entity.ID, ref value);
        }
    }

    public Vector2f LocalAnchorB
    {
        get
        {
            return NativeCalls.RevoluteJoint2DComponent_LocalAnchorB_Get(Entity.ID);
        }
        set
        {
            NativeCalls.RevoluteJoint2DComponent_LocalAnchorB_Set(Entity.ID, ref value);
        }
    }

    public bool EnableLimit
    {
        get
        {
            return NativeCalls.RevoluteJoint2DComponent_EnableLimit_Get(Entity.ID);
        }
        set
        {
            NativeCalls.RevoluteJoint2DComponent_EnableLimit_Set(Entity.ID, value);
        }
    }

    public float LowerAngle
    {
        get
        {
            return NativeCalls.RevoluteJoint2DComponent_LowerAngle_Get(Entity.ID);
        }
        set
        {
            NativeCalls.RevoluteJoint2DComponent_LowerAngle_Set(Entity.ID, value);
        }
    }

    public float UpperAngle
    {
        get
        {
            return NativeCalls.RevoluteJoint2DComponent_UpperAngle_Get(Entity.ID);
        }
        set
        {
            NativeCalls.RevoluteJoint2DComponent_UpperAngle_Set(Entity.ID, value);
        }
    }

    public bool EnableMotor
    {
        get
        {
            return NativeCalls.RevoluteJoint2DComponent_EnableMotor_Get(Entity.ID);
        }
        set
        {
            NativeCalls.RevoluteJoint2DComponent_EnableMotor_Set(Entity.ID, value);
        }
    }

    public float MotorSpeed
    {
        get
        {
            return NativeCalls.RevoluteJoint2DComponent_MotorSpeed_Get(Entity.ID);
        }
        set
        {
            NativeCalls.RevoluteJoint2DComponent_MotorSpeed_Set(Entity.ID, value);
        }
    }

    public float MaxMotorTorque
    {
        get
        {
            return NativeCalls.RevoluteJoint2DComponent_MaxMotorTorque_Get(Entity.ID);
        }
        set
        {
            NativeCalls.RevoluteJoint2DComponent_MaxMotorTorque_Set(Entity.ID, value);
        }
    }

}
public sealed class SliderJoint2DComponent : NativeComponent
{
    static SliderJoint2DComponent()
    {
        NativeProxyFactory.Register<SliderJoint2DComponent>(e => new SliderJoint2DComponent { Entity = e });
    }

    public ulong TargetEntity
    {
        get
        {
            return NativeCalls.SliderJoint2DComponent_TargetEntity_Get(Entity.ID);
        }
        set
        {
            NativeCalls.SliderJoint2DComponent_TargetEntity_Set(Entity.ID, value);
        }
    }

    public Vector2f LocalAnchorA
    {
        get
        {
            return NativeCalls.SliderJoint2DComponent_LocalAnchorA_Get(Entity.ID);
        }
        set
        {
            NativeCalls.SliderJoint2DComponent_LocalAnchorA_Set(Entity.ID, ref value);
        }
    }

    public Vector2f LocalAnchorB
    {
        get
        {
            return NativeCalls.SliderJoint2DComponent_LocalAnchorB_Get(Entity.ID);
        }
        set
        {
            NativeCalls.SliderJoint2DComponent_LocalAnchorB_Set(Entity.ID, ref value);
        }
    }

    public Vector2f Axis
    {
        get
        {
            return NativeCalls.SliderJoint2DComponent_Axis_Get(Entity.ID);
        }
        set
        {
            NativeCalls.SliderJoint2DComponent_Axis_Set(Entity.ID, ref value);
        }
    }

    public bool EnableLimit
    {
        get
        {
            return NativeCalls.SliderJoint2DComponent_EnableLimit_Get(Entity.ID);
        }
        set
        {
            NativeCalls.SliderJoint2DComponent_EnableLimit_Set(Entity.ID, value);
        }
    }

    public float LowerTranslation
    {
        get
        {
            return NativeCalls.SliderJoint2DComponent_LowerTranslation_Get(Entity.ID);
        }
        set
        {
            NativeCalls.SliderJoint2DComponent_LowerTranslation_Set(Entity.ID, value);
        }
    }

    public float UpperTranslation
    {
        get
        {
            return NativeCalls.SliderJoint2DComponent_UpperTranslation_Get(Entity.ID);
        }
        set
        {
            NativeCalls.SliderJoint2DComponent_UpperTranslation_Set(Entity.ID, value);
        }
    }

    public bool EnableMotor
    {
        get
        {
            return NativeCalls.SliderJoint2DComponent_EnableMotor_Get(Entity.ID);
        }
        set
        {
            NativeCalls.SliderJoint2DComponent_EnableMotor_Set(Entity.ID, value);
        }
    }

    public float MotorSpeed
    {
        get
        {
            return NativeCalls.SliderJoint2DComponent_MotorSpeed_Get(Entity.ID);
        }
        set
        {
            NativeCalls.SliderJoint2DComponent_MotorSpeed_Set(Entity.ID, value);
        }
    }

    public float MaxMotorForce
    {
        get
        {
            return NativeCalls.SliderJoint2DComponent_MaxMotorForce_Get(Entity.ID);
        }
        set
        {
            NativeCalls.SliderJoint2DComponent_MaxMotorForce_Set(Entity.ID, value);
        }
    }

}
public sealed class WheelJoint2DComponent : NativeComponent
{
    static WheelJoint2DComponent()
    {
        NativeProxyFactory.Register<WheelJoint2DComponent>(e => new WheelJoint2DComponent { Entity = e });
    }

    public ulong TargetEntity
    {
        get
        {
            return NativeCalls.WheelJoint2DComponent_TargetEntity_Get(Entity.ID);
        }
        set
        {
            NativeCalls.WheelJoint2DComponent_TargetEntity_Set(Entity.ID, value);
        }
    }

    public Vector2f LocalAnchorA
    {
        get
        {
            return NativeCalls.WheelJoint2DComponent_LocalAnchorA_Get(Entity.ID);
        }
        set
        {
            NativeCalls.WheelJoint2DComponent_LocalAnchorA_Set(Entity.ID, ref value);
        }
    }

    public Vector2f LocalAnchorB
    {
        get
        {
            return NativeCalls.WheelJoint2DComponent_LocalAnchorB_Get(Entity.ID);
        }
        set
        {
            NativeCalls.WheelJoint2DComponent_LocalAnchorB_Set(Entity.ID, ref value);
        }
    }

    public Vector2f Axis
    {
        get
        {
            return NativeCalls.WheelJoint2DComponent_Axis_Get(Entity.ID);
        }
        set
        {
            NativeCalls.WheelJoint2DComponent_Axis_Set(Entity.ID, ref value);
        }
    }

    public float Frequency
    {
        get
        {
            return NativeCalls.WheelJoint2DComponent_Frequency_Get(Entity.ID);
        }
        set
        {
            NativeCalls.WheelJoint2DComponent_Frequency_Set(Entity.ID, value);
        }
    }

    public float DampingRatio
    {
        get
        {
            return NativeCalls.WheelJoint2DComponent_DampingRatio_Get(Entity.ID);
        }
        set
        {
            NativeCalls.WheelJoint2DComponent_DampingRatio_Set(Entity.ID, value);
        }
    }

    public bool EnableLimit
    {
        get
        {
            return NativeCalls.WheelJoint2DComponent_EnableLimit_Get(Entity.ID);
        }
        set
        {
            NativeCalls.WheelJoint2DComponent_EnableLimit_Set(Entity.ID, value);
        }
    }

    public float LowerTranslation
    {
        get
        {
            return NativeCalls.WheelJoint2DComponent_LowerTranslation_Get(Entity.ID);
        }
        set
        {
            NativeCalls.WheelJoint2DComponent_LowerTranslation_Set(Entity.ID, value);
        }
    }

    public float UpperTranslation
    {
        get
        {
            return NativeCalls.WheelJoint2DComponent_UpperTranslation_Get(Entity.ID);
        }
        set
        {
            NativeCalls.WheelJoint2DComponent_UpperTranslation_Set(Entity.ID, value);
        }
    }

    public bool EnableMotor
    {
        get
        {
            return NativeCalls.WheelJoint2DComponent_EnableMotor_Get(Entity.ID);
        }
        set
        {
            NativeCalls.WheelJoint2DComponent_EnableMotor_Set(Entity.ID, value);
        }
    }

    public float MotorSpeed
    {
        get
        {
            return NativeCalls.WheelJoint2DComponent_MotorSpeed_Get(Entity.ID);
        }
        set
        {
            NativeCalls.WheelJoint2DComponent_MotorSpeed_Set(Entity.ID, value);
        }
    }

    public float MaxMotorTorque
    {
        get
        {
            return NativeCalls.WheelJoint2DComponent_MaxMotorTorque_Get(Entity.ID);
        }
        set
        {
            NativeCalls.WheelJoint2DComponent_MaxMotorTorque_Set(Entity.ID, value);
        }
    }

}
public sealed class DirectionalLightComponent : NativeComponent
{
    static DirectionalLightComponent()
    {
        NativeProxyFactory.Register<DirectionalLightComponent>(e => new DirectionalLightComponent { Entity = e });
    }

    public Color Color
    {
        get
        {
            return NativeCalls.DirectionalLightComponent_Color_Get(Entity.ID);
        }
        set
        {
            NativeCalls.DirectionalLightComponent_Color_Set(Entity.ID, ref value);
        }
    }

    public float Intensity
    {
        get
        {
            return NativeCalls.DirectionalLightComponent_Intensity_Get(Entity.ID);
        }
        set
        {
            NativeCalls.DirectionalLightComponent_Intensity_Set(Entity.ID, value);
        }
    }

}
public sealed class PointLightComponent : NativeComponent
{
    static PointLightComponent()
    {
        NativeProxyFactory.Register<PointLightComponent>(e => new PointLightComponent { Entity = e });
    }

    public Color Color
    {
        get
        {
            return NativeCalls.PointLightComponent_Color_Get(Entity.ID);
        }
        set
        {
            NativeCalls.PointLightComponent_Color_Set(Entity.ID, ref value);
        }
    }

    public float Intensity
    {
        get
        {
            return NativeCalls.PointLightComponent_Intensity_Get(Entity.ID);
        }
        set
        {
            NativeCalls.PointLightComponent_Intensity_Set(Entity.ID, value);
        }
    }

    public float Radius
    {
        get
        {
            return NativeCalls.PointLightComponent_Radius_Get(Entity.ID);
        }
        set
        {
            NativeCalls.PointLightComponent_Radius_Set(Entity.ID, value);
        }
    }

    public float Range
    {
        get
        {
            return NativeCalls.PointLightComponent_Range_Get(Entity.ID);
        }
        set
        {
            NativeCalls.PointLightComponent_Range_Set(Entity.ID, value);
        }
    }

}
public sealed class SpotLightComponent : NativeComponent
{
    static SpotLightComponent()
    {
        NativeProxyFactory.Register<SpotLightComponent>(e => new SpotLightComponent { Entity = e });
    }

    public Color Color
    {
        get
        {
            return NativeCalls.SpotLightComponent_Color_Get(Entity.ID);
        }
        set
        {
            NativeCalls.SpotLightComponent_Color_Set(Entity.ID, ref value);
        }
    }

    public float Intensity
    {
        get
        {
            return NativeCalls.SpotLightComponent_Intensity_Get(Entity.ID);
        }
        set
        {
            NativeCalls.SpotLightComponent_Intensity_Set(Entity.ID, value);
        }
    }

    public float Radius
    {
        get
        {
            return NativeCalls.SpotLightComponent_Radius_Get(Entity.ID);
        }
        set
        {
            NativeCalls.SpotLightComponent_Radius_Set(Entity.ID, value);
        }
    }

    public float Range
    {
        get
        {
            return NativeCalls.SpotLightComponent_Range_Get(Entity.ID);
        }
        set
        {
            NativeCalls.SpotLightComponent_Range_Set(Entity.ID, value);
        }
    }

    public float InnerAngle
    {
        get
        {
            return NativeCalls.SpotLightComponent_InnerAngle_Get(Entity.ID);
        }
        set
        {
            NativeCalls.SpotLightComponent_InnerAngle_Set(Entity.ID, value);
        }
    }

    public float OuterAngle
    {
        get
        {
            return NativeCalls.SpotLightComponent_OuterAngle_Get(Entity.ID);
        }
        set
        {
            NativeCalls.SpotLightComponent_OuterAngle_Set(Entity.ID, value);
        }
    }

}
public sealed class LineRendererComponent : NativeComponent
{
    static LineRendererComponent()
    {
        NativeProxyFactory.Register<LineRendererComponent>(e => new LineRendererComponent { Entity = e });
    }

    public Vector2f Direction
    {
        get
        {
            return NativeCalls.LineRendererComponent_Direction_Get(Entity.ID);
        }
        set
        {
            NativeCalls.LineRendererComponent_Direction_Set(Entity.ID, ref value);
        }
    }

    public float Length
    {
        get
        {
            return NativeCalls.LineRendererComponent_Length_Get(Entity.ID);
        }
        set
        {
            NativeCalls.LineRendererComponent_Length_Set(Entity.ID, value);
        }
    }

    public float Thickness
    {
        get
        {
            return NativeCalls.LineRendererComponent_Thickness_Get(Entity.ID);
        }
        set
        {
            NativeCalls.LineRendererComponent_Thickness_Set(Entity.ID, value);
        }
    }

    public Color Color
    {
        get
        {
            return NativeCalls.LineRendererComponent_Color_Get(Entity.ID);
        }
        set
        {
            NativeCalls.LineRendererComponent_Color_Set(Entity.ID, ref value);
        }
    }

}
public sealed class MeshRendererComponent : NativeComponent
{
    static MeshRendererComponent()
    {
        NativeProxyFactory.Register<MeshRendererComponent>(e => new MeshRendererComponent { Entity = e });
    }

    public Mesh Mesh
    {
        get
        {
            return Object.FindObjectFromInstanceID<Mesh>(NativeCalls.MeshRendererComponent_Mesh_Get(Entity.ID))!;
        }
        set
        {
            NativeCalls.MeshRendererComponent_Mesh_Set(Entity.ID, value?.InstanceID ?? 0);
        }
    }

    public int SectionIndex
    {
        get
        {
            return NativeCalls.MeshRendererComponent_SectionIndex_Get(Entity.ID);
        }
        set
        {
            NativeCalls.MeshRendererComponent_SectionIndex_Set(Entity.ID, value);
        }
    }

    public bool Visible
    {
        get
        {
            return NativeCalls.MeshRendererComponent_Visible_Get(Entity.ID);
        }
        set
        {
            NativeCalls.MeshRendererComponent_Visible_Set(Entity.ID, value);
        }
    }

    public bool CastShadow
    {
        get
        {
            return NativeCalls.MeshRendererComponent_CastShadow_Get(Entity.ID);
        }
        set
        {
            NativeCalls.MeshRendererComponent_CastShadow_Set(Entity.ID, value);
        }
    }

}
public sealed class PrefabInstanceComponent : NativeComponent
{
    static PrefabInstanceComponent()
    {
        NativeProxyFactory.Register<PrefabInstanceComponent>(e => new PrefabInstanceComponent { Entity = e });
    }

    public Prefab Prefab
    {
        get
        {
            return Object.FindObjectFromInstanceID<Prefab>(NativeCalls.PrefabInstanceComponent_Prefab_Get(Entity.ID))!;
        }
        set
        {
            NativeCalls.PrefabInstanceComponent_Prefab_Set(Entity.ID, value?.InstanceID ?? 0);
        }
    }

    public Vector3f Position
    {
        get
        {
            return NativeCalls.PrefabInstanceComponent_Position_Get(Entity.ID);
        }
        set
        {
            NativeCalls.PrefabInstanceComponent_Position_Set(Entity.ID, ref value);
        }
    }

    public Vector3f Rotation
    {
        get
        {
            return NativeCalls.PrefabInstanceComponent_Rotation_Get(Entity.ID);
        }
        set
        {
            NativeCalls.PrefabInstanceComponent_Rotation_Set(Entity.ID, ref value);
        }
    }

    public Vector3f Scale
    {
        get
        {
            return NativeCalls.PrefabInstanceComponent_Scale_Get(Entity.ID);
        }
        set
        {
            NativeCalls.PrefabInstanceComponent_Scale_Set(Entity.ID, ref value);
        }
    }

    public string Overrides
    {
        get
        {
            return NativeCalls.PrefabInstanceComponent_Overrides_Get(Entity.ID);
        }
        set
        {
            NativeCalls.PrefabInstanceComponent_Overrides_Set(Entity.ID, value);
        }
    }

}
public sealed class RectRendererComponent : NativeComponent
{
    static RectRendererComponent()
    {
        NativeProxyFactory.Register<RectRendererComponent>(e => new RectRendererComponent { Entity = e });
    }

    public Vector2f Size
    {
        get
        {
            return NativeCalls.RectRendererComponent_Size_Get(Entity.ID);
        }
        set
        {
            NativeCalls.RectRendererComponent_Size_Set(Entity.ID, ref value);
        }
    }

    public Color Color
    {
        get
        {
            return NativeCalls.RectRendererComponent_Color_Get(Entity.ID);
        }
        set
        {
            NativeCalls.RectRendererComponent_Color_Set(Entity.ID, ref value);
        }
    }

    public float Thickness
    {
        get
        {
            return NativeCalls.RectRendererComponent_Thickness_Get(Entity.ID);
        }
        set
        {
            NativeCalls.RectRendererComponent_Thickness_Set(Entity.ID, value);
        }
    }

}
public sealed class Rigidbody2DComponent : NativeComponent
{
    static Rigidbody2DComponent()
    {
        NativeProxyFactory.Register<Rigidbody2DComponent>(e => new Rigidbody2DComponent { Entity = e });
    }

    public float GravityScale
    {
        get
        {
            return NativeCalls.Rigidbody2DComponent_GravityScale_Get(Entity.ID);
        }
        set
        {
            NativeCalls.Rigidbody2DComponent_GravityScale_Set(Entity.ID, value);
        }
    }

    public float LinearDrag
    {
        get
        {
            return NativeCalls.Rigidbody2DComponent_LinearDrag_Get(Entity.ID);
        }
        set
        {
            NativeCalls.Rigidbody2DComponent_LinearDrag_Set(Entity.ID, value);
        }
    }

    public float AngularDrag
    {
        get
        {
            return NativeCalls.Rigidbody2DComponent_AngularDrag_Get(Entity.ID);
        }
        set
        {
            NativeCalls.Rigidbody2DComponent_AngularDrag_Set(Entity.ID, value);
        }
    }

    public bool FixedRotation
    {
        get
        {
            return NativeCalls.Rigidbody2DComponent_FixedRotation_Get(Entity.ID);
        }
        set
        {
            NativeCalls.Rigidbody2DComponent_FixedRotation_Set(Entity.ID, value);
        }
    }

}
public sealed class RigidbodyComponent : NativeComponent
{
    static RigidbodyComponent()
    {
        NativeProxyFactory.Register<RigidbodyComponent>(e => new RigidbodyComponent { Entity = e });
    }

    public float GravityScale
    {
        get
        {
            return NativeCalls.RigidbodyComponent_GravityScale_Get(Entity.ID);
        }
        set
        {
            NativeCalls.RigidbodyComponent_GravityScale_Set(Entity.ID, value);
        }
    }

    public float LinearDamping
    {
        get
        {
            return NativeCalls.RigidbodyComponent_LinearDamping_Get(Entity.ID);
        }
        set
        {
            NativeCalls.RigidbodyComponent_LinearDamping_Set(Entity.ID, value);
        }
    }

    public float AngularDamping
    {
        get
        {
            return NativeCalls.RigidbodyComponent_AngularDamping_Get(Entity.ID);
        }
        set
        {
            NativeCalls.RigidbodyComponent_AngularDamping_Set(Entity.ID, value);
        }
    }

    public float MassOverride
    {
        get
        {
            return NativeCalls.RigidbodyComponent_MassOverride_Get(Entity.ID);
        }
        set
        {
            NativeCalls.RigidbodyComponent_MassOverride_Set(Entity.ID, value);
        }
    }

    public bool LockRotation
    {
        get
        {
            return NativeCalls.RigidbodyComponent_LockRotation_Get(Entity.ID);
        }
        set
        {
            NativeCalls.RigidbodyComponent_LockRotation_Set(Entity.ID, value);
        }
    }

    public bool IsBullet
    {
        get
        {
            return NativeCalls.RigidbodyComponent_IsBullet_Get(Entity.ID);
        }
        set
        {
            NativeCalls.RigidbodyComponent_IsBullet_Set(Entity.ID, value);
        }
    }

    public bool Enabled
    {
        get
        {
            return NativeCalls.RigidbodyComponent_Enabled_Get(Entity.ID);
        }
        set
        {
            NativeCalls.RigidbodyComponent_Enabled_Set(Entity.ID, value);
        }
    }

}
public sealed class SkyLightComponent : NativeComponent
{
    static SkyLightComponent()
    {
        NativeProxyFactory.Register<SkyLightComponent>(e => new SkyLightComponent { Entity = e });
    }

    public TextureCubemap Cubemap
    {
        get
        {
            return Object.FindObjectFromInstanceID<TextureCubemap>(NativeCalls.SkyLightComponent_Cubemap_Get(Entity.ID))!;
        }
        set
        {
            NativeCalls.SkyLightComponent_Cubemap_Set(Entity.ID, value?.InstanceID ?? 0);
        }
    }

    public float Intensity
    {
        get
        {
            return NativeCalls.SkyLightComponent_Intensity_Get(Entity.ID);
        }
        set
        {
            NativeCalls.SkyLightComponent_Intensity_Set(Entity.ID, value);
        }
    }

}
public sealed class SphereColliderComponent : NativeComponent
{
    static SphereColliderComponent()
    {
        NativeProxyFactory.Register<SphereColliderComponent>(e => new SphereColliderComponent { Entity = e });
    }

    public Vector3f Offset
    {
        get
        {
            return NativeCalls.SphereColliderComponent_Offset_Get(Entity.ID);
        }
        set
        {
            NativeCalls.SphereColliderComponent_Offset_Set(Entity.ID, ref value);
        }
    }

    public Vector3f Rotation
    {
        get
        {
            return NativeCalls.SphereColliderComponent_Rotation_Get(Entity.ID);
        }
        set
        {
            NativeCalls.SphereColliderComponent_Rotation_Set(Entity.ID, ref value);
        }
    }

    public float Radius
    {
        get
        {
            return NativeCalls.SphereColliderComponent_Radius_Get(Entity.ID);
        }
        set
        {
            NativeCalls.SphereColliderComponent_Radius_Set(Entity.ID, value);
        }
    }

    public bool IsSensor
    {
        get
        {
            return NativeCalls.SphereColliderComponent_IsSensor_Get(Entity.ID);
        }
        set
        {
            NativeCalls.SphereColliderComponent_IsSensor_Set(Entity.ID, value);
        }
    }

    public uint Layer
    {
        get
        {
            return NativeCalls.SphereColliderComponent_Layer_Get(Entity.ID);
        }
        set
        {
            NativeCalls.SphereColliderComponent_Layer_Set(Entity.ID, value);
        }
    }

    public uint Mask
    {
        get
        {
            return NativeCalls.SphereColliderComponent_Mask_Get(Entity.ID);
        }
        set
        {
            NativeCalls.SphereColliderComponent_Mask_Set(Entity.ID, value);
        }
    }

    public float Density
    {
        get
        {
            return NativeCalls.SphereColliderComponent_Density_Get(Entity.ID);
        }
        set
        {
            NativeCalls.SphereColliderComponent_Density_Set(Entity.ID, value);
        }
    }

    public float Friction
    {
        get
        {
            return NativeCalls.SphereColliderComponent_Friction_Get(Entity.ID);
        }
        set
        {
            NativeCalls.SphereColliderComponent_Friction_Set(Entity.ID, value);
        }
    }

    public float Restitution
    {
        get
        {
            return NativeCalls.SphereColliderComponent_Restitution_Get(Entity.ID);
        }
        set
        {
            NativeCalls.SphereColliderComponent_Restitution_Set(Entity.ID, value);
        }
    }

}
public sealed class SpriteRendererComponent : NativeComponent
{
    static SpriteRendererComponent()
    {
        NativeProxyFactory.Register<SpriteRendererComponent>(e => new SpriteRendererComponent { Entity = e });
    }

    public Sprite Sprite
    {
        get
        {
            return Object.FindObjectFromInstanceID<Sprite>(NativeCalls.SpriteRendererComponent_Sprite_Get(Entity.ID))!;
        }
        set
        {
            NativeCalls.SpriteRendererComponent_Sprite_Set(Entity.ID, value?.InstanceID ?? 0);
        }
    }

    public bool Flip
    {
        get
        {
            return NativeCalls.SpriteRendererComponent_Flip_Get(Entity.ID);
        }
        set
        {
            NativeCalls.SpriteRendererComponent_Flip_Set(Entity.ID, value);
        }
    }

    public Vector2f Pivot
    {
        get
        {
            return NativeCalls.SpriteRendererComponent_Pivot_Get(Entity.ID);
        }
        set
        {
            NativeCalls.SpriteRendererComponent_Pivot_Set(Entity.ID, ref value);
        }
    }

    public float Depth
    {
        get
        {
            return NativeCalls.SpriteRendererComponent_Depth_Get(Entity.ID);
        }
        set
        {
            NativeCalls.SpriteRendererComponent_Depth_Set(Entity.ID, value);
        }
    }

    public Color Color
    {
        get
        {
            return NativeCalls.SpriteRendererComponent_Color_Get(Entity.ID);
        }
        set
        {
            NativeCalls.SpriteRendererComponent_Color_Set(Entity.ID, ref value);
        }
    }

    public int SortingLayer
    {
        get
        {
            return NativeCalls.SpriteRendererComponent_SortingLayer_Get(Entity.ID);
        }
        set
        {
            NativeCalls.SpriteRendererComponent_SortingLayer_Set(Entity.ID, value);
        }
    }

    public int OrderInLayer
    {
        get
        {
            return NativeCalls.SpriteRendererComponent_OrderInLayer_Get(Entity.ID);
        }
        set
        {
            NativeCalls.SpriteRendererComponent_OrderInLayer_Set(Entity.ID, value);
        }
    }

}
public sealed class TagComponent : NativeComponent
{
    static TagComponent()
    {
        NativeProxyFactory.Register<TagComponent>(e => new TagComponent { Entity = e });
    }

    public string Tag
    {
        get
        {
            return NativeCalls.TagComponent_Tag_Get(Entity.ID);
        }
        set
        {
            NativeCalls.TagComponent_Tag_Set(Entity.ID, value);
        }
    }

}
public sealed class TileLayerComponent : NativeComponent
{
    static TileLayerComponent()
    {
        NativeProxyFactory.Register<TileLayerComponent>(e => new TileLayerComponent { Entity = e });
    }

    public string LayerName
    {
        get
        {
            return NativeCalls.TileLayerComponent_LayerName_Get(Entity.ID);
        }
        set
        {
            NativeCalls.TileLayerComponent_LayerName_Set(Entity.ID, value);
        }
    }

    public uint LayerWidth
    {
        get
        {
            return NativeCalls.TileLayerComponent_LayerWidth_Get(Entity.ID);
        }
        set
        {
            NativeCalls.TileLayerComponent_LayerWidth_Set(Entity.ID, value);
        }
    }

    public uint LayerHeight
    {
        get
        {
            return NativeCalls.TileLayerComponent_LayerHeight_Get(Entity.ID);
        }
        set
        {
            NativeCalls.TileLayerComponent_LayerHeight_Set(Entity.ID, value);
        }
    }

    public bool Visible
    {
        get
        {
            return NativeCalls.TileLayerComponent_Visible_Get(Entity.ID);
        }
        set
        {
            NativeCalls.TileLayerComponent_Visible_Set(Entity.ID, value);
        }
    }

    public float Opacity
    {
        get
        {
            return NativeCalls.TileLayerComponent_Opacity_Get(Entity.ID);
        }
        set
        {
            NativeCalls.TileLayerComponent_Opacity_Set(Entity.ID, value);
        }
    }

    public int OffsetX
    {
        get
        {
            return NativeCalls.TileLayerComponent_OffsetX_Get(Entity.ID);
        }
        set
        {
            NativeCalls.TileLayerComponent_OffsetX_Set(Entity.ID, value);
        }
    }

    public int OffsetY
    {
        get
        {
            return NativeCalls.TileLayerComponent_OffsetY_Get(Entity.ID);
        }
        set
        {
            NativeCalls.TileLayerComponent_OffsetY_Set(Entity.ID, value);
        }
    }

    public int SortingLayer
    {
        get
        {
            return NativeCalls.TileLayerComponent_SortingLayer_Get(Entity.ID);
        }
        set
        {
            NativeCalls.TileLayerComponent_SortingLayer_Set(Entity.ID, value);
        }
    }

    public int OrderInLayer
    {
        get
        {
            return NativeCalls.TileLayerComponent_OrderInLayer_Get(Entity.ID);
        }
        set
        {
            NativeCalls.TileLayerComponent_OrderInLayer_Set(Entity.ID, value);
        }
    }

}
public sealed class TilemapComponent : NativeComponent
{
    static TilemapComponent()
    {
        NativeProxyFactory.Register<TilemapComponent>(e => new TilemapComponent { Entity = e });
    }

    public uint MapWidth
    {
        get
        {
            return NativeCalls.TilemapComponent_MapWidth_Get(Entity.ID);
        }
        set
        {
            NativeCalls.TilemapComponent_MapWidth_Set(Entity.ID, value);
        }
    }

    public uint MapHeight
    {
        get
        {
            return NativeCalls.TilemapComponent_MapHeight_Get(Entity.ID);
        }
        set
        {
            NativeCalls.TilemapComponent_MapHeight_Set(Entity.ID, value);
        }
    }

    public uint TileWidth
    {
        get
        {
            return NativeCalls.TilemapComponent_TileWidth_Get(Entity.ID);
        }
        set
        {
            NativeCalls.TilemapComponent_TileWidth_Set(Entity.ID, value);
        }
    }

    public uint TileHeight
    {
        get
        {
            return NativeCalls.TilemapComponent_TileHeight_Get(Entity.ID);
        }
        set
        {
            NativeCalls.TilemapComponent_TileHeight_Set(Entity.ID, value);
        }
    }

    public float PixelsPerUnit
    {
        get
        {
            return NativeCalls.TilemapComponent_PixelsPerUnit_Get(Entity.ID);
        }
        set
        {
            NativeCalls.TilemapComponent_PixelsPerUnit_Set(Entity.ID, value);
        }
    }

}
public sealed class TransformComponent : NativeComponent
{
    static TransformComponent()
    {
        NativeProxyFactory.Register<TransformComponent>(e => new TransformComponent { Entity = e });
    }

    public Vector3f Position
    {
        get
        {
            return NativeCalls.TransformComponent_Position_Get(Entity.ID);
        }
        set
        {
            NativeCalls.TransformComponent_Position_Set(Entity.ID, ref value);
        }
    }

    public Vector3f Rotation
    {
        get
        {
            return NativeCalls.TransformComponent_Rotation_Get(Entity.ID);
        }
        set
        {
            NativeCalls.TransformComponent_Rotation_Set(Entity.ID, ref value);
        }
    }

    public Vector3f Scale
    {
        get
        {
            return NativeCalls.TransformComponent_Scale_Get(Entity.ID);
        }
        set
        {
            NativeCalls.TransformComponent_Scale_Set(Entity.ID, ref value);
        }
    }

}

