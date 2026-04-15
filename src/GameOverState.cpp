#include "GameOverState.hpp"
#include "Game.hpp"
#include "MenuState.hpp"
#include "PlayingState.hpp"
#include "Constants.hpp"

GameOverState::GameOverState(Game& game, int score, float timeSurvived, int cellsAbsorbed, int sizeLevel)
    : GameState(game)
    , mFont(game.getFonts().get(FontID::Main))
    , mScore(score)
    , mTimeSurvived(timeSurvived)
    , mCellsAbsorbed(cellsAbsorbed)
    , mSizeLevel(sizeLevel)
{
    mOverlay.setSize({static_cast<float>(Constants::WINDOW_WIDTH), static_cast<float>(Constants::WINDOW_HEIGHT)});
    mOverlay.setFillColor(sf::Color(10, 0, 0, 200));

    mGameOverText = std::make_unique<sf::Text>(mFont, "GAME OVER", 56);
    mGameOverText->setFillColor(sf::Color(255, 80, 80));
    auto goBounds = mGameOverText->getLocalBounds();
    mGameOverText->setOrigin({goBounds.size.x / 2.f, goBounds.size.y / 2.f});
    mGameOverText->setPosition({Constants::WINDOW_WIDTH / 2.f, 120.f});

    mScoreText = std::make_unique<sf::Text>(mFont, "Score: " + std::to_string(score), 28);
    mScoreText->setFillColor(sf::Color(200, 255, 200));
    auto scoreBounds = mScoreText->getLocalBounds();
    mScoreText->setOrigin({scoreBounds.size.x / 2.f, scoreBounds.size.y / 2.f});
    mScoreText->setPosition({Constants::WINDOW_WIDTH / 2.f, 220.f});

    int minutes = static_cast<int>(timeSurvived) / 60;
    int seconds = static_cast<int>(timeSurvived) % 60;
    mTimeText = std::make_unique<sf::Text>(mFont, "Time: " + std::to_string(minutes) + ":" + (seconds < 10 ? "0" : "") + std::to_string(seconds), 22);
    mTimeText->setFillColor(sf::Color(180, 200, 255));
    auto timeBounds = mTimeText->getLocalBounds();
    mTimeText->setOrigin({timeBounds.size.x / 2.f, timeBounds.size.y / 2.f});
    mTimeText->setPosition({Constants::WINDOW_WIDTH / 2.f, 270.f});

    mCellsText = std::make_unique<sf::Text>(mFont, "Cells Absorbed: " + std::to_string(cellsAbsorbed), 22);
    mCellsText->setFillColor(sf::Color(180, 255, 180));
    auto cellsBounds = mCellsText->getLocalBounds();
    mCellsText->setOrigin({cellsBounds.size.x / 2.f, cellsBounds.size.y / 2.f});
    mCellsText->setPosition({Constants::WINDOW_WIDTH / 2.f, 310.f});

    mSizeLevelText = std::make_unique<sf::Text>(mFont, "Final Size: Level " + std::to_string(sizeLevel), 22);
    mSizeLevelText->setFillColor(sf::Color(255, 200, 150));
    auto sizeBounds = mSizeLevelText->getLocalBounds();
    mSizeLevelText->setOrigin({sizeBounds.size.x / 2.f, sizeBounds.size.y / 2.f});
    mSizeLevelText->setPosition({Constants::WINDOW_WIDTH / 2.f, 350.f});

    std::vector<std::string> labels = {"Try Again", "Main Menu"};
    float buttonY = 450.f;
    for (auto& label : labels) {
        GOButton btn;
        btn.shape.setSize({220.f, 50.f});
        btn.shape.setFillColor(sf::Color(20, 60, 80, 200));
        btn.shape.setOutlineThickness(2.f);
        btn.shape.setOutlineColor(sf::Color(0, 180, 200));
        btn.shape.setOrigin({110.f, 25.f});
        btn.shape.setPosition({Constants::WINDOW_WIDTH / 2.f, buttonY});

        btn.text = std::make_unique<sf::Text>(mFont, label, 24);
        btn.text->setFillColor(sf::Color(200, 255, 255));
        auto textBounds = btn.text->getLocalBounds();
        btn.text->setOrigin({textBounds.size.x / 2.f, textBounds.size.y / 2.f});
        btn.text->setPosition({Constants::WINDOW_WIDTH / 2.f, buttonY - 3.f});

        mButtons.push_back(std::move(btn));
        buttonY += 70.f;
    }
}

void GameOverState::handleEvent(const sf::Event& event) {
    if (auto* mouseBtn = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (mouseBtn->button == sf::Mouse::Button::Left) {
            sf::Vector2i mousePos = mouseBtn->position;
            if (isMouseOver(mButtons[0].shape, mousePos)) {
                mGame.getStateManager().clearAndPush(std::make_unique<PlayingState>(mGame));
            } else if (isMouseOver(mButtons[1].shape, mousePos)) {
                mGame.getStateManager().clearAndPush(std::make_unique<MenuState>(mGame));
            }
        }
    }

    if (auto* key = event.getIf<sf::Event::KeyPressed>()) {
        if (key->code == sf::Keyboard::Key::Enter) {
            mGame.getStateManager().clearAndPush(std::make_unique<PlayingState>(mGame));
        } else if (key->code == sf::Keyboard::Key::Escape) {
            mGame.getStateManager().clearAndPush(std::make_unique<MenuState>(mGame));
        }
    }
}

void GameOverState::update(float dt) {
    mAnimTimer += dt;

    float scale = 1.f + std::sin(mAnimTimer * 2.f) * 0.03f;
    mGameOverText->setScale({scale, scale});

    sf::Vector2i mousePos = sf::Mouse::getPosition(mGame.getWindow());
    for (auto& btn : mButtons) {
        btn.hovered = isMouseOver(btn.shape, mousePos);
        if (btn.hovered) {
            btn.shape.setFillColor(sf::Color(30, 90, 120, 220));
            btn.shape.setOutlineColor(sf::Color(0, 255, 255));
        } else {
            btn.shape.setFillColor(sf::Color(20, 60, 80, 200));
            btn.shape.setOutlineColor(sf::Color(0, 180, 200));
        }
    }
}

void GameOverState::render(sf::RenderWindow& window) {
    window.setView(window.getDefaultView());
    window.draw(mOverlay);
    window.draw(*mGameOverText);
    window.draw(*mScoreText);
    window.draw(*mTimeText);
    window.draw(*mCellsText);
    window.draw(*mSizeLevelText);

    for (auto& btn : mButtons) {
        window.draw(btn.shape);
        window.draw(*btn.text);
    }
}

bool GameOverState::isMouseOver(const sf::RectangleShape& shape, sf::Vector2i mousePos) {
    sf::FloatRect bounds = shape.getGlobalBounds();
    return bounds.contains(sf::Vector2f(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y)));
}
