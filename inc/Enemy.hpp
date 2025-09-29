#pragma once

#include "Entity.hpp"
#include <SFML/Graphics.hpp>

class Enemy : public Entity {
public:
    Enemy(const sf::Vector2f& pos);
    void update(float dt) override;
    void render(sf::RenderWindow& window) override;

    void update(float dt, const sf::Vector2f& target);

    sf::Vector2f getPosition() const { return mShape.getPosition(); }
    float getRadius() const { return mShape.getRadius(); }

    void hurt(int amount);

private:
    sf::CircleShape mShape;
    float mSpeed = 80.f;
    int mHP = 2;
};
