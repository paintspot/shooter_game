#pragma once

#include "Entity.hpp"
#include <SFML/Graphics.hpp>

class Bullet : public Entity {
public:
    static constexpr float SPEED = 620.f;

    Bullet(const sf::Vector2f& pos, const sf::Vector2f& vel);
    void update(float dt) override;
    void render(sf::RenderWindow& window) override;

    sf::Vector2f getPosition() const { return mShape.getPosition(); }
    float getRadius() const { return mShape.getRadius(); }

    void kill() override { mAlive = false; }

private:
    sf::CircleShape mShape;
    sf::Vector2f mVelocity;
    float mLifetime = 3.f;
};
