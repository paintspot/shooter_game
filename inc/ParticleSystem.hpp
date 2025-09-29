#pragma once

#include <SFML/Graphics.hpp>
#include <vector>

class ParticleSystem {
public:
    ParticleSystem();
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
    };

    std::vector<Particle> mParticles;
    sf::VertexArray mVerts; // points
};
