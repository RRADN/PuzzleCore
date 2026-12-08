#include "eventsManager.hpp"

Events::Events() {};

bool Events::update() {
    bool shouldClose = false;
    SDL_Event event {};

    while (SDL_PollEvent(&event)) {
        gui.update(&event);
        if (sdl.update(event)) {
            shouldClose = true;
        }
    }
    return shouldClose;
}