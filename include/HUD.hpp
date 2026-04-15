#pragma once
#include <SFML/Graphics.hpp>

class Player;

class HUD {
public:
    HUD(const sf::Font& font);

    void update(const Player& player, float dt);
    void render(sf::RenderWindow& window);

private:
    const sf::Font& mFont;

    sf::Text mScoreText;
    sf::Text mSizeLevelText;
    sf::Text mComboText;
    sf::Text mBoostText;

    sf::RectangleShape mHealthBarBg;
    sf::RectangleShape mHealthBarFill;

    sf::RectangleShape mBoostBarBg;
    sf::RectangleShape mBoostBarFill;

    float mComboDisplayTimer = 0.f;
    int mLastCombo = 0;
};
