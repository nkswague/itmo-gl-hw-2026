#pragma once

#include <QVector3D>

struct Directional {
    float azimuth = 155.8f;
    float pitch = -34.4f;
    float power = 100.0f;

    QVector3D direction() const;
};

struct Spot {
    QVector3D pos{0.4f, 0.3f, -1.5f};
    float azimuth = -19.3f;
    float pitch = -11.6f;
    float angle = 25.0f;
    float power = 70.0f;

    QVector3D direction() const;
};

struct Lights {
    Directional direct;
    Spot spot;
};
