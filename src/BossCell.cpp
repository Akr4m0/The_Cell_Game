#include "BossCell.hpp"

BossCell::BossCell(sf::Vector2f pos, const DifficultyConfig& config)
    : Entity(pos, Constants::BOSS_RADIUS, sf::Color(255, 50, 200)) // Magenta
    , mConfig(config)
{
    mMaxBossHealth = 500.f;
    mBossHealth = mMaxBossHealth;

    mShape.setFillColor(sf::Color(255, 50, 200));
    mShape.setPointCount(48);

    sf::Color glowColor = mColor;
    glowColor.a = 60;
    mGlowShape.setFillColor(glowColor);
    mGlowShape.setPointCount(48);

    mHealthRing.setRadius(mRadius * 1.3f);
    mHealthRing.setOrigin({mRadius * 1.3f, mRadius * 1.3f});
    mHealthRing.setFillColor(sf::Color::Transparent);
    mHealthRing.setOutlineThickness(3.f);
    mHealthRing.setOutlineColor(sf::Color(255, 50, 50));
    mHealthRing.setPointCount(48);
}

void BossCell::update(float dt) {
    // Determine phase based on health
    float healthRatio = mBossHealth / mMaxBossHealth;
    if (healthRatio < 0.33f) mPhase = 3;
    else if (healthRatio < 0.66f) mPhase = 2;
    else mPhase = 1;

    // Move towards player slowly
    sf::Vector2f toPlayer = mPlayerPos - mPosition;
    float dist = MathUtils::length(toPlayer);
    if (dist > 100.f) {
        float speed = 50.f + (3 - mPhase) * 20.f; // Faster in later phases
        mVelocity = MathUtils::normalize(toPlayer) * speed;
    } else {
        mVelocity *= 0.9f;
    }

    // Spawn minions periodically
    mSpawnTimer += dt;
    float spawnInterval = 5.f - mPhase; // Faster spawning in later phases
    if (mSpawnTimer >= spawnInterval) {
        mSpawnTimer = 0.f;
        mSpawnMinion = true;
    }

    mRingRotation += (60.f + mPhase * 30.f) * dt;

    Entity::update(dt);
}

void BossCell::render(sf::RenderWindow& window) {
    // Large glow
    float glowR = mRadius * 2.5f * mPulseScale;
    mGlowShape.setRadius(glowR);
    mGlowShape.setOrigin({glowR, glowR});
    mGlowShape.setPosition(mPosition);
    window.draw(mGlowShape, sf::BlendAdd);

    float displayRadius = mRadius * mPulseScale;

    // Main body
    mShape.setRadius(displayRadius);
    mShape.setOrigin({displayRadius, displayRadius});
    mShape.setPosition(mPosition);

    // Color shifts by phase
    switch (mPhase) {
        case 1: mShape.setFillColor(sf::Color(255, 50, 200)); break;
        case 2: mShape.setFillColor(sf::Color(255, 100, 50)); break;
        case 3: mShape.setFillColor(sf::Color(255, 30, 30)); break;
    }
    window.draw(mShape);

    // Rotating ring segments (CG rotation showcase)
    int numSegments = 6 + mPhase * 2;
    float ringDist = displayRadius * 1.1f;
    float segR = 5.f;
    sf::CircleShape segment;
    segment.setRadius(segR);
    segment.setOrigin({segR, segR});
    segment.setPointCount(4);

    for (int i = 0; i < numSegments; i++) {
        float angle = (mRingRotation + i * (360.f / numSegments)) * MathUtils::PI / 180.f;
        sf::Vector2f segPos = mPosition + sf::Vector2f(std::cos(angle), std::sin(angle)) * ringDist;
        segment.setPosition(segPos);
        segment.setFillColor(sf::Color(255, 150, 255, 200));
        window.draw(segment);
    }

    // Counter-rotating inner ring
    int innerSegs = 4 + mPhase;
    float innerDist = displayRadius * 0.6f;
    for (int i = 0; i < innerSegs; i++) {
        float angle = (-mRingRotation * 1.5f + i * (360.f / innerSegs)) * MathUtils::PI / 180.f;
        sf::Vector2f segPos = mPosition + sf::Vector2f(std::cos(angle), std::sin(angle)) * innerDist;
        float innerSegR = 4.f;
        segment.setRadius(innerSegR);
        segment.setOrigin({innerSegR, innerSegR});
        segment.setPosition(segPos);
        segment.setFillColor(sf::Color(200, 50, 200, 220));
        window.draw(segment);
    }

    // Health ring
    float healthR = displayRadius * 1.3f;
    mHealthRing.setRadius(healthR);
    mHealthRing.setOrigin({healthR, healthR});
    mHealthRing.setPosition(mPosition);
    float healthRatio = mBossHealth / mMaxBossHealth;
    mHealthRing.setOutlineColor(sf::Color(
        static_cast<uint8_t>(255 * (1.f - healthRatio)),
        static_cast<uint8_t>(255 * healthRatio),
        0
    ));
    window.draw(mHealthRing);
}

void BossCell::takeDamage(float amount) {
    mBossHealth -= amount;
    if (mBossHealth <= 0.f) {
        mBossHealth = 0.f;
        kill();
    }
}
