#include "Background.hpp"

Background::Background(float worldRadius) : mWorldRadius(worldRadius) {
    // Generate dots for 3 parallax layers
    int dotsPerLayer[] = {80, 50, 30};
    float layers[] = {0.2f, 0.5f, 0.8f};
    sf::Color colors[] = {
        sf::Color(30, 60, 80, 40),
        sf::Color(40, 80, 100, 60),
        sf::Color(50, 100, 120, 80)
    };

    for (int layer = 0; layer < 3; layer++) {
        for (int i = 0; i < dotsPerLayer[layer]; i++) {
            BackgroundDot dot;
            dot.position = MathUtils::randomPositionInCircle({0.f, 0.f}, worldRadius * 1.2f);
            dot.radius = MathUtils::randomFloat(1.f, 4.f - layer);
            dot.color = colors[layer];
            dot.layer = layers[layer];
            mDots.push_back(dot);
        }
    }

    mDotShape.setPointCount(8);

    // World boundary circle
    mBoundaryShape.setRadius(worldRadius);
    mBoundaryShape.setOrigin({worldRadius, worldRadius});
    mBoundaryShape.setPosition({0.f, 0.f});
    mBoundaryShape.setFillColor(sf::Color::Transparent);
    mBoundaryShape.setOutlineThickness(3.f);
    mBoundaryShape.setOutlineColor(sf::Color(50, 100, 150, 100));
    mBoundaryShape.setPointCount(64);
}

void Background::update(float dt) {
    // Background is mostly static; dots could slowly drift
    (void)dt;
}

void Background::render(sf::RenderWindow& window, sf::Vector2f cameraCenter) {
    // Dark background fill (the view handles clearing)

    // Draw parallax dots
    for (auto& dot : mDots) {
        // Parallax offset: position relative to camera, scaled by layer factor
        sf::Vector2f parallaxPos = dot.position - cameraCenter * (1.f - dot.layer);

        mDotShape.setRadius(dot.radius);
        mDotShape.setOrigin({dot.radius, dot.radius});
        mDotShape.setPosition(parallaxPos + cameraCenter);
        mDotShape.setFillColor(dot.color);
        window.draw(mDotShape);
    }

    // Draw world boundary
    window.draw(mBoundaryShape);
}
