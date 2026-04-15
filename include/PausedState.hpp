#pragma once
#include "GameState.hpp"
#include <vector>
#include <memory>

class PausedState : public GameState {
public:
    PausedState(Game& game);

    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void render(sf::RenderWindow& window) override;

private:
    struct PauseButton {
        sf::RectangleShape shape;
        std::unique_ptr<sf::Text> text;
        bool hovered = false;
    };

    sf::RectangleShape mOverlay;
    std::unique_ptr<sf::Text> mPausedText;
    std::vector<PauseButton> mButtons;
    const sf::Font& mFont;

    bool isMouseOver(const sf::RectangleShape& shape, sf::Vector2i mousePos);
};
