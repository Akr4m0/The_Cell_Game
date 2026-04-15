#pragma once
#include <SFML/Graphics.hpp>

struct Particle {
    sf::Vector2f position;
    sf::Vector2f velocity;
    sf::Color color;
    float lifetime;
    float maxLifetime;
    float radius;
    float startRadius;
    bool alive = true;

    void update(float dt) {
        if (!alive) return;
        position += velocity * dt;
        lifetime -= dt;
        if (lifetime <= 0.f) {
            alive = false;
            return;
        }
        float ratio = lifetime / maxLifetime;
        radius = startRadius * ratio;
        color.a = static_cast<std::uint8_t>(255 * ratio);
    }
};
