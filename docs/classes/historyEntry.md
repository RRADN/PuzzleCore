# HistoryEntry

`src/game/logic/historyEntry.hpp`

## Purpose

One completed level stored in the profile history: level number, moves used
and stars earned.

## Invariants

- Produced only by `HistoryStore::recordCompletion`, which validates the level
  against the catalog and stars via `StarRating`.
- `stars` is 1-3; `moves` is non-negative; `level` is 1-based and unique per
  profile (one best entry per level).
- It is a plain value type with no I/O or validation of its own.

## Public API

```cpp
struct HistoryEntry {
    int level = 0;
    int moves = 0;
    int stars = 0;
};
```

## Usage

```cpp
for (const HistoryEntry& entry : history.data().entries) {
    // entry.level, entry.moves, entry.stars
}
```

## Design decisions

- A struct keeps the history simple; `HistoryStore` owns validation and
  ordering/best-score logic.
- The history screen derives its "completed N / total" count from the vector
  size; entries are unique per level by construction.

## Requirements

RQF10, RQF12.
