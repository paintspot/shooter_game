#include "MotionUtils.hpp"

SmoothMover::SmoothMover(float acceleration, float maxSpeed, float damping)
        : mAcceleration(acceleration)
        , mMaxSpeed(maxSpeed)
        , mDamping(damping)
        , mVelocity(0.f, 0.f)
    {}

void SmoothMover::update(float dt, const sf::Vector2f& inputDir) {
    sf::Vector2f dir = inputDir;

    // Normalize input direction
    float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);
    if (len > 0.f) {
        dir /= len;
    }
        

    // Accelerate toward input direction
    if (len > 0.f) {
        mVelocity += dir * mAcceleration * dt;

        // Cap velocity
        float speed = std::sqrt(mVelocity.x * mVelocity.x + mVelocity.y * mVelocity.y);
        if (speed > mMaxSpeed)
            mVelocity = (mVelocity / speed) * mMaxSpeed;
    }
    else {
        // No input: apply damping for smooth stop
        mVelocity *= std::pow(mDamping, dt * 60.f); // damping per frame (adjustable)
        if (std::abs(mVelocity.x) < 0.01f) mVelocity.x = 0.f;
        if (std::abs(mVelocity.y) < 0.01f) mVelocity.y = 0.f;
    }
}
