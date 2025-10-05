#pragma once
#include <SFML/System.hpp>
#include <cmath>

class SmoothMover {
public:
    SmoothMover(float acceleration, float maxSpeed, float damping);

    void update(float dt, const sf::Vector2f& inputDir);

    sf::Vector2f getDisplacement(float dt) const { return mVelocity * dt;}

    const sf::Vector2f& getVelocity() const { return mVelocity; }

    void setAcceleration(float a) { mAcceleration = a; }
    void setMaxSpeed(float s) { mMaxSpeed = s; }
    void setDamping(float d) { mDamping = d; }

private:
    float mAcceleration;
    float mMaxSpeed;
    float mDamping;
    sf::Vector2f mVelocity;
};