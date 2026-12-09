# SaveGame

`src/game/logic/saveGame.hpp` / `saveGame.cpp`

## Purpose

In-progress match serialization: level number, move count and the exact
contents of every bottle. `HistoryStore` stores one save per profile.

## Format

Single line, `;`-separated:

```
level;moves;bottle0;bottle1;...
```

Each bottle is `count:c1,c2,...` with the first color at the bottom. An empty
bottle is `0:`. Example:

```
3;2;4;0,0,1,1;4;2,2,3,3;0:;0:
```

## Invariants

- The constructor rejects level <= 0, moves < 0, an empty bottle list, and a
  bottle with more than 64 units.
- `decode` rejects missing fields, non-integers, negative counts, count/color
  mismatches, colors > 255, and non-empty bottles encoded as `0:`.
- `decode` does not know the level's capacity or bottle count; the caller
  (`HistoryStore::validateSave` / `GameSession::fromSave`) validates against
  the catalog before accepting the save.
- Encode/decode are exact for every valid state.

## Public API

```cpp
SaveGame() = default;
SaveGame(int level, int moves, std::vector<std::vector<Color>> colorsBottomToTop);

int level() const;
int moves() const;
const std::vector<std::vector<Color>>& bottles() const;
std::string encode() const;
static bool decode(const std::string& text, SaveGame* out, std::string* error);
```

## Usage

```cpp
SaveGame save = session.toSave();
std::string encoded = save.encode();

SaveGame loaded;
std::string error;
if (SaveGame::decode(encoded, &loaded, &error)) {
    // ...
}
```

## Design decisions

- Text format is human-readable and easy to checksum/version; it is not a
  binary format.
- The parser is strict but catalog-aware validation is left to the caller so
  `SaveGame` does not depend on `LevelCatalog`.
- The 64-unit cap bounds a malformed/oversized line before allocation.

## Requirements

RQF10, RQF13, RQF14, RQNF20, RQNF21.
