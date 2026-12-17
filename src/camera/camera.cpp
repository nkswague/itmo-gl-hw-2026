#include "camera.h"

#include <QtMath>

#include <algorithm>
#include <cmath>

namespace {

const QVector3D worldUp{0.0f, 1.0f, 0.0f};
constexpr float zoomFactor = 0.9f;
constexpr float minZoom = 1.0f;
constexpr float maxZoom = 12.0f;
constexpr float clearance = 0.1f;
constexpr float maxPitch = 85.0f;
constexpr float fov = 60.0f;
constexpr float nearPlane = 0.1f;
constexpr float farPlane = 100.0f;

}

Camera::Camera(float floorY)
    : minY_(floorY + clearance)
{
    pos_.setY(std::max(pos_.y(), minY_));
}

void Camera::orbit(
    const QVector3D& pivot,
    float yaw,
    float pitch
) {
    const auto offset = pos_ - pivot;
    const float distance = std::max(offset.length(), 1e-4f);
    const float angle = qRadiansToDegrees(std::asin(
        std::clamp(offset.y() / distance, -1.0f, 1.0f)
    ));
    const float minAngle = qRadiansToDegrees(std::asin(
        std::clamp((minY_ - pivot.y()) / distance, -1.0f, 1.0f)
    ));
    const float nextAngle = std::clamp(
        angle + pitch,
        minAngle,
        std::max(minAngle, maxPitch)
    );

    const auto orbitRight = QVector3D::crossProduct(worldUp, offset);
    const auto axis = orbitRight.isNull() ? right() : orbitRight.normalized();
    const auto turn = QQuaternion::fromAxisAndAngle(worldUp, -yaw)
        * QQuaternion::fromAxisAndAngle(axis, angle - nextAngle);

    pos_ = pivot + turn.rotatedVector(offset);
    pos_.setY(std::max(pos_.y(), minY_));
    rot_ = (turn * rot_).normalized();
}

void Camera::zoom(const QVector3D& pivot, float steps)
{
    const auto offset = pos_ - pivot;
    const auto distance = offset.length();

    const auto nextDistance = std::clamp(
        distance * std::pow(zoomFactor, steps),
        minZoom,
        maxZoom
    );
    const auto direction = distance > 0.0f ? offset / distance : -forward();
    const auto next = pivot + direction * nextDistance;

    if (next.y() < minY_) {
        const float fraction = (pos_.y() - minY_) / (pos_.y() - next.y());
        pos_ += fraction * (next - pos_);
        pos_.setY(minY_);
    } else {
        pos_ = next;
    }
}

void Camera::moveY(float deltaY)
{
    pos_.setY(std::max(pos_.y() + deltaY, minY_));
}

QVector3D Camera::pos() const
{
    return pos_;
}

QVector3D Camera::right() const
{
    const auto horizontal = QVector3D::crossProduct(forward(), worldUp);
    return horizontal.isNull() ? rot_.rotatedVector({1.0f, 0.0f, 0.0f}) : horizontal.normalized();
}

QVector3D Camera::up() const
{
    return QVector3D::crossProduct(right(), forward());
}

float Camera::depthTo(const QVector3D& point) const
{
    return QVector3D::dotProduct(point - pos_, forward());
}

QMatrix4x4 Camera::view() const
{
    QMatrix4x4 matrix;
    matrix.lookAt(pos_, pos_ + forward(), up());
    return matrix;
}

QMatrix4x4 Camera::projection(float aspect) const
{
    QMatrix4x4 matrix;
    matrix.perspective(fov, aspect, nearPlane, farPlane);
    return matrix;
}

QVector3D Camera::pan(const QVector3D& pivot, float dx, float dy, int height) const
{
    const float depth = std::max(depthTo(pivot), nearPlane);
    const float scale = 2.0f * depth * std::tan(qDegreesToRadians(fov / 2.0f))
                      / static_cast<float>(height);
    const auto horizontal = right();
    const QVector3D back{-horizontal.z(), 0.0f, horizontal.x()};
    return horizontal * (dx * scale) + back * (dy * scale);
}

QVector3D Camera::forward() const
{
    return rot_.rotatedVector({0.0f, 0.0f, -1.0f});
}
