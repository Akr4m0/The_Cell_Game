#pragma once
#include "Entity.hpp"
#include "DifficultyConfig.hpp"

class BossCell : public Entity {
public:
    BossCell(sf::Vector2f pos, const DifficultyConfig& config);

    void update(float dt) override;
    void render(sf::RenderWindow& window) override;

    void setPlayerPos(sf::Vector2f pos) { mPlayerPos = pos; }
    int getPhase() const { return mPhase; }
    bool shouldSpawnMinion() const { return mSpawnMinion; }
    void clearSpawnFlag() { mSpawnMinion = false; }
    float getHealthRatio() const { return mBossHealth / mMaxBossHealth; }

    void takeDamage(float amount);

private:
    sf::Vector2f mPlayerPos;
    int mPhase = 1;
    float mBossHealth;
    float mMaxBossHealth;
    float mAttackTimer = 0.f;
    float mSpawnTimer = 0.f;
    bool mSpawnMinion = false;
    DifficultyConfig mConfig;
    float mRingRotation = 0.f;

    sf::CircleShape mHealthRing;
};
