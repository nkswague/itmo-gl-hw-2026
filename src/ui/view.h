#pragma once

#include "gl_widget.h"
#include "camera/mouse.h"
#include "render/renderer.h"
#include "scene/scene.h"

class View : public GLWidget
{
public:
    explicit View(Morph mesh, QWidget* parent = nullptr);
    ~View() override;

    void setWeight(float weight);
    Lights& lights();

private:
    void onInit() override;
    void onDraw() override;
    void onResize(size_t width, size_t height) override;

    Scene scene_;
    Renderer renderer_;
    QMatrix4x4 projection_;
    Mouse mouse_;
};
