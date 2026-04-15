#pragma once
#include "Player.hpp"
#include "NutrientCell.hpp"
#include "RedBloodCell.hpp"
#include "WhiteBloodCell.hpp"
#include "Virus.hpp"
#include "BossCell.hpp"
#include "ParticleSystem.hpp"
#include "Camera.hpp"
#include <vector>
#include <memory>

class CollisionSystem {
public:
    struct CollisionResult {
        bool playerDied = false;
        std::vector<std::unique_ptr<Virus>> newViruses;
    };

    static CollisionResult checkAll(
        Player& player,
        std::vector<std::unique_ptr<NutrientCell>>& nutrients,
        std::vector<std::unique_ptr<RedBloodCell>>& rbcs,
        std::vector<std::unique_ptr<WhiteBloodCell>>& wbcs,
        std::vector<std::unique_ptr<Virus>>& viruses,
        std::unique_ptr<BossCell>& boss,
        ParticleSystem& particles,
        Camera& camera,
        const DifficultyConfig& config
    );

private:
    static bool circleCollision(sf::Vector2f p1, float r1, sf::Vector2f p2, float r2);
    static void bounceEntities(Entity& a, Entity& b);
};
