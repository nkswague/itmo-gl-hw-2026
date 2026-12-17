#include "gl_widget.h"

GLWidget::GLWidget(QWidget* parent)
    : QOpenGLWidget(parent)
{}

void GLWidget::initializeGL()
{
    initializeOpenGLFunctions();
    onInit();

    timer_.start();
}

void GLWidget::resizeGL(const int width, const int height)
{
    onResize(static_cast<size_t>(width), static_cast<size_t>(height ? height : 1));
}

void GLWidget::paintGL()
{
    onDraw();

    ++frames_;

    if (timer_.elapsed() >= 1000) {
        const double seconds = timer_.restart() / 1000.0;
        const double fps = frames_ / seconds;
        frames_ = 0;
        emit fpsChanged(fps);
    }
}
