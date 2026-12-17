#include "mouse.h"

#include "camera.h"

#include <QMouseEvent>
#include <QWheelEvent>
#include <QWidget>

namespace {

constexpr float orbitSpeed = 0.3f;

}

Mouse::Mouse(QWidget& view, Camera& camera, QVector3D& pivot)
    : view_(view)
    , camera_(camera)
    , pivot_(pivot)
{
    view_.installEventFilter(this);
}

bool Mouse::eventFilter(QObject* watched, QEvent* event)
{
    switch (event->type()) {
    case QEvent::MouseButtonPress:
    case QEvent::MouseButtonDblClick:
        return press(*static_cast<QMouseEvent*>(event));
    case QEvent::MouseMove:
        return move(*static_cast<QMouseEvent*>(event));
    case QEvent::MouseButtonRelease:
        return release(*static_cast<QMouseEvent*>(event));
    case QEvent::Wheel:
        return wheel(*static_cast<QWheelEvent*>(event));
    default:
        return QObject::eventFilter(watched, event);
    }
}

bool Mouse::press(QMouseEvent& event)
{
    const auto button = event.button();
    if (button != Qt::LeftButton && button != Qt::RightButton) {
        return false;
    }

    drag_ = Drag{event.position(), button};
    event.accept();
    return true;
}

bool Mouse::move(QMouseEvent& event)
{
    if (!drag_ || !event.buttons().testFlag(drag_->button)) {
        return false;
    }

    const auto delta = event.position() - drag_->last;
    drag_->last = event.position();

    const float dx = static_cast<float>(delta.x());
    const float dy = static_cast<float>(delta.y());
    if (drag_->button == Qt::RightButton) {
        pivot_ += camera_.pan(pivot_, dx, dy, view_.height());
    } else {
        camera_.orbit(pivot_, dx * orbitSpeed, dy * orbitSpeed);
    }

    view_.update();
    event.accept();
    return true;
}

bool Mouse::release(QMouseEvent& event)
{
    if (!drag_ || event.button() != drag_->button) {
        return false;
    }

    drag_.reset();
    event.accept();
    return true;
}

bool Mouse::wheel(QWheelEvent& event)
{
    const auto steps = static_cast<float>(event.angleDelta().y()) / 120.0f;
    if (steps == 0.0f) {
        return false;
    }

    camera_.zoom(pivot_, steps);
    view_.update();
    event.accept();
    return true;
}
