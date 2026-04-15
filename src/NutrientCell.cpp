#include "NutrientCell.hpp"

NutrientCell::NutrientCell(sf::Vector2f pos)
    : Entity(pos, MathUtils::randomFloat(Constants::NUTRIENT_MIN_RADIUS, Constants::NUTRIENT_MAX_RADIUS),
             sf::Color(100, 255, 100)) // Green base
{
    mNutritionValue = mRadius * 0.5f;
    mDriftAngle = MathUtils::randomFloat(0.f, 2.f * MathUtils::PI);
    mColorVariant = MathUtils::randomInt(0, 2);

    // Color variants: green, yellow-green, bright green
    switch (mColorVariant) {
        case 0: mColor = sf::Color(100, 255, 100); break;
        case 1: mColor = sf::Color(200, 255, 50); break;
        case 2: mColor = sf::Color(50, 255, 150); break;
    }
    mShape.setFillColor(mColor);

    sf::Color glowColor = mColor;
    glowColor.a = 40;
    mGlowShape.setFillColor(glowColor);

    mVelocity = sf::Vector2f(std::cos(mDriftAngle), std::sin(mDriftAngle)) * Constants::NUTRIENT_DRIFT_SPEED;
}

void NutrientCell::update(float dt) {
    // Gentle drift with slight direction change
    mDriftAngle += MathUtils::randomFloat(-0.5f, 0.5f) * dt;
    mVelocity = sf::Vector2f(std::cos(mDriftAngle), std::sin(mDriftAngle)) * Constants::NUTRIENT_DRIFT_SPEED;
    Entity::update(dt);
}

void NutrientCell::render(sf::RenderWindow& window) {
    Entity::render(window);
}
