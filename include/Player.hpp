#pragma once
#include "Entity.hpp"
#include "DifficultyConfig.hpp"

class Player : public Entity {
public:
    Player(sf::Vector2f pos, const DifficultyConfig& config);

    void handleInput(float dt);
    void update(float dt) override;
    void render(sf::RenderWindow& window) override;

    void setMouseWorldPos(sf::Vector2f pos) { mMouseWorldPos = pos; }
    void takeDamage(float amount);
    void heal(float amount);
    void grow(float nutritionValue);
    void addScore(int points);

    float getHealth() const { return mHealth; }
    float getMaxHealth() const { return Constants::PLAYER_MAX_HEALTH; }
    int getScore() const { return mScore; }
    float getTargetRadius() const { return mTargetRadius; }
    int getSizeLevel() const;
    bool isInvincible() const { return mInvincibilityTimer > 0.f; }
    bool isBoosting() const { return mBoostTimer > 0.f; }
    float getBoostCooldownRatio() const;

    int getComboMultiplier() const { return mComboCount >= Constants::MAX_COMBO ? Constants::MAX_COMBO : (mComboCount > 0 ? mComboCount : 1); }
    void registerAbsorb();
    int getCellsAbsorbed() const { return mCellsAbsorbed; }
    float getTimeSurvived() const { return mTimeSurvived; }

private:
    float mHealth;
    int mScore = 0;
    float mTargetRadius;
    float mBoostTimer = 0.f;
    float mBoostCooldown = 0.f;
    float mInvincibilityTimer = 0.f;
    float mTimeSinceDamage = 0.f;
    float mTimeSurvived = 0.f;
    sf::Vector2f mMouseWorldPos;
    float mFacingAngle = 0.f;

    int mComboCount = 0;
    float mComboTimer = 0.f;
    int mCellsAbsorbed = 0;

    DifficultyConfig mConfig;

    sf::CircleShape mInnerOrganelle;
    float mOrganelleRotation = 0.f;
};
