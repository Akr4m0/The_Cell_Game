#pragma once
#include <SFML/Graphics.hpp>
#include "StateManager.hpp"
#include "ResourceManager.hpp"
#include "DifficultyConfig.hpp"

class Game {
public:
    Game();
    void run();

    sf::RenderWindow& getWindow() { return mWindow; }
    StateManager& getStateManager() { return mStateManager; }
    ResourceManager<sf::Font, FontID>& getFonts() { return mFonts; }
    ResourceManager<sf::Texture, TextureID>& getTextures() { return mTextures; }

    void setDifficulty(Difficulty d) { mDifficulty = d; }
    Difficulty getDifficulty() const { return mDifficulty; }

private:
    void processEvents();
    void update(float dt);
    void render();
    void loadResources();

    sf::RenderWindow mWindow;
    StateManager mStateManager;
    ResourceManager<sf::Font, FontID> mFonts;
    ResourceManager<sf::Texture, TextureID> mTextures;
    Difficulty mDifficulty = Difficulty::Medium;
};
