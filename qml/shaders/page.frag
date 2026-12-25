// Printed paper. The far side's print and the lamp both show through when a leaf is held up to the light.
vec3 folioThrough;

vec3 folioLinear(vec3 c) { return c * (c * (c * 0.305306011 + 0.682171111) + 0.012522878); }

// Swaps light and dark but keeps the hue, so red stays red and blue stays blue
vec3 folioNight(vec3 c)
{
    vec3 n = c + 1.0 - max(c.r, max(c.g, c.b)) - min(c.r, min(c.g, c.b));
    return mix(c, 0.13 + 0.80 * n, dark);
}

// Four taps spread over the pixel, each from a sharper mip level: crisper small text than plain trilinear
vec3 folioTap(sampler2D map, vec2 uv, vec2 dx, vec2 dy)
{
    vec2 gx = dx * 0.5, gy = dy * 0.5;
    return 0.25 * (textureGrad(map, uv + dx * 0.125 + dy * 0.375, gx, gy).rgb + textureGrad(map, uv - dx * 0.125 - dy * 0.375, gx, gy).rgb
                 + textureGrad(map, uv + dx * 0.375 - dy * 0.125, gx, gy).rgb + textureGrad(map, uv - dx * 0.375 + dy * 0.125, gx, gy).rgb);
}

void MAIN()
{
    vec2 dx = dFdx(UV0), dy = dFdy(UV0);
    vec3 c = folioTap(pageMap, UV0, dx, dy);
    if (detail > 0.0) {
        vec2 d = (UV0 - region.xy) / region.zw, w = max(fwidth(d), vec2(1e-6));
        vec2 e = min(d, 1.0 - d) / w - 1.0;
        float inside = clamp(min(e.x, e.y), 0.0, 1.0) * detail;
        if (inside > 0.0) c = mix(c, folioTap(detailMap, d, dx / region.zw, dy / region.zw), inside);
    }
    c = folioLinear(folioNight(mix(vec3(1.0 - 0.93 * plain), c, ink)));

    vec3 n = texture(toothMap, UV0 * vec2(4.0, 5.2)).xyz * 2.0 - 1.0;
    n.xy *= tooth * (1.0 - 0.85 * even);
    NORMAL = normalize(TANGENT * n.x + BINORMAL * n.y + NORMAL * n.z);

    folioThrough = vec3(0.0);
    if (thin > 0.0) {
        vec3 back = folioLinear(folioNight(mix(vec3(1.0 - 0.93 * plain), texture(backMap, vec2(1.0 - UV0.x, UV0.y)).rgb, backInk)));
        folioThrough = thin * c * mix(vec3(1.0), back, 0.75) * vec3(1.0, 0.80, 0.58) * tint.rgb;
    }
    // Close up, trade some of the lamp's shape for flat, even light
    BASE_COLOR = vec4(c * tint.rgb * (1.0 - 0.8 * even), 1.0);
    EMISSIVE_COLOR = c * glow.rgb * even;
    METALNESS = 0.0;
    ROUGHNESS = 0.66;
    SPECULAR_AMOUNT = 0.30 * (1.0 - 0.8 * even);
}

void SPOT_LIGHT()
{
    float facing = dot(NORMAL, TO_LIGHT_DIR);
    vec3 light = LIGHT_COLOR * LIGHT_ATTENUATION * SPOT_FACTOR;
    DIFFUSE += BASE_COLOR.rgb * light * SHADOW_CONTRIB * max(facing, 0.0);
    DIFFUSE += folioThrough * light * max(-facing, 0.0);     // its own shadow does not count
}
