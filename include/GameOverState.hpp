#pragma once
#include "GameState.hpp"
#include <vector>
#include <memory>

class GameOverState : public GameState {
public:
    GameOverState(Game& game, int score, float timeSurvived, int cellsAbsorbed, int sizeLevel);

    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void render(sf::RenderWindow& window) override;

private:
    struct GOButton {
        sf::RectangleShape shape;
        std::unique_ptr<sf::Text> text;
        bool hovered = false;
    };

    sf::RectangleShape mOverlay;
    std::unique_ptr<sf::Text> mGameOverText;
    std::unique_ptr<sf::Text> mScoreText;
    std::unique_ptr<sf::Text> mTimeText;
    std::unique_ptr<sf::Text> mCellsText;
    std::unique_ptr<sf::Text> mSizeLevelText;
    std::vector<GOButton> mButtons;
    const sf::Font& mFont;

    int mScore;
    float mTimeSurvived;
    int mCellsAbsorbed;
    int mSizeLevel;
    float mAnimTimer = 0.f;

    bool isMouseOver(const sf::RectangleShape& shape, sf::Vector2i mousePos);
};
