# LevelCatalog

`src/game/logic/levelCatalog.hpp` / `levelCatalog.cpp`

## Purpose

Static access to the shipped level set. It is the only place the game asks
"which levels exist"; the generator module can replace the contents later
without changing the interface.

## Contents (current build)

| Id | Name | Capacity | Bottles | Min moves |
| :--- | :--- | ---: | ---: | ---: |
| 1 | First Pour | 4 | 4 | 2 |
| 2 | Sorting Day | 4 | 5 | 5 |
| 3 | Four Colors | 4 | 6 | 8 |
| 4 | Five Deep | 5 | 7 | 16 |
| 5 | Six Shooter | 6 | 8 | 24 |

Levels 1-2 have two empty bottles, 3 has two, 4 has two, 5 has two. The
generator requirements (bottles = level/8 + 4, max 11; colors = bottles - 1,
max 10) are not implemented; the hand-authored data follows the same
single-color-per-bottle finish contract.

## Invariants

- The catalog is a process-wide singleton with immutable contents.
- `find(1)` is the first level; `find(size())` is the last; out-of-range
  numbers return `nullptr`.
- `at(index)` uses zero-based indexing and throws `std::out_of_range` when
  invalid; `find` uses the UI/history one-based level number.

## Public API

```cpp
static const LevelCatalog& instance();
std::size_t size() const;
const Level& at(std::size_t index) const;
const Level* find(int levelNumber) const;
```

## Usage

```cpp
const auto& catalog = LevelCatalog::instance();
const Level* level = catalog.find(profile.lastLevel());
if (level == nullptr) {
    level = catalog.find(1);
}
```

`HistoryStore` is constructed with `catalog.size()` as `maxLevel` and rejects
saves/history entries for unknown levels.

## Design decisions

- Hardcoded levels keep the build independent of the forbidden generator and
  make the shipped game deterministic.
- The catalog exposes only read access; replacing it later means changing the
  singleton contents, not call sites.
- `find` is used for 1-based levels, `at` for zero-based iteration.

## Requirements

RQF3-RQF8 excluded; RQF14/RQNF25 use `find`.
