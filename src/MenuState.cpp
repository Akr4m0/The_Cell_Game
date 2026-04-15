#include "MenuState.hpp"
#include "Game.hpp"
#include "DifficultySelectState.hpp"

MenuState::MenuState(Game& game)
    : GameState(game)
    , mFont(game.getFonts().get(FontID::Main))
{
    mTitleText = std::make_unique<sf::Text>(mFont, "Cell Survival", 64);
    mTitleText->setFillColor(sf::Color(0, 255, 200));
    auto titleBounds = mTitleText->getLocalBounds();
    mTitleText->setOrigin({titleBounds.size.x / 2.f, titleBounds.size.y / 2.f});
    mTitleText->setPosition({Constants::WINDOW_WIDTH / 2.f, 180.f});

    std::vector<std::string> labels = {"Play", "Quit"};
    float buttonY = 350.f;
    for (auto& label : labels) {
        MenuButton btn;
        btn.shape.setSize({220.f, 55.f});
        btn.shape.setFillColor(sf::Color(20, 60, 80, 200));
        btn.shape.setOutlineThickness(2.f);
        btn.shape.setOutlineColor(sf::Color(0, 180, 200));
        btn.shape.setOrigin({110.f, 27.5f});
        btn.shape.setPosition({Constants::WINDOW_WIDTH / 2.f, buttonY});

        btn.text = std::make_unique<sf::Text>(mFont, label, 28);
        btn.text->setFillColor(sf::Color(200, 255, 255));
        auto textBounds = btn.text->getLocalBounds();
        btn.text->setOrigin({textBounds.size.x / 2.f, textBounds.size.y / 2.f});
        btn.text->setPosition({Constants::WINDOW_WIDTH / 2.f, buttonY - 3.f});

        mButtons.push_back(std::move(btn));
        buttonY += 80.f;
    }

    initFloatingCells();
}

void MenuState::handleEvent(const sf::Event& event) {
    if (auto* mouseBtn = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (mouseBtn->button == sf::Mouse::Button::Left) {
            sf::Vector2i mousePos = mouseBtn->position;
            if (isMouseOver(mButtons[0].shape, mousePos)) {
                mGame.getStateManager().pushState(std::make_unique<DifficultySelectState>(mGame));
            } else if (isMouseOver(mButtons[1].shape, mousePos)) {
                mGame.getWindow().close();
            }
        }
    }
}

void MenuState::update(float dt) {
    mTitlePulse += dt * 2.f;
    float scale = 1.f + std::sin(mTitlePulse) * 0.05f;
    mTitleText->setScale({scale, scale});

    for (auto& cell : mFloatingCells) {
        cell.position += cell.velocity * dt;
        cell.pulsePhase += 3.f * dt;
        cell.rotation += 30.f * dt;

        if (cell.position.x < -50.f) cell.position.x = Constants::WINDOW_WIDTH + 50.f;
        if (cell.position.x > Constants::WINDOW_WIDTH + 50.f) cell.position.x = -50.f;
        if (cell.position.y < -50.f) cell.position.y = Constants::WINDOW_HEIGHT + 50.f;
        if (cell.position.y > Constants::WINDOW_HEIGHT + 50.f) cell.position.y = -50.f;
    }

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

void MenuState::render(sf::RenderWindow& window) {
    window.setView(window.getDefaultView());

    sf::RectangleShape bg;
    bg.setSize({static_cast<float>(Constants::WINDOW_WIDTH), static_cast<float>(Constants::WINDOW_HEIGHT)});
    bg.setFillColor(sf::Color(5, 15, 25));
    window.draw(bg);

    for (auto& cell : mFloatingCells) {
        float r = cell.radius * (1.f + std::sin(cell.pulsePhase) * 0.1f);

        float glowR = r * 2.f;
        mCellShape.setRadius(glowR);
        mCellShape.setOrigin({glowR, glowR});
        mCellShape.setPosition(cell.position);
        sf::Color glowCol = cell.color;
        glowCol.a = 20;
        mCellShape.setFillColor(glowCol);
        mCellShape.setPointCount(24);
        window.draw(mCellShape, sf::BlendAdd);

        mCellShape.setRadius(r);
        mCellShape.setOrigin({r, r});
        mCellShape.setPosition(cell.position);
        mCellShape.setFillColor(cell.color);
        window.draw(mCellShape);
    }

    window.draw(*mTitleText);

    sf::Text subtitle(mFont, "A Microscopic Adventure", 20);
    subtitle.setFillColor(sf::Color(100, 180, 200, 180));
    auto subBounds = subtitle.getLocalBounds();
    subtitle.setOrigin({subBounds.size.x / 2.f, subBounds.size.y / 2.f});
    subtitle.setPosition({Constants::WINDOW_WIDTH / 2.f, 240.f});
    window.draw(subtitle);

    for (auto& btn : mButtons) {
        window.draw(btn.shape);
        window.draw(*btn.text);
    }
}

void MenuState::initFloatingCells() {
    sf::Color colors[] = {
        sf::Color(0, 200, 255, 80),
        sf::Color(100, 255, 100, 60),
        sf::Color(255, 100, 100, 50),
        sf::Color(200, 50, 200, 60),
        sf::Color(255, 255, 50, 50)
    };

    for (int i = 0; i < 15; i++) {
        FloatingCell cell;
        cell.position = {MathUtils::randomFloat(0.f, static_cast<float>(Constants::WINDOW_WIDTH)),
                         MathUtils::randomFloat(0.f, static_cast<float>(Constants::WINDOW_HEIGHT))};
        cell.velocity = MathUtils::randomDirection() * MathUtils::randomFloat(10.f, 40.f);
        cell.radius = MathUtils::randomFloat(8.f, 25.f);
        cell.color = colors[i % 5];
        cell.pulsePhase = MathUtils::randomFloat(0.f, 6.28f);
        cell.rotation = MathUtils::randomFloat(0.f, 360.f);
        mFloatingCells.push_back(cell);
    }
}

bool MenuState::isMouseOver(const sf::RectangleShape& shape, sf::Vector2i mousePos) {
    sf::FloatRect bounds = shape.getGlobalBounds();
    return bounds.contains(sf::Vector2f(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y)));
}
