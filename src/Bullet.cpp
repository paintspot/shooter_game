#include "Bullet.hpp"

Bullet::Bullet(const sf::Vector2f& pos, const sf::Vector2f& vel)
: mVelocity(vel)
{
    mShape.setRadius(4.f);
    mShape.setFillColor(sf::Color::Yellow);
    mShape.setOrigin(sf::Vector2f(mShape.getRadius(), mShape.getRadius()));
    mShape.setPosition(pos);
}

void Bullet::update(float dt) {
    mShape.move(mVelocity * dt);
    mLifetime -= dt;
    if (mLifetime <= 0.f) mAlive = false;
}

void Bullet::render(sf::RenderWindow& window) {
    window.draw(mShape);
}
