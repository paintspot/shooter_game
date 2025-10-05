#include "Interface.hpp"

// simple atlas layout: assume 5 weapons horizontally in the image, each 32x32
static const int ICON_SIZE = 32;

sf::IntRect Interface::getTextureRectForWeapon(WeaponType type) const {
    int idx = static_cast<int>(type) - 1;
    return sf::IntRect(idx * ICON_SIZE, 0, ICON_SIZE, ICON_SIZE);
}

void Interface::setWeapon(WeaponType type) {
    mCurrentWeapon = type;
    if (mWeaponTexture.getSize().x > 0) {
        mWeaponSprite.setTextureRect(getTextureRectForWeapon(type));
    }
}

void Interface::render(sf::RenderWindow& window) {
    if (mWeaponTexture.getSize().x == 0) return; // nothing loaded



    // draw a background rect
    sf::RectangleShape bg(sf::Vector2f(ICON_SIZE * 5 + 8.f, ICON_SIZE + 8.f));
    bg.setFillColor(sf::Color(20,20,20,200));
    bg.setPosition(8.f, 8.f);
    window.draw(bg);

    // draw icons
    for (int i = 0; i < 5; ++i) {
        sf::Sprite s(mWeaponTexture);
        s.setTextureRect(getTextureRectForWeapon(static_cast<WeaponType>(i+1)));
        s.setPosition(12.f + i * ICON_SIZE, 12.f);
        if (i + 1 == static_cast<int>(mCurrentWeapon)) {
            s.setColor(sf::Color::White);
            // draw selection highlight
            sf::RectangleShape sel(sf::Vector2f(ICON_SIZE, ICON_SIZE));
            sel.setPosition(12.f + i * ICON_SIZE, 12.f);
            sel.setFillColor(sf::Color::Transparent);
            sel.setOutlineColor(sf::Color::Yellow);
            sel.setOutlineThickness(2.f);
            window.draw(sel);
        } else {
            s.setColor(sf::Color(160,160,160));
        }
        window.draw(s);
    }

    mScoreText.setString("Score: " + std::to_string(mScore));
    window.draw(mScoreText);
}
