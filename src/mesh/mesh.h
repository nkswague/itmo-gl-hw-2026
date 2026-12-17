#pragma once

#include <array>
#include <cstdint>
#include <vector>

struct Mesh
{
    using Vec3 = std::array<float, 3>;
    using Index = std::uint16_t;

    std::vector<Vec3> points;
    std::vector<Vec3> normals;
    std::vector<Index> indices;
};
