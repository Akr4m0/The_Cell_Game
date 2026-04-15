#pragma once

enum class Difficulty { Easy, Medium, Hard };

struct DifficultyConfig {
    float nutrientSpawnRate;
    float enemySpawnRate;
    int maxEnemies;
    float enemySpeedMult;
    float wbcChaseRange;
    bool virusSplitting;
    bool bossEnabled;
    float playerSpeedMult;
    float healthRegen;
    float damageMult;
    float worldRadius;

    static DifficultyConfig get(Difficulty d) {
        switch (d) {
            case Difficulty::Easy:
                return {3.0f, 0.5f, 10, 0.6f, 150.f, false, false, 1.2f, 4.f, 0.5f, 2000.f};
            case Difficulty::Medium:
                return {1.5f, 1.0f, 20, 1.0f, 250.f, false, false, 1.0f, 2.f, 1.0f, 2500.f};
            case Difficulty::Hard:
                return {0.8f, 2.0f, 35, 1.5f, 400.f, true, true, 0.9f, 0.f, 1.5f, 3000.f};
        }
        return get(Difficulty::Medium);
    }
};
