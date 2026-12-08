#include "app.hpp"

#include <SDL3/SDL.h>

#include <stdexcept>

ADN_ENGINE::ADN_ENGINE() {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        throw std::runtime_error(SDL_GetError());
    }
    if (SDL_InitSubSystem(SDL_INIT_EVENTS) < 0) {
        throw std::runtime_error(SDL_GetError());
    }

    done = false;
    game_ = std::make_unique<puzzletecore::Game>(renderer, input, paths_);
}

void ADN_ENGINE::run() {
    window.show();

    while (!done) {
        update();
        render();

        window.present();
    }

    if (game_) {
        game_->onExit();
    }
}

void ADN_ENGINE::update() {
    done = events.update();

    input.update();

    if (game_) {
        game_->update();
    }
}

void ADN_ENGINE::render() {
    renderer.setRenderTarget();

    if (game_) {
        game_->render();
    }

    renderer.setDefaultTarget();
    renderer.presentViewport();
}