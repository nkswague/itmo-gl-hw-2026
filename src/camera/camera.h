#pragma once

#include <QMatrix4x4>
#include <QQuaternion>
#include <QVector3D>

class Camera
{
public:
    explicit Camera(float floorY);

    void orbit(const QVector3D& pivot, float yaw, float pitch);
    void zoom(const QVector3D& pivot, float steps);
    void moveY(float deltaY);
    QVector3D pos() const;
    QVector3D right() const;
    QVector3D up() const;
    float depthTo(const QVector3D& point) const;
    QMatrix4x4 view() const;
    QMatrix4x4 projection(float aspect) const;
    QVector3D pan(const QVector3D& pivot, float dx, float dy, int height) const;

private:
    QVector3D forward() const;

    const float minY_;
    QVector3D pos_{0.0f, 0.0f, 2.0f};
    QQuaternion rot_;
};
