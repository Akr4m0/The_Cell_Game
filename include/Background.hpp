#pragma once
#include <SFML/Graphics.hpp>
#include "MathUtils.hpp"
#include <vector>

class Background {
public:
    Background(float worldRadius);

    void update(float dt);
    void render(sf::RenderWindow& window, sf::Vector2f cameraCenter);

private:
    struct BackgroundDot {
        sf::Vector2f position;
        float radius;
        sf::Color color;
        float layer; // 0.2, 0.5, 0.8
    };

    std::vector<BackgroundDot> mDots;
    float mWorldRadius;
    sf::CircleShape mDotShape;
    sf::CircleShape mBoundaryShape;
};
