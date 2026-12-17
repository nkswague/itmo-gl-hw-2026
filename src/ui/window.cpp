#include "window.h"

#include "fps.h"
#include "light/light_dialog.h"
#include "morph/slider.h"
#include "view.h"

#include <QBoxLayout>
#include <QPushButton>
#include <QSlider>

#include <utility>

Window::Window(Morph mesh)
{
    auto* view = new View(std::move(mesh), this);
    auto* layout = new QVBoxLayout(this);
    const auto margins = layout->contentsMargins();
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(view);

    addFps(*view);
    addControls(view, margins);
}

Window::~Window() = default;

void Window::addControls(View* view, const QMargins& margins)
{
    auto* controls = new QHBoxLayout;
    auto* slider = addMorphSlider(*controls, view);
    connect(slider, &QSlider::valueChanged, view, [view](int percent) {
        view->setWeight(percent / 100.0f);
    });

    lightDialog_ = std::make_unique<LightDialog>(view->lights(), this);
    connect(lightDialog_.get(), &LightDialog::changed, view, [view] {
        view->update();
    });
    controls->addWidget(lightDialog_->button(view));

    auto* overlay = new QVBoxLayout(view);
    overlay->setContentsMargins(margins);
    overlay->addStretch();
    overlay->addLayout(controls);
}
