uniform sampler2D shadowMap;
uniform mat4 shadowVp;
uniform bool shadowEnabled;

float shadowVisibility(vec3 pos)
{
    if (!shadowEnabled) {
        return 1.0;
    }

    vec4 clip = shadowVp * vec4(pos, 1.0);
    if (clip.w <= 0.0) {
        return 1.0;
    }

    vec3 projected = 0.5 * (clip.xyz / clip.w) + 0.5;
    if (any(lessThan(projected, vec3(0.0))) || any(greaterThan(projected, vec3(1.0)))) {
        return 1.0;
    }

    float depth = texture(shadowMap, projected.xy).r;
    return step(projected.z, depth);
}
