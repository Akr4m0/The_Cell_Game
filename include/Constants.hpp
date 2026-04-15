#pragma once

namespace Constants {
    // Window
    constexpr unsigned int WINDOW_WIDTH = 1280;
    constexpr unsigned int WINDOW_HEIGHT = 720;
    constexpr float FIXED_TIMESTEP = 1.f / 120.f;

    // Player defaults
    constexpr float PLAYER_START_RADIUS = 20.f;
    constexpr float PLAYER_MAX_SPEED = 300.f;
    constexpr float PLAYER_ACCELERATION = 1200.f;
    constexpr float PLAYER_FRICTION = 4.f;
    constexpr float BOOST_SPEED_MULT = 2.5f;
    constexpr float BOOST_DURATION = 0.3f;
    constexpr float BOOST_COOLDOWN = 3.f;
    constexpr float PLAYER_MAX_HEALTH = 100.f;
    constexpr float INVINCIBILITY_TIME = 1.5f;
    constexpr float HEALTH_REGEN_DELAY = 5.f;

    // Growth
    constexpr float ABSORB_RATIO = 0.8f;
    constexpr float DAMAGE_RATIO = 1.2f;
    constexpr float GROWTH_LERP_SPEED = 5.f;

    // Combo
    constexpr float COMBO_WINDOW = 2.f;
    constexpr int MAX_COMBO = 5;

    // Pulse
    constexpr float PULSE_AMPLITUDE = 0.05f;
    constexpr float PULSE_SPEED = 3.f;

    // Camera
    constexpr float CAMERA_SMOOTH = 5.f;
    constexpr float CAMERA_ZOOM_SMOOTH = 3.f;
    constexpr float CAMERA_BASE_ZOOM = 1.f;

    // Particles
    constexpr int MAX_PARTICLES = 500;
    constexpr float PARTICLE_BUBBLE_RATE = 8.f;

    // Nutrient
    constexpr float NUTRIENT_MIN_RADIUS = 6.f;
    constexpr float NUTRIENT_MAX_RADIUS = 14.f;
    constexpr float NUTRIENT_DRIFT_SPEED = 30.f;

    // Red Blood Cell
    constexpr float RBC_RADIUS = 18.f;
    constexpr float RBC_DRIFT_SPEED = 40.f;

    // White Blood Cell
    constexpr float WBC_RADIUS = 25.f;
    constexpr float WBC_PATROL_SPEED = 60.f;
    constexpr float WBC_CHASE_SPEED = 180.f;

    // Virus
    constexpr float VIRUS_RADIUS = 15.f;
    constexpr float VIRUS_SPEED = 100.f;
    constexpr float VIRUS_ERRATIC_INTERVAL = 0.5f;

    // Boss
    constexpr float BOSS_RADIUS = 60.f;
    constexpr float BOSS_SPAWN_TIME = 90.f;
}
