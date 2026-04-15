#pragma once
#include "Entity.hpp"
#include "DifficultyConfig.hpp"

class Virus : public Entity {
public:
    Virus(sf::Vector2f pos, const DifficultyConfig& config, bool fromSplit = false);

    void update(float dt) override;
    void render(sf::RenderWindow& window) override;

    bool canSplit() const { return mCanSplit && !mFromSplit; }
    sf::Vector2f getSplitPosition() const;

private:
    float mErraticTimer;
    sf::Vector2f mDirection;
    bool mCanSplit;
    bool mFromSplit;
    DifficultyConfig mConfig;
    float mSpikeRotation = 0.f;
};
