#include "ParticleSystem.hpp"

#include <cmath>
#include <random>

static std::mt19937& rng() {
    static std::random_device rd;
    static std::mt19937 g(rd());
    return g;
}

ParticleSystem::ParticleSystem()
    : mVerts(sf::Quads), mHasTexture(false)
{
}

void ParticleSystem::setTexture(const sf::Texture& tex) {
    mTexture = tex; // copy texture
    mHasTexture = true;
}

void ParticleSystem::burst(const sf::Vector2f& pos, const sf::Color& color, int count) {
    std::uniform_real_distribution<float> angDist(angleDist_m[0], angleDist_m[1]);
    std::uniform_real_distribution<float> speedDist(speedDist_m[0], speedDist_m[1]);
    std::uniform_real_distribution<float> lifeDist(lifeDist_m[0], lifeDist_m[1]);
    std::uniform_real_distribution<float> sizeDist(sizeDist_m[0], sizeDist_m[1]); // radius range

    for (int i = 0; i < count; ++i) {
        float a = angDist(rng());
        float s = speedDist(rng());
        float l = lifeDist(rng());
        float size = sizeDist(rng());
        Particle p;
        p.pos = pos;
        p.vel = sf::Vector2f(std::cos(a) * s, std::sin(a) * s);
        p.life = l;
        p.maxLife = l;
        p.size = size;
        p.color = color;
        mParticles.emplace_back(p);
    }
}

void ParticleSystem::update(float dt) {
    if (mParticles.empty()) {
        mVerts.clear();
        return;
    }

    mVerts.clear();

    float texW = 1.f, texH = 1.f;
    if (mHasTexture) {
        texW = static_cast<float>(mTexture.getSize().x);
        texH = static_cast<float>(mTexture.getSize().y);
    }

    for (auto it = mParticles.begin(); it != mParticles.end();) {
        it->life -= dt;
        if (it->life <= 0.f) {
            it = mParticles.erase(it);
            continue;
        }

        // simple physics + damping
        it->vel *= (1.f - 2.f * dt);
        it->pos += it->vel * dt;

        float t = it->life / it->maxLife;
        sf::Color c = it->color;
        c.a = static_cast<sf::Uint8>(255 * t);

        float half = it->size * 0.5f;

        // build a quad for each particle
        mVerts.append(sf::Vertex(it->pos + sf::Vector2f(-half, -half), c, sf::Vector2f(0.f, 0.f)));
        mVerts.append(sf::Vertex(it->pos + sf::Vector2f( half, -half), c, sf::Vector2f(texW, 0.f)));
        mVerts.append(sf::Vertex(it->pos + sf::Vector2f( half,  half), c, sf::Vector2f(texW, texH)));
        mVerts.append(sf::Vertex(it->pos + sf::Vector2f(-half,  half), c, sf::Vector2f(0.f, texH)));

        ++it;
    }
}

void ParticleSystem::render(sf::RenderWindow& window) {
    if (!mVerts.getVertexCount()) return;

    sf::RenderStates states;
    if (mHasTexture) {
        states.texture = &mTexture;
        states.blendMode = sf::BlendAdd; // nice glowing effect
    } else {
        states.texture = nullptr;
        states.blendMode = sf::BlendAlpha;
    }
    window.draw(mVerts, states);
}

bool ParticleSystem::isAlive() const {
    return !mParticles.empty();
}
