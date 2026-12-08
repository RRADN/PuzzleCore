#include "sdlEvents.hpp"

sdlEvents::sdlEvents() {
    shouldClose = false;
}

bool sdlEvents::update(const SDL_Event& event) {
    inputCase(event);

    return shouldClose;
}


void sdlEvents::inputCase(const SDL_Event& event) {
    if (event.type == SDL_EVENT_QUIT) {
        shouldClose = true;
    }
}
