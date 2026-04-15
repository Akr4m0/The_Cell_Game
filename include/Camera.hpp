#pragma once
#include <SFML/Graphics.hpp>
#include "Constants.hpp"
#include "MathUtils.hpp"

class Camera {
public:
    Camera();

    void setTarget(sf::Vector2f target, float playerRadius);
    void update(float dt);
    void apply(sf::RenderWindow& window);
    void shake(float intensity, float duration);

    sf::View getView() const { return mView; }
    sf::Vector2f getCenter() const { return mView.getCenter(); }
    float getZoom() const { return mCurrentZoom; }

private:
    sf::View mView;
    sf::Vector2f mTargetPos;
    float mTargetZoom = Constants::CAMERA_BASE_ZOOM;
    float mCurrentZoom = Constants::CAMERA_BASE_ZOOM;
    float mShakeIntensity = 0.f;
    float mShakeDuration = 0.f;
    float mShakeTimer = 0.f;
};
