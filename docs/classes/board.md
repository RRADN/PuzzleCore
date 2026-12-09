# Board

`src/game/logic/board.hpp` / `board.cpp`

## Purpose

An ordered list of bottles and the operations over them. The board is the
authoritative match state for a level; move counting and undo belong to
`GameSession`.

## Invariants

- `count()` is the number of bottles; indices are 0..count-1.
- `at` and `pour*` reject out-of-range indices (`validIndex`).
- Queries (`canPour`, `pourAmount`, `isSolved`) do not mutate.
- `pour(from, to)` moves the maximum valid top run and returns the number of
  segments moved, or 0 when the pour is invalid.
- A level is solved when no bottle contains more than one color. Empty bottles
  and monochrome bottles count as solved; the level does not require every
  bottle to be full.

## Public API

```cpp
explicit Board(std::vector<Bottle> bottles);
const std::vector<Bottle>& bottles() const;
Bottle& at(int index);
const Bottle& at(int index) const;
int count() const;
bool validIndex(int index) const;
bool canPour(int from, int to) const;
int pourAmount(int from, int to) const;
int pour(int from, int to);
bool isSolved() const;
```

## Usage

```cpp
Board board(level.createBottles());
if (board.canPour(0, 2)) {
    const int moved = board.pour(0, 2);
}
```

`GameSession` wraps a board, counts pours and keeps the undo stack. It never
creates a new board for an undo; it restores a stored `Board` value.

## Design decisions

- The board is a value object and does not know about moves, undo, stars or I/O.
- `isSolved` follows RQNF19: a bottle is valid if it is empty or single-color,
  so levels can be finished with empty spare bottles.
- `pour` uses `Bottle::pourAmount` and moves exactly that many segments, so the
  returned count and the visual animation agree.

## Requirements

RQF9, RQNF19, RQF12.
