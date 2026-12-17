#pragma once

#include "lights.h"

#include <QOpenGLBuffer>
#include <QOpenGLFunctions>
#include <QOpenGLShaderProgram>
#include <QOpenGLVertexArrayObject>

#include <memory>

class Lamp : protected QOpenGLFunctions {
public:
    void init();
    void draw(const QMatrix4x4& vp, const Spot& spot);
    void destroy();

private:
    QOpenGLBuffer vertices_{QOpenGLBuffer::Type::VertexBuffer};
    QOpenGLVertexArrayObject vao_;
    std::unique_ptr<QOpenGLShaderProgram> program_;

    GLsizei count_ = 0;
    GLint mvp_ = -1;
    GLint power_ = -1;
};
