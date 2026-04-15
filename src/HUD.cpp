#include "HUD.hpp"
#include "Player.hpp"
#include "Constants.hpp"

HUD::HUD(const sf::Font& font)
    : mFont(font)
    , mScoreText(font, "", 24)
    , mSizeLevelText(font, "", 18)
    , mComboText(font, "", 28)
    , mBoostText(font, "", 16)
{
    mScoreText.setFillColor(sf::Color(200, 255, 200));
    mSizeLevelText.setFillColor(sf::Color(180, 220, 255));
    mComboText.setFillColor(sf::Color(255, 255, 100));
    mBoostText.setFillColor(sf::Color(100, 200, 255));

    // Health bar background
    mHealthBarBg.setSize({200.f, 16.f});
    mHealthBarBg.setFillColor(sf::Color(60, 60, 60, 180));
    mHealthBarBg.setOutlineThickness(1.f);
    mHealthBarBg.setOutlineColor(sf::Color(100, 100, 100));

    // Health bar fill
    mHealthBarFill.setSize({200.f, 16.f});
    mHealthBarFill.setFillColor(sf::Color(50, 200, 50));

    // Boost bar
    mBoostBarBg.setSize({120.f, 8.f});
    mBoostBarBg.setFillColor(sf::Color(40, 40, 40, 150));
    mBoostBarBg.setOutlineThickness(1.f);
    mBoostBarBg.setOutlineColor(sf::Color(80, 80, 80));

    mBoostBarFill.setSize({120.f, 8.f});
    mBoostBarFill.setFillColor(sf::Color(50, 150, 255));
}

void HUD::update(const Player& player, float dt) {
    mScoreText.setString("Score: " + std::to_string(player.getScore()));
    mSizeLevelText.setString("Size: Lv." + std::to_string(player.getSizeLevel()));

    // Combo
    int combo = player.getComboMultiplier();
    if (combo > 1) {
        mComboText.setString("x" + std::to_string(combo) + " COMBO!");
        mComboDisplayTimer = 0.5f;
        mLastCombo = combo;
    }
    if (mComboDisplayTimer > 0.f) {
        mComboDisplayTimer -= dt;
    }

    // Health bar color gradient (green -> yellow -> red)
    float healthRatio = player.getHealth() / player.getMaxHealth();
    uint8_t r = static_cast<uint8_t>(255 * (1.f - healthRatio));
    uint8_t g = static_cast<uint8_t>(255 * healthRatio);
    mHealthBarFill.setFillColor(sf::Color(r, g, 50));
    mHealthBarFill.setSize({200.f * healthRatio, 16.f});

    // Boost bar
    float boostRatio = player.getBoostCooldownRatio();
    mBoostBarFill.setSize({120.f * boostRatio, 8.f});
    if (boostRatio >= 1.f)
        mBoostBarFill.setFillColor(sf::Color(50, 200, 255));
    else
        mBoostBarFill.setFillColor(sf::Color(50, 100, 150));
}

void HUD::render(sf::RenderWindow& window) {
    // Switch to default view for HUD
    sf::View hudView = window.getDefaultView();
    sf::View gameView = window.getView();
    window.setView(hudView);

    // Score - top left
    mScoreText.setPosition({15.f, 10.f});
    window.draw(mScoreText);

    // Size level - below score
    mSizeLevelText.setPosition({15.f, 40.f});
    window.draw(mSizeLevelText);

    // Health bar - top left, below size
    mHealthBarBg.setPosition({15.f, 65.f});
    mHealthBarFill.setPosition({15.f, 65.f});
    window.draw(mHealthBarBg);
    window.draw(mHealthBarFill);

    // Boost bar - below health bar
    mBoostBarBg.setPosition({15.f, 88.f});
    mBoostBarFill.setPosition({15.f, 88.f});
    window.draw(mBoostBarBg);
    window.draw(mBoostBarFill);
    mBoostText.setString("Boost");
    mBoostText.setPosition({140.f, 83.f});
    window.draw(mBoostText);

    // Combo display - center top
    if (mComboDisplayTimer > 0.f && mLastCombo > 1) {
        mComboText.setString("x" + std::to_string(mLastCombo) + " COMBO!");
        float scale = 1.f + mComboDisplayTimer * 0.5f;
        mComboText.setScale({scale, scale});
        auto bounds = mComboText.getLocalBounds();
        mComboText.setPosition({
            static_cast<float>(Constants::WINDOW_WIDTH) / 2.f - bounds.size.x * scale / 2.f,
            80.f
        });
        sf::Color comboColor(255, 255, 100, static_cast<uint8_t>(255 * std::min(1.f, mComboDisplayTimer * 2.f)));
        mComboText.setFillColor(comboColor);
        window.draw(mComboText);
        mComboText.setScale({1.f, 1.f});
    }

    // Restore game view
    window.setView(gameView);
}
