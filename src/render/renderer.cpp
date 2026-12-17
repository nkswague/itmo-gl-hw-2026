#include "renderer.h"

#include "light/light_uniforms.h"

#include <QByteArray>
#include <QDebug>
#include <QFile>
#include <QOpenGLContext>

namespace {

QByteArray fragmentSource()
{
    constexpr const char* files[]{
        ":/shaders/mesh.frag",
        ":/shaders/floor.glsl",
        ":/shaders/phong.glsl",
        ":/shaders/shadow.glsl",
        ":/shaders/stone.glsl"
    };

    QByteArray source;
    for (const char* path : files) {
        QFile file(QString::fromLatin1(path));
        if (!file.open(QIODevice::ReadOnly)) {
            qWarning().noquote() << QStringLiteral("Не удалось открыть шейдер:") << file.fileName();
            return {};
        }
        source += file.readAll();
        source += '\n';
    }
    return source;
}

}

void Renderer::init(const Morph& mesh)
{
    const auto fragment = fragmentSource();
    if (fragment.isEmpty()) {
        return;
    }

    program_ = std::make_unique<QOpenGLShaderProgram>();
    if (
        !program_->addShaderFromSourceFile(QOpenGLShader::Vertex, ":/shaders/mesh.vert") ||
        !program_->addShaderFromSourceCode(QOpenGLShader::Fragment, fragment) ||
        !program_->link()
    ) {
        qWarning().noquote() << QStringLiteral("Не удалось собрать шейдерную программу:") << program_->log();
        return;
    }

    vp_ = program_->uniformLocation("vp");
    modelPos_ = program_->uniformLocation("modelPos");
    eye_ = program_->uniformLocation("eye");
    weight_ = program_->uniformLocation("weight");
    floorPass_ = program_->uniformLocation("floorPass");

    geometry_.init(mesh, *program_);
    stone_.init(*program_);
    floor_.init(*program_);
    lamp_.init();
    shadow_.init(*program_);

    auto* gl = QOpenGLContext::currentContext()->functions();
    gl->glEnable(GL_DEPTH_TEST);
    gl->glEnable(GL_CULL_FACE);
}

bool Renderer::draw(const Frame& frame, const Lights& lights)
{
    if (!program_ || !program_->isLinked()) {
        return false;
    }

    shadow_.draw(geometry_, lights.spot, frame.modelPos, frame.weight);
    program_->bind();
    program_->setUniformValue(vp_, frame.vp);
    program_->setUniformValue(eye_, frame.eye);
    program_->setUniformValue(weight_, frame.weight);
    uploadLights(*program_, lights);
    shadow_.bind(*program_);
    stone_.bind(*program_);

    const QVector3D floorPos{
        frame.modelPos.x(),
        frame.floorY,
        frame.modelPos.z()
    };
    program_->setUniformValue(floorPass_, 1);
    program_->setUniformValue(modelPos_, floorPos);
    floor_.draw();

    program_->setUniformValue(floorPass_, 0);
    program_->setUniformValue(modelPos_, frame.modelPos);
    geometry_.draw();
    stone_.release();
    shadow_.release();
    program_->release();
    lamp_.draw(frame.vp, lights.spot);

    return true;
}

void Renderer::destroy()
{
    shadow_.destroy();
    lamp_.destroy();
    floor_.destroy();
    stone_.destroy();
    geometry_.destroy();
    program_.reset();
}
