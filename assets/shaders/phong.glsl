uniform vec3 lightDir;
uniform float lightPower;
uniform vec3 spotPos;
uniform vec3 spotDir;
uniform float innerCos;
uniform float outerCos;
uniform float spotPower;

const float shininess = 32.0;

vec3 phongDirect(
    vec3 baseColor,
    vec3 toLight,
    vec3 normal,
    vec3 viewDir,
    float specular
) {
    float diffuse = max(dot(normal, toLight), 0.0);
    vec3 color = baseColor * (0.8 * diffuse);

    if (diffuse > 0.0) {
        vec3 reflected = reflect(-toLight, normal);
        float alignment = max(dot(reflected, viewDir), 0.0);
        color += vec3(specular * pow(alignment, shininess));
    }

    return color;
}

vec3 spotLight(
    vec3 baseColor,
    vec3 pos,
    vec3 normal,
    vec3 viewDir,
    float specular
) {
    vec3 offset = spotPos - pos;
    float dist = length(offset);
    vec3 toSpot = offset / max(dist, 1e-4);
    float angleCos = dot(spotDir, -toSpot);
    float cone = smoothstep(outerCos, innerCos, angleCos);
    float attenuation = 1.0 / (
        1.0 + 0.2 * dist + 0.1 * dist * dist
    );
    float strength = spotPower * cone * attenuation;
    return strength * phongDirect(baseColor, toSpot, normal, viewDir, specular);
}

vec3 phong(
    vec3 baseColor,
    float specular,
    vec3 pos,
    vec3 surfaceNormal,
    vec3 eye,
    float spotVisibility
) {
    vec3 normal = normalize(surfaceNormal);
    vec3 viewDir = normalize(eye - pos);

    vec3 color = baseColor * 0.2;
    color += lightPower * phongDirect(baseColor, lightDir, normal, viewDir, specular);
    color += spotVisibility * spotLight(baseColor, pos, normal, viewDir, specular);

    return color;
}
