#pragma once
#include <SFML/Graphics.hpp>
#include <memory>

class Game;

class GameState {
public:
    virtual ~GameState() = default;
    virtual void handleEvent(const sf::Event& event) = 0;
    virtual void update(float dt) = 0;
    virtual void render(sf::RenderWindow& window) = 0;

protected:
    GameState(Game& game) : mGame(game) {}
    Game& mGame;
};
