# HistoryStore

`src/game/logic/historyStore.hpp` / `historyStore.cpp`

## Purpose

Completion history and the in-progress save for one profile. The file is
line-based, versioned, protected by a checksum, and validated strictly on load.

## File format

```
PUZZLE_CORE_HISTORY 1
name=<profile>
entries=<n>
LEVEL <level> <moves> <stars>
...
SAVE <encoded save>      (optional)
CHECKSUM <16 hex digits>
```

The checksum covers everything before the `CHECKSUM` line. The profile name in
the file must match the requested profile.

## Invariants

- A load with a missing checksum, bad checksum, wrong name, duplicate level,
  invalid level/moves/stars, oversized bottle, unknown level or negative moves
  is corrupt: `ok=false`, `corrupt=true`, and a message. It is never silently
  accepted.
- `recordCompletion` records the best entry per level (fewest moves) and
  clears any in-progress save. It backs up a corrupt existing file before
  writing the new one.
- `setSave` validates the save against the catalog (level, bottle count,
  capacity, non-negative moves) before storing it.
- `clearSave` removes the save but keeps completions.
- Writes are atomic (temp file + replacement) and stay under the data root.
- `maxLevel` bounds valid history levels.

## Public API

```cpp
HistoryStore(const StoragePaths& paths, int maxLevel);

struct Data { std::string name; std::vector<HistoryEntry> entries;
              bool hasSave=false; SaveGame save; };
struct LoadResult { bool ok=false; bool corrupt=false; std::string message;
                   Data data; };

LoadResult load(const std::string& name);
bool saveCurrent(std::string* error);
bool recordCompletion(int level, int moves, int minMoves, std::string* error);
bool setSave(const SaveGame& save, std::string* error);
bool clearSave(std::string* error);

const Data& data() const;
bool isCorrupt() const;
const std::string& corruptionMessage() const;
const HistoryEntry* entryFor(int level) const;
```

## Usage

```cpp
HistoryStore store(paths, catalog.size());
auto result = store.load(profile.name());
if (result.corrupt) { /* show warning; first save will back it up */ }
store.recordCompletion(level, moves, level.minMoves(), &error);
```

`Game` uses `entryFor` for the "Best" display and `data().entries` for the
history screen. `startOrContinue` uses `data().save` and `GameSession::fromSave`.

## Design decisions

- Checksum (FNV-1a 64-bit, hex) detects accidental corruption/tampering; the
  strict parser detects semantically invalid data that still checksums.
- Corrupt files are backed up to `<file>.corrupt` before the next write, so
  data is not silently destroyed.
- Best-entry-per-level keeps the history small and matches the "best score"
  requirement; `recordCompletion` replaces a worse entry.
- `Data` is the in-memory representation; `load` replaces it atomically in the
  object so readers see either the old or the new state.

## Requirements

RQF10, RQF12, RQF13, RQF14, RQNF20, RQNF21, RQNF23, RQNF24, RQNF25.
