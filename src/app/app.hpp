#pragma once

#include <memory>

#include "../core/config/configs.hpp"
#include "../game/game.hpp"
#include "../game/logic/storagePaths.hpp"
#include "../logic/input/inputManager.hpp"
#include "../platform/events/sdlEvents.hpp"
#include "../platform/rendering/renderManager.hpp"
#include "../platform/window/sdlWindow.hpp"
#include "../core/dataTipes/resolution.hpp"

class ADN_ENGINE {
public:
    ADN_ENGINE();
    ~ADN_ENGINE() = default;

    void run();

private:
    void update();
    void render();

    Configs configs {};

    Input input {};

    puzzletecore::StoragePaths paths_ {"./data"};

    Viewport viewport {nullptr, configs.HD, configs.HD, 16.0f / 9.0f};

    bool done = false;

    Window window {"ADN_ENGINE", viewport.windowResolution};

    Render renderer {window.getRenderer(), input.getSystemInputs()};

    sdlEvents sdlEvents_;

    std::unique_ptr<puzzletecore::Game> game_;
};