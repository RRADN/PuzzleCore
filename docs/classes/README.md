# PuzzleCore class documentation

One page per class created for the game layer. Pure logic lives in `src/game/logic`
and is SDL-free; rendering and game flow live in `src/game/render` and
`src/game/game.cpp`. The level generator (RQF3-RQF8) is intentionally not part
of this build: `LevelCatalog` ships five hand-authored levels that follow the
same contract a generated level would use.

## Index

| Class | File | Responsibility |
| :--- | :--- | :--- |
| `Game` | `src/game/game.hpp` | Screens, registration, play loop orchestration, save/continue, win overlay, input-to-action mapping. |
| `LiquidSegment` | `src/game/logic/liquidSegment.hpp` | One unit of liquid and its color. |
| `Bottle` | `src/game/logic/bottle.hpp` | Fixed-capacity stack of segments, pour amount, top run. |
| `Board` | `src/game/logic/board.hpp` | Ordered bottles and pour/solve operations over them. |
| `Level` | `src/game/logic/level.hpp` | Immutable level definition and validation. |
| `LevelCatalog` | `src/game/logic/levelCatalog.hpp` | Static lookup of the shipped levels. |
| `GameSession` | `src/game/logic/gameSession.hpp` | Active match: board, move counter, undo stack, save/load. |
| `Profile` | `src/game/logic/profile.hpp` | Registered player name, creation time, highest unlocked level. |
| `ProfileStore` | `src/game/logic/profileStore.hpp` | Per-profile files, settings, registration and loading. |
| `SaveGame` | `src/game/logic/saveGame.hpp` | Encoded/decoded in-progress match. |
| `HistoryStore` | `src/game/logic/historyStore.hpp` | Checksummed completion history and in-progress save. |
| `HistoryEntry` | `src/game/logic/historyEntry.hpp` | One completed level: level, moves, stars. |
| `StoragePaths` | `src/game/logic/storagePaths.hpp` | Root and derived paths for profiles/history/settings. |
| `StarRating` | `src/game/logic/starRating.hpp` | 1-3 star calculation against the move floor. |
| `TextRenderer` | `src/game/render/textRenderer.hpp` | Bitmap text measurement and drawing. |
| `BoardRenderer` | `src/game/render/boardRenderer.hpp` | Bottle row, liquid, highlights, hit testing. |
| `UIRenderer` | `src/game/render/uiRenderer.hpp` | Buttons, panels, text, text fields, stars, dimming. |
| `PourAnimation` | `src/game/render/pourAnimation.hpp` | Before/after snapshot for the visual transfer. |
| `Mouse` | `src/logic/input/mouse.cpp` | Window and logical pointer state with press/release edges. |
| `Input` | `src/logic/input/inputManager.hpp` | Aggregates keys, mouse, system inputs and actions. |

## Conventions

- Design space is 1920x1080. The window is 1280x720; all game coordinates are
  logical coordinates converted once by `Mouse::setLogicalPosition`.
- Pure logic must not include SDL. It is compiled into both `ADN_ENGINE` and
  `puzzlecore_tests`; the tests run with no video or audio driver.
- Invalid user input returns `false` plus an error string. Exceptions are used
  for constructor invariants (`Level`, `SaveGame`, `Bottle` capacity).
- Persistent data is validated on load. A corrupt history/profile is reported,
  never silently accepted, and a corrupt history is backed up before the next
  write.
- No networking. Files stay below the `data/` root.

## Build and test

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j8
./build/puzzlecore_tests
ctest --test-dir build --output-on-failure
```

The suite currently reports 22 cases / 279 checks / 0 failures for the pure
logic target, plus the `puzzlecore_smoke` integration test (main menu -> PLAY
-> real bottle clicks through the mouse, using the SDL dummy driver).

## Requirement map

| Requirement | Implemented in |
| :--- | :--- |
| RQF1, RQNF1-RQNF4 | `ProfileStore::isValidName`, `registerProfile` |
| RQF2, RQNF5 | `ProfileStore` per-profile files, `StoragePaths` |
| RQF3-RQF8, RQNF6-RQNF18 | Excluded: level generator not implemented (user request) |
| RQF9, RQNF19 | `Board::isSolved`, `GameSession::isSolved` |
| RQF10, RQNF20, RQNF21 | `HistoryStore::recordCompletion`, `SaveGame` |
| RQF11, RQNF22 | `StarRating::calculate` |
| RQF12 | `HistoryStore` entries, `Game::renderHistory` |
| RQF13, RQNF23 | `HistoryStore` load/save, `Game::saveCurrent` |
| RQF14, RQNF25 | `Game::startOrContinue`, `GameSession::fromSave` validation |
| RQF15, RQNF26 | `GameSession::undo` (Regresar/undo decrements moves, never below zero) |
| RQNF27 | C++17 (`target_compile_features cxx_std_17`) |
| RQNF28 | SDL3 (window, renderer, events, mouse) |
| RQNF29 | CMake >= 3.20 (`cmake_minimum_required`) |
| RQNF30 | Linux build path; Windows paths are in CMake but not executed here |
