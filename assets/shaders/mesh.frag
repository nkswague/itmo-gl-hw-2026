#version 330 core

in vec3 worldPos;
in vec3 worldNormal;
in vec3 restPos;
in vec3 restNormal;

uniform vec3 eye;
uniform float weight;
uniform bool floorPass;

out vec4 fragColor;

vec3 floorColor(vec3 pos, vec3 eye);
vec3 stoneColor(vec3 pos, vec3 normal);
float shadowVisibility(vec3 pos);
vec3 phong(
    vec3 baseColor,
    float specular,
    vec3 pos,
    vec3 normal,
    vec3 eye,
    float spotVisibility
);

void main()
{
    vec3 baseColor = floorPass ? floorColor(worldPos, eye) : stoneColor(restPos, restNormal);
    float specular = floorPass ? 0.0 : mix(0.1, 0.3, weight);
    float spotVisibility = floorPass ? shadowVisibility(worldPos) : 1.0;
    fragColor = vec4(phong(baseColor, specular, worldPos, worldNormal, eye, spotVisibility), 1.0);
}
