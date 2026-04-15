#include "DifficultySelectState.hpp"
#include "Game.hpp"
#include "PlayingState.hpp"
#include "Constants.hpp"
#include "MathUtils.hpp"

DifficultySelectState::DifficultySelectState(Game& game)
    : GameState(game)
    , mFont(game.getFonts().get(FontID::Main))
{
    mTitleText = std::make_unique<sf::Text>(mFont, "Select Difficulty", 42);
    mTitleText->setFillColor(sf::Color(200, 255, 255));
    auto titleBounds = mTitleText->getLocalBounds();
    mTitleText->setOrigin({titleBounds.size.x / 2.f, titleBounds.size.y / 2.f});
    mTitleText->setPosition({Constants::WINDOW_WIDTH / 2.f, 100.f});

    mBackText = std::make_unique<sf::Text>(mFont, "Press ESC to go back", 16);
    mBackText->setFillColor(sf::Color(120, 150, 170));
    auto backBounds = mBackText->getLocalBounds();
    mBackText->setOrigin({backBounds.size.x / 2.f, backBounds.size.y / 2.f});
    mBackText->setPosition({Constants::WINDOW_WIDTH / 2.f, Constants::WINDOW_HEIGHT - 50.f});

    struct ButtonDef {
        std::string label;
        std::string desc;
        sf::Color color;
        Difficulty diff;
    };

    std::vector<ButtonDef> defs = {
        {"Easy", "More nutrients\nFewer enemies\nHealth regen", sf::Color(50, 200, 50), Difficulty::Easy},
        {"Medium", "Balanced\nChallenge", sf::Color(220, 200, 50), Difficulty::Medium},
        {"Hard", "Scarce resources\nVirus splitting\nBoss at 90s", sf::Color(220, 50, 50), Difficulty::Hard}
    };

    float spacing = Constants::WINDOW_WIDTH / 4.f;
    for (int i = 0; i < 3; i++) {
        DifficultyButton btn;
        float x = spacing * (i + 1);
        float y = Constants::WINDOW_HEIGHT / 2.f;

        btn.shape.setRadius(65.f);
        btn.shape.setOrigin({65.f, 65.f});
        btn.shape.setPosition({x, y});
        btn.shape.setFillColor(defs[i].color);
        btn.shape.setOutlineThickness(3.f);
        btn.shape.setOutlineColor(sf::Color(255, 255, 255, 100));
        btn.shape.setPointCount(32);
        btn.baseColor = defs[i].color;
        btn.difficulty = defs[i].diff;
        btn.pulsePhase = MathUtils::randomFloat(0.f, 6.28f);

        btn.label = std::make_unique<sf::Text>(mFont, defs[i].label, 26);
        btn.label->setFillColor(sf::Color::White);
        auto labelBounds = btn.label->getLocalBounds();
        btn.label->setOrigin({labelBounds.size.x / 2.f, labelBounds.size.y / 2.f});
        btn.label->setPosition({x, y - 5.f});

        btn.description = std::make_unique<sf::Text>(mFont, defs[i].desc, 14);
        btn.description->setFillColor(sf::Color(200, 200, 200, 180));
        auto descBounds = btn.description->getLocalBounds();
        btn.description->setOrigin({descBounds.size.x / 2.f, 0.f});
        btn.description->setPosition({x, y + 85.f});

        mButtons.push_back(std::move(btn));
    }
}

void DifficultySelectState::handleEvent(const sf::Event& event) {
    if (auto* key = event.getIf<sf::Event::KeyPressed>()) {
        if (key->code == sf::Keyboard::Key::Escape) {
            mGame.getStateManager().popState();
        }
    }

    if (auto* mouseBtn = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (mouseBtn->button == sf::Mouse::Button::Left) {
            for (auto& btn : mButtons) {
                if (isMouseOverCircle(btn.shape, mouseBtn->position)) {
                    mGame.setDifficulty(btn.difficulty);
                    mGame.getStateManager().clearAndPush(std::make_unique<PlayingState>(mGame));
                    return;
                }
            }
        }
    }
}

void DifficultySelectState::update(float dt) {
    sf::Vector2i mousePos = sf::Mouse::getPosition(mGame.getWindow());

    for (auto& btn : mButtons) {
        btn.hovered = isMouseOverCircle(btn.shape, mousePos);
        btn.pulsePhase += (btn.hovered ? 8.f : 3.f) * dt;

        float pulseScale = 1.f + std::sin(btn.pulsePhase) * (btn.hovered ? 0.1f : 0.04f);
        btn.shape.setScale({pulseScale, pulseScale});

        if (btn.hovered) {
            btn.shape.setOutlineColor(sf::Color(255, 255, 255, 220));
            btn.shape.setOutlineThickness(4.f);
        } else {
            btn.shape.setOutlineColor(sf::Color(255, 255, 255, 100));
            btn.shape.setOutlineThickness(3.f);
        }
    }
}

void DifficultySelectState::render(sf::RenderWindow& window) {
    window.setView(window.getDefaultView());

    sf::RectangleShape bg;
    bg.setSize({static_cast<float>(Constants::WINDOW_WIDTH), static_cast<float>(Constants::WINDOW_HEIGHT)});
    bg.setFillColor(sf::Color(5, 15, 25));
    window.draw(bg);

    window.draw(*mTitleText);

    for (auto& btn : mButtons) {
        if (btn.hovered) {
            float glowR = 65.f * 2.f;
            sf::CircleShape glow;
            glow.setRadius(glowR);
            glow.setOrigin({glowR, glowR});
            glow.setPosition(btn.shape.getPosition());
            sf::Color glowCol = btn.baseColor;
            glowCol.a = 30;
            glow.setFillColor(glowCol);
            glow.setPointCount(32);
            window.draw(glow, sf::BlendAdd);
        }

        window.draw(btn.shape);
        window.draw(*btn.label);
        window.draw(*btn.description);
    }

    window.draw(*mBackText);
}

bool DifficultySelectState::isMouseOverCircle(const sf::CircleShape& shape, sf::Vector2i mousePos) {
    sf::Vector2f center = shape.getPosition();
    float radius = shape.getRadius() * shape.getScale().x;
    sf::Vector2f mouse(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));
    return MathUtils::lengthSq(mouse - center) < radius * radius;
}
