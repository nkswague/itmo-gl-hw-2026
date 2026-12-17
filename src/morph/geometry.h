#pragma once

#include "morph.h"

#include <QOpenGLBuffer>
#include <QOpenGLFunctions>
#include <QOpenGLShaderProgram>
#include <QOpenGLVertexArrayObject>

class Geometry : protected QOpenGLFunctions {
public:
    void init(const Morph& mesh, QOpenGLShaderProgram& program);
    void draw();
    void destroy();

private:
    QOpenGLBuffer points_{QOpenGLBuffer::Type::VertexBuffer};
    QOpenGLBuffer targetPoints_{QOpenGLBuffer::Type::VertexBuffer};
    QOpenGLBuffer normals_{QOpenGLBuffer::Type::VertexBuffer};
    QOpenGLBuffer targetNormals_{QOpenGLBuffer::Type::VertexBuffer};
    QOpenGLBuffer ibo_{QOpenGLBuffer::Type::IndexBuffer};
    QOpenGLVertexArrayObject vao_;

    GLsizei indexCount_ = 0;
};
