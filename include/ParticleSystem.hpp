#pragma once
#include "Particle.hpp"
#include "MathUtils.hpp"
#include "Constants.hpp"
#include <vector>

class ParticleSystem {
public:
    ParticleSystem();

    void emit(sf::Vector2f pos, sf::Color color, int count,
              float speed = 100.f, float lifetime = 1.f, float radius = 3.f);
    void emitBubble(sf::Vector2f pos, float worldRadius);
    void emitAbsorption(sf::Vector2f pos, sf::Color color);
    void emitDeath(sf::Vector2f pos, float entityRadius, sf::Color color);
    void emitBoostTrail(sf::Vector2f pos, sf::Color color);
    void emitDamage(sf::Vector2f pos);

    void update(float dt);
    void render(sf::RenderWindow& window);

private:
    std::vector<Particle> mParticles;
    sf::CircleShape mShape;
};
