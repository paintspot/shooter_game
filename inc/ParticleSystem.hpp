#pragma once

#include <SFML/Graphics.hpp>
#include <vector>

class ParticleSystem {
public:
    ParticleSystem();

    void setTexture(const sf::Texture& tex);
    void update(float dt);
    void render(sf::RenderWindow& window);

    // spawn a burst of particles at position with base color
    void burst(const sf::Vector2f& pos, const sf::Color& color, int count = 16);

    bool isAlive() const;

private:
    struct Particle {
        sf::Vector2f pos;
        sf::Vector2f vel;
        float life;
        float maxLife;
        sf::Color color;
        float size;   // how big the quad should be
    };

    const std::vector<float> angleDist_m{0.f, 2.f * 3.14159265f};
    const std::vector<float> speedDist_m{40.f, 160.f};
    const std::vector<float> lifeDist_m{0.4f, 0.9f};
    const std::vector<float> sizeDist_m{2.f, 20.f}; // radius range

    std::vector<Particle> mParticles;
    sf::VertexArray mVerts; // points
        sf::Texture mTexture;
        bool mHasTexture = false;
};
