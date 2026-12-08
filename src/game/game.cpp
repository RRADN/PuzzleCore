#include "game.hpp"

#include "game/logic/starRating.hpp"

#include <SDL3/SDL.h>

#include <algorithm>
#include <string>
#include <vector>

namespace puzzletecore {
namespace {

constexpr SDL_Color kBackground{16, 20, 28, 255};
constexpr SDL_Color kPanel{26, 32, 44, 255};
constexpr SDL_Color kBorder{58, 72, 96, 255};
constexpr SDL_Color kText{235, 240, 250, 255};
constexpr SDL_Color kSecondary{150, 162, 182, 255};
constexpr SDL_Color kAccent{94, 200, 255, 255};
constexpr SDL_Color kGold{255, 200, 90, 255};
constexpr SDL_Color kRed{255, 110, 110, 255};
constexpr SDL_Color kGreen{120, 230, 160, 255};
constexpr SDL_Color kEmptyStar{70, 80, 100, 255};

constexpr SDL_FRect kRegisterField{680.0f, 420.0f, 560.0f, 64.0f};
constexpr SDL_FRect kRegisterButton{780.0f, 560.0f, 360.0f, 64.0f};
constexpr SDL_FRect kSecondaryButton{835.0f, 645.0f, 250.0f, 56.0f};

constexpr SDL_FRect kMenuPlay{780.0f, 420.0f, 360.0f, 64.0f};
constexpr SDL_FRect kMenuHistory{780.0f, 500.0f, 360.0f, 64.0f};
constexpr SDL_FRect kMenuNew{780.0f, 580.0f, 360.0f, 64.0f};
constexpr SDL_FRect kMenuExit{780.0f, 660.0f, 360.0f, 64.0f};

constexpr SDL_FRect kUndoButton{1110.0f, 40.0f, 180.0f, 48.0f};
constexpr SDL_FRect kRestartButton{1300.0f, 40.0f, 180.0f, 48.0f};
constexpr SDL_FRect kHistoryButton{1490.0f, 40.0f, 180.0f, 48.0f};
constexpr SDL_FRect kMenuButton{1680.0f, 40.0f, 180.0f, 48.0f};

constexpr SDL_FRect kWinNext{700.0f, 640.0f, 260.0f, 60.0f};
constexpr SDL_FRect kWinMenu{960.0f, 640.0f, 260.0f, 60.0f};

constexpr SDL_FRect kHistoryBack{860.0f, 900.0f, 200.0f, 56.0f};

} // namespace

Game::Game(Render& renderer, Input& input, const StoragePaths& paths)
    : renderer_(renderer),
      input_(input),
      paths_(paths),
      ui_(renderer_, textRenderer_, input_.getKeys(), input_.getMouse()),
      historyStore_(paths, static_cast<int>(LevelCatalog::instance().size())),
      profileStore_(paths) {
    paths.ensureDirectories();
    loadInitialProfile();
}

void Game::update() {
    timer_.update();
    const float deltaTime = std::min(timer_.getDeltaTime(), 0.05f);

    if (toastTimer_ > 0.0f) {
        toastTimer_ = std::max(0.0f, toastTimer_ - deltaTime);
    }
    if (animation_.active()) {
        animation_.update(deltaTime);
    }

    input_.getMouse().setLogicalPosition(renderer_.getRenderer());

    switch (screen_) {
    case Screen::Registration:
        updateRegistration();
        break;
    case Screen::MainMenu:
        updateMainMenu();
        break;
    case Screen::Playing:
        updatePlaying(deltaTime);
        break;
    case Screen::History:
        updateHistory();
        break;
    }
}

void Game::render() {
    renderer_.clear(kBackground);

    if (screen_ == Screen::Playing && !session_.has_value()) {
        screen_ = Screen::MainMenu;
    }

    switch (screen_) {
    case Screen::Registration:
        renderRegistration();
        break;
    case Screen::MainMenu:
        renderMainMenu();
        break;
    case Screen::Playing:
        renderPlaying();
        break;
    case Screen::History:
        renderHistory();
        break;
    }

    if (toastTimer_ > 0.0f) {
        drawToast();
    }
}

void Game::updateRegistration() {
    if (input_.getKeys().isKeyPressed(SDL_SCANCODE_ESCAPE)) {
        if (registrationReturnToMenu_) {
            screen_ = Screen::MainMenu;
        } else {
            quitRequested_ = true;
        }
        return;
    }

    ui_.handleTextInput(usernameInput_, true);

    if (ui_.clicked(kRegisterButton)) {
        attemptRegistration();
    }
    if (ui_.clicked(kSecondaryButton)) {
        if (registrationReturnToMenu_) {
            screen_ = Screen::MainMenu;
        } else {
            quitRequested_ = true;
        }
    }
}

void Game::updateMainMenu() {
    if (input_.getKeys().isKeyPressed(SDL_SCANCODE_ESCAPE)) {
        quitRequested_ = true;
        return;
    }

    if (ui_.clicked(kMenuPlay)) {
        startOrContinue();
    } else if (ui_.clicked(kMenuHistory)) {
        historyReturn_ = Screen::MainMenu;
        screen_ = Screen::History;
    } else if (ui_.clicked(kMenuNew)) {
        registrationReturnToMenu_ = true;
        usernameInput_.clear();
        errorMessage_.clear();
        screen_ = Screen::Registration;
    } else if (ui_.clicked(kMenuExit)) {
        quitRequested_ = true;
    }
}

void Game::updatePlaying(float deltaTime) {
    (void)deltaTime;
    if (!session_.has_value()) {
        return;
    }

    if (input_.getKeys().isKeyPressed(SDL_SCANCODE_ESCAPE)) {
        saveCurrent();
        screen_ = Screen::MainMenu;
        return;
    }

    if (!won_ && session_->isSolved()) {
        completeLevel();
    }

    if (won_) {
        if (ui_.clicked(kWinNext)) {
            nextLevel();
        }
        if (ui_.clicked(kWinMenu)) {
            screen_ = Screen::MainMenu;
        }
        return;
    }

    if (animation_.active()) {
        return;
    }

    if (input_.getKeys().isKeyPressed(SDL_SCANCODE_R)) {
        undo();
    }
    if (ui_.clicked(kUndoButton)) {
        undo();
    }
    if (ui_.clicked(kRestartButton)) {
        session_->restart();
        selected_ = -1;
        saveCurrent();
        showToast("Level restarted");
    }
    if (ui_.clicked(kHistoryButton)) {
        historyReturn_ = Screen::Playing;
        screen_ = Screen::History;
        return;
    }
    if (ui_.clicked(kMenuButton)) {
        saveCurrent();
        screen_ = Screen::MainMenu;
        return;
    }

    if (input_.getMouse().leftPressed()) {
        const int index = boardRenderer_.hitTest(input_.getMouse().logicalX(),
                                                input_.getMouse().logicalY());
        if (index >= 0) {
            handleBottleClick(index);
        }
    }
}

void Game::updateHistory() {
    if (input_.getKeys().isKeyPressed(SDL_SCANCODE_ESCAPE) || ui_.clicked(kHistoryBack)) {
        screen_ = historyReturn_;
    }
}

void Game::handleBottleClick(int index) {
    if (!session_.has_value()) {
        return;
    }

    const Board& board = session_->board();

    if (selected_ < 0) {
        if (board.at(index).isEmpty()) {
            showToast("That bottle is empty");
            return;
        }
        selected_ = index;
        return;
    }

    if (index == selected_) {
        selected_ = -1;
        return;
    }

    const int from = selected_;
    const int amount = session_->pourAmount(from, index);
    if (amount <= 0) {
        showToast("Cannot pour there");
        return;
    }

    const Bottle sourceBefore = board.at(from);
    const Bottle destinationBefore = board.at(index);
    const Color color = *sourceBefore.topColor();

    if (!session_->pour(from, index)) {
        selected_ = -1;
        showToast("Cannot pour there");
        return;
    }

    animation_.start(from, index, amount, color, sourceBefore, destinationBefore);
    selected_ = -1;
    saveCurrent();
}

void Game::attemptRegistration() {
    std::string error;
    if (profileStore_.registerProfile(usernameInput_, &profile_, &error)) {
        hasProfile_ = true;
        historyStore_.load(profile_.name());
        registrationReturnToMenu_ = false;
        usernameInput_.clear();
        errorMessage_.clear();
        screen_ = Screen::MainMenu;
        showToast("Profile created");
    } else {
        errorMessage_ = error;
    }
}

void Game::startOrContinue() {
    if (historyStore_.data().hasSave) {
        GameSession loaded;
        std::string error;
        if (GameSession::fromSave(historyStore_.data().save,
                                  LevelCatalog::instance(),
                                  &loaded,
                                  &error)) {
            session_.emplace(std::move(loaded));
            sessionActive_ = true;
            won_ = false;
            selected_ = -1;
            animation_.reset();
            screen_ = Screen::Playing;
            showToast("Resumed saved game");
            return;
        }

        std::string clearError;
        historyStore_.clearSave(&clearError);
    }

    const Level* level = LevelCatalog::instance().find(profile_.lastLevel());
    if (level == nullptr) {
        level = LevelCatalog::instance().find(1);
    }
    if (level == nullptr) {
        return;
    }

    session_.emplace(*level);
    sessionActive_ = true;
    won_ = false;
    selected_ = -1;
    animation_.reset();
    screen_ = Screen::Playing;
}

void Game::undo() {
    if (!session_.has_value()) {
        return;
    }

    if (session_->undo()) {
        selected_ = -1;
        saveCurrent();
        showToast("Regresar: -1 move");
    } else {
        showToast("Nothing to undo");
    }
}

void Game::saveCurrent() {
    if (!sessionActive_ || !session_.has_value()) {
        return;
    }

    std::string error;
    if (!historyStore_.setSave(session_->toSave(), &error)) {
        showToast("Could not save game: " + error, 3.0f);
    }
}

void Game::completeLevel() {
    if (!session_.has_value()) {
        return;
    }

    won_ = true;
    selected_ = -1;
    animation_.reset();

    const int level = session_->level().id();
    const int moves = session_->moves();
    const int minMoves = session_->level().minMoves();

    std::string error;
    if (historyStore_.recordCompletion(level, moves, minMoves, &error)) {
        const int unlocked = std::min(static_cast<int>(LevelCatalog::instance().size()), level + 1);
        if (unlocked > profile_.lastLevel()) {
            profile_.setLastLevel(unlocked);
        }
        profileStore_.save(profile_, &error);
        showToast("Level complete");
    } else {
        showToast("Could not save progress: " + error, 4.0f);
    }
}

void Game::nextLevel() {
    const int next = (session_.has_value() ? session_->level().id() : 0) + 1;
    const Level* level = LevelCatalog::instance().find(next);
    if (level == nullptr) {
        screen_ = Screen::MainMenu;
        return;
    }

    session_.emplace(*level);
    sessionActive_ = true;
    won_ = false;
    selected_ = -1;
    animation_.reset();
    screen_ = Screen::Playing;
}

void Game::loadInitialProfile() {
    Profile profile;
    std::string error;
    if (profileStore_.loadLast(&profile, &error)) {
        profile_ = profile;
        hasProfile_ = true;

        const HistoryStore::LoadResult result = historyStore_.load(profile.name());
        if (!result.ok) {
            showToast("History is corrupt: " + result.message, 5.0f);
        }
        screen_ = Screen::MainMenu;
        return;
    }

    std::vector<std::string> names;
    if (profileStore_.list(&names) && !names.empty()) {
        Profile first;
        if (profileStore_.load(names.front(), &first, &error)) {
            profile_ = first;
            hasProfile_ = true;
            profileStore_.saveLast(first.name(), &error);
            historyStore_.load(first.name());
            screen_ = Screen::MainMenu;
            return;
        }
    }

    screen_ = Screen::Registration;
}

std::string Game::registrationMessage() const {
    if (!errorMessage_.empty()) {
        return errorMessage_;
    }

    std::string error;
    if (!ProfileStore::isValidName(usernameInput_, &error)) {
        return error;
    }
    if (profileStore_.exists(usernameInput_)) {
        return "That username is already taken";
    }
    return "Username available";
}

bool Game::registrationHasError() const {
    if (!errorMessage_.empty()) {
        return true;
    }

    std::string error;
    if (!ProfileStore::isValidName(usernameInput_, &error)) {
        return true;
    }
    return profileStore_.exists(usernameInput_);
}

int Game::hoverBottle() const {
    if (screen_ != Screen::Playing || won_ || animation_.active() || !session_.has_value()) {
        return -1;
    }
    return boardRenderer_.hitTest(input_.getMouse().logicalX(), input_.getMouse().logicalY());
}

void Game::showToast(const std::string& message, float seconds) {
    toast_ = message;
    toastTimer_ = seconds;
}

void Game::drawToast() {
    const int fontSize = 22;
    const SDL_FRect textSize = ui_.measureText(toast_, fontSize);

    float width = std::max(360.0f, textSize.w + 60.0f);
    width = std::min(width, 1400.0f);
    const float x = (1920.0f - width) / 2.0f;
    const SDL_FRect panel{x, 950.0f, width, 56.0f};

    ui_.drawPanel(panel, SDL_Color{10, 14, 22, 225}, kAccent, 2.0f);
    ui_.drawText(panel, toast_, fontSize, kText);
}

void Game::renderRegistration() {
    ui_.drawPanel({560.0f, 200.0f, 800.0f, 680.0f}, kPanel, kBorder, 2.0f);
    ui_.drawText({560.0f, 240.0f, 800.0f, 60.0f}, "CREATE PROFILE", 44, kText);
    ui_.drawText({560.0f, 312.0f, 800.0f, 36.0f},
                 "3-20 characters, letters and numbers only.",
                 20, kSecondary);
    ui_.drawText({560.0f, 382.0f, 800.0f, 30.0f},
                 "USERNAME",
                 20, kSecondary, UIRenderer::HAlign::Left, UIRenderer::VAlign::Middle);
    ui_.drawTextInput(kRegisterField, usernameInput_, true, 28, kText, kBorder);

    const std::string message = registrationMessage();
    ui_.drawText({560.0f, 500.0f, 800.0f, 36.0f},
                 message,
                 20,
                 registrationHasError() ? kRed : kGreen);

    ui_.drawButton(kRegisterButton, "REGISTER", true, UIRenderer::Style::Primary);
    ui_.drawButton(kSecondaryButton,
                   registrationReturnToMenu_ ? "BACK" : "EXIT",
                   true,
                   UIRenderer::Style::Secondary);
    ui_.drawText({560.0f, 790.0f, 800.0f, 40.0f},
                 "Profiles are stored locally on this machine.",
                 18, kSecondary);
}

void Game::renderMainMenu() {
    ui_.drawText({0.0f, 150.0f, 1920.0f, 110.0f}, "PuzzleCore", 76, kText);
    ui_.drawText({0.0f, 268.0f, 1920.0f, 40.0f}, "A liquid sorting puzzle", 24, kSecondary);

    const int completed = static_cast<int>(historyStore_.data().entries.size());
    const int total = static_cast<int>(LevelCatalog::instance().size());
    const std::string info = "Player: " + profile_.name() +
                            "    |    Completed: " + std::to_string(completed) +
                            " / " + std::to_string(total);
    ui_.drawText({0.0f, 322.0f, 1920.0f, 34.0f}, info, 22, kSecondary);

    const Level* level = LevelCatalog::instance().find(profile_.lastLevel());
    std::string playLabel = "PLAY - LEVEL " + std::to_string(level != nullptr ? level->id() : 1);
    if (historyStore_.data().hasSave) {
        playLabel = "CONTINUE - LEVEL " + std::to_string(historyStore_.data().save.level());
    }

    ui_.drawButton(kMenuPlay, playLabel, true, UIRenderer::Style::Primary);
    ui_.drawButton(kMenuHistory, "HISTORY", true, UIRenderer::Style::Secondary);
    ui_.drawButton(kMenuNew, "NEW PLAYER", true, UIRenderer::Style::Secondary);
    ui_.drawButton(kMenuExit, "EXIT", true, UIRenderer::Style::Secondary);
}

void Game::renderPlaying() {
    if (!session_.has_value()) {
        return;
    }

    const Level& level = session_->level();
    ui_.drawPanel({0.0f, 0.0f, 1920.0f, 150.0f}, kPanel, kBorder, 2.0f);
    ui_.drawText({60.0f, 10.0f, 900.0f, 60.0f},
                 "LEVEL " + std::to_string(level.id()) + " - " + level.name(),
                 34, kText, UIRenderer::HAlign::Left, UIRenderer::VAlign::Middle);

    const HistoryEntry* best = historyStore_.entryFor(level.id());
    std::string bestText = "Best: --";
    if (best != nullptr) {
        bestText = "Best: " + std::to_string(best->moves);
    }

    ui_.drawText({60.0f, 80.0f, 700.0f, 36.0f},
                 "Moves: " + std::to_string(session_->moves()),
                 24, kText, UIRenderer::HAlign::Left, UIRenderer::VAlign::Middle);
    ui_.drawText({60.0f, 118.0f, 700.0f, 28.0f},
                 bestText,
                 20, kSecondary, UIRenderer::HAlign::Left, UIRenderer::VAlign::Middle);

    ui_.drawButton(kUndoButton, "UNDO (REGRESAR)", session_->canUndo(), UIRenderer::Style::Secondary);
    ui_.drawButton(kRestartButton, "RESTART", true, UIRenderer::Style::Secondary);
    ui_.drawButton(kHistoryButton, "HISTORY", true, UIRenderer::Style::Secondary);
    ui_.drawButton(kMenuButton, "MENU", true, UIRenderer::Style::Secondary);

    boardRenderer_.layout(session_->board());
    boardRenderer_.draw(renderer_, session_->board(), animation_, selected_, hoverBottle());

    ui_.drawText({0.0f, 820.0f, 1920.0f, 40.0f},
                 "Click a bottle to select, then another to pour.  R = Regresar.",
                 20, kSecondary);

    if (won_) {
        renderWinOverlay();
    }
}

void Game::renderWinOverlay() {
    if (!session_.has_value()) {
        return;
    }

    ui_.dim(0.68f);
    ui_.drawPanel({640.0f, 270.0f, 640.0f, 520.0f}, kPanel, kGold, 3.0f);
    ui_.drawText({640.0f, 305.0f, 640.0f, 60.0f}, "LEVEL COMPLETE", 38, kGold);

    const int stars = StarRating::calculate(session_->moves(), session_->level().minMoves());
    ui_.drawStars({760.0f, 390.0f, 400.0f, 90.0f}, stars, kGold, kEmptyStar);

    ui_.drawText({640.0f, 500.0f, 640.0f, 36.0f},
                 "Moves: " + std::to_string(session_->moves()),
                 26, kText);
    ui_.drawText({640.0f, 540.0f, 640.0f, 36.0f},
                 "Optimal: " + std::to_string(session_->level().minMoves()),
                 22, kSecondary);

    const bool hasNext = session_->level().id() < static_cast<int>(LevelCatalog::instance().size());
    if (hasNext) {
        ui_.drawButton(kWinNext, "NEXT LEVEL", true, UIRenderer::Style::Primary);
    }
    ui_.drawButton(kWinMenu, "MAIN MENU", true, UIRenderer::Style::Secondary);
}

void Game::renderHistory() {
    ui_.drawPanel({420.0f, 100.0f, 1080.0f, 880.0f}, kPanel, kBorder, 2.0f);
    ui_.drawText({420.0f, 140.0f, 1080.0f, 60.0f}, "HISTORY", 44, kText);
    ui_.drawText({420.0f, 208.0f, 1080.0f, 34.0f},
                 "Player: " + profile_.name(),
                 22, kSecondary, UIRenderer::HAlign::Left, UIRenderer::VAlign::Middle);

    const int completed = static_cast<int>(historyStore_.data().entries.size());
    const int total = static_cast<int>(LevelCatalog::instance().size());
    ui_.drawText({420.0f, 248.0f, 1080.0f, 30.0f},
                 "Levels completed: " + std::to_string(completed) + " / " + std::to_string(total),
                 20, kSecondary, UIRenderer::HAlign::Left, UIRenderer::VAlign::Middle);

    if (historyStore_.isCorrupt()) {
        ui_.drawPanel({480.0f, 292.0f, 960.0f, 92.0f},
                      SDL_Color{52, 20, 26, 235}, kRed, 2.0f);
        ui_.drawText({480.0f, 292.0f, 960.0f, 92.0f},
                     "History file is corrupt: " + historyStore_.corruptionMessage(),
                     18, kRed);
    }

    int y = 410;
    for (const HistoryEntry& entry : historyStore_.data().entries) {
        ui_.drawText({500.0f, static_cast<float>(y), 140.0f, 48.0f},
                     "LEVEL " + std::to_string(entry.level),
                     22, kText, UIRenderer::HAlign::Left, UIRenderer::VAlign::Middle);
        ui_.drawStars({660.0f, static_cast<float>(y), 140.0f, 48.0f},
                     entry.stars, kGold, kEmptyStar);
        ui_.drawText({840.0f, static_cast<float>(y), 300.0f, 48.0f},
                     "Moves: " + std::to_string(entry.moves),
                     22, kText, UIRenderer::HAlign::Right, UIRenderer::VAlign::Middle);
        ui_.drawPanel({500.0f, static_cast<float>(y + 54), 920.0f, 1.0f},
                      SDL_Color{50, 60, 80, 255},
                      SDL_Color{50, 60, 80, 255}, 1.0f);
        y += 64;
    }

    if (completed == 0) {
        ui_.drawText({420.0f, 470.0f, 1080.0f, 40.0f},
                     "No completed levels yet.",
                     24, kSecondary);
    }

    ui_.drawButton(kHistoryBack, "BACK", true, UIRenderer::Style::Secondary);
}

bool Game::shouldQuit() const {
    return quitRequested_;
}

bool Game::isPlaying() const {
    return screen_ == Screen::Playing;
}

int Game::currentMoves() const {
    return session_ ? session_->moves() : 0;
}

void Game::onExit() {
    if (sessionActive_ && session_.has_value() && !won_) {
        saveCurrent();
    }
    if (hasProfile_) {
        std::string error;
        profileStore_.saveLast(profile_.name(), &error);
    }
}

} // namespace puzzletecore