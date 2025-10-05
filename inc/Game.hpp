#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>

class Player;
class Bullet;
class Enemy;
class ResourceManager;
class Interface;

class Game {
public:
  Game();
  ~Game();
  void run();

private:
  void processEvents();
  void update(sf::Time dt);
  void render();

  void handlePlayerShooting();
  void spawnEnemy();

  sf::RenderWindow mWindow;
  std::unique_ptr<Player> mPlayer;
  std::vector<std::unique_ptr<Bullet>> mBullets;
  std::vector<std::unique_ptr<Enemy>> mEnemies;

  // particle effects for hits
  std::unique_ptr<class ParticleSystem> mParticles;

  // UI interface
  std::unique_ptr<class Interface> mInterface;

  ResourceManager *mResources = nullptr;

  
  int mScoreForKillingNormalEnemy = 1;
  int mHitBurstCount = 10;
  int mKillBurstCount = 18;

  sf::Clock mSpawnClock;
  float mSpawnInterval = 1.2f; // seconds

  bool mIsRunning = true;
};
