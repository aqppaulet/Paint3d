#include "Camera.h"

#include <algorithm>

namespace lab7 {

Vec3 Camera::forward() const {
    float yawRad = degToRad(yaw_);
    float pitchRad = degToRad(pitch_);
    return normalize({
        std::cos(pitchRad) * std::sin(yawRad),
        std::sin(pitchRad),
        std::cos(pitchRad) * std::cos(yawRad)
    });
}

Vec3 Camera::right() const {
    return normalize(cross({0.0f, 1.0f, 0.0f}, forward()));
}

Vec3 Camera::up() const {
    return normalize(cross(forward(), right()));
}

Vec3 Camera::eye() const {
    return target_ - forward() * distance_;
}

void Camera::orbit(float yawDelta, float pitchDelta) {
    yaw_ += yawDelta;
    pitch_ = std::clamp(pitch_ + pitchDelta, -85.0f, 85.0f);
}

void Camera::moveForward(float amount) {
    target_ = target_ + forward() * amount;
}

void Camera::moveRight(float amount) {
    target_ = target_ + right() * amount;
}

void Camera::moveVertical(float amount) {
    target_.y += amount;
}

void Camera::zoom(float amount) {
    distance_ = std::clamp(distance_ + amount, 2.0f, 80.0f);
}

void Camera::setState(Vec3 target, float distance, float yaw, float pitch) {
    target_ = target;
    distance_ = std::clamp(distance, 2.0f, 80.0f);
    yaw_ = yaw;
    pitch_ = std::clamp(pitch, -85.0f, 85.0f);
}

} // namespace lab7
