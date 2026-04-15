#include "Camera.hpp"

Camera::Camera() {
    mView = sf::View(sf::Vector2f(0.f, 0.f),
                     sf::Vector2f(static_cast<float>(Constants::WINDOW_WIDTH),
                                  static_cast<float>(Constants::WINDOW_HEIGHT)));
}

void Camera::setTarget(sf::Vector2f target, float playerRadius) {
    mTargetPos = target;
    // Zoom out as player grows
    float zoomFactor = 1.f + (playerRadius - Constants::PLAYER_START_RADIUS) * 0.008f;
    mTargetZoom = Constants::CAMERA_BASE_ZOOM * zoomFactor;
}

void Camera::update(float dt) {
    // Smooth follow
    sf::Vector2f currentCenter = mView.getCenter();
    sf::Vector2f newCenter = MathUtils::lerp(currentCenter, mTargetPos, Constants::CAMERA_SMOOTH * dt);

    // Smooth zoom
    mCurrentZoom = MathUtils::lerp(mCurrentZoom, mTargetZoom, Constants::CAMERA_ZOOM_SMOOTH * dt);

    // Screen shake
    sf::Vector2f shakeOffset(0.f, 0.f);
    if (mShakeTimer > 0.f) {
        mShakeTimer -= dt;
        float intensity = mShakeIntensity * (mShakeTimer / mShakeDuration);
        shakeOffset.x = MathUtils::randomFloat(-intensity, intensity);
        shakeOffset.y = MathUtils::randomFloat(-intensity, intensity);
    }

    mView.setCenter(newCenter + shakeOffset);
    mView.setSize(sf::Vector2f(static_cast<float>(Constants::WINDOW_WIDTH) * mCurrentZoom,
                                static_cast<float>(Constants::WINDOW_HEIGHT) * mCurrentZoom));
}

void Camera::apply(sf::RenderWindow& window) {
    window.setView(mView);
}

void Camera::shake(float intensity, float duration) {
    mShakeIntensity = intensity;
    mShakeDuration = duration;
    mShakeTimer = duration;
}
