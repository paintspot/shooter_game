#include "ParticleSystem.hpp"

#include <cmath>
#include <random>

static std::mt19937& rng() {
    static std::random_device rd;
    static std::mt19937 g(rd());
    return g;
}

ParticleSystem::ParticleSystem()
    : mVerts(sf::Points)
{
}

void ParticleSystem::burst(const sf::Vector2f& pos, const sf::Color& color, int count) {
    std::uniform_real_distribution<float> angDist(0.f, 2.f * 3.14159265f);
    std::uniform_real_distribution<float> speedDist(40.f, 160.f);
    std::uniform_real_distribution<float> lifeDist(0.4f, 0.9f);

    for (int i = 0; i < count; ++i) {
        float a = angDist(rng());
        float s = speedDist(rng());
        float l = lifeDist(rng());
        Particle p;
        p.pos = pos;
        p.vel = sf::Vector2f(std::cos(a) * s, std::sin(a) * s);
        p.life = l;
        p.maxLife = l;
        p.color = color;
        mParticles.push_back(p);
        mVerts.append(sf::Vertex(p.pos, p.color));
    }
}

void ParticleSystem::update(float dt) {
    if (mParticles.empty()) return;

    mVerts.clear();
    for (auto it = mParticles.begin(); it != mParticles.end(); ) {
        it->life -= dt;
        if (it->life <= 0.f) {
            it = mParticles.erase(it);
            continue;
        }
        // simple physics + damping
        it->vel *= (1.f - 2.f * dt); // damping
        it->pos += it->vel * dt;
        float t = it->life / it->maxLife;
        sf::Color c = it->color;
        c.a = static_cast<sf::Uint8>(255 * t);
        mVerts.append(sf::Vertex(it->pos, c));
        ++it;
    }
}

void ParticleSystem::render(sf::RenderWindow& window) {
    if (!mVerts.getVertexCount()) return;
    window.draw(mVerts);
}

bool ParticleSystem::isAlive() const {
    return !mParticles.empty();
}
