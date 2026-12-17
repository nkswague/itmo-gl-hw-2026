#version 330 core

flat in vec2 surface;

uniform float power;

out vec4 fragColor;

void main()
{
    float lens = 0.2 + 0.8 * clamp(power, 0.0, 1.0);
    vec3 color = vec3(mix(surface.x, lens, surface.y));
    fragColor = vec4(color, 1.0);
}
