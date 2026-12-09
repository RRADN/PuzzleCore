# Profile

`src/game/logic/profile.hpp` / `profile.cpp`

## Purpose

A registered local player: display name, creation timestamp and the highest
level the profile has unlocked (the next level the player may start).

## Invariants

- `name` is validated by `ProfileStore` before construction from user input
  (3-20 ASCII alphanumeric characters, unique).
- `createdAt` is an epoch-seconds timestamp.
- `lastLevel` starts at 1 and is advanced only after a level completion.
  `Profile` itself does not enforce an upper bound; the catalog does.

## Public API

```cpp
Profile() = default;
Profile(std::string name, std::int64_t createdAt, int lastLevel);

const std::string& name() const;
std::int64_t createdAt() const;
int lastLevel() const;
void setLastLevel(int lastLevel);
```

## Usage

```cpp
Profile profile("Ada", nowEpochSeconds(), 1);
profile.setLastLevel(3);
```

`ProfileStore` serializes/deserializes this value. The profile file contains
name, creation time and last level; the settings file remembers which profile
was last used.

## Design decisions

- The profile is a plain value object; validation and persistence belong to
  `ProfileStore`.
- `lastLevel` means "highest unlocked / next to play", so completing level N
  can set it to N+1 (capped by the catalog in `Game::completeLevel`).
- The default constructor allows stores and `loadLast` out-parameters; it is
  not a valid profile until fields are set.

## Requirements

RQF1, RQF2, RQF14, RQNF1-RQNF5.
