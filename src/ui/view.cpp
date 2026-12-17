#include "view.h"

#include <utility>

View::View(Morph mesh, QWidget* parent)
    : GLWidget(parent)
    , scene_(std::move(mesh))
    , mouse_(*this, scene_.camera(), scene_.pos())
{}

View::~View()
{
    if (isValid()) {
        makeCurrent();
        renderer_.destroy();
        doneCurrent();
    }
}

void View::setWeight(float weight)
{
    scene_.setWeight(weight);
    update();
}

Lights& View::lights()
{
    return scene_.lights();
}

void View::onInit()
{
    renderer_.init(scene_.mesh());
}

void View::onDraw()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    const auto& camera = scene_.camera();
    const Frame frame{
        projection_ * camera.view(),
        scene_.pos(),
        camera.pos(),
        scene_.weight(),
        scene_.floorY()
    };

    if (renderer_.draw(frame, scene_.lights())) {
        update();
    }
}

void View::onResize(const size_t width, const size_t height)
{
    glViewport(0, 0, static_cast<GLint>(width), static_cast<GLint>(height));
    const auto aspect = static_cast<float>(width) / static_cast<float>(height);
    projection_ = scene_.camera().projection(aspect);
}
