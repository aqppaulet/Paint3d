#pragma once

#include "Math3D.h"

namespace lab7 {

class Camera {
public:
    Vec3 forward() const;
    Vec3 right() const;
    Vec3 up() const;
    Vec3 eye() const;

    void orbit(float yawDelta, float pitchDelta);
    void moveForward(float amount);
    void moveRight(float amount);
    void moveVertical(float amount);
    void zoom(float amount);
    void setState(Vec3 target, float distance, float yaw, float pitch);

    const Vec3& target() const { return target_; }
    float distance() const { return distance_; }
    float yaw() const { return yaw_; }
    float pitch() const { return pitch_; }

private:
    Vec3 target_ = {0.0f, 0.9f, 0.0f};
    float distance_ = 10.0f;
    float yaw_ = 42.0f;
    float pitch_ = -24.0f;
};

} // namespace lab7
