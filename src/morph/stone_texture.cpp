#include "stone_texture.h"

#include <QImage>

void StoneTexture::init(const QOpenGLShaderProgram& program)
{
    initializeOpenGLFunctions();
    sampler_ = program.uniformLocation("stoneTex");
    texture_.setData(QImage(QStringLiteral(":/textures/stone.png")));
    texture_.setWrapMode(QOpenGLTexture::Repeat);
    texture_.setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
    texture_.setMagnificationFilter(QOpenGLTexture::Linear);
}

void StoneTexture::bind(QOpenGLShaderProgram& program)
{
    program.setUniformValue(sampler_, unit);
    texture_.bind(unit);
    glActiveTexture(GL_TEXTURE0);
}

void StoneTexture::release()
{
    texture_.release(unit);
    glActiveTexture(GL_TEXTURE0);
}

void StoneTexture::destroy()
{
    texture_.destroy();
}
