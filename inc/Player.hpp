#pragma once

#include "Entity.hpp"
#include <SFML/Graphics.hpp>
#include <memory>
#include "defines.hpp"
#include "interface.hpp"
#include "MotionUtils.hpp"

class Bullet;

class Player : public Entity {
public:
    Player(const sf::Vector2f& pos);
    void update(float dt) override;
    void update(float dt, const sf::RenderWindow& window);
    void render(sf::RenderWindow& window) override;

    std::vector<std::unique_ptr<Bullet>> shoot(const sf::Vector2f& target);
    sf::Vector2f getPosition() const { return mSprite.getPosition(); }
    void setWeapon(WeaponType type) { mCurrentWeapon = type; }
    WeaponType getWeapon() const { return mCurrentWeapon; }

private:
    std::vector<std::unique_ptr<Bullet>> shootSingleBullet(const sf::Vector2f& target);
    std::vector<std::unique_ptr<Bullet>> shootShotgun(const sf::Vector2f& target);
    std::vector<std::unique_ptr<Bullet>> shootLaser(const sf::Vector2f& target);
    std::vector<std::unique_ptr<Bullet>> shootFlamethrower(const sf::Vector2f& target);

    WeaponType mCurrentWeapon{WEAPON_PISTOL};
    sf::CircleShape mSprite;
    float mSpeed = 220.f;
    float mShootCooldown = 0.5f;
    float mShootTimer = 0.f;
    SmoothMover mMover{2000.f, 300.f, 0.85f};
};