#include "test_framework.hpp"

#include "game/logic/board.hpp"
#include "game/logic/level.hpp"
#include "game/logic/levelCatalog.hpp"
#include "game/logic/saveGame.hpp"
#include "game/logic/starRating.hpp"

#include <stdexcept>

namespace {

using puzzletecore::Board;
using puzzletecore::Bottle;
using puzzletecore::Color;
using puzzletecore::Level;
using puzzletecore::LevelCatalog;
using puzzletecore::SaveGame;

void testBottleCapacityAndStack() {
    Bottle bottle(3);
    CHECK(bottle.capacity() == 3);
    CHECK(bottle.isEmpty());
    CHECK(!bottle.isFull());
    CHECK(bottle.topColor() == std::nullopt);
    CHECK(bottle.pop() == std::nullopt);

    CHECK(bottle.push(7));
    CHECK(bottle.push(7));
    CHECK(bottle.push(7));
    CHECK(bottle.isFull());
    CHECK(!bottle.push(9));
    CHECK_EQ(bottle.size(), 3);
    CHECK_EQ(*bottle.topColor(), 7);
    CHECK_EQ(bottle.topRun(), 3);
    CHECK(bottle.isMonochrome());

    const auto top = bottle.pop();
    CHECK(top.has_value());
    CHECK_EQ(*top, 7);
    CHECK(bottle.size() == 2);
    CHECK(!bottle.isFull());
}

void testBottlePourAmount() {
    Bottle source(std::vector<Color>{1, 1, 2}, 4);
    Bottle empty(3);
    Bottle smallSpace(3);
    smallSpace.push(5);

    int amount = 0;
    CHECK(source.canPourInto(empty, amount));
    CHECK_EQ(amount, 1); // only the top run of 2s can move
    CHECK_EQ(source.pourAmount(empty), 1);

    CHECK(!source.canPourInto(smallSpace, amount));
    CHECK_EQ(amount, 0); // different top color
    CHECK_EQ(source.pourAmount(smallSpace), 0);

    Bottle tight(1);
    tight.push(3);
    CHECK(!source.canPourInto(tight, amount));
    CHECK_EQ(amount, 0); // different top color

    Bottle space(1);
    CHECK(source.canPourInto(space, amount));
    CHECK_EQ(amount, 1);

    Bottle full(2);
    full.push(2);
    full.push(2);
    CHECK(!source.canPourInto(full, amount));
    CHECK_EQ(source.pourAmount(full), 0); // full

    Bottle big(3);
    Bottle sourceRun(std::vector<Color>{4, 4, 4}, 3);
    CHECK(sourceRun.canPourInto(big, amount));
    CHECK_EQ(amount, 3); // destination capacity limits the run
}

void testBoardPoursAndSolved() {
    Board board({
        Bottle({0, 0, 1, 1}, 4),
        Bottle({2, 2, 3, 3}, 4),
        Bottle(4),
        Bottle(4)
    });

    CHECK(!board.isSolved());
    CHECK(board.count() == 4);
    CHECK(board.pourAmount(0, 2) == 2);
    CHECK_EQ(board.pour(0, 2), 2);
    CHECK_EQ(board.at(0).topColor(), std::optional<Color>(0));
    CHECK_EQ(board.at(2).topColor(), std::optional<Color>(1));
    CHECK(!board.isSolved());

    CHECK_EQ(board.pour(1, 3), 2);
    CHECK(board.isSolved());
    CHECK(board.at(1).isMonochrome());
    CHECK(board.at(3).isMonochrome());

    CHECK(!board.canPour(0, 0));
    CHECK(!board.canPour(9, 1));
    CHECK_EQ(board.pour(0, 1), 0);
}

void testBoardIsSolvedWithMixedColors() {
    Board board({
        Bottle({1, 2, 1, 2}, 4),
        Bottle(4)
    });
    CHECK(!board.isSolved());
    CHECK(board.at(0).isMonochrome() == false);
}

void testLevelValidationAndCreation() {
    Level level(1, "Test", 3, {{0, 0, 1}, {}}, 4);
    CHECK(level.id() == 1);
    CHECK(level.name() == "Test");
    CHECK(level.capacity() == 3);
    CHECK(level.bottleCount() == 2);
    CHECK(level.minMoves() == 4);
    CHECK(level.initialBottles().size() == 2);

    const auto bottles = level.createBottles();
    CHECK(bottles.size() == 2);
    CHECK_EQ(bottles[0].size(), 3);
    CHECK_EQ(bottles[1].size(), 0);

    bool threw = false;
    try {
        Level invalid(2, "Invalid", 2, {{0, 0, 0}}, 1);
        (void)invalid;
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    CHECK(threw);

    threw = false;
    try {
        Level invalid(2, "Invalid", 0, {}, 1);
        (void)invalid;
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    CHECK(threw);
}

void testLevelCatalog() {
    const LevelCatalog& catalog = LevelCatalog::instance();
    CHECK(catalog.size() == 5);
    CHECK(catalog.find(1) != nullptr);
    CHECK(catalog.find(1)->id() == 1);
    CHECK(catalog.find(5)->minMoves() == 24);
    CHECK(catalog.find(6) == nullptr);
    CHECK(catalog.find(0) == nullptr);
    CHECK(catalog.at(0).id() == 1);

    for (std::size_t i = 0; i < catalog.size(); ++i) {
        const Level& level = catalog.at(i);
        for (const auto& bottle : level.initialBottles()) {
            CHECK(bottle.size() <= static_cast<std::size_t>(level.capacity()));
        }
    }
}

void testStarRatingBoundaries() {
    CHECK_EQ(puzzletecore::StarRating::calculate(10, 10), 3);
    CHECK_EQ(puzzletecore::StarRating::calculate(12, 10), 3);
    CHECK_EQ(puzzletecore::StarRating::calculate(13, 10), 2);
    CHECK_EQ(puzzletecore::StarRating::calculate(15, 10), 2);
    CHECK_EQ(puzzletecore::StarRating::calculate(16, 10), 1);
    CHECK_EQ(puzzletecore::StarRating::calculate(0, 10), 3);
    CHECK_EQ(puzzletecore::StarRating::calculate(2, 2), 3);
    CHECK_EQ(puzzletecore::StarRating::calculate(3, 2), 2);
    CHECK_EQ(puzzletecore::StarRating::calculate(4, 2), 1);
}

void testSaveGameRoundTrip() {
    SaveGame save(3, 7, {{0, 1}, {}, {2, 2, 3}});
    const std::string encoded = save.encode();
    CHECK(encoded.find("3;7;") == 0);

    SaveGame decoded;
    std::string error;
    CHECK(SaveGame::decode(encoded, &decoded, &error));
    CHECK(error.empty());
    CHECK_EQ(decoded.level(), 3);
    CHECK_EQ(decoded.moves(), 7);
    CHECK_EQ(decoded.bottles().size(), 3);
    CHECK_EQ(decoded.bottles()[0].size(), 2);
    CHECK_EQ(decoded.bottles()[1].size(), 0);
    CHECK_EQ(decoded.bottles()[2].size(), 3);
    CHECK_EQ(decoded.bottles()[2][2], static_cast<Color>(3));
}

void testSaveGameRejectsInvalidData() {
    SaveGame valid(1, 0, {{0, 1}, {}});
    const std::string encoded = valid.encode();

    std::string error;
    SaveGame out;

    CHECK(!SaveGame::decode("", &out, &error));
    CHECK(!SaveGame::decode("1;0", &out, &error));
    CHECK(!SaveGame::decode("0;0;0:", &out, &error));
    CHECK(!SaveGame::decode("-1;0;0:", &out, &error));
    CHECK(!SaveGame::decode("1;x;0:", &out, &error));
    CHECK(!SaveGame::decode("1;0;2:0", &out, &error)); // count mismatch
    CHECK(!SaveGame::decode("1;0;1:0,1", &out, &error)); // count mismatch
    CHECK(!SaveGame::decode("1;0;:0", &out, &error));    // empty count
    CHECK(!SaveGame::decode("1;0;0", &out, &error));     // missing colon
    CHECK(!SaveGame::decode("1;0;0:0,256", &out, &error));
}

void testSaveGameRejectsInvalidConstructors() {
    bool threw = false;
    try {
        SaveGame save(0, 0, {{0}});
        (void)save;
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    CHECK(threw);

    threw = false;
    try {
        SaveGame save(1, -1, {{0}});
        (void)save;
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    CHECK(threw);

    threw = false;
    try {
        SaveGame save(1, -1, {{0}});
        (void)save;
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    CHECK(threw);

    threw = false;
    try {
        SaveGame save(1, 0, {});
        (void)save;
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    CHECK(threw);
}

} // namespace

void registerCoreTests() {
    test::add("Bottle", "capacity stack and top run", testBottleCapacityAndStack);
    test::add("Bottle", "pour amount respects color run and space", testBottlePourAmount);
    test::add("Board", "pours move segments and solve the level", testBoardPoursAndSolved);
    test::add("Board", "mixed bottle is not solved", testBoardIsSolvedWithMixedColors);
    test::add("Level", "validates data and creates bottles", testLevelValidationAndCreation);
    test::add("LevelCatalog", "has five valid levels", testLevelCatalog);
    test::add("StarRating", "applies the 1.2x / 1.5x boundaries", testStarRatingBoundaries);
    test::add("SaveGame", "round trips bottles and moves", testSaveGameRoundTrip);
    test::add("SaveGame", "rejects malformed saves", testSaveGameRejectsInvalidData);
    test::add("SaveGame", "rejects invalid constructors", testSaveGameRejectsInvalidConstructors);
}