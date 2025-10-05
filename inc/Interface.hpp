#pragma once

#include <SFML/Graphics.hpp>
#include "defines.hpp"


class Interface {
public:
    Interface(){
        // load the weapon atlas; if it fails we'll keep an empty texture and skip drawing
        if (mWeaponTexture.loadFromFile("assets/images/weapons_wip.png")) {
            mWeaponSprite.setTexture(mWeaponTexture);
            // initialize sprite rect
            mWeaponSprite.setTextureRect(getTextureRectForWeapon(mCurrentWeapon));
        }
            // draw score
    
        if (mScoreFont.loadFromFile("assets/fonts/ByteBounce.ttf")) {
            mScoreText.setFont(mScoreFont);
            mScoreText.setCharacterSize(48);
            mScoreText.setFillColor(sf::Color::White);
            mScoreText.setPosition(WIN_WIDTH - 200.f, 10.f);
        }
    }
    int getScore() const { return mScore; }
    void setScore(int score) { mScore = score; }
    void render(sf::RenderWindow& window);
    void setWeapon(WeaponType type);
    WeaponType getWeapon() const { return mCurrentWeapon; }
    sf::IntRect getTextureRectForWeapon(WeaponType type) const;

private:
    WeaponType mCurrentWeapon{WEAPON_PISTOL};
    sf::Texture mWeaponTexture;
    sf::Sprite mWeaponSprite;
    sf::Font mScoreFont;
    sf::Text mScoreText;
    int mScore = 0;
};


