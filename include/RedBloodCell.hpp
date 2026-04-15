#pragma once
#include "Entity.hpp"

class RedBloodCell : public Entity {
public:
    RedBloodCell(sf::Vector2f pos);

    void update(float dt) override;
    void render(sf::RenderWindow& window) override;

private:
    float mDriftAngle;
    float mSinePhase;
};
