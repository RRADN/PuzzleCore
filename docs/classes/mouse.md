# Mouse

`src/logic/input/mouse.hpp` / `mouse.cpp`

## Purpose

Pointer state in both window and logical coordinates, with press/release edges
for the left/right buttons. The game uses logical coordinates (1920x1080) for
hit testing and UI layout.

## Invariants

- Call `update()` once per frame before reading button edges; it copies the
  previous state and samples `SDL_GetMouseState`.
- Call `setLogicalPosition(renderer)` after the window/logical presentation is
  configured to convert window pixels to logical coordinates. `Game` does this
  each frame.
- `leftPressed`/`rightPressed` are true on the frame the button transitions
  from up to down; `leftReleased`/`rightReleased` on the down-to-up frame.
- `*Down()` is true while the button is held.
- `x()/y()` are window coordinates; `logicalX()/logicalY()` are design-space
  coordinates (0..1920, 0..1080).

## API

```cpp
void update();
void setLogicalPosition(SDL_Renderer* renderer);

float x() const;
float y() const;
float logicalX() const;
float logicalY() const;

bool leftPressed() const;
bool leftReleased() const;
bool rightPressed() const;
bool rightReleased() const;
bool leftDown() const;
bool rightDown() const;
```

## Usage

```cpp
input.update();                        // keys + mouse
game.update();                         // Game calls setLogicalPosition and reads edges
if (mouse.leftPressed() && board.hitTest(mouse.logicalX(), mouse.logicalY()) >= 0) {
    // ...
}
```

### Automation/testing hooks

`injectMove(windowX, windowY)`, `injectPress()` and `injectRelease()` set the
pointer/button state directly instead of polling SDL. They are used by the
headless smoke harness to click real UI coordinates through the game's normal
update path; production code uses `update()` + `setLogicalPosition`.

## Design decisions

- Polling `SDL_GetMouseState` is simpler than event plumbing and matches the
  app's single input update; the app polls events separately for the window
  close/quit.
- `SDL_RenderCoordinatesFromWindow` (the current SDL3 name) handles the
  logical presentation and letterboxing; the old `SDL_RenderWindowToLogical`
  is not used.
- Button edges are stored as current/previous `uint32` flags, which makes the
  pressed/released queries trivial and independent of key repeat.

## Requirements

RQNF28; RQF1/RQF12 input handling.
