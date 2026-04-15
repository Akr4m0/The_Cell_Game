#pragma once
#include "Entity.hpp"

class NutrientCell : public Entity {
public:
    NutrientCell(sf::Vector2f pos);

    void update(float dt) override;
    void render(sf::RenderWindow& window) override;

    float getNutritionValue() const { return mNutritionValue; }

private:
    float mNutritionValue;
    float mDriftAngle;
    int mColorVariant;
};
