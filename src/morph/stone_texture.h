#pragma once

#include <QOpenGLFunctions>
#include <QOpenGLShaderProgram>
#include <QOpenGLTexture>

class StoneTexture : protected QOpenGLFunctions {
public:
    void init(const QOpenGLShaderProgram& program);
    void bind(QOpenGLShaderProgram& program);
    void release();
    void destroy();

private:
    static constexpr int unit = 1;

    QOpenGLTexture texture_{QOpenGLTexture::Target2D};
    GLint sampler_ = -1;
};
