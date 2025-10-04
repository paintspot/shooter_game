#pragma once

#include <SFML/Graphics.hpp>
#include "defines.hpp"


class Interface {
public:
    Interface(){
        // load the weapon atlas; if it fails we'll keep an empty texture and skip drawing
        if (mWeaponTexture.loadFromFile("assets/images/weapons.png")) {
            mWeaponSprite.setTexture(mWeaponTexture);
            // initialize sprite rect
            mWeaponSprite.setTextureRect(getTextureRectForWeapon(mCurrentWeapon));
        }
    }

    void render(sf::RenderWindow& window);
    void setWeapon(WeaponType type);
    WeaponType getWeapon() const { return mCurrentWeapon; }
    sf::IntRect getTextureRectForWeapon(WeaponType type) const;

private:
    WeaponType mCurrentWeapon{WEAPON_PISTOL};
    sf::Texture mWeaponTexture;
    sf::Sprite mWeaponSprite;
};


