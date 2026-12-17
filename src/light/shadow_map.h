#pragma once

#include <QMatrix4x4>
#include <QOpenGLFunctions_3_3_Core>
#include <QOpenGLShaderProgram>

#include <memory>

class Geometry;
struct Spot;

class ShadowMap : protected QOpenGLFunctions_3_3_Core {
public:
    void init(const QOpenGLShaderProgram& scene);
    void draw(Geometry& geometry, const Spot& spot, const QVector3D& pos, float weight);
    void bind(QOpenGLShaderProgram& scene);
    void release();
    void destroy();

private:
    void makeBuffer();

    std::unique_ptr<QOpenGLShaderProgram> program_;
    QMatrix4x4 vp_;
    GLuint buffer_ = 0;
    GLuint texture_ = 0;
    GLint depthVp_ = -1;
    GLint modelPos_ = -1;
    GLint weight_ = -1;
    GLint shadowVp_ = -1;
    GLint sampler_ = -1;
    GLint enabled_ = -1;
};
