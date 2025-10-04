#include "Game.hpp"
#include "Player.hpp"
#include "Bullet.hpp"
#include "Enemy.hpp"
#include "ResourceManager.hpp"
#include "ParticleSystem.hpp"
#include "Interface.hpp"

#include <iostream>
#include <algorithm>
#include <cstdlib>
// SFML 2.x target; no SFML3-specific headers

Game::Game()
{
    // Create window in a way compatible with both SFML 2 and 3
#if SFML_VERSION_MAJOR >= 3
    sf::VideoMode vm(sf::Vector2u(800u, 600u));
    mWindow.create(vm, "Top-Down Shooter");
#else
    sf::VideoMode vm(800, 600);
    mWindow.create(vm, "Top-Down Shooter");
#endif
    mWindow.setFramerateLimit(60);
    mPlayer = std::make_unique<Player>(sf::Vector2f(400.f, 300.f));
    mParticles = std::make_unique<ParticleSystem>();
    mInterface = std::make_unique<Interface>();
    // attempt to load a spark texture for particles (assets/images)
    {
        sf::Texture tex;
        bool loaded = false;
        // try several likely locations
        std::vector<std::string> tries = {
            "assets/images/spark.png",
            "../assets/images/spark.png",
        };
        for (auto &p : tries) {
            if (tex.loadFromFile(p)) { loaded = true; break; }
        }
        if (loaded) {
            mParticles->setTexture(tex);
        }
    }
    (void)ResourceManager(); // keep header referenced
}

Game::~Game() = default;

void Game::run() {
    sf::Clock clock;
    while (mWindow.isOpen()) {
        sf::Time dt = clock.restart();
        processEvents();
        update(dt);
        render();
    }
}

void Game::processEvents() {
    sf::Event event;
    while (mWindow.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            mWindow.close();
        }
        if (event.type == sf::Event::MouseButtonPressed) {
            if (event.mouseButton.button == sf::Mouse::Left) {
                handlePlayerShooting();
            }
        }
        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code >= sf::Keyboard::Num1 && event.key.code <= sf::Keyboard::Num5) {
                int idx = static_cast<int>(event.key.code - sf::Keyboard::Num1 + 1);
                if (mInterface) mInterface->setWeapon(static_cast<WeaponType>(idx));
            }
        }
    }
}

void Game::handlePlayerShooting() {
    sf::Vector2i mousePos = sf::Mouse::getPosition(mWindow);
    sf::Vector2f worldMouse = mWindow.mapPixelToCoords(mousePos);
    auto bullet = mPlayer->shoot(worldMouse);
    if (bullet) mBullets.emplace_back(std::move(bullet));
}

void Game::spawnEnemy() {
    float w = static_cast<float>(mWindow.getSize().x);
    float h = static_cast<float>(mWindow.getSize().y);

    int edge = rand() % 4;
    sf::Vector2f pos;
    switch (edge) {
        case 0: pos = { -20.f, static_cast<float>(rand() % static_cast<int>(h)) }; break;
        case 1: pos = { w + 20.f, static_cast<float>(rand() % static_cast<int>(h)) }; break;
        case 2: pos = { static_cast<float>(rand() % static_cast<int>(w)), -20.f }; break;
        default: pos = { static_cast<float>(rand() % static_cast<int>(w)), h + 20.f }; break;
    }
    mEnemies.emplace_back(std::make_unique<Enemy>(pos));
}

void Game::update(sf::Time dt) {
    float delta = dt.asSeconds();

    mPlayer->update(delta, mWindow);

    // allow spraying bullets by holding the left mouse button; Player::shoot
    // enforces its own cooldown so calling this repeatedly is fine
    if (sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
        handlePlayerShooting();
    }

    for (auto &b : mBullets) b->update(delta);
    mBullets.erase(std::remove_if(mBullets.begin(), mBullets.end(),
        [](const std::unique_ptr<Bullet>& b){ return !b->isAlive(); }),
        mBullets.end());

    if (mSpawnClock.getElapsedTime().asSeconds() > mSpawnInterval) {
        spawnEnemy();
        mSpawnClock.restart();
    }

    for (auto &e : mEnemies) e->update(delta, mPlayer->getPosition());

    // collisions
    for (auto &e : mEnemies) {
        for (auto &b : mBullets) {
            if (!e->isAlive() || !b->isAlive()) continue;
            float dx = e->getPosition().x - b->getPosition().x;
            float dy = e->getPosition().y - b->getPosition().y;
            float dist2 = dx*dx + dy*dy;
            float colDist = e->getRadius() + b->getRadius();
            if (dist2 < colDist*colDist) {
                e->hurt(1);
                b->kill();
                // spawn small particle burst on hit
                mParticles->burst(b->getPosition(), sf::Color::Yellow, 10);
                if (!e->isAlive()) {
                    mScore += 10;
                    // larger burst for kill
                    mParticles->burst(e->getPosition(), sf::Color::Red, 18);
                }
            }
        }
    }

    // cleanup dead enemies
    mEnemies.erase(std::remove_if(mEnemies.begin(), mEnemies.end(),
        [](const std::unique_ptr<Enemy>& e){ return !e->isAlive(); }),
        mEnemies.end());

    // update particles
    mParticles->update(delta);

    // score updated in mScore; no text drawing to avoid font dependency
}

void Game::render() {
    mWindow.clear(sf::Color(30,30,30));

    mPlayer->render(mWindow);

    for (auto &b : mBullets) b->render(mWindow);
    for (auto &e : mEnemies) e->render(mWindow);

    // render particles on top
    mParticles->render(mWindow);

    // render interface
    if (mInterface) mInterface->render(mWindow);

    (void)mScore;

    mWindow.display();
}
