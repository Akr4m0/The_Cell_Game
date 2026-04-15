# Cell Survival — Project Context for Claude

## What This Is
A 2D microscopic action game built in **C++17 with SFML 3** as a Computer Graphics course project. The player is a cell that absorbs smaller cells to grow, avoids bigger threats, and survives as long as possible. Three difficulty levels (Easy / Medium / Hard). Visual polish and CG transformation demonstrations are graded.

Reference guide for the full design spec: `CODING_GUIDE.md`

## Tech Stack
- **Language**: C++17
- **Graphics**: SFML 3 (NOT SFML 2.6 — the CODING_GUIDE mentions 2.6 but the actual code uses SFML 3 API throughout)
- **Build**: CMake 3.20+
- **Build dir**: `/Users/akr4m/ComputerGraphPro/build`
- **Run**: `cd build && cmake .. && make && ./CellSurvival`
- **Font**: `assets/fonts/main.otf` (falls back to system fonts if missing)

## Project Structure
```
ComputerGraphPro/
├── CMakeLists.txt
├── CODING_GUIDE.md        ← full design blueprint (phases 1–7)
├── assets/
│   ├── fonts/main.otf
│   ├── shaders/           ← exists but unused
│   └── sounds/            ← exists but empty / unused
├── include/               ← all .hpp headers
└── src/                   ← all .cpp implementations
```

## Architecture
- **State machine**: `StateManager` holds a stack of `GameState*`. States: `MenuState` → `DifficultySelectState` → `PlayingState` ↔ `PausedState` → `GameOverState`
- **Fixed timestep**: 120 Hz update, 60 fps render cap
- **Entity base class**: `Entity` — position, velocity, radius, color, pulse animation, glow shape
- **Resources**: `FontManager` (template `ResourceManager<sf::Font, FontID>`) — loaded in `Game::loadResources()`

## Key Files
| File | Purpose |
|------|---------|
| `include/Constants.hpp` | All tuning constants (window, player, enemies, camera, particles) |
| `include/DifficultyConfig.hpp` | Easy/Medium/Hard struct with all per-difficulty values |
| `include/MathUtils.hpp` | length, normalize, dot, lerp, randomFloat/Int/Direction/PositionInCircle, PI |
| `src/Game.cpp` | Window creation, resource loading, main loop |
| `src/PlayingState.cpp` | Core game loop: spawn, update, collide, render |
| `src/CollisionSystem.cpp` | Circle collision + absorb/damage/bounce logic for all entity pairs |
| `src/Player.cpp` | WASD movement, boost, growth lerp, organelle rotation, invincibility flash |
| `src/BossCell.cpp` | 3-phase boss: health-ratio phase transitions, rotating ring segments, minion spawning |
| `src/HUD.cpp` | Score, size level, health bar (color gradient), boost bar, combo flash |
| `src/Camera.cpp` | Smooth follow + screen shake |
| `src/Background.cpp` | Parallax dot layers + circular world boundary shape |
| `src/ParticleSystem.cpp` | Absorb burst, death explosion, damage hit, boost trail, ambient bubbles |

## What Is Already Working
- Full state machine navigation (menu → difficulty → play → pause → game over)
- Player: WASD movement, mouse-aim rotation, boost (Space/LClick), health, growth, combo
- All 4 enemy types: NutrientCell, RedBloodCell, WhiteBloodCell (patrol/chase AI), Virus (erratic + split on Hard)
- BossCell: 3 phases, minion spawning, rotating rings, health ring display — only spawns on Hard at 90s
- Collision system: absorb, damage, bounce for all entity pairs including boss
- Particle system: absorption burst, death explosion, damage, boost trail, ambient bubbles
- HUD: score, size level, health bar (green→yellow→red), boost bar, combo text
- Camera: smooth follow, dynamic zoom on growth, screen shake on damage
- Background: parallax layers, circular world boundary
- Difficulty config: Easy/Medium/Hard fully parameterized

## What Is Still Missing (Needs to Be Implemented)

### 1. Victory Condition (Hard Mode)
When the BossCell dies, the game currently never detects it — there's no win check in `PlayingState::update()`. Need to:
- Detect boss death in `PlayingState::update()` after boss update
- Transition to `GameOverState` with a "VICTORY" flag
- `GameOverState` should show "VICTORY!" (gold text) instead of "GAME OVER" (red text) when that flag is set
- `GameOverState` constructor currently takes `(Game&, int score, float time, int cells, int sizeLevel)` — needs a `bool victory = false` parameter

### 2. Sound System
- SFML::Audio is linked in CMakeLists but nothing is loaded or played
- `SoundID` enum exists in `ResourceManager.hpp` (Absorb, Hurt, Death, MenuSelect)
- `assets/sounds/` folder exists but is empty
- Need to: add `.wav`/`.ogg` files, load them in `Game::loadResources()`, play them at the right moments (absorb in CollisionSystem, hurt/death in Player, menu clicks in states)

### 3. Virus Slow Debuff
- CODING_GUIDE specifies virus contact should apply a **3-second speed debuff** to the player
- Currently virus just deals 25 damage and bounces — no debuff
- Need a `mSlowTimer` in Player and `applySlowDebuff()` method, reduce `playerSpeedMult` while active

### 4. World Boundary Visual
- The circular world boundary shape exists in `Background.cpp` but needs verification it renders as a pulsing membrane at the world edge
- CODING_GUIDE Phase 7: "pulsing membrane edge" — the `mBoundaryShape` outline color/alpha should pulse with a sine wave

### 5. GameOverState "Try Again" Without Difficulty
- `GameOverState` doesn't receive the difficulty level, so "Try Again" can't pass it to a new `PlayingState`
- Currently `PlayingState` reads difficulty from `game.getDifficulty()` so this should work — but verify the difficulty is stored correctly in `Game` after `DifficultySelectState` sets it

## SFML 3 API Notes (Important — Don't Use SFML 2 API)
The codebase uses **SFML 3** syntax throughout:
- `sf::Text(font, "string", size)` constructor (not `setFont` + `setString` separately)
- `event.getIf<sf::Event::KeyPressed>()` (not `event.type == sf::Event::KeyPressed`)
- `sf::VideoMode({width, height})` (brace-init)
- `sf::Mouse::getPosition(window)` returns `sf::Vector2i`
- `shape.setOrigin({x, y})` (brace-init)
- `sf::degrees(angle)` for rotation
- `window.pollEvent()` returns `std::optional<sf::Event>`

## CG Concepts Grading Checklist
| Concept | Status | Location |
|---------|--------|---------|
| Translation | ✅ Done | Player WASD, entity drift, parallax, camera follow, particles |
| Scaling | ✅ Done | Sine pulse on all entities, growth lerp, camera zoom, particle shrink |
| Rotation | ✅ Done | Mouse-aim on player, organelle orbit, virus spikes, boss rings |
| Sprites/Shapes | ✅ Done | All entities as sf::CircleShape with glow layers |
| Additive blending | ✅ Done | sf::BlendAdd for all glows and particles |
| Camera/View | ✅ Done | sf::View smooth follow + dynamic zoom in Camera.cpp |
| Input | ✅ Done | WASD + Escape/P + Space + mouse aim + LClick boost |
| Menu system | ✅ Done | All 4 states with animations and hover effects |
| Particle system | ✅ Done | 6 effect types |
| Sound | ❌ Missing | — |
| Victory screen | ❌ Missing | — |
