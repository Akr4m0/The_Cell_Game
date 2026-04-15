#pragma once
#include "GameState.hpp"
#include "Player.hpp"
#include "NutrientCell.hpp"
#include "RedBloodCell.hpp"
#include "WhiteBloodCell.hpp"
#include "Virus.hpp"
#include "BossCell.hpp"
#include "ParticleSystem.hpp"
#include "Camera.hpp"
#include "HUD.hpp"
#include "Background.hpp"
#include "CollisionSystem.hpp"
#include "DifficultyConfig.hpp"
#include <vector>
#include <memory>

class PlayingState : public GameState {
public:
    PlayingState(Game& game);

    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void render(sf::RenderWindow& window) override;

private:
    void spawnNutrients(float dt);
    void spawnEnemies(float dt);
    void enforceWorldBoundary(Entity& entity);
    void removeDeadEntities();
    int countEnemies() const;

    DifficultyConfig mConfig;
    std::unique_ptr<Player> mPlayer;
    std::vector<std::unique_ptr<NutrientCell>> mNutrients;
    std::vector<std::unique_ptr<RedBloodCell>> mRedBloodCells;
    std::vector<std::unique_ptr<WhiteBloodCell>> mWhiteBloodCells;
    std::vector<std::unique_ptr<Virus>> mViruses;
    std::unique_ptr<BossCell> mBoss;

    ParticleSystem mParticles;
    Camera mCamera;
    HUD mHUD;
    Background mBackground;

    float mNutrientSpawnTimer = 0.f;
    float mEnemySpawnTimer = 0.f;
    float mGameTime = 0.f;
    bool mBossSpawned = false;
    float mBubbleTimer = 0.f;
};
