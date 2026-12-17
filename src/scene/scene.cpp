#include "scene.h"

#include <utility>

Scene::Scene(Morph mesh)
    : mesh_(std::move(mesh))
    , floorY_(mesh_.minY(0.0f))
    , camera_(floorY_)
{
    camera_.orbit(pos_, 0.0f, 15.0f);
}

void Scene::setWeight(float weight)
{
    weight_ = weight;
    const float y = floorY_ - mesh_.minY(weight);
    camera_.moveY(y - pos_.y());
    pos_.setY(y);
}

const Morph& Scene::mesh() const
{
    return mesh_;
}

Camera& Scene::camera()
{
    return camera_;
}

const Camera& Scene::camera() const
{
    return camera_;
}

QVector3D& Scene::pos()
{
    return pos_;
}

const QVector3D& Scene::pos() const
{
    return pos_;
}

float Scene::weight() const
{
    return weight_;
}

float Scene::floorY() const
{
    return floorY_;
}

Lights& Scene::lights()
{
    return lights_;
}
