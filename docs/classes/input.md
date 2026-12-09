# Input

`src/logic/input/inputManager.hpp` / `inputManager.cpp`

## Purpose

Aggregates the engine's input sources for the app loop: `Keys`, `Mouse`,
`SystemInputs` and `Actions`. `Input::update()` refreshes them in a fixed
order before game code reads them.

## Invariants

- `update()` order: keys, mouse, system inputs, game actions. The mouse logical
  position is set by the game (or by the app) after this, using the renderer.
- The game flow owns action semantics (ESC pauses/menu, R undo, etc.); `Input`
  only exposes state.
- `getKeys`/`getMouse` return non-const references so the UI can read and the
  game can inspect edges; they are not setters.

## API

```cpp
Input();
void update();

SystemInputs& getSystemInputs();
Action& getActions();
Keys& getKeys();
Mouse& getMouse();
```

## Usage

```cpp
input.update();
game.update();
```

The app constructs one `Input` and passes `getSystemInputs()` to `Render` and
`getKeys`/`getMouse` to `UIRenderer`/`Game`.

## Design decisions

- Aggregation keeps the app loop simple and lets the game depend on one input
  object; sources remain separately testable.
- The `Mouse` was added here for the game; the engine's `Keys`/system inputs
  are unchanged.
- No event queue ownership: the app's `Events` polls SDL events (quit, ImGui),
  while `Input::update` polls the current state. This is intentional for the
  game's polling model.

## Requirements

RQNF28; RQF1/RQF12 input handling.
