const uint kShapeFlagCircle = 1u << 5;
const uint kShapeFlagOutline = 1u << 6;

float sprite_shape_sdf(vec2 local_pos, uint flags) {
    if ((flags & kShapeFlagCircle) != 0u) {
        return length(local_pos) - 1.0;
    }
    vec2 d = abs(local_pos) - 1.0;
    return min(max(d.x, d.y), 0.0) + length(max(d, 0.0));
}

vec4 apply_sprite_shape(vec4 base_color, vec2 uv, uint flags, float shape_param) {
    if ((flags & (kShapeFlagCircle | kShapeFlagOutline)) == 0u) {
        return base_color;
    }
    vec2 local_pos = (uv - vec2(0.5)) * 2.0;
    float sd = sprite_shape_sdf(local_pos, flags);
    float aa = fwidth(sd) + 1e-6;
    float alpha;
    if ((flags & kShapeFlagOutline) != 0u) {
        float ring = abs(sd);
        alpha = 1.0 - smoothstep(shape_param - aa, shape_param + aa, ring);
    } else {
        alpha = 1.0 - smoothstep(-aa, aa, sd);
    }
    return vec4(base_color.rgb, base_color.a * alpha);
}
