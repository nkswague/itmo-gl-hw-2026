vec3 floorColor(vec3 pos, vec3 eye)
{
    vec2 grid = abs(fract(pos.xz) - 0.5);
    vec2 width = fwidth(pos.xz);
    vec2 lines = smoothstep(vec2(0.5) - 1.2 * width, vec2(0.5), grid);
    float fade = 1.0 - smoothstep(5.0, 12.0, distance(eye, pos));
    float brightness = mix(0.2, 0.3, max(lines.x, lines.y) * fade);
    return vec3(1.0, 1.0, 1.1) * brightness;
}
