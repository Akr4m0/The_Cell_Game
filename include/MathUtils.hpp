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
        if (len > 0.0001f)
            return v / len;
        return {0.f, 0.f};
    }

    inline float dot(sf::Vector2f a, sf::Vector2f b) {
        return a.x * b.x + a.y * b.y;
    }

    inline float lerp(float a, float b, float t) {
        return a + (b - a) * t;
    }

    inline sf::Vector2f lerp(sf::Vector2f a, sf::Vector2f b, float t) {
        return a + (b - a) * t;
    }

    inline float clamp(float val, float minVal, float maxVal) {
        if (val < minVal) return minVal;
        if (val > maxVal) return maxVal;
        return val;
    }

    inline float randomFloat(float min, float max) {
        static std::mt19937 rng(std::random_device{}());
        std::uniform_real_distribution<float> dist(min, max);
        return dist(rng);
    }

    inline int randomInt(int min, int max) {
        static std::mt19937 rng(std::random_device{}());
        std::uniform_int_distribution<int> dist(min, max);
        return dist(rng);
    }

    inline sf::Vector2f randomDirection() {
        float angle = randomFloat(0.f, 2.f * 3.14159265f);
        return {std::cos(angle), std::sin(angle)};
    }

    inline sf::Vector2f randomPositionInCircle(sf::Vector2f center, float radius) {
        float angle = randomFloat(0.f, 2.f * 3.14159265f);
        float r = radius * std::sqrt(randomFloat(0.f, 1.f));
        return center + sf::Vector2f(std::cos(angle) * r, std::sin(angle) * r);
    }

    constexpr float PI = 3.14159265358979323846f;
}
