#include "Enemy.hpp"

#include <cmath>

Enemy::Enemy(const sf::Vector2f& pos) {
    mShape.setRadius(12.f);
    mShape.setFillColor(sf::Color::Red);
    mShape.setOrigin(sf::Vector2f(mShape.getRadius(), mShape.getRadius()));
    mShape.setPosition(pos);
}

void Enemy::update(float dt) {
    // no-op
}

void Enemy::update(float dt, const sf::Vector2f& target) {
    sf::Vector2f dir = target - mShape.getPosition();
    float len = std::sqrt(dir.x*dir.x + dir.y*dir.y);
    if (len > 0.1f) {
        dir /= len;
        mShape.move(dir * mSpeed * dt);
    }
}

void Enemy::render(sf::RenderWindow& window) {
    window.draw(mShape);
}

void Enemy::hurt(int amount) {
    mHP -= amount;
    if (mHP <= 0) mAlive = false;
}
