#pragma once

#include "mesh/mesh.h"

struct Morph
{
    Mesh base;
    Mesh target;

    float minY(float weight) const;
};
