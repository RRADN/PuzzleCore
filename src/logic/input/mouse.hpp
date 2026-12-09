#pragma once

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_render.h>

#include <cstdint>

// Mouse state with press/release edges and logical (game) coordinates.
//
// The engine window is 1280x720 while the game is designed at 1920x1080.
// `update` reads the window position, `setLogicalPosition` converts it with
// the renderer's logical size so the game can work in one coordinate space.
class Mouse {
public:
    void update();
    void setLogicalPosition(SDL_Renderer* renderer);

    // Automation/testing hooks: move the pointer or change the left button
    // state without polling SDL. The game still calls
    // setLogicalPosition each frame to map window coordinates to logical ones.
    void injectMove(float windowX, float windowY);
    void injectPress();
    void injectRelease();

    float x() const;
    float y() const;
    float logicalX() const;
    float logicalY() const;

    bool leftPressed() const;
    bool leftReleased() const;
    bool rightPressed() const;
    bool rightReleased() const;

    bool leftDown() const;
    bool rightDown() const;

private:
    float windowX_ = 0.0f;
    float windowY_ = 0.0f;
    float logicalX_ = 0.0f;
    float logicalY_ = 0.0f;

    std::uint32_t leftState_ = 0;
    std::uint32_t previousLeftState_ = 0;
    std::uint32_t rightState_ = 0;
    std::uint32_t previousRightState_ = 0;
};