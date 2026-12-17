#pragma once

#include "camera/camera.h"
#include "light/lights.h"
#include "morph/morph.h"

class Scene
{
public:
    explicit Scene(Morph mesh);

    void setWeight(float weight);

    const Morph& mesh() const;
    Camera& camera();
    const Camera& camera() const;
    QVector3D& pos();
    const QVector3D& pos() const;
    float weight() const;
    float floorY() const;
    Lights& lights();

private:
    Morph mesh_;
    const float floorY_;
    Camera camera_;
    QVector3D pos_;
    float weight_ = 0.0f;
    Lights lights_;
};
