# Cell Survival — Sonnet Implementation Guide

> **Purpose**: This document is a complete coding blueprint for building "Cell Survival" — a 2D microscopic action game in C++ with SFML. Follow each phase in order. Each phase produces a runnable build.

---

## Project Overview

**Game**: You are a cell in a microscopic world. Absorb smaller cells to grow, avoid bigger threats. Three difficulty levels (Easy/Medium/Hard). This is a Computer Graphics course project — visual polish and transformation demonstrations are graded.

**Tech**: C++ 17, SFML 2.6, CMake

**CG Concepts to Showcase**: Translation, Scaling, Rotation, Sprite rendering, Additive blending, Camera/View manipulation, Particle systems, Animation (sine-wave, lerp interpolation)

---

## Project Structure

Create this exact directory layout:

```
ComputerGraphPro/
├── CMakeLists.txt
├── assets/
│   ├── fonts/
│   │   └── (place a .ttf font here, e.g. Roboto-Regular.ttf)
│   ├── textures/
│   │   └── (generated programmatically or placed here)
│   └── sounds/
│       └── (optional .wav/.ogg files)
├── include/
│   ├── Constants.hpp
│   ├── MathUtils.hpp
│   ├── ResourceManager.hpp
│   ├── Game.hpp
│   ├── StateManager.hpp
│   ├── GameState.hpp
│   ├── MenuState.hpp
│   ├── DifficultySelectState.hpp
│   ├── PlayingState.hpp
│   ├── PausedState.hpp
│   ├── GameOverState.hpp
│   ├── Entity.hpp
│   ├── Player.hpp
│   ├── NutrientCell.hpp
│   ├── RedBloodCell.hpp
│   ├── WhiteBloodCell.hpp
│   ├── Virus.hpp
│   ├── BossCell.hpp
│   ├── ParticleSystem.hpp
│   ├── Camera.hpp
│   ├── HUD.hpp
│   ├── Background.hpp
│   ├── DifficultyConfig.hpp
│   └── CollisionSystem.hpp
└── src/
    ├── main.cpp
    ├── Game.cpp
    ├── StateManager.cpp
    ├── MenuState.cpp
    ├── DifficultySelectState.cpp
    ├── PlayingState.cpp
    ├── PausedState.cpp
    ├── GameOverState.cpp
    ├── Entity.cpp
    ├── Player.cpp
    ├── NutrientCell.cpp
    ├── RedBloodCell.cpp
    ├── WhiteBloodCell.cpp
    ├── Virus.cpp
    ├── BossCell.cpp
    ├── ParticleSystem.cpp
    ├── Camera.cpp
    ├── HUD.cpp
    ├── Background.cpp
    ├── DifficultyConfig.cpp
    └── CollisionSystem.cpp
```

---

## CMakeLists.txt

```cmake
cmake_minimum_required(VERSION 3.16)
project(CellSurvival LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)

find_package(SFML 2.6 COMPONENTS graphics window system audio REQUIRED)

file(GLOB_RECURSE SOURCES src/*.cpp)
add_executable(CellSurvival ${SOURCES})

target_include_directories(CellSurvival PRIVATE include)
target_link_libraries(CellSurvival sfml-graphics sfml-window sfml-system sfml-audio)

# Copy assets to build directory
file(COPY ${CMAKE_SOURCE_DIR}/assets DESTINATION ${CMAKE_BINARY_DIR})
```

Build: `mkdir build && cd build && cmake .. && make && ./CellSurvival`

---

## PHASE 1: Foundation

### 1.1 Constants.hpp

```cpp
#pragma once
#include <SFML/Graphics.hpp>

namespace Constants {
    constexpr unsigned WINDOW_WIDTH = 1280;
    constexpr unsigned WINDOW_HEIGHT = 720;
    constexpr float FIXED_DT = 1.0f / 120.0f;
    constexpr float PI = 3.14159265f;

    // Colors — bioluminescent palette
    const sf::Color BG_COLOR(10, 14, 39);          // deep navy
    const sf::Color PLAYER_COLOR(0, 229, 255);     // cyan
    const sf::Color NUTRIENT_GREEN(118, 255, 3);
    const sf::Color NUTRIENT_YELLOW(198, 255, 0);
    const sf::Color NUTRIENT_AMBER(255, 214, 0);
    const sf::Color RBC_COLOR(213, 0, 0);          // red blood cell
    const sf::Color WBC_COLOR(224, 224, 224);       // white blood cell
    const sf::Color VIRUS_COLOR(0, 230, 118);       // toxic green
    const sf::Color BOSS_COLOR(213, 0, 249);        // magenta

    // Player defaults
    constexpr float PLAYER_START_RADIUS = 20.0f;
    constexpr float PLAYER_MAX_HEALTH = 100.0f;
    constexpr float PLAYER_ACCELERATION = 400.0f;
    constexpr float PLAYER_FRICTION = 3.0f;
    constexpr float BOOST_SPEED_MULT = 3.0f;
    constexpr float BOOST_DURATION = 0.3f;
    constexpr float BOOST_COOLDOWN = 3.0f;
    constexpr float INVINCIBILITY_TIME = 1.5f;

    // Growth
    constexpr float GROWTH_LERP_SPEED = 5.0f;
    constexpr float ABSORB_RADIUS_RATIO = 0.8f;  // can absorb if enemy < this * playerRadius
    constexpr float DAMAGE_RADIUS_RATIO = 1.2f;   // takes damage if enemy > this * playerRadius

    // Animation
    constexpr float PULSE_SPEED = 2.5f;
    constexpr float PULSE_AMPLITUDE = 0.05f;
    constexpr float ORGANELLE_ROTATION_SPEED = 20.0f; // degrees/sec

    // Camera
    constexpr float CAMERA_LERP_SPEED = 5.0f;
    constexpr float CAMERA_MIN_ZOOM = 1.0f;
    constexpr float CAMERA_MAX_ZOOM = 3.0f;
}
```

### 1.2 MathUtils.hpp

```cpp
#pragma once
#include <SFML/System/Vector2.hpp>
#include <cmath>
#include <random>

namespace MathUtils {
    inline float length(sf::Vector2f v) {
        return std::sqrt(v.x * v.x + v.y * v.y);
    }

    inline float lengthSq(sf::Vector2f v) {
        return v.x * v.x + v.y * v.y;
    }

    inline sf::Vector2f normalize(sf::Vector2f v) {
        float len = length(v);
        return (len > 0.0001f) ? v / len : sf::Vector2f(0, 0);
    }

    inline float lerp(float a, float b, float t) {
        return a + (b - a) * std::min(t, 1.0f);
    }

    inline sf::Vector2f lerpVec(sf::Vector2f a, sf::Vector2f b, float t) {
        return a + (b - a) * std::min(t, 1.0f);
    }

    inline float clamp(float val, float min, float max) {
        return std::max(min, std::min(max, val));
    }

    inline float randomFloat(float min, float max) {
        static std::mt19937 gen(std::random_device{}());
        std::uniform_real_distribution<float> dist(min, max);
        return dist(gen);
    }

    inline int randomInt(int min, int max) {
        static std::mt19937 gen(std::random_device{}());
        std::uniform_int_distribution<int> dist(min, max);
        return dist(gen);
    }

    inline float degToRad(float deg) { return deg * 3.14159265f / 180.0f; }
    inline float radToDeg(float rad) { return rad * 180.0f / 3.14159265f; }
}
```

### 1.3 ResourceManager.hpp

```cpp
#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <map>
#include <memory>
#include <string>
#include <stdexcept>

enum class TextureID {
    PlayerCell, Nutrient, RedBloodCell, WhiteBloodCell,
    Virus, BossCell, ParticleBubble, ParticleGlow,
    Organelle, BgLayer0, BgLayer1, BgLayer2, MenuBg
};

enum class FontID { Main };
enum class SoundID { Absorb, Hurt, Death, MenuSelect };

template <typename Resource, typename Identifier>
class ResourceManager {
public:
    void load(Identifier id, const std::string& filename) {
        auto resource = std::make_unique<Resource>();
        if (!resource->loadFromFile(filename))
            throw std::runtime_error("Failed to load: " + filename);
        resources[id] = std::move(resource);
    }

    Resource& get(Identifier id) {
        auto found = resources.find(id);
        if (found == resources.end())
            throw std::runtime_error("Resource not found");
        return *found->second;
    }

    bool has(Identifier id) const {
        return resources.find(id) != resources.end();
    }

private:
    std::map<Identifier, std::unique_ptr<Resource>> resources;
};

using TextureManager = ResourceManager<sf::Texture, TextureID>;
using FontManager = ResourceManager<sf::Font, FontID>;
using SoundBufferManager = ResourceManager<sf::SoundBuffer, SoundID>;
```

### 1.4 GameState.hpp (Base)

```cpp
#pragma once
#include <SFML/Graphics.hpp>

class Game; // forward declaration

class GameState {
public:
    explicit GameState(Game& game) : game(game) {}
    virtual ~GameState() = default;

    virtual void handleEvent(const sf::Event& event) = 0;
    virtual void update(float dt) = 0;
    virtual void render(sf::RenderWindow& window) = 0;

protected:
    Game& game;
};
```

### 1.5 StateManager.hpp

```cpp
#pragma once
#include "GameState.hpp"
#include <vector>
#include <memory>

class StateManager {
public:
    void pushState(std::unique_ptr<GameState> state);
    void popState();
    void changeState(std::unique_ptr<GameState> state); // pop + push
    GameState* currentState();
    bool empty() const;

private:
    std::vector<std::unique_ptr<GameState>> stack;
};
```

**StateManager.cpp**: `pushState` appends, `popState` removes last, `changeState` pops then pushes, `currentState` returns `stack.back()`.

### 1.6 Game.hpp

```cpp
#pragma once
#include <SFML/Graphics.hpp>
#include "StateManager.hpp"
#include "ResourceManager.hpp"

class Game {
public:
    Game();
    void run();

    // State transitions
    StateManager& getStateManager() { return stateManager; }
    TextureManager& getTextures() { return textures; }
    FontManager& getFonts() { return fonts; }
    sf::RenderWindow& getWindow() { return window; }

private:
    void processEvents();
    void loadResources();

    sf::RenderWindow window;
    StateManager stateManager;
    TextureManager textures;
    FontManager fonts;
};
```

**Game.cpp** — implement the fixed-timestep loop:
```cpp
void Game::run() {
    loadResources();
    stateManager.pushState(std::make_unique<MenuState>(*this));

    sf::Clock clock;
    float accumulator = 0.0f;

    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        accumulator += dt;

        processEvents();

        while (accumulator >= Constants::FIXED_DT) {
            if (auto* state = stateManager.currentState())
                state->update(Constants::FIXED_DT);
            accumulator -= Constants::FIXED_DT;
        }

        window.clear(Constants::BG_COLOR);
        if (auto* state = stateManager.currentState())
            state->render(window);
        window.display();
    }
}
```

### 1.7 main.cpp

```cpp
#include "Game.hpp"

int main() {
    Game game;
    game.run();
    return 0;
}
```

**Test**: Build and run. A dark navy window should appear. Pressing the close button exits.

---

## PHASE 2: Menu System

### 2.1 MenuState

- Render title "CELL SURVIVAL" centered, with pulsing scale animation: `title.setScale(1.0f + sin(time * 2.0f) * 0.03f, ...)`
- Two text buttons: "Play" and "Quit"
- On hover (check mouse position vs text bounds): change color to `PLAYER_COLOR`, scale up slightly
- On click: "Play" → `changeState(DifficultySelectState)`, "Quit" → `window.close()`
- Background: spawn 10-15 `sf::CircleShape` cells that drift slowly across the screen, wrapping around edges. Different sizes and colors from the palette. Each pulses with sine wave. This is purely visual and shows off transformations.

### 2.2 DifficultySelectState

- Three large circles (radius ~60) arranged horizontally, labeled "Easy" / "Medium" / "Hard"
- Colors: Easy = green (#76ff03), Medium = amber (#ffd600), Hard = red (#d50000)
- Each circle pulses. On hover, pulse faster (increase `pulseSpeed * 2`) and draw glow underlay
- On click → `changeState(PlayingState(selectedDifficulty))`
- Brief description text below each circle

### 2.3 PausedState

- Semi-transparent overlay: `sf::RectangleShape` fullscreen with `sf::Color(0, 0, 0, 150)`
- "PAUSED" text centered, pulsing
- Buttons: "Resume" (pop state), "Restart" (change to new PlayingState), "Quit to Menu" (change to MenuState)
- The PlayingState renders behind because it's still on the stack

### 2.4 GameOverState

Constructor receives: `int finalScore, float timeSurvived, int cellsAbsorbed, int finalSizeLevel, int difficulty`

- Dark tinted background
- "GAME OVER" in large red text with glow
- Stats listed below
- "Try Again" → new PlayingState with same difficulty
- "Main Menu" → MenuState

**Test**: Full navigation flow: Menu → Difficulty → Playing (empty, just background) → Escape → Pause → Resume → (simulate death) → Game Over → Menu. All transitions should work.

---

## PHASE 3: Core Gameplay

### 3.1 Entity.hpp (Base Class)

```cpp
#pragma once
#include <SFML/Graphics.hpp>

class Entity {
public:
    Entity(sf::Vector2f pos, float radius, sf::Color color);
    virtual ~Entity() = default;

    virtual void update(float dt) = 0;
    virtual void render(sf::RenderWindow& window) = 0;

    // Getters
    sf::Vector2f getPosition() const { return position; }
    float getRadius() const { return radius; }
    float getCollisionRadius() const;  // radius * current pulse scale
    bool isAlive() const { return alive; }
    void kill() { alive = false; }

    // CG TRANSFORMATION: Pulsing animation — call in every entity's update()
    void updatePulse(float dt);

protected:
    sf::Vector2f position;
    sf::Vector2f velocity;
    float radius;
    float baseRadius;
    float targetRadius;
    sf::Color color;
    bool alive = true;

    // Pulse animation state
    float pulsePhase;       // randomized on construction so entities don't sync
    float pulseSpeed;
    float pulseAmplitude;
    float currentPulseScale = 1.0f;

    // Rotation
    float rotation = 0.0f;

    // Visual
    sf::CircleShape shape;  // primary rendering shape (replace with sprite later)
    void updateShape();     // sync shape with position/scale/rotation
};
```

**Entity.cpp — Key implementation**:
```cpp
void Entity::updatePulse(float dt) {
    pulsePhase += dt * pulseSpeed;
    currentPulseScale = 1.0f + std::sin(pulsePhase) * pulseAmplitude;
}

void Entity::updateShape() {
    float displayRadius = radius * currentPulseScale;
    shape.setRadius(displayRadius);
    shape.setOrigin(displayRadius, displayRadius);  // center origin
    shape.setPosition(position);
    shape.setRotation(rotation);
    shape.setFillColor(color);
}
```

### 3.2 Player.hpp

```cpp
class Player : public Entity {
public:
    Player(sf::Vector2f pos);

    void update(float dt) override;
    void render(sf::RenderWindow& window) override;

    void handleInput(float dt, sf::Vector2f mouseWorldPos);
    void tryBoost();
    void absorb(float nutritionValue);
    void takeDamage(float amount);

    float getHealth() const { return health; }
    int getScore() const { return score; }
    int getSizeLevel() const;

private:
    float health = Constants::PLAYER_MAX_HEALTH;
    int score = 0;
    float targetRadius;  // for smooth growth interpolation

    // Boost
    float boostTimer = 0.0f;
    float boostCooldown = 0.0f;
    bool boosting = false;

    // Invincibility
    float invincibilityTimer = 0.0f;
    bool invincible = false;

    // Combo
    float comboTimer = 0.0f;
    int comboCount = 0;

    // Organelle rotation (CG: rotation transformation)
    float organelleRotation = 0.0f;
    sf::CircleShape organelleShape;

    // Damage regen
    float regenCooldown = 0.0f;

    void updateMovement(float dt, sf::Vector2f mouseWorldPos);
    void updateGrowth(float dt);
    void updateInvincibility(float dt);
    void updateCombo(float dt);
};
```

**Key Player::update() logic**:
- `updatePulse(dt)` — inherited sine breathing
- `updateGrowth(dt)` — `radius = lerp(radius, targetRadius, GROWTH_LERP_SPEED * dt)`
- `organelleRotation += ORGANELLE_ROTATION_SPEED * dt` — **rotation transformation**
- Movement: read WASD, compute direction vector, apply acceleration, apply friction
- Facing: `rotation = atan2(mouseWorld.y - pos.y, mouseWorld.x - pos.x)` in degrees — **rotation transformation**
- Boost: if active, multiply speed by `BOOST_SPEED_MULT` for `BOOST_DURATION` seconds
- Invincibility: flash alpha on/off every 0.1s

**Player::render()**:
- Draw glow underlay: larger semi-transparent circle with `sf::BlendAdd`
- Draw main cell shape
- Draw organelle shape (smaller, rotated by `organelleRotation`)

### 3.3 NutrientCell.hpp

```cpp
class NutrientCell : public Entity {
public:
    NutrientCell(sf::Vector2f pos, float radius, float nutritionValue);
    void update(float dt) override;
    void render(sf::RenderWindow& window) override;

    float getNutritionValue() const { return nutritionValue; }

private:
    float nutritionValue;
    float driftAngle;
    float driftSpeed;
    float directionChangeTimer;
};
```

- Spawns with random position outside camera view but within world bounds
- Drifts slowly in a direction, changes direction every 3-5 seconds
- 3 color variants: green, yellow-green, amber (random on spawn)
- Pulse amplitude slightly higher than other entities (0.07) for juicy feel

### 3.4 Camera.hpp

```cpp
class Camera {
public:
    Camera(sf::Vector2f viewSize);
    void update(float dt, sf::Vector2f targetPos, float playerRadius);
    void applyTo(sf::RenderWindow& window);
    sf::View getView() const { return view; }
    sf::Vector2f screenToWorld(sf::Vector2i screenPos, const sf::RenderWindow& window);

private:
    sf::View view;
    sf::Vector2f baseSize;
    sf::Vector2f center;
    float currentZoom = 1.0f;
};
```

**Camera::update()** — THE dynamic zoom showcase:
```cpp
void Camera::update(float dt, sf::Vector2f targetPos, float playerRadius) {
    // Smooth follow (TRANSLATION)
    center = MathUtils::lerpVec(center, targetPos, Constants::CAMERA_LERP_SPEED * dt);

    // Dynamic zoom (SCALING) — zoom out as player grows
    float targetZoom = 1.0f + (playerRadius - Constants::PLAYER_START_RADIUS) / 200.0f;
    targetZoom = MathUtils::clamp(targetZoom, Constants::CAMERA_MIN_ZOOM, Constants::CAMERA_MAX_ZOOM);
    currentZoom = MathUtils::lerp(currentZoom, targetZoom, 2.0f * dt);

    view.setCenter(center);
    view.setSize(baseSize * currentZoom);
}
```

### 3.5 CollisionSystem.hpp

```cpp
class CollisionSystem {
public:
    static bool checkCollision(const Entity& a, const Entity& b);
    static void resolvePlayerNutrient(Player& player, NutrientCell& nutrient, ParticleSystem& particles);
    static void resolvePlayerEnemy(Player& player, Entity& enemy, ParticleSystem& particles);
    static void bounceApart(Entity& a, Entity& b);
};
```

**checkCollision**: `distSq < (r1 + r2)^2`
**resolvePlayerNutrient**: if `nutrient.radius < ABSORB_RADIUS_RATIO * player.radius` → absorb, kill nutrient, grow player, add score, spawn particles
**resolvePlayerEnemy**: if `enemy.radius > DAMAGE_RADIUS_RATIO * player.radius` → damage + knockback + invincibility; else if similar size → bounce

### 3.6 HUD.hpp

```cpp
class HUD {
public:
    HUD(sf::Font& font);
    void update(int score, float health, int sizeLevel, int comboMultiplier, float boostCooldown);
    void render(sf::RenderWindow& window); // uses window.setView(window.getDefaultView())

private:
    sf::Text scoreText, sizeText, comboText, boostText;
    sf::RectangleShape healthBarBg, healthBarFill;
};
```

- Renders with default view (screen coordinates), not world view
- Health bar: green when > 60%, yellow when > 30%, red below
- Combo text appears briefly with scale-in animation when combo > 1

### 3.7 PlayingState — Bringing It Together

```cpp
class PlayingState : public GameState {
public:
    PlayingState(Game& game, int difficulty);

    void handleEvent(const sf::Event& event) override;
    void update(float dt) override;
    void render(sf::RenderWindow& window) override;

private:
    DifficultyConfig config;
    Player player;
    Camera camera;
    HUD hud;
    ParticleSystem particles;
    Background background;

    std::vector<std::unique_ptr<Entity>> entities;

    float nutrientSpawnTimer = 0.0f;
    float enemySpawnTimer = 0.0f;
    float survivalTime = 0.0f;
    int cellsAbsorbed = 0;

    void spawnNutrient();
    void spawnEnemy();
    void checkCollisions();
    void removeDeadEntities();
    sf::Vector2f getSpawnPosition(); // outside camera, inside world
};
```

**PlayingState::update(dt)**:
1. Get mouse world position via `camera.screenToWorld()`
2. `player.handleInput(dt, mouseWorldPos)`
3. `player.update(dt)`
4. Update all entities
5. Spawn nutrients/enemies on timers based on `config`
6. `checkCollisions()` — player vs all entities
7. `removeDeadEntities()`
8. `camera.update(dt, player.getPosition(), player.getRadius())`
9. `particles.update(dt)`
10. `hud.update(player score, health, size, combo, boost)`
11. Check death → transition to GameOverState

**PlayingState::render(window)**:
1. `camera.applyTo(window)` — set world view
2. `background.render(window, camera.getView().getCenter())`
3. Render all entities
4. `player.render(window)`
5. `particles.render(window)`
6. `window.setView(window.getDefaultView())` — switch to screen view
7. `hud.render(window)`

**Test**: Player moves with WASD, faces mouse, absorbs nutrients, grows smoothly, camera follows and zooms out. Score updates in HUD.

---

## PHASE 4: Enemies

### 4.1 RedBloodCell

- Radius: 25-35 (medium, obstacle)
- Movement: sine-wave drift `position.x += cos(driftAngle) * speed * dt; position.y += sin(time * 0.5) * wobbleAmount`
- Passive — no chasing, just obstacles
- Bounces off world boundaries
- Deep red color with soft glow

### 4.2 WhiteBloodCell

```cpp
class WhiteBloodCell : public Entity {
    enum class State { Patrol, Chase };
    State state = State::Patrol;
    float detectionRadius;
    float chaseSpeed;
    sf::Vector2f patrolTarget;
    float patrolTimer;
};
```

- Radius: 35-50 (larger than player initially)
- **Patrol**: wander to random points slowly
- **Chase**: if player within `detectionRadius`, steer toward player at `chaseSpeed`
- Return to Patrol if player exits `detectionRadius * 1.5` (hysteresis)
- White/grey color with cold blue glow
- Contact: 30 damage + strong knockback

### 4.3 Virus

- Radius: 15-25 (small-medium)
- Erratic: changes direction randomly every 0.5-1.5 seconds
- Speed oscillates with sine wave
- **Split mechanic (Hard only)**: when absorbed by player, instead of dying, splits into 2 smaller viruses that fly apart. Spawn green particle burst.
- Toxic green with sharp glow
- Contact: 15 damage + slow debuff (3 seconds)

### 4.4 DifficultyConfig.hpp

```cpp
struct DifficultyConfig {
    float nutrientSpawnRate;
    float enemySpawnRate;
    int maxEnemies;
    int maxNutrients;
    float enemySpeedMultiplier;
    float wbcChaseRange;
    bool virusesCanSplit;
    bool spawnBossCell;
    float playerSpeedMultiplier;
    float healthRegenRate;
    float damageMultiplier;
    float absorptionRadiusRatio;
    float worldRadius;

    static DifficultyConfig easy();
    static DifficultyConfig medium();
    static DifficultyConfig hard();
};
```

Values — see table:

| | Easy | Medium | Hard |
|---|---|---|---|
| nutrientSpawnRate | 3.0 | 1.5 | 0.8 |
| enemySpawnRate | 0.5 | 1.0 | 2.0 |
| maxEnemies | 10 | 20 | 35 |
| maxNutrients | 40 | 25 | 15 |
| enemySpeedMultiplier | 0.6 | 1.0 | 1.5 |
| wbcChaseRange | 150 | 250 | 400 |
| virusesCanSplit | false | false | true |
| spawnBossCell | false | false | true |
| playerSpeedMultiplier | 1.2 | 1.0 | 0.9 |
| healthRegenRate | 4.0 | 2.0 | 0.0 |
| damageMultiplier | 0.5 | 1.0 | 1.5 |
| absorptionRadiusRatio | 0.9 | 0.8 | 0.7 |
| worldRadius | 2000 | 2500 | 3000 |

**Test**: Play all three difficulties. Easy should feel relaxed, Medium balanced, Hard hostile.

---

## PHASE 5: Visual Polish (CG Showcase)

### 5.1 ParticleSystem

```cpp
struct Particle {
    sf::Vector2f position;
    sf::Vector2f velocity;
    float lifetime, maxLifetime;
    float size, startSize;
    sf::Color color;
    float rotation, rotationSpeed;
};

class ParticleSystem {
public:
    void emit(sf::Vector2f pos, int count, sf::Color color, ParticleType type);
    void update(float dt);
    void render(sf::RenderWindow& window);  // uses sf::BlendAdd for glow

private:
    std::vector<Particle> particles;
};
```

**Particle types to implement**:
1. **Ambient bubbles**: small (2-4px), float upward slowly, low opacity, always spawning
2. **Absorption burst**: 10-15 particles fly from absorbed cell toward player, shrink and fade
3. **Death explosion**: 30-50 particles expand outward, decelerate, fade — ALL THREE transformations (translate + scale + rotate)
4. **Damage hit**: red particles burst from collision point
5. **Boost trail**: small particles left behind player during boost
6. **Virus split**: green particles when virus divides

All particles rendered with `sf::BlendAdd` for glow. Each particle: `size = lerp(startSize, 0, lifetime/maxLifetime)` and `color.a = 255 * (1 - lifetime/maxLifetime)`.

### 5.2 Glow Effect (No Shader Required)

For every entity, draw a "glow" before the entity:

```cpp
void drawGlow(sf::RenderWindow& window, sf::Vector2f pos, float radius, sf::Color color) {
    sf::CircleShape glow(radius * 1.5f);
    glow.setOrigin(radius * 1.5f, radius * 1.5f);
    glow.setPosition(pos);
    glow.setFillColor(sf::Color(color.r, color.g, color.b, 40));
    window.draw(glow, sf::RenderStates(sf::BlendAdd));
}
```

This creates a soft halo. Layer 2-3 glow circles at different radii (1.3x, 1.6x, 2.0x) with decreasing alpha for a richer effect.

### 5.3 Organelle Layer

For the Player (and optionally other cells), draw a second smaller circle inside that rotates independently:

```cpp
void Player::render(sf::RenderWindow& window) {
    drawGlow(window, position, radius, Constants::PLAYER_COLOR);

    // Main cell body
    updateShape();
    shape.setFillColor(sf::Color(color.r, color.g, color.b, 200));  // slightly transparent
    window.draw(shape);

    // Organelle — ROTATION TRANSFORMATION showcase
    float orgRadius = radius * 0.4f * currentPulseScale;
    organelleShape.setRadius(orgRadius);
    organelleShape.setOrigin(orgRadius, orgRadius);
    organelleShape.setPosition(position);
    organelleShape.setRotation(organelleRotation);  // rotates independently!
    organelleShape.setFillColor(sf::Color(color.r, color.g, color.b, 120));
    window.draw(organelleShape);
}
```

### 5.4 Parallax Background

```cpp
class Background {
public:
    Background();
    void render(sf::RenderWindow& window, sf::Vector2f cameraCenter, float zoom);

private:
    // 3 layers of drifting shapes at different parallax speeds
    struct BgElement {
        sf::CircleShape shape;
        sf::Vector2f position;
        float parallaxFactor;
        float pulsePhase;
    };
    std::vector<BgElement> elements;
};
```

- Layer 0 (parallax 0.2x): large, dark, blurry circles — deep background
- Layer 1 (parallax 0.5x): medium debris/particles
- Layer 2 (parallax 0.8x): small, brighter, closer feel
- Generate ~50-100 random BgElements spread across the world
- Each element pulses with its own phase
- Position offset: `drawPos = element.position - cameraCenter * (1.0 - element.parallaxFactor)`

### 5.5 Screen Shake (Damage Feedback)

On taking damage, offset the camera by a random small amount that decays:

```cpp
// In Camera
float shakeIntensity = 0.0f;
void triggerShake(float intensity) { shakeIntensity = intensity; }

void Camera::update(...) {
    // ... normal follow + zoom ...
    if (shakeIntensity > 0.1f) {
        center.x += MathUtils::randomFloat(-shakeIntensity, shakeIntensity);
        center.y += MathUtils::randomFloat(-shakeIntensity, shakeIntensity);
        shakeIntensity *= 0.9f; // decay
    }
}
```

**Test**: All visual effects visible — pulsing cells, glow halos, particles on absorb/death, parallax depth, camera shake on hit.

---

## PHASE 6: Advanced Features

### 6.1 BossCell (Hard Mode Only, Spawns at 90s)

```cpp
class BossCell : public Entity {
    enum class Phase { Chase, Spawn, Pulse };
    Phase phase = Phase::Chase;
    float phaseTimer = 0.0f;
    float spawnTimer = 0.0f;
};
```

- Radius: 80-100 (massive)
- Cycles through 3 phases every 15 seconds:
  1. **Chase**: slowly pursues player
  2. **Spawn**: stops, spawns 4-6 small viruses around itself (with particle burst)
  3. **Pulse**: emits expanding ring (sf::CircleShape with increasing radius, decreasing alpha, outline only) — damages player if touched
- Magenta with intense purple glow
- Defeating (absorbing) the boss = victory on Hard mode

### 6.2 Combo System

In Player:
```cpp
void Player::absorb(float nutritionValue) {
    comboTimer = 2.0f;  // reset
    comboCount++;
    int multiplier = std::min(comboCount, 5);
    score += static_cast<int>(nutritionValue * 10 * multiplier);
    targetRadius += nutritionValue * 0.5f;
}

void Player::updateCombo(float dt) {
    if (comboTimer > 0) {
        comboTimer -= dt;
        if (comboTimer <= 0) comboCount = 0;
    }
}
```

HUD shows "x2", "x3"... with a scale-in animation when combo increases.

### 6.3 World Boundary

Circular boundary matching the theme:
```cpp
// In PlayingState::update
float distFromCenter = MathUtils::length(player.getPosition());
if (distFromCenter + player.getRadius() > config.worldRadius) {
    sf::Vector2f pushBack = MathUtils::normalize(player.getPosition()) * -1.0f;
    player.setPosition(MathUtils::normalize(player.getPosition()) * (config.worldRadius - player.getRadius()));
}
```

Render a faint circular membrane at the world edge (large `sf::CircleShape` with outline only, low alpha).

---

## PHASE 7: Final Polish

1. **Tune spawn rates** — nutrients should always be visible but require movement to reach
2. **Balance damage/health** — Easy should be hard to die, Hard should be tense
3. **Smooth all transitions** — state changes should feel clean
4. **Add sound** (optional) — absorb pop, damage thud, ambient hum
5. **Profile** — ensure 60fps with max entities (use `sf::Clock` to measure frame times)
6. **World boundary visual** — pulsing membrane edge
7. **Victory condition** on Hard — defeating the boss shows a special Game Over with "VICTORY" instead

---

## CG Concepts Checklist (For Grading)

| Concept | Implementation | Where |
|---|---|---|
| **Translation** | Player WASD movement, entity drift, parallax scrolling, camera follow, particle movement, knockback | Player.cpp, Entity.cpp, Background.cpp, Camera.cpp |
| **Scaling** | Sine-wave pulse on ALL entities, smooth growth interpolation, camera dynamic zoom, menu hover scale-up, particle shrink | Entity.cpp, Player.cpp, Camera.cpp, MenuState.cpp |
| **Rotation** | Mouse-aim facing, organelle layer rotation, virus spinning, particle rotation | Player.cpp, Virus.cpp, ParticleSystem.cpp |
| **Sprites/Shapes** | All entities rendered as shapes (or sprites if textures added), background layers | All entity files |
| **Compositing** | Additive blending for glow, alpha blending for pause overlay, layered parallax | ParticleSystem.cpp, PausedState.cpp, Background.cpp |
| **View/Camera** | sf::View smooth follow + dynamic zoom, screen-space HUD | Camera.cpp, HUD.cpp |
| **Input** | Keyboard (WASD + Escape + Space), Mouse (aim + click) | Player.cpp, all State files |
| **Menu System** | Main menu, difficulty select, pause, game over — all with animations | Menu/Difficulty/Paused/GameOver State files |
| **Animation** | Frame-independent sine pulsing, lerp interpolation, state-based AI | Entity.cpp, Player.cpp, WhiteBloodCell.cpp |
| **Particle System** | 6 particle effect types with additive blending | ParticleSystem.cpp |
