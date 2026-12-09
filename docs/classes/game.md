# Game

`src/game/game.hpp` / `game.cpp`

## Purpose

Owns the game's screens and the flow between them:

1. `Registration` - create a local profile.
2. `MainMenu` - continue, history, new player, exit.
3. `Playing` - select a bottle, pour into another, undo, restart, save, open history.
4. `History` - list completions and stars for the profile.

It also owns the win overlay (stars, next level, main menu) and transient toasts.

## Invariants

- At most one active `GameSession` (`session_`). The board is authoritative and
  is mutated by `GameSession::pour` exactly once per accepted click.
- Selection (`selected_`) is view state; it is cleared when a pour is rejected,
  when the level restarts, when the win overlay appears, and after a pour.
- A level is marked won only when `GameSession::isSolved()` becomes true; the
  animation is reset so the overlay can be handled immediately.
- Progress is saved on every accepted pour, undo, restart, on menu/escape, and
  in `onExit`. A level completion updates `Profile::lastLevel` and the profile
  file.
- Corrupt history is reported in the UI and on a toast; it is not silently
  treated as empty. The first successful save backs it up.

## Public API

```cpp
Game(Render& renderer, Input& input, const StoragePaths& paths);
void update();
void render();
bool shouldQuit() const;
void onExit();
bool isPlaying() const;      // read-only query used by diagnostics/tests
int currentMoves() const;    // read-only query used by diagnostics/tests
```

The constructor reads the last profile (or the first profile) and creates the
data directories. `update()` advances the timer, animation, mouse logical
position and the current screen. `render()` clears the viewport and draws the
active screen. `onExit()` saves an unfinished match and the last profile.

## Usage

The app owns `Window`, `Render`, `Input` and this object. The loop is:

```cpp
input.update();
game.update();
game.render();
window.present();
```

The game calls `Mouse::setLogicalPosition` each frame, so clicks arrive in the
1920x1080 design space. `UIRenderer::clicked` and
`BoardRenderer::hitTest` use those logical coordinates.

## Design decisions

- Screens are an enum inside `Game`; there is no scene graph for the game UI.
- Drawing is immediate mode; the game reacts to click edges in `update()` and
  the same frame's `render()` shows the result.
- The animation is visual only: the board is already updated when
  `PourAnimation::start` is called. This keeps undo/save correct.
- Text uses a built-in bitmap font because SDL3_ttf is not available in this
  build environment; see `TextRenderer`.
- `isPlaying`/`currentMoves` are narrow read-only queries for the headless
  smoke harness and debugging; they do not expose mutable state.

## Verification

- Logic: `tests/test_session.cpp`, `tests/test_core.cpp`, `tests/test_persistence.cpp`.
- Flow: a headless smoke harness constructed the same `Window`/`Render`/`Input`/
  `Game`, seeded a temporary data root, clicked PLAY, then bottle 0 and an
  empty bottle; it observed `isPlaying() == true` and `currentMoves() == 1`.
  The harness used temporary read-only queries, not private access.
