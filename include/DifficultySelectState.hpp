#pragma once
#include "GameState.hpp"
#include "DifficultyConfig.hpp"
#include <vector>
#include <memory>

class DifficultySelectState : public GameState {
public:
    DifficultySelectState(Game& game);

    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void render(sf::RenderWindow& window) override;

private:
    struct DifficultyButton {
        sf::CircleShape shape;
        std::unique_ptr<sf::Text> label;
        std::unique_ptr<sf::Text> description;
        Difficulty difficulty;
        bool hovered = false;
        float pulsePhase;
        sf::Color baseColor;
    };

    std::unique_ptr<sf::Text> mTitleText;
    std::unique_ptr<sf::Text> mBackText;
    std::vector<DifficultyButton> mButtons;
    const sf::Font& mFont;

    bool isMouseOverCircle(const sf::CircleShape& shape, sf::Vector2i mousePos);
};
