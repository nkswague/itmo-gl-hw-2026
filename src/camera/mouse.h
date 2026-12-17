#pragma once

#include <QObject>
#include <QPointF>

#include <optional>

class Camera;
class QMouseEvent;
class QVector3D;
class QWheelEvent;
class QWidget;

class Mouse : public QObject
{
public:
    Mouse(QWidget& view, Camera& camera, QVector3D& pivot);

private:
    bool eventFilter(QObject* watched, QEvent* event) override;
    bool press(QMouseEvent& event);
    bool move(QMouseEvent& event);
    bool release(QMouseEvent& event);
    bool wheel(QWheelEvent& event);

    struct Drag {
        QPointF last;
        Qt::MouseButton button;
    };

    QWidget& view_;
    Camera& camera_;
    QVector3D& pivot_;
    std::optional<Drag> drag_;
};
