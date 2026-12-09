# Level

`src/game/logic/level.hpp` / `level.cpp`

## Purpose

Immutable definition of one level: id, display name, bottle capacity, initial
contents (bottom -> top per bottle) and the move floor used for stars.

The level generator module (RQF3-RQF8) is not part of this build. The catalog
supplies five hand-authored levels, but this class has no knowledge of how the
data was produced.

## Invariants

- `id > 0`, `capacity > 0`, `minMoves > 0`.
- At least one bottle.
- Every initial bottle has at most `capacity` segments.
- The level is immutable after construction; `createBottles` copies the data
  into mutable `Bottle` values.

## Public API

```cpp
Level() = default;
Level(int id, std::string name, int capacity,
      std::vector<std::vector<Color>> colorsBottomToTop, int minMoves);

int id() const;
const std::string& name() const;
int capacity() const;
int bottleCount() const;
int minMoves() const;
const std::vector<std::vector<Color>>& initialBottles() const;
std::vector<Bottle> createBottles() const;
```

The default constructor produces an invalid, empty level and exists so containers
and optional fields can hold a `Level` before assignment; it must not be used
for play.

## Usage

```cpp
const Level* level = LevelCatalog::instance().find(1);
if (level) {
    Board board(level->createBottles());
}
```

## Design decisions

- Validation lives in the constructor, so a malformed level cannot enter the
  catalog or a session.
- The initial data is stored as color vectors, not `Bottle` objects: capacity
  is a level property and the bottles are rebuilt for each new match.
- `minMoves` is required and positive; `StarRating` handles the edge case of a
  non-positive floor defensively.

## Requirements

RQF3-RQF8 are excluded; RQF9-RQF15 use a validated `Level`.
