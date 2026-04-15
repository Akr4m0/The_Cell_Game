#include "Game.hpp"
#include "MenuState.hpp"
#include "Constants.hpp"
#include <filesystem>

Game::Game() {
    mWindow.create(sf::VideoMode({Constants::WINDOW_WIDTH, Constants::WINDOW_HEIGHT}), "Cell Survival");
    mWindow.setFramerateLimit(60);

    loadResources();

    mStateManager.pushState(std::make_unique<MenuState>(*this));
    mStateManager.applyPending();
}

void Game::run() {
    sf::Clock clock;
    float accumulator = 0.f;

    while (mWindow.isOpen()) {
        float frameTime = clock.restart().asSeconds();
        if (frameTime > 0.1f) frameTime = 0.1f; // Cap frame time

        processEvents();

        accumulator += frameTime;
        while (accumulator >= Constants::FIXED_TIMESTEP) {
            update(Constants::FIXED_TIMESTEP);
            accumulator -= Constants::FIXED_TIMESTEP;
        }

        render();
    }
}

void Game::processEvents() {
    while (const auto event = mWindow.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            mWindow.close();
            return;
        }

        if (auto* state = mStateManager.currentState()) {
            state->handleEvent(*event);
        }
    }
}

void Game::update(float dt) {
    mStateManager.applyPending();
    if (auto* state = mStateManager.currentState()) {
        state->update(dt);
    }
}

void Game::render() {
    mWindow.clear(sf::Color(5, 10, 20));

    if (auto* state = mStateManager.currentState()) {
        state->render(mWindow);
    }

    mWindow.display();
}

void Game::loadResources() {
    // Find the assets directory - check both relative to executable and project root
    std::filesystem::path assetsDir;
    if (std::filesystem::exists("assets/fonts")) {
        assetsDir = "assets";
    } else if (std::filesystem::exists("../assets/fonts")) {
        assetsDir = "../assets";
    } else {
        assetsDir = "assets";
    }

    // We need a font - use system font as fallback
    std::filesystem::path fontPath = assetsDir / "fonts" / "main.otf";
    if (!std::filesystem::exists(fontPath)) {
        // Try system fonts
        std::vector<std::string> systemFonts = {
            "/System/Library/Fonts/Helvetica.ttc",
            "/System/Library/Fonts/SFNSMono.ttf",
            "/Library/Fonts/Arial.ttf",
            "/System/Library/Fonts/Supplemental/Arial.ttf",
            "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"
        };
        for (auto& sf : systemFonts) {
            if (std::filesystem::exists(sf)) {
                fontPath = sf;
                break;
            }
        }
    }

    mFonts.load(FontID::Main, fontPath);
}
