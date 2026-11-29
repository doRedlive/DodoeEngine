// do@Redlive

#ifndef DOE_BASELINE_SHADOW_CSM_GLSL
#define DOE_BASELINE_SHADOW_CSM_GLSL

vec2 BaselineCascadeAtlasOrigin(int cascade) {
    return vec2(float(cascade & 1), float(cascade >> 1)) * 0.5;
}

float BaselineShadowDepthCompare(vec2 atlas_origin, vec2 uv, float z_receiver, float intensity) {
    float map_depth = texture(sampler2D(u_ShadowMap, u_Sampler), atlas_origin + uv * 0.5).r;
    if (map_depth <= 1e-5 || map_depth >= 0.99999) {
        return 1.0;
    }
    return z_receiver <= map_depth ? 1.0 : intensity;
}

float BaselineShadowBilinear(vec2 atlas_origin, vec2 quadrant_uv, float texel_size,
                             float z_receiver, float intensity) {
    vec2 texel_pos = quadrant_uv / texel_size;
    vec2 texel_center = floor(texel_pos - 0.5) + 0.5;
    vec2 blend = fract(texel_pos - 0.5);
    vec2 base_uv = texel_center * texel_size;
    float t00 = BaselineShadowDepthCompare(atlas_origin, base_uv, z_receiver, intensity);
    float t10 = BaselineShadowDepthCompare(atlas_origin, base_uv + vec2(texel_size, 0.0), z_receiver, intensity);
    float t01 = BaselineShadowDepthCompare(atlas_origin, base_uv + vec2(0.0, texel_size), z_receiver, intensity);
    float t11 = BaselineShadowDepthCompare(atlas_origin, base_uv + vec2(texel_size, texel_size), z_receiver, intensity);
    float top = mix(t00, t10, blend.x);
    float bottom = mix(t01, t11, blend.x);
    return mix(top, bottom, blend.y);
}

float BaselinePcf(vec2 atlas_origin, vec2 quadrant_uv, float texel_size, float filter_radius,
                  float z_receiver, float intensity, float dither) {
    float angle = dither * 6.2831853;
    float s = sin(angle);
    float c = cos(angle);
    mat2 rot = mat2(c, -s, s, c);
    float sum = 0.0;
    float total = 0.0;
    for (int y = -1; y <= 1; ++y) {
        for (int x = -1; x <= 1; ++x) {
            float weight = (x == 0 ? 2.0 : 1.0) * (y == 0 ? 2.0 : 1.0);
            vec2 offset = rot * vec2(float(x), float(y)) * filter_radius;
            sum += BaselineShadowBilinear(atlas_origin, quadrant_uv + offset, texel_size,
                                          z_receiver, intensity) * weight;
            total += weight;
        }
    }
    return sum / total;
}

float BaselineSampleCascade(float atlas_texel,
                            vec3 world_position,
                            vec3 normal,
                            vec3 dir_to_light,
                            mat4 cascade_vp,
                            int cascade,
                            vec4 shadow_params,
                            float dither) {
    float ortho_width = 2.0 / max(abs(cascade_vp[0][0]), 1e-8);
    float world_texel = ortho_width * atlas_texel;
    float ndc_per_world = abs(cascade_vp[2][2]);

    float normal_offset = shadow_params.z > 0.0 ? shadow_params.z : world_texel * 2.0;
    vec4 light_clip = cascade_vp * vec4(world_position + normal * normal_offset, 1.0);
    if (light_clip.w <= 0.0) {
        return 1.0;
    }

    vec3 light_ndc = light_clip.xyz / light_clip.w;
    if (light_ndc.z < 0.0 || light_ndc.z > 1.0) {
        return 1.0;
    }
    vec2 quadrant_uv = vec2(light_ndc.x * 0.5 + 0.5, 0.5 - light_ndc.y * 0.5);
    if (quadrant_uv.x < 0.0 || quadrant_uv.x > 1.0 || quadrant_uv.y < 0.0 || quadrant_uv.y > 1.0) {
        return 1.0;
    }

    float ndotl = max(dot(normal, dir_to_light), 0.0);
    float slope_scale = 1.0 + (1.0 - ndotl) * 8.0;
    float depth_bias = world_texel * 1.5 * slope_scale * ndc_per_world;
    float z_receiver = light_ndc.z - depth_bias;

    vec2 atlas_origin = BaselineCascadeAtlasOrigin(cascade);
    float filter_radius = clamp(
        (shadow_params.w > 0.0 ? shadow_params.w : 1.5) * atlas_texel,
        atlas_texel, atlas_texel * 4.0);
    float shadow = BaselinePcf(atlas_origin, quadrant_uv, atlas_texel, filter_radius,
                               z_receiver, shadow_params.y, dither);
    return clamp(shadow, shadow_params.y, 1.0);
}

float BaselineComputeDirectionalShadow(float atlas_texel,
                                       vec3 world_position,
                                       vec3 normal,
                                       vec3 dir_to_light,
                                       vec3 camera_position,
                                       vec3 camera_forward,
                                       mat4 cascade_view_projections[4],
                                       vec4 cascade_splits,
                                       vec4 shadow_params,
                                       float dither) {
    float view_depth = dot(world_position - camera_position, camera_forward);
    if (view_depth < 0.0 || view_depth >= cascade_splits.w) {
        return 1.0;
    }

    int cascade = 3;
    if (view_depth < cascade_splits.x) {
        cascade = 0;
    } else if (view_depth < cascade_splits.y) {
        cascade = 1;
    } else if (view_depth < cascade_splits.z) {
        cascade = 2;
    }

    float shadow = BaselineSampleCascade(atlas_texel, world_position, normal, dir_to_light,
                                         cascade_view_projections[cascade], cascade, shadow_params, dither);
    if (cascade < 3) {
        float split = cascade_splits[cascade];
        float previous_split = cascade == 0 ? 0.0 : cascade_splits[cascade - 1];
        float blend_width = max((split - previous_split) * 0.1, 1.0);
        float blend_start = split - blend_width;
        if (view_depth > blend_start) {
            float next_shadow = BaselineSampleCascade(atlas_texel, world_position, normal, dir_to_light,
                                                      cascade_view_projections[cascade + 1],
                                                      cascade + 1, shadow_params, dither);
            float blend_factor = clamp((view_depth - blend_start) / blend_width, 0.0, 1.0);
            shadow = mix(shadow, next_shadow, blend_factor);
        }
    }
    return shadow;
}

#endif
