#pragma once

#include "floor/floor.h"
#include "light/lamp.h"
#include "light/shadow_map.h"
#include "morph/geometry.h"
#include "morph/stone_texture.h"

#include <QMatrix4x4>
#include <QOpenGLShaderProgram>
#include <QVector3D>

#include <memory>

struct Frame {
    QMatrix4x4 vp;
    QVector3D modelPos;
    QVector3D eye;
    float weight;
    float floorY;
};

class Renderer {
public:
    void init(const Morph& mesh);
    bool draw(const Frame& frame, const Lights& lights);
    void destroy();

private:
    Geometry geometry_;
    StoneTexture stone_;
    Floor floor_;
    Lamp lamp_;
    ShadowMap shadow_;
    std::unique_ptr<QOpenGLShaderProgram> program_;

    GLint vp_ = -1;
    GLint modelPos_ = -1;
    GLint eye_ = -1;
    GLint weight_ = -1;
    GLint floorPass_ = -1;
};
