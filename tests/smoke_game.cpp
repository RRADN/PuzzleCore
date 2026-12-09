// Headless smoke test: constructs the same Window/Render/Input/Game objects the
// app uses, seeds a temporary data root and clicks through the real screen
// transitions and mouse hit-testing. Run with the SDL dummy video driver:
//   SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy ./puzzlecore_smoke
#include <SDL3/SDL.h>

#include <filesystem>
#include <iostream>
#include <string>

#include "core/config/configs.hpp"
#include "game/game.hpp"
#include "game/logic/profileStore.hpp"
#include "game/logic/storagePaths.hpp"
#include "logic/input/inputManager.hpp"
#include "platform/rendering/renderManager.hpp"
#include "platform/window/sdlWindow.hpp"

namespace {

constexpr const char* kDataRoot = "/tmp/pc_smoke_data";

int fail(const char* message) {
    std::cerr << "SMOKE FAIL: " << message << "\n";
    return 1;
}

} // namespace

int main() {
    std::error_code ignored;
    std::filesystem::remove_all(kDataRoot, ignored);

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cerr << "SMOKE FAIL: SDL_Init: " << SDL_GetError() << "\n";
        return 1;
    }

    Configs configs;
    Input input;
    Window window("PuzzleCore Smoke", configs.HD);
    Render renderer(window.getRenderer(), input.getSystemInputs());

    puzzletecore::StoragePaths paths(kDataRoot);
    paths.ensureDirectories();

    puzzletecore::ProfileStore store(paths);
    puzzletecore::Profile profile;
    std::string error;
    if (!store.registerProfile("Smoke", &profile, &error)) {
        std::cerr << "SMOKE FAIL: registerProfile: " << error << "\n";
        return 1;
    }
    if (!store.saveLast("Smoke", &error)) {
        std::cerr << "SMOKE FAIL: saveLast: " << error << "\n";
        return 1;
    }

    puzzletecore::Game game(renderer, input, paths);

    auto frame = [&]() {
        input.update();
        game.update();
        game.render();
    };

    frame();
    if (game.isPlaying()) {
        std::cerr << "SMOKE FAIL: expected the main menu, got playing\n";
        return 1;
    }

    auto click = [&](float logicalX, float logicalY) {
        auto& mouse = input.getMouse();
        mouse.injectMove(logicalX * 1280.0f / 1920.0f, logicalY * 720.0f / 1080.0f);
        mouse.injectPress();
        game.update();
        mouse.injectRelease();
        game.update();
    };

    // PLAY button center (logical 1920x1080 space).
    click(960.0f, 452.0f);
    if (!game.isPlaying()) {
        std::cerr << "SMOKE FAIL: PLAY did not start the level\n";
        return 1;
    }

    frame(); // lays out the board so hit testing has rects

    // Level 1: 4 bottles, 130x380, 45 gap, top 400, centered.
    const int count = 4;
    const float total = count * 130.0f + (count - 1) * 45.0f;
    const float startX = (1920.0f - total) / 2.0f;
    click(startX + 65.0f, 400.0f + 190.0f);                 // bottle 0
    click(startX + 3 * 175.0f + 65.0f, 400.0f + 190.0f);     // empty bottle 3

    if (game.currentMoves() == 0) {
        std::cerr << "SMOKE FAIL: bottle clicks did not register a pour\n";
        return 1;
    }

    std::cout << "SMOKE OK (moves=" << game.currentMoves() << ")\n";

    game.onExit();
    SDL_Quit();
    return 0;
}