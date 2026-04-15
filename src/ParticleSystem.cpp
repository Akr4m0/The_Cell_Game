#include "ParticleSystem.hpp"

ParticleSystem::ParticleSystem() {
    mParticles.reserve(Constants::MAX_PARTICLES);
    mShape.setPointCount(8);
}

void ParticleSystem::emit(sf::Vector2f pos, sf::Color color, int count,
                          float speed, float lifetime, float radius) {
    for (int i = 0; i < count; i++) {
        if (static_cast<int>(mParticles.size()) >= Constants::MAX_PARTICLES) {
            // Find a dead particle to reuse
            bool found = false;
            for (auto& p : mParticles) {
                if (!p.alive) {
                    p.position = pos;
                    p.velocity = MathUtils::randomDirection() * MathUtils::randomFloat(speed * 0.3f, speed);
                    p.color = color;
                    p.lifetime = lifetime * MathUtils::randomFloat(0.5f, 1.f);
                    p.maxLifetime = p.lifetime;
                    p.radius = radius * MathUtils::randomFloat(0.5f, 1.5f);
                    p.startRadius = p.radius;
                    p.alive = true;
                    found = true;
                    break;
                }
            }
            if (!found) return;
        } else {
            Particle p;
            p.position = pos;
            p.velocity = MathUtils::randomDirection() * MathUtils::randomFloat(speed * 0.3f, speed);
            p.color = color;
            p.lifetime = lifetime * MathUtils::randomFloat(0.5f, 1.f);
            p.maxLifetime = p.lifetime;
            p.radius = radius * MathUtils::randomFloat(0.5f, 1.5f);
            p.startRadius = p.radius;
            p.alive = true;
            mParticles.push_back(p);
        }
    }
}

void ParticleSystem::emitBubble(sf::Vector2f pos, float worldRadius) {
    sf::Vector2f bubblePos = MathUtils::randomPositionInCircle(pos, worldRadius);
    emit(bubblePos, sf::Color(150, 200, 255, 80), 1, 15.f, 4.f, 2.f);
}

void ParticleSystem::emitAbsorption(sf::Vector2f pos, sf::Color color) {
    emit(pos, color, 12, 80.f, 0.6f, 3.f);
}

void ParticleSystem::emitDeath(sf::Vector2f pos, float entityRadius, sf::Color color) {
    emit(pos, color, 30, 150.f, 1.2f, entityRadius * 0.15f);
    // Secondary burst
    sf::Color white(255, 255, 255, 200);
    emit(pos, white, 15, 200.f, 0.8f, 2.f);
}

void ParticleSystem::emitBoostTrail(sf::Vector2f pos, sf::Color color) {
    emit(pos, color, 2, 30.f, 0.4f, 4.f);
}

void ParticleSystem::emitDamage(sf::Vector2f pos) {
    emit(pos, sf::Color(255, 50, 50), 8, 120.f, 0.5f, 3.f);
}

void ParticleSystem::update(float dt) {
    for (auto& p : mParticles) {
        p.update(dt);
    }
}

void ParticleSystem::render(sf::RenderWindow& window) {
    for (auto& p : mParticles) {
        if (!p.alive) continue;
        mShape.setRadius(p.radius);
        mShape.setOrigin({p.radius, p.radius});
        mShape.setPosition(p.position);
        mShape.setFillColor(p.color);
        window.draw(mShape, sf::BlendAdd);
    }
}
