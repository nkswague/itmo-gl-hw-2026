#include "lights.h"

#include <QtMath>

#include <cmath>

namespace {

QVector3D fromAngles(float azimuth, float pitch)
{
    const float yaw = qDegreesToRadians(azimuth);
    const float tilt = qDegreesToRadians(pitch);
    const float horizontal = std::cos(tilt);

    return {
        std::sin(yaw) * horizontal,
        std::sin(tilt),
        std::cos(yaw) * horizontal
    };
}

}

QVector3D Directional::direction() const
{
    return fromAngles(azimuth, pitch);
}

QVector3D Spot::direction() const
{
    return fromAngles(azimuth, pitch);
}
