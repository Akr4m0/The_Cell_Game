#include "Player.hpp"
#include <cmath>

Player::Player(sf::Vector2f pos, const DifficultyConfig& config)
    : Entity(pos, Constants::PLAYER_START_RADIUS, sf::Color(0, 220, 255)) // Cyan
    , mHealth(Constants::PLAYER_MAX_HEALTH)
    , mTargetRadius(Constants::PLAYER_START_RADIUS)
    , mConfig(config)
{
    // Inner organelle for rotation showcase
    float innerR = mRadius * 0.25f;
    mInnerOrganelle.setRadius(innerR);
    mInnerOrganelle.setOrigin({innerR, innerR});
    mInnerOrganelle.setFillColor(sf::Color(100, 255, 255, 150));
    mInnerOrganelle.setPointCount(6); // hexagonal organelle
}

void Player::handleInput(float dt) {
    sf::Vector2f moveDir{0.f, 0.f};
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) moveDir.y -= 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) moveDir.y += 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) moveDir.x -= 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) moveDir.x += 1.f;

    float maxSpeed = Constants::PLAYER_MAX_SPEED * mConfig.playerSpeedMult;

    if (MathUtils::lengthSq(moveDir) > 0.f) {
        moveDir = MathUtils::normalize(moveDir);
        mVelocity += moveDir * Constants::PLAYER_ACCELERATION * dt;
    }

    // Trigger boost
    if ((sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) ||
         sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) &&
        mBoostCooldown <= 0.f && mBoostTimer <= 0.f) {
        mBoostTimer = Constants::BOOST_DURATION;
        mBoostCooldown = Constants::BOOST_COOLDOWN;
    }

    // Boost
    if (mBoostTimer > 0.f) {
        maxSpeed *= Constants::BOOST_SPEED_MULT;
    }

    // Clamp speed
    if (MathUtils::lengthSq(mVelocity) > maxSpeed * maxSpeed) {
        mVelocity = MathUtils::normalize(mVelocity) * maxSpeed;
    }

    // Friction
    mVelocity *= (1.f - Constants::PLAYER_FRICTION * dt);

    // Facing angle from mouse
    sf::Vector2f toMouse = mMouseWorldPos - mPosition;
    if (MathUtils::lengthSq(toMouse) > 1.f) {
        mFacingAngle = std::atan2(toMouse.y, toMouse.x);
    }
}

void Player::update(float dt) {
    handleInput(dt);
    Entity::update(dt);

    mTimeSurvived += dt;

    // Smooth growth
    mRadius = MathUtils::lerp(mRadius, mTargetRadius, Constants::GROWTH_LERP_SPEED * dt);

    // Update shape visuals after radius change
    float displayRadius = mRadius * mPulseScale;
    mShape.setRadius(displayRadius);
    mShape.setOrigin({displayRadius, displayRadius});

    // Glow
    float glowRadius = mRadius * 1.8f;
    mGlowShape.setRadius(glowRadius);
    mGlowShape.setOrigin({glowRadius, glowRadius});
    sf::Color glowColor = mColor;
    glowColor.a = 40;
    mGlowShape.setFillColor(glowColor);

    // Boost timer
    if (mBoostTimer > 0.f) mBoostTimer -= dt;
    if (mBoostCooldown > 0.f) mBoostCooldown -= dt;

    // Invincibility
    if (mInvincibilityTimer > 0.f) mInvincibilityTimer -= dt;

    // Health regen
    mTimeSinceDamage += dt;
    if (mTimeSinceDamage >= Constants::HEALTH_REGEN_DELAY && mConfig.healthRegen > 0.f) {
        mHealth = std::min(Constants::PLAYER_MAX_HEALTH, mHealth + mConfig.healthRegen * dt);
    }

    // Combo timer
    if (mComboTimer > 0.f) {
        mComboTimer -= dt;
        if (mComboTimer <= 0.f) mComboCount = 0;
    }

    // Organelle rotation (CG showcase - independent rotation)
    mOrganelleRotation += 90.f * dt;
}

void Player::render(sf::RenderWindow& window) {
    // Glow (additive blending)
    renderGlow(window);

    float displayRadius = mRadius * mPulseScale;

    // Main body
    mShape.setRadius(displayRadius);
    mShape.setOrigin({displayRadius, displayRadius});
    mShape.setPosition(mPosition);

    // Flash when invincible
    if (mInvincibilityTimer > 0.f) {
        float flash = std::sin(mInvincibilityTimer * 20.f);
        if (flash > 0.f)
            mShape.setFillColor(sf::Color(255, 255, 255, 200));
        else
            mShape.setFillColor(mColor);
    } else {
        mShape.setFillColor(mColor);
    }

    // Rotate the main body to face mouse
    mShape.setRotation(sf::degrees(mFacingAngle * 180.f / MathUtils::PI));
    window.draw(mShape);

    // Inner organelle - rotates independently (CG rotation showcase)
    float orgDist = mRadius * 0.35f;
    float orgAngle = mOrganelleRotation * MathUtils::PI / 180.f;
    sf::Vector2f orgPos = mPosition + sf::Vector2f(std::cos(orgAngle) * orgDist, std::sin(orgAngle) * orgDist);
    float innerR = displayRadius * 0.25f;
    mInnerOrganelle.setRadius(innerR);
    mInnerOrganelle.setOrigin({innerR, innerR});
    mInnerOrganelle.setPosition(orgPos);
    window.draw(mInnerOrganelle);

    // Second organelle orbit (opposite side)
    sf::Vector2f orgPos2 = mPosition + sf::Vector2f(std::cos(orgAngle + MathUtils::PI) * orgDist,
                                                     std::sin(orgAngle + MathUtils::PI) * orgDist);
    mOrganelle.setRadius(innerR * 0.8f);
    mOrganelle.setOrigin({innerR * 0.8f, innerR * 0.8f});
    mOrganelle.setPosition(orgPos2);
    mOrganelle.setFillColor(sf::Color(0, 180, 220, 150));
    window.draw(mOrganelle);

    // Boost trail indicator - brighter glow when boosting
    if (mBoostTimer > 0.f) {
        sf::CircleShape boostGlow;
        float bgr = displayRadius * 2.5f;
        boostGlow.setRadius(bgr);
        boostGlow.setOrigin({bgr, bgr});
        boostGlow.setPosition(mPosition);
        boostGlow.setFillColor(sf::Color(0, 200, 255, 30));
        boostGlow.setPointCount(32);
        window.draw(boostGlow, sf::BlendAdd);
    }
}

void Player::takeDamage(float amount) {
    if (mInvincibilityTimer > 0.f) return;
    mHealth -= amount * mConfig.damageMult;
    mInvincibilityTimer = Constants::INVINCIBILITY_TIME;
    mTimeSinceDamage = 0.f;
    if (mHealth <= 0.f) {
        mHealth = 0.f;
        kill();
    }
}

void Player::heal(float amount) {
    mHealth = std::min(Constants::PLAYER_MAX_HEALTH, mHealth + amount);
}

void Player::grow(float nutritionValue) {
    mTargetRadius += nutritionValue * 0.5f;
}

void Player::addScore(int points) {
    mScore += points * getComboMultiplier();
}

int Player::getSizeLevel() const {
    if (mRadius >= 120.f) return 6;
    if (mRadius >= 90.f) return 5;
    if (mRadius >= 65.f) return 4;
    if (mRadius >= 45.f) return 3;
    if (mRadius >= 30.f) return 2;
    return 1;
}

float Player::getBoostCooldownRatio() const {
    if (mBoostCooldown <= 0.f) return 1.f;
    return 1.f - (mBoostCooldown / Constants::BOOST_COOLDOWN);
}

void Player::registerAbsorb() {
    mCellsAbsorbed++;
    mComboCount++;
    if (mComboCount > Constants::MAX_COMBO) mComboCount = Constants::MAX_COMBO;
    mComboTimer = Constants::COMBO_WINDOW;
}
