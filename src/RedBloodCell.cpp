#include "RedBloodCell.hpp"

RedBloodCell::RedBloodCell(sf::Vector2f pos)
    : Entity(pos, Constants::RBC_RADIUS, sf::Color(220, 50, 50))
{
    mDriftAngle = MathUtils::randomFloat(0.f, 2.f * MathUtils::PI);
    mSinePhase = MathUtils::randomFloat(0.f, 2.f * MathUtils::PI);
    mVelocity = sf::Vector2f(std::cos(mDriftAngle), std::sin(mDriftAngle)) * Constants::RBC_DRIFT_SPEED;

    // Make RBC slightly darker red
    mShape.setFillColor(sf::Color(200, 40, 40));
    sf::Color glowColor = mColor;
    glowColor.a = 30;
    mGlowShape.setFillColor(glowColor);
}

void RedBloodCell::update(float dt) {
    // Sine-wave wobble perpendicular to drift direction
    mSinePhase += 2.f * dt;
    float perpX = -std::sin(mDriftAngle);
    float perpY = std::cos(mDriftAngle);

    sf::Vector2f drift(std::cos(mDriftAngle), std::sin(mDriftAngle));
    sf::Vector2f wobble(perpX, perpY);
    mVelocity = drift * Constants::RBC_DRIFT_SPEED + wobble * std::sin(mSinePhase) * 30.f;

    Entity::update(dt);
}

void RedBloodCell::render(sf::RenderWindow& window) {
    // Draw as slightly oval (scale transform showcase)
    renderGlow(window);

    float displayRadius = mRadius * mPulseScale;
    mShape.setRadius(displayRadius);
    mShape.setOrigin({displayRadius, displayRadius});
    mShape.setPosition(mPosition);
    // Slight oval deformation to look like a real red blood cell
    mShape.setScale({1.2f, 0.85f});
    mShape.setRotation(sf::degrees(mDriftAngle * 180.f / MathUtils::PI));
    window.draw(mShape);
    mShape.setScale({1.f, 1.f}); // Reset scale

    // Draw concave center
    float innerR = displayRadius * 0.4f;
    mOrganelle.setRadius(innerR);
    mOrganelle.setOrigin({innerR, innerR});
    mOrganelle.setPosition(mPosition);
    mOrganelle.setFillColor(sf::Color(150, 20, 20, 180));
    window.draw(mOrganelle);
}
