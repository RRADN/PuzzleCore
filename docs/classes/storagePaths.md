# StoragePaths

`src/game/logic/storagePaths.hpp` / `storagePaths.cpp`

## Purpose

Resolve the local data root and the derived paths for profiles, history and
settings. The app builds the root as `./data/`; tests pass a temporary folder.

## Layout

```
<root>/
  profiles/<name>.profile
  history/<name>.history
  settings.txt            (last_profile=<name>)
```

## Invariants

- The constructor stores the root and ensures it ends with `/` or `\\`.
- `profilesDir`/`historyDir` end with a separator; `ensureDirectories` creates
  both (errors are ignored by design because callers check the actual file
  operations; the app calls it before use).
- Paths are derived, never absolute-cached, so a moved root works.
- The class does not read or write files itself; stores use the paths.

## Public API

```cpp
explicit StoragePaths(std::string root);
const std::string& root() const;
std::string profilesDir() const;
std::string historyDir() const;
std::string profileFile(const std::string& name) const;
std::string historyFile(const std::string& name) const;
std::string settingsFile() const;
void ensureDirectories() const;
```

## Usage

```cpp
StoragePaths paths("./data");
paths.ensureDirectories();
ProfileStore store(paths);
HistoryStore history(paths, LevelCatalog::instance().size());
```

## Design decisions

- One root keeps filesystem access inside the allowed data directory
  (no networking, no arbitrary paths from user input beyond validated profile
  names).
- The class is tiny and stateless beyond the root; it is easy to test with a
  temporary directory.
- `profileFile`/`historyFile` concatenate the validated name; `ProfileStore`
  is the only caller and validates names first.

## Requirements

RQF2, RQNF5, RQF13, RQF14, RQNF20.
