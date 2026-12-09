# ProfileStore

`src/game/logic/profileStore.hpp` / `profileStore.cpp`

## Purpose

Registration, validation, persistence and lookup of local profiles, plus the
"last profile" pointer in `settings.txt`.

## Responsibilities

- Validate usernames: non-empty, 3-20 characters, ASCII alphanumeric only,
  not already present (RQF1, RQNF1-RQNF4).
- Create one independent file per profile (`profiles/<name>.profile`) and mark
  it as last used (RQF2, RQNF5).
- Load/save profiles and the last-profile pointer.
- Report corrupt/unreadable data through `false` + `*error`; never silently
  accept a malformed profile.

## Invariants

- A profile file has exactly four lines: header, name, created, last_level.
  The name must match the requested name; `last_level >= 1`.
- `registerProfile` checks uniqueness, writes the profile, then writes the
  settings pointer; failures return false and do not leave a partially
  accepted registration.
- `saveLast` writes an atomic temp-file replacement.
- `loadLast` reads `last_profile=<name>` and loads that profile; a missing or
  invalid pointer is an error, not a silent fallback to an arbitrary profile.
- Filesystem access stays under the `StoragePaths` root.

## Public API

```cpp
explicit ProfileStore(const StoragePaths& paths);

static bool isValidName(const std::string& name, std::string* error = nullptr);
bool exists(const std::string& name) const;
bool list(std::vector<std::string>* out) const;
bool load(const std::string& name, Profile* out, std::string* error) const;
bool create(const Profile& profile, std::string* error);
bool save(const Profile& profile, std::string* error);
bool registerProfile(const std::string& name, Profile* out, std::string* error);
bool loadLast(Profile* out, std::string* error) const;
bool saveLast(const std::string& name, std::string* error) const;
```

## Usage

```cpp
ProfileStore store(paths);
Profile profile;
if (store.registerProfile("Ada", &profile, &error)) {
    store.saveLast("Ada", &error);
}
```

`Game` uses `loadLast` at startup and falls back to the first profile or the
registration screen. It calls `registerProfile` on the registration screen.

## Design decisions

- `isValidName` is static and pure so the UI and tests share one rule set.
- Profile files are separate per player (RQNF5); the settings file is the only
  shared file and stores just the last name.
- Corrupt profile data is an error; `Game` shows the registration screen when
  no valid last/first profile can be loaded, rather than inventing a profile.
- Atomic writes avoid leaving a truncated profile/settings file.

## Requirements

RQF1, RQF2, RQF14, RQNF1-RQNF5.
