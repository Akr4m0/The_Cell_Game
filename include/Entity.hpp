#pragma once
#include <SFML/Graphics.hpp>
#include "MathUtils.hpp"
#include "Constants.hpp"

class Entity {
public:
    Entity(sf::Vector2f pos, float radius, sf::Color color);
    virtual ~Entity() = default;

    virtual void update(float dt);
    virtual void render(sf::RenderWindow& window);

    sf::Vector2f getPosition() const { return mPosition; }
    void setPosition(sf::Vector2f pos) { mPosition = pos; }
    sf::Vector2f getVelocity() const { return mVelocity; }
    void setVelocity(sf::Vector2f vel) { mVelocity = vel; }
    float getRadius() const { return mRadius; }
    float getDisplayRadius() const { return mRadius * mPulseScale; }
    bool isAlive() const { return mAlive; }
    void kill() { mAlive = false; }
    sf::Color getColor() const { return mColor; }

protected:
    sf::Vector2f mPosition;
    sf::Vector2f mVelocity{0.f, 0.f};
    float mRadius;
    float mRotation = 0.f;
    float mPulsePhase;
    float mPulseScale = 1.f;
    sf::Color mColor;
    bool mAlive = true;

    sf::CircleShape mShape;
    sf::CircleShape mGlowShape;
    sf::CircleShape mOrganelle;

    void updatePulse(float dt);
    void renderGlow(sf::RenderWindow& window);
};
