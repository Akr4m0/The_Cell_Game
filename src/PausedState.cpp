#include "PausedState.hpp"
#include "Game.hpp"
#include "MenuState.hpp"
#include "PlayingState.hpp"
#include "Constants.hpp"

PausedState::PausedState(Game& game)
    : GameState(game)
    , mFont(game.getFonts().get(FontID::Main))
{
    mOverlay.setSize({static_cast<float>(Constants::WINDOW_WIDTH), static_cast<float>(Constants::WINDOW_HEIGHT)});
    mOverlay.setFillColor(sf::Color(0, 0, 0, 150));

    mPausedText = std::make_unique<sf::Text>(mFont, "PAUSED", 52);
    mPausedText->setFillColor(sf::Color(200, 255, 255));
    auto bounds = mPausedText->getLocalBounds();
    mPausedText->setOrigin({bounds.size.x / 2.f, bounds.size.y / 2.f});
    mPausedText->setPosition({Constants::WINDOW_WIDTH / 2.f, 200.f});

    std::vector<std::string> labels = {"Resume", "Restart", "Main Menu"};
    float buttonY = 320.f;
    for (auto& label : labels) {
        PauseButton btn;
        btn.shape.setSize({200.f, 50.f});
        btn.shape.setFillColor(sf::Color(20, 60, 80, 200));
        btn.shape.setOutlineThickness(2.f);
        btn.shape.setOutlineColor(sf::Color(0, 180, 200));
        btn.shape.setOrigin({100.f, 25.f});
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

void PausedState::handleEvent(const sf::Event& event) {
    if (auto* key = event.getIf<sf::Event::KeyPressed>()) {
        if (key->code == sf::Keyboard::Key::Escape || key->code == sf::Keyboard::Key::P) {
            mGame.getStateManager().popState();
            return;
        }
    }

    if (auto* mouseBtn = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (mouseBtn->button == sf::Mouse::Button::Left) {
            sf::Vector2i mousePos = mouseBtn->position;
            if (isMouseOver(mButtons[0].shape, mousePos)) {
                mGame.getStateManager().popState();
            } else if (isMouseOver(mButtons[1].shape, mousePos)) {
                mGame.getStateManager().clearAndPush(std::make_unique<PlayingState>(mGame));
            } else if (isMouseOver(mButtons[2].shape, mousePos)) {
                mGame.getStateManager().clearAndPush(std::make_unique<MenuState>(mGame));
            }
        }
    }
}

void PausedState::update(float dt) {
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

void PausedState::render(sf::RenderWindow& window) {
    window.setView(window.getDefaultView());
    window.draw(mOverlay);
    window.draw(*mPausedText);

    for (auto& btn : mButtons) {
        window.draw(btn.shape);
        window.draw(*btn.text);
    }
}

bool PausedState::isMouseOver(const sf::RectangleShape& shape, sf::Vector2i mousePos) {
    sf::FloatRect bounds = shape.getGlobalBounds();
    return bounds.contains(sf::Vector2f(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y)));
}
