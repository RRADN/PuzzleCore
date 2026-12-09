#include "mouse.hpp"

#include <cstdint>

#include <SDL3/SDL_mouse.h>

void Mouse::update() {
    float windowX = 0.0f;
    float windowY = 0.0f;
    const std::uint32_t state = SDL_GetMouseState(&windowX, &windowY);

    previousLeftState_ = leftState_;
    previousRightState_ = rightState_;

    windowX_ = windowX;
    windowY_ = windowY;
    logicalX_ = windowX_;
    logicalY_ = windowY_;

    leftState_ = (state & SDL_BUTTON_LMASK) ? 1U : 0U;
    rightState_ = (state & SDL_BUTTON_RMASK) ? 1U : 0U;
}

void Mouse::setLogicalPosition(SDL_Renderer* renderer) {
    if (renderer == nullptr) {
        return;
    }

    float logicalX = 0.0f;
    float logicalY = 0.0f;
    if (SDL_RenderCoordinatesFromWindow(renderer,
                                        static_cast<float>(windowX_),
                                        static_cast<float>(windowY_),
                                        &logicalX,
                                        &logicalY)) {
        logicalX_ = logicalX;
        logicalY_ = logicalY;
    }
}

float Mouse::x() const {
    return windowX_;
}

float Mouse::y() const {
    return windowY_;
}

float Mouse::logicalX() const {
    return logicalX_;
}

float Mouse::logicalY() const {
    return logicalY_;
}

void Mouse::injectMove(float windowX, float windowY) {
    windowX_ = windowX;
    windowY_ = windowY;
}

void Mouse::injectPress() {
    previousLeftState_ = leftState_;
    leftState_ = 1;
}

void Mouse::injectRelease() {
    previousLeftState_ = leftState_;
    leftState_ = 0;
}

bool Mouse::leftPressed() const {
    return leftState_ != 0 && previousLeftState_ == 0;
}

bool Mouse::leftReleased() const {
    return leftState_ == 0 && previousLeftState_ != 0;
}

bool Mouse::rightPressed() const {
    return rightState_ != 0 && previousRightState_ == 0;
}

bool Mouse::rightReleased() const {
    return rightState_ == 0 && previousRightState_ != 0;
}

bool Mouse::leftDown() const {
    return leftState_ != 0;
}

bool Mouse::rightDown() const {
    return rightState_ != 0;
}