#pragma once
#include "Entity.hpp"
#include "DifficultyConfig.hpp"

class WhiteBloodCell : public Entity {
public:
    WhiteBloodCell(sf::Vector2f pos, const DifficultyConfig& config);

    void update(float dt) override;
    void render(sf::RenderWindow& window) override;

    void setPlayerPos(sf::Vector2f pos) { mPlayerPos = pos; }
    bool isChasing() const { return mState == State::Chase; }

private:
    enum class State { Patrol, Chase };
    State mState = State::Patrol;

    sf::Vector2f mPatrolTarget;
    sf::Vector2f mPlayerPos;
    float mDetectionRadius;
    float mChaseSpeed;
    float mPatrolTimer = 0.f;
    DifficultyConfig mConfig;

    void pickPatrolTarget();
};
