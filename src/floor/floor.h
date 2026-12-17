#pragma once

#include <QOpenGLBuffer>
#include <QOpenGLFunctions>
#include <QOpenGLShaderProgram>
#include <QOpenGLVertexArrayObject>

class Floor : protected QOpenGLFunctions {
public:
    void init(QOpenGLShaderProgram& program);
    void draw();
    void destroy();

private:
    QOpenGLBuffer vertices_{QOpenGLBuffer::Type::VertexBuffer};
    QOpenGLVertexArrayObject vao_;
};
