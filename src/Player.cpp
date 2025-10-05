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

    // if (dir.x != 0.f || dir.y != 0.f) {
    //     float len = std::sqrt(dir.x*dir.x + dir.y*dir.y);
    //     dir /= len;
    //     mSprite.move(dir * mSpeed * dt);
    // }
    // Update smooth motion
    mMover.update(dt, dir);
    mSprite.move(mMover.getDisplacement(dt));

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

std::vector<std::unique_ptr<Bullet>> Player::shootSingleBullet(const sf::Vector2f& target) {
    mShootTimer = 0.f;

    sf::Vector2f dir = target - mSprite.getPosition();
    float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);
    if (len == 0.f) return {};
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
    std::vector<std::unique_ptr<Bullet>> bullets;
    bullets.push_back(std::make_unique<Bullet>(mSprite.getPosition() + dir * (mSprite.getRadius() + 6.f), vel));
    return bullets;
}

std::vector<std::unique_ptr<Bullet>> Player::shootShotgun(const sf::Vector2f& target) {
    mShootTimer = 0.f;

    sf::Vector2f dir = target - mSprite.getPosition();
    float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);
    if (len == 0.f) return {};
    dir /= len;
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_real_distribution<float> spread(-0.349f, 0.349f); // ~±20 deg
    std::uniform_real_distribution<float> speed(0.8f, 1.2f); // ~±20 deg

    // create multiple bullets with slight angle variations
    std::vector<std::unique_ptr<Bullet>> pellets;
    for (int i = 0; i < 10; ++i) {
        
        float angle = spread(gen);
        float cosA = std::cos(angle);
        float sinA = std::sin(angle);

        sf::Vector2f randomizedDir(
            dir.x * cosA - dir.y * sinA,
            dir.x * sinA + dir.y * cosA
        );

        sf::Vector2f vel = randomizedDir * Bullet::SPEED * speed(gen);
        pellets.push_back(std::make_unique<Bullet>(mSprite.getPosition() + dir * (mSprite.getRadius() + 6.f), vel));
    }
    return pellets;
}

std::vector<std::unique_ptr<Bullet>> Player::shootLaser(const sf::Vector2f& target) {
    // Not implemented yet
    return {};
}

std::vector<std::unique_ptr<Bullet>> Player::shootFlamethrower(const sf::Vector2f& target) {
    // Not implemented yet
    return {};
}

std::vector<std::unique_ptr<Bullet>> Player::shoot(const sf::Vector2f& target) {
    if (mShootTimer < mShootCooldown) return {};

    switch (WeaponType(mCurrentWeapon))
    {
    case WEAPON_PISTOL:
        mShootCooldown = 0.5f;
        return shootSingleBullet(target);
    case WEAPON_RIFLE:
        mShootCooldown = 0.1f;
        return shootSingleBullet(target);
    case WEAPON_SHOTGUN:
        mShootCooldown = 1.0f;
        return shootShotgun(target);
    case WEAPON_LASER:
        mShootCooldown = 0.2f;      
        return shootLaser(target);
    case WEAPON_FLAMETHROWER:
        mShootCooldown = 0.1f;
        return shootFlamethrower(target);

    default:
        mShootCooldown = 0.5f;
        return {};
    }
}
