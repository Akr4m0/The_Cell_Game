#include "Virus.hpp"

Virus::Virus(sf::Vector2f pos, const DifficultyConfig& config, bool fromSplit)
    : Entity(pos, Constants::VIRUS_RADIUS, sf::Color(50, 255, 50))
    , mCanSplit(config.virusSplitting)
    , mFromSplit(fromSplit)
    , mConfig(config)
{
    mErraticTimer = MathUtils::randomFloat(0.f, Constants::VIRUS_ERRATIC_INTERVAL);
    mDirection = MathUtils::randomDirection();
    mVelocity = mDirection * Constants::VIRUS_SPEED * config.enemySpeedMult;

    // Toxic green color
    mColor = sf::Color(50, 255, 50);
    mShape.setFillColor(mColor);
    sf::Color glowColor = mColor;
    glowColor.a = 50;
    mGlowShape.setFillColor(glowColor);

    if (fromSplit) {
        mRadius *= 0.7f;
        mShape.setRadius(mRadius);
        mShape.setOrigin({mRadius, mRadius});
    }
}

void Virus::update(float dt) {
    mErraticTimer -= dt;
    if (mErraticTimer <= 0.f) {
        mErraticTimer = Constants::VIRUS_ERRATIC_INTERVAL + MathUtils::randomFloat(-0.2f, 0.2f);
        // Erratic direction change
        float angleChange = MathUtils::randomFloat(-MathUtils::PI * 0.8f, MathUtils::PI * 0.8f);
        float currentAngle = std::atan2(mDirection.y, mDirection.x);
        currentAngle += angleChange;
        mDirection = sf::Vector2f(std::cos(currentAngle), std::sin(currentAngle));
    }

    mVelocity = mDirection * Constants::VIRUS_SPEED * mConfig.enemySpeedMult;
    mSpikeRotation += 120.f * dt;

    Entity::update(dt);
}

void Virus::render(sf::RenderWindow& window) {
    renderGlow(window);

    float displayRadius = mRadius * mPulseScale;
    mShape.setRadius(displayRadius);
    mShape.setOrigin({displayRadius, displayRadius});
    mShape.setPosition(mPosition);
    window.draw(mShape);

    // Draw spike-like protrusions (rotating - CG showcase)
    int numSpikes = 8;
    float spikeLen = displayRadius * 0.5f;
    float spikeR = 2.5f;
    sf::CircleShape spike;
    spike.setRadius(spikeR);
    spike.setOrigin({spikeR, spikeR});
    spike.setFillColor(sf::Color(100, 255, 100, 200));
    spike.setPointCount(4); // diamond shape

    for (int i = 0; i < numSpikes; i++) {
        float angle = (mSpikeRotation + i * (360.f / numSpikes)) * MathUtils::PI / 180.f;
        sf::Vector2f spikePos = mPosition + sf::Vector2f(std::cos(angle), std::sin(angle)) * (displayRadius + spikeLen * 0.3f);
        spike.setPosition(spikePos);
        window.draw(spike);
    }

    // Inner core
    float coreR = displayRadius * 0.3f;
    mOrganelle.setRadius(coreR);
    mOrganelle.setOrigin({coreR, coreR});
    mOrganelle.setPosition(mPosition);
    mOrganelle.setFillColor(sf::Color(20, 180, 20, 200));
    window.draw(mOrganelle);
}

sf::Vector2f Virus::getSplitPosition() const {
    return mPosition + MathUtils::randomDirection() * mRadius * 2.f;
}
