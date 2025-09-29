#pragma once

#include "Entity.hpp"
#include <SFML/Graphics.hpp>
#include <memory>

class Bullet;

class Player : public Entity {
public:
    Player(const sf::Vector2f& pos);
    void update(float dt) override;
    void update(float dt, const sf::RenderWindow& window);
    void render(sf::RenderWindow& window) override;

    std::unique_ptr<Bullet> shoot(const sf::Vector2f& target);
    sf::Vector2f getPosition() const { return mSprite.getPosition(); }

private:
    sf::CircleShape mSprite;
    float mSpeed = 220.f;
    float mShootCooldown = 0.1f;
    float mShootTimer = 0.f;
};
