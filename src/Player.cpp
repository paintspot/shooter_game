#include "Player.hpp"
#include "Bullet.hpp"
#include <random>
#include <cmath>

Player::Player(const sf::Vector2f& pos) {
    mSprite.setRadius(14.f);
    mSprite.setFillColor(sf::Color::Cyan);
    mSprite.setOrigin(sf::Vector2f(mSprite.getRadius(), mSprite.getRadius()));
    mSprite.setPosition(pos);
}

void Player::update(float dt) {
    // not used
}

void Player::update(float dt, const sf::RenderWindow& window) {
    sf::Vector2f dir(0.f, 0.f);
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::W) || sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) dir.y -= 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::S) || sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) dir.y += 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) dir.x -= 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) dir.x += 1.f;

    if (dir.x != 0.f || dir.y != 0.f) {
        float len = std::sqrt(dir.x*dir.x + dir.y*dir.y);
        dir /= len;
        mSprite.move(dir * mSpeed * dt);
    }

    // rotate towards mouse
    sf::Vector2i mouse = sf::Mouse::getPosition(const_cast<sf::RenderWindow&>(window));
    sf::Vector2f world = window.mapPixelToCoords(mouse);
    sf::Vector2f diff = world - mSprite.getPosition();
    float angle = std::atan2(diff.y, diff.x) * 180.f / 3.14159265f;
    mSprite.setRotation(angle + 90.f);

    mShootTimer += dt;
}

void Player::render(sf::RenderWindow& window) {
    window.draw(mSprite);
}

std::unique_ptr<Bullet> Player::shoot(const sf::Vector2f& target) {
    if (mShootTimer < mShootCooldown) return nullptr;
    mShootTimer = 0.f;

    sf::Vector2f dir = target - mSprite.getPosition();
    float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);
    if (len == 0.f) return nullptr;
    dir /= len;

    // pick a small random angle in radians (say ±5 degrees = ±0.087 rad)
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dist(-0.087f, 0.087f); // ~±5 deg

    float angle = dist(gen);
    float cosA = std::cos(angle);
    float sinA = std::sin(angle);

    // rotate dir by angle
    sf::Vector2f randomizedDir(
        dir.x * cosA - dir.y * sinA,
        dir.x * sinA + dir.y * cosA
    );

    // scale to bullet speed
    sf::Vector2f vel = randomizedDir * Bullet::SPEED;

    return std::make_unique<Bullet>(mSprite.getPosition() + dir * (mSprite.getRadius() + 6.f), vel);
}
