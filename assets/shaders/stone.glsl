uniform sampler2D stoneTex;

vec3 stoneColor(vec3 pos, vec3 normal)
{
    vec3 axis = abs(normal);
    vec2 uv = pos.xy;
    if (axis.x >= axis.y && axis.x >= axis.z) {
        uv = pos.yz;
    } else if (axis.y >= axis.z) {
        uv = pos.xz;
    }

    return vec3(texture(stoneTex, 2.0 * uv).r);
}
