#include "morph.h"

#include <algorithm>

float Morph::minY(float weight) const
{
    const auto y = [this, weight](std::size_t i) {
        return (1.0f - weight) * base.points[i][1]
            + weight * target.points[i][1];
    };

    float lowest = y(0);
    for (std::size_t i = 1; i < base.points.size(); ++i) {
        lowest = std::min(lowest, y(i));
    }

    return lowest;
}
