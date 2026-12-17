#include "lamp.h"

#include <QDebug>
#include <QMatrix4x4>
#include <QQuaternion>

#include <array>
#include <cstddef>

namespace {

using Point = std::array<float, 3>;

struct Vertex {
    Point pos;
    std::array<float, 2> material;
};

std::array<Vertex, 36> makeLamp()
{
    constexpr std::array<Point, 8> corners{{
        {-1.0f, -0.8f,  0.0f}, {1.0f, -0.8f,  0.0f},
        { 1.0f,  0.8f,  0.0f}, {-1.0f, 0.8f,  0.0f},
        {-1.0f, -0.8f, -2.0f}, {1.0f, -0.8f, -2.0f},
        { 1.0f,  0.8f, -2.0f}, {-1.0f, 0.8f, -2.0f}
    }};
    std::array<Vertex, 36> vertices{};
    std::size_t count = 0;

    const auto face = [&](
        std::size_t a,
        std::size_t b,
        std::size_t c,
        std::size_t d,
        float shade,
        float lens = 0.0f
    ) {
        const std::array<float, 2> material{shade, lens};
        for (const auto corner : std::array{a, b, c, a, c, d}) {
            vertices[count++] = {
                corners[corner],
                material
            };
        }
    };

    face(0, 1, 2, 3, 0.0f, 1.0f);
    face(5, 4, 7, 6, 0.3f);
    face(4, 0, 3, 7, 0.2f);
    face(1, 5, 6, 2, 0.3f);
    face(3, 2, 6, 7, 0.4f);
    face(4, 5, 1, 0, 0.2f);

    return vertices;
}

}

void Lamp::init()
{
    program_ = std::make_unique<QOpenGLShaderProgram>();
    if (
        !program_->addShaderFromSourceFile(QOpenGLShader::Vertex, ":/shaders/lamp.vert") ||
        !program_->addShaderFromSourceFile(QOpenGLShader::Fragment, ":/shaders/lamp.frag") ||
        !program_->link()
    ) {
        qWarning().noquote() << QStringLiteral("Не удалось собрать шейдер прожектора:") << program_->log();
        return;
    }

    mvp_ = program_->uniformLocation("mvp");
    power_ = program_->uniformLocation("power");

    const auto vertices = makeLamp();
    count_ = static_cast<GLsizei>(vertices.size());
    initializeOpenGLFunctions();

    vao_.create();
    QOpenGLVertexArrayObject::Binder bindVao(&vao_);
    vertices_.create();
    vertices_.bind();
    vertices_.setUsagePattern(QOpenGLBuffer::StaticDraw);
    vertices_.allocate(vertices.data(), static_cast<int>(vertices.size() * sizeof(Vertex)));
    program_->enableAttributeArray(0);
    program_->setAttributeBuffer(0, GL_FLOAT, offsetof(Vertex, pos), 3, sizeof(Vertex));
    program_->enableAttributeArray(1);
    program_->setAttributeBuffer(1, GL_FLOAT, offsetof(Vertex, material), 2, sizeof(Vertex));
    vertices_.release();
}

void Lamp::draw(const QMatrix4x4& vp, const Spot& spot)
{
    if (!program_ || !program_->isLinked()) {
        return;
    }

    QMatrix4x4 model;
    model.translate(spot.pos);
    model.rotate(QQuaternion::rotationTo({0.0f, 0.0f, 1.0f}, spot.direction()));
    model.scale(0.1f);

    program_->bind();
    program_->setUniformValue(mvp_, vp * model);
    program_->setUniformValue(power_, spot.power / 100.0f);

    QOpenGLVertexArrayObject::Binder bindVao(&vao_);
    glDrawArrays(GL_TRIANGLES, 0, count_);
    program_->release();
}

void Lamp::destroy()
{
    vao_.destroy();
    vertices_.destroy();
    program_.reset();
}
