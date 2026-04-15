#include "CollisionSystem.hpp"

bool CollisionSystem::circleCollision(sf::Vector2f p1, float r1, sf::Vector2f p2, float r2) {
    float dx = p2.x - p1.x;
    float dy = p2.y - p1.y;
    float distSq = dx * dx + dy * dy;
    float radiusSum = r1 + r2;
    return distSq < radiusSum * radiusSum;
}

void CollisionSystem::bounceEntities(Entity& a, Entity& b) {
    sf::Vector2f diff = b.getPosition() - a.getPosition();
    float dist = MathUtils::length(diff);
    if (dist < 0.001f) return;

    sf::Vector2f normal = diff / dist;
    float overlap = (a.getRadius() + b.getRadius()) - dist;

    // Push apart
    a.setPosition(a.getPosition() - normal * overlap * 0.5f);
    b.setPosition(b.getPosition() + normal * overlap * 0.5f);

    // Bounce velocities
    sf::Vector2f relVel = b.getVelocity() - a.getVelocity();
    float velAlongNormal = MathUtils::dot(relVel, normal);
    if (velAlongNormal > 0) return; // Already separating

    a.setVelocity(a.getVelocity() + normal * velAlongNormal * 0.5f);
    b.setVelocity(b.getVelocity() - normal * velAlongNormal * 0.5f);
}

CollisionSystem::CollisionResult CollisionSystem::checkAll(
    Player& player,
    std::vector<std::unique_ptr<NutrientCell>>& nutrients,
    std::vector<std::unique_ptr<RedBloodCell>>& rbcs,
    std::vector<std::unique_ptr<WhiteBloodCell>>& wbcs,
    std::vector<std::unique_ptr<Virus>>& viruses,
    std::unique_ptr<BossCell>& boss,
    ParticleSystem& particles,
    Camera& camera,
    const DifficultyConfig& config
) {
    CollisionResult result;
    sf::Vector2f playerPos = player.getPosition();
    float playerRadius = player.getRadius();

    // Player vs Nutrients
    for (auto& nutrient : nutrients) {
        if (!nutrient->isAlive()) continue;
        if (circleCollision(playerPos, playerRadius, nutrient->getPosition(), nutrient->getRadius())) {
            if (nutrient->getRadius() < playerRadius * Constants::ABSORB_RATIO) {
                // Absorb
                nutrient->kill();
                player.grow(nutrient->getNutritionValue());
                player.addScore(static_cast<int>(nutrient->getNutritionValue() * 10));
                player.registerAbsorb();
                particles.emitAbsorption(nutrient->getPosition(), nutrient->getColor());
            } else {
                // Bounce
                bounceEntities(player, *nutrient);
            }
        }
    }

    // Player vs Red Blood Cells
    for (auto& rbc : rbcs) {
        if (!rbc->isAlive()) continue;
        if (circleCollision(playerPos, playerRadius, rbc->getPosition(), rbc->getRadius())) {
            if (rbc->getRadius() < playerRadius * Constants::ABSORB_RATIO) {
                rbc->kill();
                player.addScore(20);
                player.grow(1.f);
                player.registerAbsorb();
                particles.emitAbsorption(rbc->getPosition(), rbc->getColor());
            } else if (rbc->getRadius() > playerRadius * Constants::DAMAGE_RATIO) {
                player.takeDamage(15.f);
                camera.shake(5.f, 0.3f);
                particles.emitDamage(playerPos);
                bounceEntities(player, *rbc);
            } else {
                bounceEntities(player, *rbc);
            }
        }
    }

    // Player vs White Blood Cells
    for (auto& wbc : wbcs) {
        if (!wbc->isAlive()) continue;
        if (circleCollision(playerPos, playerRadius, wbc->getPosition(), wbc->getRadius())) {
            if (wbc->getRadius() < playerRadius * Constants::ABSORB_RATIO) {
                wbc->kill();
                player.addScore(50);
                player.grow(2.f);
                player.registerAbsorb();
                particles.emitAbsorption(wbc->getPosition(), wbc->getColor());
            } else {
                // WBCs always deal damage on contact
                player.takeDamage(20.f);
                camera.shake(8.f, 0.4f);
                particles.emitDamage(playerPos);
                bounceEntities(player, *wbc);
            }
        }
    }

    // Player vs Viruses
    for (auto& virus : viruses) {
        if (!virus->isAlive()) continue;
        if (circleCollision(playerPos, playerRadius, virus->getPosition(), virus->getRadius())) {
            if (virus->getRadius() < playerRadius * Constants::ABSORB_RATIO) {
                // Check if it should split
                if (virus->canSplit()) {
                    auto newVirus = std::make_unique<Virus>(virus->getSplitPosition(), config, true);
                    result.newViruses.push_back(std::move(newVirus));
                }
                virus->kill();
                player.addScore(30);
                player.registerAbsorb();
                particles.emitAbsorption(virus->getPosition(), virus->getColor());
            } else {
                player.takeDamage(25.f);
                camera.shake(6.f, 0.3f);
                particles.emitDamage(playerPos);
                bounceEntities(player, *virus);
            }
        }
    }

    // Player vs Boss
    if (boss && boss->isAlive()) {
        if (circleCollision(playerPos, playerRadius, boss->getPosition(), boss->getRadius())) {
            player.takeDamage(30.f);
            camera.shake(12.f, 0.5f);
            particles.emitDamage(playerPos);
            bounceEntities(player, *boss);

            // Player deals damage to boss when boosting
            if (player.isBoosting()) {
                boss->takeDamage(50.f);
                particles.emitAbsorption(boss->getPosition(), sf::Color(255, 100, 255));
            }
        }
    }

    if (!player.isAlive()) {
        result.playerDied = true;
    }

    return result;
}
