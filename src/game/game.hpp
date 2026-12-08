#pragma once

#include <optional>
#include <string>

#include "core/timer/timer.hpp"
#include "game/logic/gameSession.hpp"
#include "game/logic/historyStore.hpp"
#include "game/logic/levelCatalog.hpp"
#include "game/logic/profileStore.hpp"
#include "game/render/boardRenderer.hpp"
#include "game/render/pourAnimation.hpp"
#include "game/render/textRenderer.hpp"
#include "game/render/uiRenderer.hpp"
#include "logic/input/inputManager.hpp"
#include "platform/rendering/renderManager.hpp"

namespace puzzletecore {

class Game {
public:
    Game(Render& renderer, Input& input, const StoragePaths& paths);

    void update();
    void render();
    bool shouldQuit() const;
    void onExit();

    bool isPlaying() const;
    int currentMoves() const;

private:
    enum class Screen { Registration, MainMenu, Playing, History };

    void loadInitialProfile();

    void updateRegistration();
    void updateMainMenu();
    void updatePlaying(float deltaTime);
    void updateHistory();

    void handleBottleClick(int index);
    void attemptRegistration();
    void startOrContinue();
    void undo();
    void saveCurrent();
    void completeLevel();
    void nextLevel();

    void showToast(const std::string& message, float seconds = 2.2f);

    void renderRegistration();
    void renderMainMenu();
    void renderPlaying();
    void renderHistory();
    void renderWinOverlay();
    void drawToast();

    std::string registrationMessage() const;
    bool registrationHasError() const;
    int hoverBottle() const;

    Render& renderer_;
    Input& input_;
    StoragePaths paths_;
    TextRenderer textRenderer_;
    UIRenderer ui_;
    BoardRenderer boardRenderer_;
    PourAnimation animation_;
    HistoryStore historyStore_;
    ProfileStore profileStore_;
    Profile profile_;
    std::optional<GameSession> session_;
    Timer timer_;

    Screen screen_ = Screen::MainMenu;
    Screen historyReturn_ = Screen::MainMenu;
    bool hasProfile_ = false;
    bool registrationReturnToMenu_ = false;
    bool quitRequested_ = false;
    bool sessionActive_ = false;
    bool won_ = false;
    int selected_ = -1;
    std::string usernameInput_;
    std::string errorMessage_;
    std::string toast_;
    float toastTimer_ = 0.0f;
};

} // namespace puzzletecore