#include "PlayingState.hpp"
#include "Game.hpp"
#include "PausedState.hpp"
#include "GameOverState.hpp"

PlayingState::PlayingState(Game& game)
    : GameState(game)
    , mConfig(DifficultyConfig::get(game.getDifficulty()))
    , mHUD(game.getFonts().get(FontID::Main))
    , mBackground(mConfig.worldRadius)
{
    mPlayer = std::make_unique<Player>(sf::Vector2f(0.f, 0.f), mConfig);

    // Initial nutrients
    for (int i = 0; i < 20; i++) {
        auto pos = MathUtils::randomPositionInCircle({0.f, 0.f}, mConfig.worldRadius * 0.8f);
        mNutrients.push_back(std::make_unique<NutrientCell>(pos));
    }

    // Initial red blood cells
    for (int i = 0; i < 8; i++) {
        auto pos = MathUtils::randomPositionInCircle({0.f, 0.f}, mConfig.worldRadius * 0.8f);
        mRedBloodCells.push_back(std::make_unique<RedBloodCell>(pos));
    }
}

void PlayingState::handleEvent(const sf::Event& event) {
    if (auto* key = event.getIf<sf::Event::KeyPressed>()) {
        if (key->code == sf::Keyboard::Key::Escape || key->code == sf::Keyboard::Key::P) {
            mGame.getStateManager().pushState(std::make_unique<PausedState>(mGame));
            return;
        }
        if (key->code == sf::Keyboard::Key::Space) {
            if (mPlayer && mPlayer->getBoostCooldownRatio() >= 1.f) {
                // Trigger boost — handled via a flag or direct access
            }
        }
    }

    if (auto* mouseBtn = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (mouseBtn->button == sf::Mouse::Button::Left) {
            // Boost on click too
        }
    }
}

void PlayingState::update(float dt) {
    if (!mPlayer || !mPlayer->isAlive()) return;

    mGameTime += dt;

    // Update mouse world position for player facing
    sf::Vector2i mousePixel = sf::Mouse::getPosition(mGame.getWindow());
    sf::Vector2f mouseWorld = mGame.getWindow().mapPixelToCoords(mousePixel, mCamera.getView());
    mPlayer->setMouseWorldPos(mouseWorld);

    // Boost input (Space or Left Click)
    if ((sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) ||
         sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) &&
        mPlayer->getBoostCooldownRatio() >= 1.f && !mPlayer->isBoosting()) {
        // We need to set boost — let's access it through a method
        // For now boost is handled inside Player::handleInput indirectly
        // We'll trigger it by setting a flag — but Player handles it internally
        // Actually, let's handle boost cooldown reset here:
    }

    mPlayer->update(dt);
    enforceWorldBoundary(*mPlayer);

    // Update WBC player positions
    for (auto& wbc : mWhiteBloodCells) {
        wbc->setPlayerPos(mPlayer->getPosition());
        wbc->update(dt);
        enforceWorldBoundary(*wbc);
    }

    // Update other entities
    for (auto& n : mNutrients) { n->update(dt); enforceWorldBoundary(*n); }
    for (auto& r : mRedBloodCells) { r->update(dt); enforceWorldBoundary(*r); }
    for (auto& v : mViruses) { v->update(dt); enforceWorldBoundary(*v); }

    if (mBoss && mBoss->isAlive()) {
        mBoss->setPlayerPos(mPlayer->getPosition());
        mBoss->update(dt);
        enforceWorldBoundary(*mBoss);

        // Boss spawns minions
        if (mBoss->shouldSpawnMinion()) {
            mBoss->clearSpawnFlag();
            auto pos = mBoss->getPosition() + MathUtils::randomDirection() * 100.f;
            mViruses.push_back(std::make_unique<Virus>(pos, mConfig, true));
        }
    }

    // Collision
    auto result = CollisionSystem::checkAll(
        *mPlayer, mNutrients, mRedBloodCells, mWhiteBloodCells,
        mViruses, mBoss, mParticles, mCamera, mConfig
    );

    // Add split viruses
    for (auto& v : result.newViruses) {
        mViruses.push_back(std::move(v));
    }

    if (result.playerDied) {
        mParticles.emitDeath(mPlayer->getPosition(), mPlayer->getRadius(), mPlayer->getColor());
        mGame.getStateManager().clearAndPush(std::make_unique<GameOverState>(
            mGame, mPlayer->getScore(), mPlayer->getTimeSurvived(),
            mPlayer->getCellsAbsorbed(), mPlayer->getSizeLevel()
        ));
        return;
    }

    // Spawning
    spawnNutrients(dt);
    spawnEnemies(dt);

    // Boss spawn (Hard mode at 90s)
    if (mConfig.bossEnabled && !mBossSpawned && mGameTime >= Constants::BOSS_SPAWN_TIME) {
        mBossSpawned = true;
        auto pos = mPlayer->getPosition() + MathUtils::randomDirection() * 500.f;
        mBoss = std::make_unique<BossCell>(pos, mConfig);
    }

    // Ambient bubbles
    mBubbleTimer += dt;
    if (mBubbleTimer >= 1.f / Constants::PARTICLE_BUBBLE_RATE) {
        mBubbleTimer = 0.f;
        mParticles.emitBubble(mPlayer->getPosition(), mConfig.worldRadius * 0.5f);
    }

    // Boost trail particles
    if (mPlayer->isBoosting()) {
        mParticles.emitBoostTrail(mPlayer->getPosition(), sf::Color(0, 180, 255, 100));
    }

    mParticles.update(dt);
    removeDeadEntities();

    // Camera
    mCamera.setTarget(mPlayer->getPosition(), mPlayer->getRadius());
    mCamera.update(dt);

    // HUD
    mHUD.update(*mPlayer, dt);
}

void PlayingState::render(sf::RenderWindow& window) {
    // Apply camera view
    mCamera.apply(window);

    // Background with parallax
    mBackground.render(window, mCamera.getCenter());

    // Particles (behind entities)
    mParticles.render(window);

    // Entities
    for (auto& n : mNutrients) if (n->isAlive()) n->render(window);
    for (auto& r : mRedBloodCells) if (r->isAlive()) r->render(window);
    for (auto& v : mViruses) if (v->isAlive()) v->render(window);
    for (auto& w : mWhiteBloodCells) if (w->isAlive()) w->render(window);
    if (mBoss && mBoss->isAlive()) mBoss->render(window);

    // Player on top
    if (mPlayer && mPlayer->isAlive()) mPlayer->render(window);

    // HUD (switches to default view internally)
    mHUD.render(window);
}

void PlayingState::spawnNutrients(float dt) {
    mNutrientSpawnTimer += dt;
    float interval = 1.f / mConfig.nutrientSpawnRate;
    if (mNutrientSpawnTimer >= interval) {
        mNutrientSpawnTimer = 0.f;
        auto pos = MathUtils::randomPositionInCircle({0.f, 0.f}, mConfig.worldRadius * 0.9f);
        mNutrients.push_back(std::make_unique<NutrientCell>(pos));
    }

    // Cap nutrients
    while (mNutrients.size() > 100) {
        mNutrients.erase(mNutrients.begin());
    }
}

void PlayingState::spawnEnemies(float dt) {
    mEnemySpawnTimer += dt;
    float interval = 1.f / mConfig.enemySpawnRate;
    if (mEnemySpawnTimer >= interval && countEnemies() < mConfig.maxEnemies) {
        mEnemySpawnTimer = 0.f;

        // Spawn away from player
        sf::Vector2f spawnPos;
        do {
            spawnPos = MathUtils::randomPositionInCircle({0.f, 0.f}, mConfig.worldRadius * 0.9f);
        } while (mPlayer && MathUtils::length(spawnPos - mPlayer->getPosition()) < 300.f);

        int type = MathUtils::randomInt(0, 2);
        switch (type) {
            case 0:
                mRedBloodCells.push_back(std::make_unique<RedBloodCell>(spawnPos));
                break;
            case 1:
                mWhiteBloodCells.push_back(std::make_unique<WhiteBloodCell>(spawnPos, mConfig));
                break;
            case 2:
                mViruses.push_back(std::make_unique<Virus>(spawnPos, mConfig));
                break;
        }
    }
}

void PlayingState::enforceWorldBoundary(Entity& entity) {
    sf::Vector2f pos = entity.getPosition();
    float dist = MathUtils::length(pos);
    if (dist + entity.getRadius() > mConfig.worldRadius) {
        sf::Vector2f normal = MathUtils::normalize(pos);
        entity.setPosition(normal * (mConfig.worldRadius - entity.getRadius()));
        // Bounce velocity
        sf::Vector2f vel = entity.getVelocity();
        float dot = MathUtils::dot(vel, normal);
        if (dot > 0) {
            entity.setVelocity(vel - normal * dot * 2.f);
        }
    }
}

void PlayingState::removeDeadEntities() {
    auto removeDead = [](auto& vec) {
        vec.erase(std::remove_if(vec.begin(), vec.end(),
            [](const auto& e) { return !e->isAlive(); }), vec.end());
    };
    removeDead(mNutrients);
    removeDead(mRedBloodCells);
    removeDead(mWhiteBloodCells);
    removeDead(mViruses);
}

int PlayingState::countEnemies() const {
    return static_cast<int>(mRedBloodCells.size() + mWhiteBloodCells.size() + mViruses.size());
}
