#include "light_uniforms.h"

#include "lights.h"

#include <QOpenGLShaderProgram>
#include <QtMath>

#include <cmath>

void uploadLights(QOpenGLShaderProgram& program, const Lights& lights)
{
    const auto& direct = lights.direct;
    const auto& spot = lights.spot;
    const float innerAngle = spot.angle * 0.6f;

    program.setUniformValue("lightDir", -direct.direction());
    program.setUniformValue("lightPower", direct.power / 100.0f);
    program.setUniformValue("spotPos", spot.pos);
    program.setUniformValue("spotDir", spot.direction());
    program.setUniformValue("innerCos", std::cos(qDegreesToRadians(innerAngle)));
    program.setUniformValue("outerCos", std::cos(qDegreesToRadians(spot.angle)));
    program.setUniformValue("spotPower", spot.power / 100.0f);
}
