#version 330 core

layout(location = 0) in vec3 pos;
layout(location = 1) in vec3 targetPos;
layout(location = 2) in vec3 normal;
layout(location = 3) in vec3 targetNormal;

uniform mat4 vp;
uniform vec3 modelPos;
uniform float weight;

out vec3 worldPos;
out vec3 worldNormal;
out vec3 restPos;
out vec3 restNormal;

void main()
{
    vec3 morphedPos = mix(pos, targetPos, weight);
    worldPos = morphedPos + modelPos;
    worldNormal = mix(normal, targetNormal, weight);
    restPos = pos;
    restNormal = normal;
    gl_Position = vp * vec4(worldPos, 1.0);
}
