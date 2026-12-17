#pragma once

#include <QElapsedTimer>
#include <QOpenGLFunctions>
#include <QOpenGLWidget>

class GLWidget : public QOpenGLWidget, protected QOpenGLFunctions
{
    Q_OBJECT

public:
    GLWidget(QWidget* parent = nullptr);

signals:
    void fpsChanged(double fps);

protected:
    virtual void onInit() = 0;
    virtual void onDraw() = 0;
    virtual void onResize(size_t width, size_t height) = 0;

private:
    void initializeGL() override;
    void resizeGL(int width, int height) override;
    void paintGL() override;

    QElapsedTimer timer_;
    quint64 frames_ = 0;
};
