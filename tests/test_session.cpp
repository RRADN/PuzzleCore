#include "test_framework.hpp"

#include "game/logic/gameSession.hpp"
#include "game/logic/levelCatalog.hpp"
#include "game/logic/saveGame.hpp"

#include <string>

namespace {

using puzzletecore::GameSession;
using puzzletecore::LevelCatalog;
using puzzletecore::SaveGame;

void testSessionPlayAndUndo() {
    const LevelCatalog& catalog = LevelCatalog::instance();
    const auto* level = catalog.find(1);
    GameSession session(*level);

    CHECK_EQ(session.moves(), 0);
    CHECK(!session.canUndo());
    CHECK(!session.isSolved());

    CHECK_EQ(session.pourAmount(0, 2), 2);
    CHECK_EQ(session.moves(), 0); // query does not modify the game

    CHECK(session.pour(0, 2));
    CHECK_EQ(session.moves(), 1);
    CHECK(session.canUndo());
    CHECK(!session.isSolved());

    CHECK(session.pour(1, 3));
    CHECK_EQ(session.moves(), 2);
    CHECK(session.isSolved());

    CHECK(session.undo());
    CHECK_EQ(session.moves(), 1);
    CHECK(!session.isSolved());

    CHECK(session.undo());
    CHECK_EQ(session.moves(), 0);
    CHECK(!session.canUndo());
    CHECK(!session.undo());
    CHECK_EQ(session.moves(), 0); // never negative
}

void testSessionInvalidPours() {
    const LevelCatalog& catalog = LevelCatalog::instance();
    GameSession session(*catalog.find(2));

    const int before = session.moves();
    CHECK(!session.pour(0, 0)); // same bottle
    CHECK(!session.pour(-1, 1));
    CHECK(!session.pour(0, 99));
    CHECK_EQ(session.moves(), before);
    CHECK(!session.canUndo());
}

void testSessionRestart() {
    const LevelCatalog& catalog = LevelCatalog::instance();
    GameSession session(*catalog.find(1));
    session.pour(0, 2);
    session.pour(1, 3);
    CHECK(session.isSolved());

    session.restart();
    CHECK_EQ(session.moves(), 0);
    CHECK(!session.canUndo());
    CHECK(!session.isSolved());
    CHECK_EQ(session.board().at(0).size(), 4);
}

void testSessionSaveRoundTrip() {
    const LevelCatalog& catalog = LevelCatalog::instance();
    GameSession session(*catalog.find(3));
    session.pour(0, 4);
    session.pour(1, 5);
    session.pour(2, 3);

    const SaveGame save = session.toSave();
    GameSession loaded;
    std::string error;
    CHECK(GameSession::fromSave(save, catalog, &loaded, &error));
    CHECK(error.empty());
    CHECK_EQ(loaded.level().id(), 3);
    CHECK_EQ(loaded.moves(), session.moves());
    CHECK(loaded.board().bottles().size() == session.board().bottles().size());
    for (std::size_t i = 0; i < loaded.board().bottles().size(); ++i) {
        CHECK(loaded.board().bottles()[i] == session.board().bottles()[i]);
    }
}

void testSessionFromSaveValidation() {
    const LevelCatalog& catalog = LevelCatalog::instance();
    GameSession session(*catalog.find(1));
    const SaveGame valid = session.toSave();

    GameSession loaded;
    std::string error;
    CHECK(GameSession::fromSave(valid, catalog, &loaded, &error));

    SaveGame unknownLevel(99, 0, {{0}, {}, {}, {}});
    CHECK(!GameSession::fromSave(unknownLevel, catalog, &loaded, &error));

    SaveGame wrongCount(2, 0, {{0}, {}});
    CHECK(!GameSession::fromSave(wrongCount, catalog, &loaded, &error));

    SaveGame fullBottle(1, 0, {{0, 0, 0, 0, 0}, {}, {}, {}});
    CHECK(!GameSession::fromSave(fullBottle, catalog, &loaded, &error));
}

} // namespace

void registerSessionTests() {
    test::add("GameSession", "pours, solves and undoes with move floor", testSessionPlayAndUndo);
    test::add("GameSession", "rejects invalid pours", testSessionInvalidPours);
    test::add("GameSession", "restart clears history", testSessionRestart);
    test::add("GameSession", "save round trip preserves the board", testSessionSaveRoundTrip);
    test::add("GameSession", "validates loaded saves", testSessionFromSaveValidation);
}