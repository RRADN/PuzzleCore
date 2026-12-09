# GameSession

`src/game/logic/gameSession.hpp` / `game.cpp`

## Purpose

The active match: the level, the mutable board, the move counter and the undo
stack. It is the object `Game` saves and restores.

## Invariants

- A fresh session starts from `Level::createBottles()` with 0 moves and an
  empty undo stack.
- `pour(from, to)` is atomic: it validates the pour, pushes the previous board
  on the undo stack, applies the pour, and increments the move counter by one.
  Invalid pours change nothing and do not increment.
- `undo()` restores the previous board and decrements moves by one; it returns
  false when the stack is empty and never moves below zero (RQF15/RQNF26).
- `restart()` returns to the initial board with 0 moves and an empty undo stack.
- `isSolved()` delegates to `Board::isSolved` (empty or single-color bottles).
- `fromSave` validates the level exists, the bottle count matches, no bottle
  exceeds the level capacity, and moves are non-negative before assigning `out`.
  It throws nothing on invalid data; it returns false and sets `*error`.

## Public API

```cpp
GameSession() = default;
explicit GameSession(const Level& level);

const Level& level() const;
const Board& board() const;
int moves() const;
bool canUndo() const;
int pourAmount(int from, int to) const; // query, no mutation
bool pour(int from, int to);
bool undo();
void restart();
bool isSolved() const;
SaveGame toSave() const;
static bool fromSave(const SaveGame& save, const LevelCatalog& catalog,
                    GameSession* out, std::string* error);
```

## Usage

```cpp
GameSession session(*LevelCatalog::instance().find(1));
if (session.pour(0, 2)) {
    // moves() == 1
}
if (session.undo()) {
    // moves() == 0, board restored
}
```

## Design decisions

- The undo stack stores full `Board` values, not inverse operations. It is
  simple and exact; levels are small. If a level grows large, switch to inverse
  operations or cap the stack.
- `pourAmount` is a query used by the animation; it does not push undo state.
- The default constructor exists so `std::optional`/`fromSave` can have an
  out-parameter; a default session is not playable until assigned.
- `fromSave` builds a fresh board from the level and then copies the saved
  bottles, so a save can never change capacity or bottle count.

## Requirements

RQF9-RQF15, RQNF19, RQNF21, RQNF26.
