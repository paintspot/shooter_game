#pragma once

#include <SFML/Graphics.hpp>
#include <string>

class ResourceManager {
public:
    static bool loadFont(const std::string& path, sf::Font& outFont) {
        return outFont.loadFromFile(path);
    }
    
    static sf::Texture loadTexture(const std::string& path) {
        sf::Texture particleTex;
        if (!particleTex.loadFromFile(path)) {
            printf("Failed to load texture: %s\n", path.c_str());
            // Handle loading error
        }
        particleTex.setSmooth(true);
        return particleTex;
    }
};
