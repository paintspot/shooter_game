#pragma once

#include <SFML/Graphics.hpp>

class Entity {
public:
    virtual ~Entity() = default;
    virtual void update(float dt) = 0;
    virtual void render(sf::RenderWindow& window) = 0;
    virtual bool isAlive() const { return mAlive; }
    virtual void kill() { mAlive = false; }

protected:
    bool mAlive = true;
};
