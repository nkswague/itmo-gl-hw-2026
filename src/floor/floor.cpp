#include "floor.h"

#include <array>
#include <cstddef>

namespace {

struct Vertex {
    std::array<float, 3> pos;
    std::array<float, 3> normal;
};

constexpr float halfSize = 48.0f;
constexpr std::array<float, 3> up{0.0f, 1.0f, 0.0f};
constexpr std::array<Vertex, 4> vertices{{
    {{-halfSize, 0.0f, -halfSize}, up},
    {{-halfSize, 0.0f,  halfSize}, up},
    {{ halfSize, 0.0f, -halfSize}, up},
    {{ halfSize, 0.0f,  halfSize}, up}
}};

}

void Floor::init(QOpenGLShaderProgram& program)
{
    initializeOpenGLFunctions();

    vao_.create();
    QOpenGLVertexArrayObject::Binder bindVao(&vao_);
    vertices_.create();
    vertices_.bind();
    vertices_.setUsagePattern(QOpenGLBuffer::StaticDraw);
    vertices_.allocate(vertices.data(), static_cast<int>(sizeof(vertices)));

    constexpr int stride = sizeof(Vertex);
    constexpr int posOffset = offsetof(Vertex, pos);
    constexpr int normalOffset = offsetof(Vertex, normal);
    constexpr std::array<int, 4> offsets{posOffset, posOffset, normalOffset, normalOffset};
    for (int attr = 0; attr < static_cast<int>(offsets.size()); ++attr) {
        program.enableAttributeArray(attr);
        program.setAttributeBuffer(attr, GL_FLOAT, offsets[attr], 3, stride);
    }
    vertices_.release();
}

void Floor::draw()
{
    QOpenGLVertexArrayObject::Binder bindVao(&vao_);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, static_cast<GLsizei>(vertices.size()));
}

void Floor::destroy()
{
    vao_.destroy();
    vertices_.destroy();
}
