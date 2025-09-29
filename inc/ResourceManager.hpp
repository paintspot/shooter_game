#pragma once

#include <SFML/Graphics.hpp>
#include <string>

class ResourceManager {
public:
    bool loadFont(const std::string& path, sf::Font& outFont) {
        return outFont.loadFromFile(path);
    }
};
