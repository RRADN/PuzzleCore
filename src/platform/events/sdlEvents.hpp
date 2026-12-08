#pragma once 

#include <SDL3/SDL_events.h>

class sdlEvents {
public:
    sdlEvents();
    ~sdlEvents() = default;

    bool update(const SDL_Event& event);

private:
    bool shouldClose;

    void inputCase(const SDL_Event& event);
};