#pragma once
#include "GameState.hpp"
#include "ParticleSystem.hpp"
#include <vector>
#include <memory>

class MenuState : public GameState {
public:
    MenuState(Game& game);

    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void render(sf::RenderWindow& window) override;

private:
    struct MenuButton {
        sf::RectangleShape shape;
        std::unique_ptr<sf::Text> text;
        bool hovered = false;
    };

    struct FloatingCell {
        sf::Vector2f position;
        sf::Vector2f velocity;
        float radius;
        sf::Color color;
        float pulsePhase;
        float rotation;
    };

    std::unique_ptr<sf::Text> mTitleText;
    float mTitlePulse = 0.f;
    std::vector<MenuButton> mButtons;
    std::vector<FloatingCell> mFloatingCells;
    sf::CircleShape mCellShape;
    const sf::Font& mFont;

    void initFloatingCells();
    bool isMouseOver(const sf::RectangleShape& shape, sf::Vector2i mousePos);
};
