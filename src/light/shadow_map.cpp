#include "shadow_map.h"

#include "lights.h"
#include "morph/geometry.h"

#include <QDebug>

#include <cmath>

namespace {

constexpr GLsizei size = 1024;

QMatrix4x4 spotVp(const Spot& spot)
{
    const auto dir = spot.direction();
    const auto up = std::abs(dir.y()) > 0.9f ? QVector3D{0.0f, 0.0f, 1.0f} : QVector3D{0.0f, 1.0f, 0.0f};

    QMatrix4x4 view;
    view.lookAt(spot.pos, spot.pos + dir, up);

    QMatrix4x4 projection;
    projection.perspective(2.0f * spot.angle, 1.0f, 0.1f, 100.0f);
    return projection * view;
}

}

void ShadowMap::init(const QOpenGLShaderProgram& scene)
{
    initializeOpenGLFunctions();
    shadowVp_ = scene.uniformLocation("shadowVp");
    sampler_ = scene.uniformLocation("shadowMap");
    enabled_ = scene.uniformLocation("shadowEnabled");

    program_ = std::make_unique<QOpenGLShaderProgram>();
    if (
        !program_->addShaderFromSourceFile(QOpenGLShader::Vertex, ":/shaders/mesh.vert") ||
        !program_->addShaderFromSourceFile(QOpenGLShader::Fragment, ":/shaders/shadow.frag") ||
        !program_->link()
    ) {
        qWarning().noquote() << QStringLiteral("Не удалось собрать шейдер карты теней:") << program_->log();
        return;
    }

    depthVp_ = program_->uniformLocation("vp");
    modelPos_ = program_->uniformLocation("modelPos");
    weight_ = program_->uniformLocation("weight");
    makeBuffer();
}

void ShadowMap::makeBuffer()
{
    glGenTextures(1, &texture_);
    glBindTexture(GL_TEXTURE_2D, texture_);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24, size, size, 0, GL_DEPTH_COMPONENT, GL_UNSIGNED_INT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    const GLfloat border[] = {1.0f, 1.0f, 1.0f, 1.0f};
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, border);
    glBindTexture(GL_TEXTURE_2D, 0);

    GLint previousDraw = 0;
    GLint previousRead = 0;
    glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &previousDraw);
    glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &previousRead);
    glGenFramebuffers(1, &buffer_);
    glBindFramebuffer(GL_FRAMEBUFFER, buffer_);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, texture_, 0);
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);
    const auto status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, static_cast<GLuint>(previousDraw));
    glBindFramebuffer(GL_READ_FRAMEBUFFER, static_cast<GLuint>(previousRead));

    if (status != GL_FRAMEBUFFER_COMPLETE) {
        qWarning() << QStringLiteral("Не удалось создать буфер карты теней");
        destroy();
    }
}

void ShadowMap::draw(Geometry& geometry, const Spot& spot, const QVector3D& pos, float weight)
{
    if (!buffer_) {
        return;
    }

    vp_ = spotVp(spot);
    GLint previousDraw = 0;
    GLint viewport[4]{};
    glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &previousDraw);
    glGetIntegerv(GL_VIEWPORT, viewport);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, buffer_);
    glViewport(0, 0, size, size);
    glClear(GL_DEPTH_BUFFER_BIT);

    program_->bind();
    program_->setUniformValue(depthVp_, vp_);
    program_->setUniformValue(modelPos_, pos);
    program_->setUniformValue(weight_, weight);
    geometry.draw();
    program_->release();

    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, static_cast<GLuint>(previousDraw));
    glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);
}

void ShadowMap::bind(QOpenGLShaderProgram& scene)
{
    scene.setUniformValue(enabled_, buffer_ != 0 ? 1 : 0);
    scene.setUniformValue(shadowVp_, vp_);
    scene.setUniformValue(sampler_, 0);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture_);
}

void ShadowMap::release()
{
    glBindTexture(GL_TEXTURE_2D, 0);
}

void ShadowMap::destroy()
{
    if (buffer_) {
        glDeleteFramebuffers(1, &buffer_);
        glDeleteTextures(1, &texture_);
        buffer_ = 0;
        texture_ = 0;
    }
    program_.reset();
}
