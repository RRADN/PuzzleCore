#include "inputManager.hpp"

#include <SDL3/SDL_scancode.h>

Input::Input() {}

SystemInputs& Input::getSystemInputs() {
    return systemInputs;
}

Action& Input::getActions() {
    return actions;
}

Keys& Input::getKeys() {
    return keys;
}

Mouse& Input::getMouse() {
    return mouse;
}

void Input::update() {
    keys.update();
    mouse.update();
    systemUpdate();
    gameUpdate();
}

void Input::systemUpdate() {
    if (keys.isKeyPressed (SDL_SCANCODE_ESCAPE)) {
        systemInputs.paused = !systemInputs.paused;
    }
    if (keys.isKeyPressed(SDL_SCANCODE_LALT)) {
        systemInputs.debuging = !systemInputs.debuging;
    }
}

void Input::gameUpdate() {
    
}