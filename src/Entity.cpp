#include "Entity.hpp"

Entity::Entity(sf::Vector2f pos, float radius, sf::Color color)
    : mPosition(pos), mRadius(radius), mColor(color)
{
    mPulsePhase = MathUtils::randomFloat(0.f, 2.f * MathUtils::PI);

    mShape.setRadius(radius);
    mShape.setOrigin({radius, radius});
    mShape.setFillColor(color);
    mShape.setPointCount(32);

    // Glow underlay - larger, semi-transparent
    float glowRadius = radius * 1.8f;
    mGlowShape.setRadius(glowRadius);
    mGlowShape.setOrigin({glowRadius, glowRadius});
    sf::Color glowColor = color;
    glowColor.a = 40;
    mGlowShape.setFillColor(glowColor);
    mGlowShape.setPointCount(32);

    // Organelle - small inner circle that rotates independently
    float orgRadius = radius * 0.3f;
    mOrganelle.setRadius(orgRadius);
    mOrganelle.setOrigin({orgRadius, orgRadius});
    sf::Color orgColor = color;
    orgColor.r = static_cast<uint8_t>(std::min(255, (int)orgColor.r + 60));
    orgColor.g = static_cast<uint8_t>(std::min(255, (int)orgColor.g + 60));
    orgColor.b = static_cast<uint8_t>(std::min(255, (int)orgColor.b + 60));
    orgColor.a = 180;
    mOrganelle.setFillColor(orgColor);
    mOrganelle.setPointCount(16);
}

void Entity::update(float dt) {
    updatePulse(dt);
    mPosition += mVelocity * dt;

    // Rotate organelle independently
    mRotation += 45.f * dt;
}

void Entity::render(sf::RenderWindow& window) {
    renderGlow(window);

    float displayRadius = mRadius * mPulseScale;
    mShape.setRadius(displayRadius);
    mShape.setOrigin({displayRadius, displayRadius});
    mShape.setPosition(mPosition);
    window.draw(mShape);

    // Draw organelle offset from center, rotating around the center
    float orgDist = mRadius * 0.4f;
    float orgAngle = mRotation * MathUtils::PI / 180.f;
    sf::Vector2f orgPos = mPosition + sf::Vector2f(std::cos(orgAngle) * orgDist, std::sin(orgAngle) * orgDist);
    float orgRadius = mRadius * 0.3f * mPulseScale;
    mOrganelle.setRadius(orgRadius);
    mOrganelle.setOrigin({orgRadius, orgRadius});
    mOrganelle.setPosition(orgPos);
    window.draw(mOrganelle);
}

void Entity::updatePulse(float dt) {
    mPulsePhase += Constants::PULSE_SPEED * dt;
    if (mPulsePhase > 2.f * MathUtils::PI)
        mPulsePhase -= 2.f * MathUtils::PI;
    mPulseScale = 1.f + std::sin(mPulsePhase) * Constants::PULSE_AMPLITUDE;
}

void Entity::renderGlow(sf::RenderWindow& window) {
    float glowRadius = mRadius * 1.8f * mPulseScale;
    mGlowShape.setRadius(glowRadius);
    mGlowShape.setOrigin({glowRadius, glowRadius});
    mGlowShape.setPosition(mPosition);
    window.draw(mGlowShape, sf::BlendAdd);
}
