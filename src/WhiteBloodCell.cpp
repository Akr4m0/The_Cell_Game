#include "WhiteBloodCell.hpp"

WhiteBloodCell::WhiteBloodCell(sf::Vector2f pos, const DifficultyConfig& config)
    : Entity(pos, Constants::WBC_RADIUS, sf::Color(230, 230, 240))
    , mConfig(config)
{
    mDetectionRadius = config.wbcChaseRange;
    mChaseSpeed = Constants::WBC_CHASE_SPEED * config.enemySpeedMult;
    pickPatrolTarget();

    mShape.setFillColor(sf::Color(220, 220, 235));
    sf::Color glowColor = sf::Color(200, 200, 255);
    glowColor.a = 35;
    mGlowShape.setFillColor(glowColor);
}

void WhiteBloodCell::update(float dt) {
    // Check distance to player
    float distToPlayer = MathUtils::length(mPlayerPos - mPosition);

    if (distToPlayer < mDetectionRadius) {
        mState = State::Chase;
    } else if (mState == State::Chase && distToPlayer > mDetectionRadius * 1.5f) {
        mState = State::Patrol;
        pickPatrolTarget();
    }

    if (mState == State::Chase) {
        sf::Vector2f dir = MathUtils::normalize(mPlayerPos - mPosition);
        mVelocity = dir * mChaseSpeed;
    } else {
        // Patrol towards target
        sf::Vector2f toTarget = mPatrolTarget - mPosition;
        float distToTarget = MathUtils::length(toTarget);
        if (distToTarget < 20.f) {
            pickPatrolTarget();
        }
        mVelocity = MathUtils::normalize(toTarget) * Constants::WBC_PATROL_SPEED * mConfig.enemySpeedMult;
    }

    Entity::update(dt);
}

void WhiteBloodCell::render(sf::RenderWindow& window) {
    renderGlow(window);

    float displayRadius = mRadius * mPulseScale;
    mShape.setRadius(displayRadius);
    mShape.setOrigin({displayRadius, displayRadius});
    mShape.setPosition(mPosition);

    // Change color when chasing
    if (mState == State::Chase) {
        mShape.setFillColor(sf::Color(255, 200, 200));
        sf::Color glowColor(255, 100, 100, 50);
        mGlowShape.setFillColor(glowColor);
    } else {
        mShape.setFillColor(sf::Color(220, 220, 235));
        sf::Color glowColor(200, 200, 255, 35);
        mGlowShape.setFillColor(glowColor);
    }

    window.draw(mShape);

    // Draw nucleus
    float innerR = displayRadius * 0.35f;
    mOrganelle.setRadius(innerR);
    mOrganelle.setOrigin({innerR, innerR});
    mOrganelle.setPosition(mPosition);
    mOrganelle.setFillColor(sf::Color(180, 180, 220, 200));
    window.draw(mOrganelle);

    // Draw pseudopod (amoeba-like extension towards movement direction)
    if (MathUtils::lengthSq(mVelocity) > 1.f) {
        sf::Vector2f dir = MathUtils::normalize(mVelocity);
        sf::Vector2f podPos = mPosition + dir * displayRadius * 0.8f;
        float podR = displayRadius * 0.3f;
        sf::CircleShape pod;
        pod.setRadius(podR);
        pod.setOrigin({podR, podR});
        pod.setPosition(podPos);
        pod.setFillColor(sf::Color(220, 220, 235, 180));
        pod.setPointCount(16);
        window.draw(pod);
    }
}

void WhiteBloodCell::pickPatrolTarget() {
    mPatrolTarget = mPosition + MathUtils::randomDirection() * MathUtils::randomFloat(100.f, 300.f);
}
